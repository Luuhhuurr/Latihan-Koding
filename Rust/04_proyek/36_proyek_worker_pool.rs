// =============================================================================
// MATERI 36 - PROYEK 4: WORKER POOL
// =============================================================================
//
// PRASYARAT : materi 30 (thread, Arc, Mutex), 31 (mpsc channel)
// ESTIMASI  : 90 menit
// FILE      : 04_proyek/36_proyek_worker_pool.rs
//
// PETA BAGIAN:
//   1. Antrean kerja bersama Arc<Mutex<VecDeque<T>>>
//   2. Worker: ambil kerja, lepas lock, kirim hasil lewat mpsc
//   3. Collect + join: tidak ada worker yang ditinggalkan
//   4. Urutkan hasil agar deterministik & ringkasan
//   5. Argumen CLI --workers / --jobs
//   +  Latihan
//
// CARA MENJALANKAN (dari folder Rust/):
//   rustc --edition 2021 04_proyek/36_proyek_worker_pool.rs -o 36_proyek_worker_pool
//   .\36_proyek_worker_pool                    (default: 4 worker, 12 job)
//   .\36_proyek_worker_pool --workers 4 --jobs 12
//
// CATATAN:
//   Worker mengambil satu job dengan lock, LALU MELEPAS lock sebelum memproses.
//   Jika lock dipegang sampai selesai, worker lain menunggu tanpa gunakan CPU
//   dan pool tidak lebih cepat dari satu thread. Urutan penyelesaian antar
//   worker tidak dijamin, jadi hasil diurutkan berdasarkan nilai job sebelum
//   dicetak. Semua JoinHandle di-join sebelum program selesai.
// =============================================================================

use std::collections::VecDeque;
use std::env;
use std::sync::mpsc;
use std::sync::{Arc, Mutex};
use std::thread;

// -----------------------------------------------------------------------------
// 1 & 2. Antrean bersama + worker
// -----------------------------------------------------------------------------
// Kerja: menghitung jumlah pembagi (divisor) sebuah bilangan. Sengaja dibuat
// ringan agar demo selesai cepat, tapi cukup untuk melihat distribusi kerja.
fn hitung_pembagi(n: u32) -> u64 {
    (1..=n).filter(|d| n % d == 0).count() as u64
}

fn jalankan_pool(jobs: Vec<u32>, worker_count: usize) -> Vec<(usize, u32, u64)> {
    let worker_count = worker_count.max(1);
    let antrean = Arc::new(Mutex::new(VecDeque::from(jobs)));
    let (tx, rx) = mpsc::channel::<(usize, u32, u64)>();

    let mut pekerja = Vec::new();
    for id in 0..worker_count {
        let antrean = Arc::clone(&antrean);
        let tx = tx.clone();
        pekerja.push(thread::spawn(move || loop {
            // Lock hanya dipegang saat mengambil job.
            let kerja = {
                let mut guard = antrean.lock().expect("antrean ter-poison");
                guard.pop_front()
            };
            let Some(nilai) = kerja else {
                break; // antrean kosong -> worker selesai
            };

            let hasil = hitung_pembagi(nilai);
            tx.send((id, nilai, hasil))
                .expect("penerima hasil sudah ditutup");
        }));
    }

    // -------------------------------------------------------------------------
    // 3 & 4. Kumpulkan hasil, join, urutkan
    // -------------------------------------------------------------------------
    drop(tx); // hanya sender milik worker yang tersisa -> iter() akan berakhir
    let mut hasil: Vec<(usize, u32, u64)> = rx.iter().collect();
    for pekerja in pekerja {
        pekerja.join().expect("worker panik");
    }

    // Urut berdasarkan nilai job (bukan worker) supaya output stabil.
    hasil.sort_by_key(|(_, nilai, _)| *nilai);
    hasil
}

// -----------------------------------------------------------------------------
// 5. Argumen CLI
// -----------------------------------------------------------------------------
fn arg_usize(args: &[String], kunci: &str) -> Option<usize> {
    args.iter()
        .position(|a| a == kunci)
        .and_then(|pos| args.get(pos + 1))
        .and_then(|value| value.parse().ok())
}

fn main() {
    let args: Vec<String> = env::args().skip(1).collect();
    let worker_count = arg_usize(&args, "--workers").unwrap_or(4);
    let job_count = arg_usize(&args, "--jobs").unwrap_or(12);

    if worker_count == 0 || job_count == 0 {
        eprintln!("--workers dan --jobs harus lebih dari 0");
        std::process::exit(1);
    }

    let jobs: Vec<u32> = (1..=job_count as u32).collect();
    println!(
        "=== WORKER POOL: {} worker, {} job ===",
        worker_count, job_count
    );

    let hasil = jalankan_pool(jobs.clone(), worker_count);

    println!("  worker | job | pembagi");
    println!("  -------+-----+--------");
    for (id, nilai, pembagi) in &hasil {
        println!("  {:>6} | {:>3} | {:>7}", id, nilai, pembagi);
    }

    let total: u64 = hasil.iter().map(|(_, _, p)| p).sum();
    println!("  ------------------------");
    println!("  total pembagi : {total}");
    println!("  job selesai   : {}", hasil.len());

    // Jaminan: setiap job diproses tepat sekali, terlepas dari jumlah worker.
    assert_eq!(hasil.len(), jobs.len());
    assert_eq!(
        hasil.iter().map(|(_, nilai, _)| *nilai).collect::<Vec<_>>(),
        jobs
    );
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Jalankan dengan `--workers 1`, `--workers 4`, dan
//               `--workers 20`; bandingkan hasil totalnya (harus sama).
// 2. [Mudah]    Tambahkan jeda buatan `thread::sleep(Duration::from_millis(1))`
//               di dalam worker dan amati apakah urutan `hasil` sebelum
//               diurutkan berubah.
// 3. [Sedang]   Ubah kerja menjadi `String` dan hasilnya `jumlah huruf vokal`;
//               tetap kembalikan hasil terurut berdasarkan input.
// 4. [Sedang]   Buat `fn jalankan_pool_timeout(jobs, workers, batas_ms)` yang
//               menghentikan worker setelah waktu tertentu memakai
//               `mpsc::recv_timeout` di main. Jelaskan bagaimana worker tahu
//               harus berhenti.
// 5. [Tantangan] Hilangkan `drop(tx)` dan amati apa yang terjadi pada
//               `rx.iter()`. Perbaiki dengan membiarkan closure scope atau
//               `mem::drop` pada tempat yang tepat, lalu jelaskan alasannya.
// =============================================================================
