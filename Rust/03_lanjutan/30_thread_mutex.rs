// =============================================================================
// MATERI 30 - THREAD & MUTEX
// =============================================================================
//
// PRASYARAT : ownership, borrowing, closure `move`, trait Send & Sync
// ESTIMASI  : 50 menit
// FILE      : 03_lanjutan/30_thread_mutex.rs
//
// PETA BAGIAN:
//   1. thread::spawn, move, join
//   2. Arc<Mutex<T>>: shared mutable state
//   3. Poison error & cara memulihkan data
//   4. AtomicUsize & memory ordering
//   5. Kenapa data race dicegah compiler
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 03_lanjutan/30_thread_mutex.rs -o 30_thread_mutex
//   .\30_thread_mutex
//
// CATATAN:
//   Thread membuat output mudah berbeda urutan. Demo ini mengumpulkan hasil
//   tiap thread lalu mengurutkan atau menjumlahkannya, sehingga output selalu
//   sama di setiap eksekusi.
// =============================================================================

use std::panic;
use std::sync::atomic::{AtomicUsize, Ordering};
use std::sync::{Arc, Mutex};
use std::thread;

fn main() {
    // -------------------------------------------------------------------------
    // 1. spawn + move + join
    //    `move` memindahkan ownership variabel ke closure thread.
    //    join() menunggu thread selesai dan mengembalikan Result<T, _>.
    // -------------------------------------------------------------------------
    println!("=== 1. thread::spawn + move + join ===");
    let base = 10u32;
    let handles: Vec<_> = (1..=4u32)
        .map(|index| {
            thread::spawn(move || {
                let value = base + index;
                (index, value, value * value)
            })
        })
        .collect();

    let mut results = Vec::new();
    for handle in handles {
        let result = handle.join().expect("thread panik");
        results.push(result);
    }
    results.sort_by_key(|(index, _, _)| *index);
    for (index, value, square) in &results {
        println!(
            "thread {}: basis + {} = {}, kuadrat = {}",
            index, index, value, square
        );
    }

    // -------------------------------------------------------------------------
    // 2. Arc<Mutex<T>>: banyak thread, satu data mutable
    //    Arc  -> shared ownership (referensi bersyarat lintas thread)
    //    Mutex -> hanya satu thread yang bisa memegang guard pada satu waktu
    // -------------------------------------------------------------------------
    println!("\n=== 2. Arc<Mutex<u32>> ===");
    let counter = Arc::new(Mutex::new(0u32));
    let worker_count = 4u32;
    let increments_per_worker = 2_500u32;
    let mut handles = Vec::new();
    for worker in 0..worker_count {
        let shared = Arc::clone(&counter);
        handles.push(thread::spawn(move || {
            for _ in 0..increments_per_worker {
                // lock() menunggu sampai lock tersedia.
                // MutexGuard otomatis dilepas saat variabel keluar scope.
                let mut value = shared.lock().expect("mutex ter-poison");
                *value += 1;
            }
            worker
        }));
    }
    for handle in handles {
        handle.join().expect("worker panik");
    }
    let total = *counter.lock().expect("mutex ter-poison");
    println!(
        "{} thread x {} increment = {}",
        worker_count, increments_per_worker, total
    );
    assert_eq!(total, 10_000);

    // -------------------------------------------------------------------------
    // 3. Poison error
    //    Jika thread panik SAAT memegang MutexGuard, mutex menjadi "poisoned".
    //    lock() berikutnya mengembalikan Err(PoisonError) yang masih membungkus
    //    guard; data bisa diambil lewat into_inner() jika memang aman dipakai.
    // -------------------------------------------------------------------------
    println!("\n=== 3. Poison error & pemulihan ===");
    let shared = Arc::new(Mutex::new(99u32));
    let poison_source = Arc::clone(&shared);

    // Redam pesan panic di stderr agar output demo tetap rapi.
    let previous_hook = panic::take_hook();
    panic::set_hook(Box::new(|_| {}));
    let joined = thread::spawn(move || {
        let mut guard = poison_source.lock().expect("lock pertama sukses");
        *guard = 123;
        panic!("panic saat memegang lock");
    })
    .join();
    panic::set_hook(previous_hook);

    println!("thread panik? {}", joined.is_err());
    match shared.lock() {
        Ok(guard) => println!("lock sukses, nilai = {}", *guard),
        Err(poisoned) => {
            println!("mutex ter-poison: true");
            let guard = poisoned.into_inner();
            println!("nilai tetap bisa diambil: {}", *guard);
            assert_eq!(*guard, 123);
        }
    }

    // -------------------------------------------------------------------------
    // 4. AtomicUsize: counter tanpa Mutex
    //    Operasi atomik tidak bisa disela thread lain. Ordering mengatur
    //    seberapa ketat urutan memori:
    //      Relaxed -> paling longgar, cukup untuk counter mandiri
    //      SeqCst  -> urutan global paling ketat, paling mudah dipahami
    // -------------------------------------------------------------------------
    println!("\n=== 4. Arc<AtomicUsize> ===");
    let atomic_counter = Arc::new(AtomicUsize::new(0));
    let mut handles = Vec::new();
    for _ in 0..worker_count {
        let shared = Arc::clone(&atomic_counter);
        handles.push(thread::spawn(move || {
            for _ in 0..increments_per_worker {
                shared.fetch_add(1, Ordering::SeqCst);
            }
        }));
    }
    for handle in handles {
        handle.join().expect("worker panik");
    }
    let atomic_total = atomic_counter.load(Ordering::SeqCst);
    println!("hasil atomic = {}", atomic_total);
    assert_eq!(atomic_total, 10_000);

    // -------------------------------------------------------------------------
    // 5. Kenapa data race dicegah compiler?
    //    Data race = dua thread mengakses data sama, minimal satu menulis,
    //    tanpa sinkronisasi. Rust mencegahnya lewat ownership + trait:
    //      - `Rc<T>` bukan Send  -> tidak bisa dipindah ke thread lain.
    //      - `&mut T` eksklusif  -> tidak bisa dibagi tanpa Mutex.
    //      - `Mutex<T>` adalah Sync jika T: Send -> aman dibagi lewat Arc.
    //    Contoh yang DITOLAK compiler (jangan di-uncomment):
    //      let data = std::rc::Rc::new(vec![1, 2, 3]);
    //      thread::spawn(move || println!("{:?}", data));
    //      // error[E0277]: `Rc<Vec<i32>>` cannot be sent between threads safely
    // -------------------------------------------------------------------------
    println!("\n=== 5. Data race & compiler ===");
    println!("Rc<T> tidak Send       -> ditolak saat dipindah ke thread (E0277)");
    println!("&mut T tidak bisa dibagi -> perlu Mutex untuk akses eksklusif");
    println!("Arc<Mutex<T>>          -> shared ownership + akses berurutan aman");

    // Peringatan: beberapa lock yang diambil dengan urutan berbeda bisa
    // deadlock. Jaga scope guard tetap pendek dan hindari lock bersarang.
}

// =============================================================================
// LATIHAN:
//   1. Spawn 5 thread yang masing-masing menghitung jumlah angka 1..=n (n beda),
//      kumpulkan hasilnya dalam struct, urutkan, lalu cetak tabelnya.
//   2. Buat `Arc<Mutex<Vec<String>>>` tempat 3 thread menambahkan nama thread
//      masing-masing 3 kali. Setelah join, sort Vec lalu cetak.
//   3. Ganti `Mutex<u32>` pada bagian 2 dengan `AtomicU32` dan bandingkan
//      kecepatannya secara kasar memakai `std::time::Instant`.
//   4. Buat demo `Arc<RwLock<Vec<u32>>>`: 2 thread pembaca dan 1 penulis.
//      Jelaskan kapan RwLock lebih cocok daripada Mutex.
//   5. Buat thread yang panic, tangkap dengan `join().is_err()`, lalu
//      pulihkan Mutex yang ter-poison dengan `into_inner`. Cetak isinya.
//   6. Jelaskan (dalam komentar) kenapa `Rc<RefCell<T>>` tidak bisa dipakai
//      untuk berbagi data antar thread.
// =============================================================================
