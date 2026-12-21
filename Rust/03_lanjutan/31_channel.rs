// =============================================================================
// MATERI 31 - CHANNEL & SHARED QUEUE (mpsc)
// =============================================================================
//
// PRASYARAT : materi 30 (thread, Arc, Mutex), trait Iterator
// ESTIMASI  : 45 menit
// FILE      : 03_lanjutan/31_channel.rs
//
// PETA BAGIAN:
//   1. Channel dasar: send, recv, dan iter
//   2. Multiple producer dengan clone sender
//   3. try_recv: menerima tanpa blocking
//   4. Shared queue Arc<Mutex<VecDeque<T>>> + worker pool mini
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 03_lanjutan/31_channel.rs -o 31_channel
//   .\31_channel
//
// CATATAN:
//   mpsc = multi-producer, single-consumer. Banyak sender boleh mengirim,
//   tetapi hanya ada satu Receiver. Channel putus saat SEMUA sender di-drop.
//   recv() menunggu (blocking), try_recv() langsung kembali dengan Ok atau
//   Err(Empty / Disconnected). Hasil dari banyak worker diurutkan sebelum
//   dicetak supaya output deterministik.
// =============================================================================

use std::collections::VecDeque;
use std::sync::mpsc;
use std::sync::{Arc, Mutex};
use std::thread;

fn main() {
    // -------------------------------------------------------------------------
    // 1. Channel dasar: send, recv, iter
    // -------------------------------------------------------------------------
    println!("=== 1. mpsc channel dasar ===");
    let (tx, rx) = mpsc::channel();
    let producer = thread::spawn(move || {
        for value in [3, 1, 4, 1, 5] {
            tx.send(value).expect("receiver sudah ditutup");
        }
        // `tx` di-drop di akhir closure -> recv() berikutnya mengembalikan Err
    });

    let mut received = Vec::new();
    while let Ok(value) = rx.recv() {
        received.push(value);
    }
    producer.join().expect("producer panik");
    received.sort();
    println!("recv() loop, terurut : {:?}", received);
    assert_eq!(received, vec![1, 1, 3, 4, 5]);

    // -------------------------------------------------------------------------
    // 2. Multiple producer: clone sender
    //    Receiver tetap satu; urutan pesan dari thread berbeda tidak dijamin.
    // -------------------------------------------------------------------------
    println!("\n=== 2. Multiple producer (clone sender) ===");
    let (tx, rx) = mpsc::channel();
    let tx_a = tx.clone();
    let tx_b = tx.clone();

    let producer_a = thread::spawn(move || {
        for number in 1..=3 {
            tx_a.send(format!("A{}", number)).unwrap();
        }
    });
    let producer_b = thread::spawn(move || {
        for number in 1..=3 {
            tx_b.send(format!("B{}", number)).unwrap();
        }
    });

    drop(tx); // sender asli tidak dipakai; channel tutup setelah clone di-drop
              // `rx` sebagai iterator: membaca sampai semua sender selesai.
    let mut messages: Vec<String> = rx.iter().collect();
    producer_a.join().expect("producer A panik");
    producer_b.join().expect("producer B panik");
    messages.sort();
    println!("semua pesan (terurut): {:?}", messages);
    assert_eq!(messages, vec!["A1", "A2", "A3", "B1", "B2", "B3"]);

    // -------------------------------------------------------------------------
    // 3. try_recv: non-blocking
    // -------------------------------------------------------------------------
    println!("\n=== 3. try_recv (non-blocking) ===");
    let (tx, rx) = mpsc::channel();
    tx.send(10).unwrap();
    tx.send(20).unwrap();
    println!("try_recv #1            : {:?}", rx.try_recv()); // Ok(10)
    println!("try_recv #2            : {:?}", rx.try_recv()); // Ok(20)
    println!("try_recv #3            : {:?}", rx.try_recv()); // Err(Empty)
    drop(tx);
    println!("setelah sender drop    : {:?}", rx.try_recv()); // Err(Disconnected)

    // -------------------------------------------------------------------------
    // 4. Worker pool mini dengan shared queue
    //    Arc<Mutex<VecDeque<T>>> menyimpan job; hasil dikirim ke channel.
    //    PENTING: lepas lock SEBELUM memproses job dan mengirim hasil agar
    //    worker lain bisa mengambil job berikutnya.
    // -------------------------------------------------------------------------
    println!("\n=== 4. Worker pool mini: Arc<Mutex<VecDeque<i32>>> ===");
    let queue = Arc::new(Mutex::new(VecDeque::from([1, 2, 3, 4, 5, 6, 7, 8, 9, 10])));
    let (result_tx, result_rx) = mpsc::channel::<(u32, i32)>();
    let worker_count = 3u32;
    let mut workers = Vec::new();

    for worker_id in 0..worker_count {
        let shared_queue = Arc::clone(&queue);
        let tx = result_tx.clone();
        workers.push(thread::spawn(move || loop {
            let job = {
                let mut guard = shared_queue.lock().expect("queue ter-poison");
                guard.pop_front()
            };
            let Some(value) = job else {
                break; // antrean kosong -> worker selesai
            };
            let processed = value * value;
            tx.send((worker_id, processed))
                .expect("receiver hasil sudah ditutup");
        }));
    }
    drop(result_tx); // hanya clone milik worker yang tersisa

    let mut results: Vec<(u32, i32)> = result_rx.iter().collect();
    for worker in workers {
        worker.join().expect("worker panik");
    }
    results.sort_by_key(|(_, processed)| *processed);
    let squares: Vec<i32> = results.iter().map(|(_, processed)| *processed).collect();
    let total: i32 = squares.iter().sum();

    println!("jumlah job diproses : {}", results.len());
    println!("hasil kuadrat (urut): {:?}", squares);
    println!("total               : {}", total);
    // Setiap job 1..=10 diambil tepat sekali; urutan antar-worker tidak penting.
    assert_eq!(squares, vec![1, 4, 9, 16, 25, 36, 49, 64, 81, 100]);
    assert_eq!(total, 385);
}

// =============================================================================
// LATIHAN:
//   1. Buat pipeline 3 tahap: producer mengirim angka 1..=10 -> tahap filter
//      (hanya genap) -> tahap akhir mengkuadratkan. Gunakan 2 channel dan 2
//      thread perantara, lalu cetak hasil terurut.
//   2. Buat channel `Result<u32, String>`; kirim beberapa hasil sukses dan
//      satu error dari thread, lalu kumpulkan keduanya di main.
//   3. Tambahkan batas antrean? Jelaskan kenapa `mpsc::channel()` tidak
//      memiliki backpressure, lalu coba `mpsc::sync_channel(2)` dan amati
//      perilaku `send` yang menunggu.
//   4. Pada worker pool, ubah job menjadi `String` dan hasilnya jumlah huruf.
//      Sort hasil berdasarkan nilai lalu cetak.
//   5. Buat fungsi `fn run_pool(jobs: Vec<u32>, workers: usize) -> Vec<u32>`
//      yang mengembalikan semua hasil terurut; uji dengan beberapa ukuran.
//   6. Jelaskan apa yang terjadi jika `drop(result_tx)` dihapus dan semua
//      worker sudah selesai (petunjuk: `result_rx.iter()` tidak pernah selesai).
// =============================================================================
