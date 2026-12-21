/*
 * =============================================================================
 * MATERI 20 - WORKER THREADS
 * =============================================================================
 *
 * PRASYARAT : materi 19 (Promise), materi 06 (console/process)
 * ESTIMASI  : 50 menit
 * FILE      : 03_lanjutan/20_worker_threads.js
 *
 * PETA BAGIAN:
 *   1. Konsep worker thread
 *   2. Membuat worker dari kode string (`eval`)
 *   3. Message passing dengan `workerData` dan `parentPort`
 *   4. Menunggu worker selesai (join)
 *   5. Merangkum hasil secara deterministik
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 03_lanjutan/20_worker_threads.js
 *
 * CATATAN:
 *   Worker dijalankan dari string dengan opsi `eval: true`, jadi tidak ada
 *   berkas tambahan di repo. Setiap worker di-`join` lewat event `exit`;
 *   `terminate()` dipakai sebagai pengaman di `finally`.
 * =============================================================================
 */

import { Worker } from "node:worker_threads";

// -----------------------------------------------------------------------------
// 1. Konsep worker thread
// -----------------------------------------------------------------------------
// Worker thread menjalankan JavaScript di thread terpisah. Cocok untuk tugas
// CPU-intensif karena tidak memblokir event loop thread utama. Komunikasi
// dilakukan dengan mengirim pesan (bukan membagi memori secara langsung).

console.log("=== 1. Konsep ===");
console.log("  Worker tersedia :", typeof Worker === "function");

// -----------------------------------------------------------------------------
// 2 & 3. Membuat worker dan message passing
// -----------------------------------------------------------------------------
// `workerData` adalah data sekali jalan saat worker dibuat. `parentPort` dipakai
// worker untuk mengirim pesan kembali ke thread utama.

const kodeAnak = `
  const { parentPort, workerData } = require("node:worker_threads");
  let jumlah = 0;
  for (let i = workerData.awal; i <= workerData.akhir; i++) jumlah += i;
  parentPort.postMessage({ tugas: workerData.nama, jumlah, threadId: workerData.nama });
`;

const tugas = [
  { nama: "A", awal: 1, akhir: 10 },
  { nama: "B", awal: 1, akhir: 5 },
  { nama: "C", awal: 3, akhir: 3 },
];

console.log("\n=== 2. Message passing ===");
console.log("  tugas dikirim :", tugas.map((t) => t.nama).join(", "));

// -----------------------------------------------------------------------------
// 4. Menunggu worker selesai (join)
// -----------------------------------------------------------------------------
// Fungsi ini membuat satu worker, mengumpulkan pesannya, lalu resolve ketika
// event `exit` terjadi. Error ditangkap agar Promise tidak menggantung.

const pekerjaAktif = [];

function jalankanWorker(data) {
  return new Promise((resolve, reject) => {
    const pekerja = new Worker(kodeAnak, { eval: true, workerData: data });
    pekerjaAktif.push(pekerja);
    let pesan = null;
    let pesanError = null;

    pekerja.on("message", (nilai) => (pesan = nilai));
    pekerja.on("error", (err) => (pesanError = err.message));
    pekerja.on("exit", (kode) => {
      if (pesanError) reject(new Error(pesanError));
      else resolve({ ...pesan, kodeKeluar: kode });
    });
  });
}

const hasil = [];

try {
  // Dijalankan paralel, tetapi hasil diurutkan sebelum dicetak.
  const janji = tugas.map((data) => jalankanWorker(data));
  const selesai = await Promise.all(janji);
  selesai.forEach((item) => hasil.push(item));
} finally {
  // `terminate()` hanya pengaman: worker yang sudah exit tetap aman dipanggil.
  await Promise.all(pekerjaAktif.map((p) => p.terminate().catch(() => 0)));
}

console.log("\n=== 4. Join selesai ===");
console.log("  worker bergabung :", hasil.length === tugas.length);

// -----------------------------------------------------------------------------
// 5. Ringkasan deterministik
// -----------------------------------------------------------------------------
console.log("\n=== 5. Hasil (diurutkan) ===");
hasil.sort((a, b) => a.tugas.localeCompare(b.tugas, "id"));
hasil.forEach((item) => {
  console.log(`  ${item.tugas} : jumlah=${item.jumlah}, exit=${item.kodeKeluar}`);
});

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat worker yang mengirim pesan "halo dari worker", lalu
//               cetak pesan tersebut di thread utama.
// 2. [Mudah]    Kirim `workerData: { angka: 6 }` dan cetak hasil `angka * 2`.
// 3. [Sedang]   Buat tiga worker yang masing-masing menghitung pangkat dua
//               dari sebuah angka, lalu urutkan hasil berdasarkan angka.
// 4. [Sedang]   Tangkap event `error` dari worker yang sengaja melempar error
//               dan cetak pesannya tanpa membuat program keluar dengan kode 1.
// 5. [Tantangan] Buat worker pool berisi dua worker yang memproses enam tugas;
//               gunakan antrean, join semua worker, lalu cetak hasil yang sudah
//               diurutkan berdasarkan nomor tugas.
// =============================================================================
