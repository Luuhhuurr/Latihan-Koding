/*
 * =============================================================================
 * PROYEK 36 - TASK WORKER
 * =============================================================================
 *
 * PRASYARAT : materi 19, 20, 31
 * ESTIMASI  : 60 menit
 * FILE      : 04_proyek/36_proyek_task_worker.js
 *
 * PETA BAGIAN:
 *   1. Model job
 *   2. Skrip worker (inline)
 *   3. Pembagian kerja & pengumpulan hasil
 *   4. Ringkasan deterministik
 *   5. Demo & argumen CLI
 *   +  Latihan
 *
 * CARA MENJALANKAN:
 *   node 04_proyek/36_proyek_task_worker.js
 *   node 04_proyek/36_proyek_task_worker.js --workers 2 --jobs 8
 *
 * CATATAN:
 *   Worker dibuat dari string dengan opsi `eval: true` agar file tetap mandiri.
 *   Semua worker di-terminate sebelum exit; hasil diurutkan berdasarkan id.
 * =============================================================================
 */

import { Worker } from "node:worker_threads";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { existsSync, unlinkSync, writeFileSync } from "node:fs";

// -----------------------------------------------------------------------------
// 1. Model job
// -----------------------------------------------------------------------------
function buatJobs(jumlah) {
  return Array.from({ length: jumlah }, (_, i) => ({
    id: i + 1,
    nilai: ((i + 1) * 37) % 101,
  }));
}

// -----------------------------------------------------------------------------
// 2. Skrip worker
// -----------------------------------------------------------------------------
const kodeWorker = `
const { parentPort, workerData } = require("node:worker_threads");
const { jobs, nomor } = workerData;
const hasil = jobs.map((j) => ({ id: j.id, nilai: j.nilai * 2, pekerja: nomor }));
parentPort.postMessage(hasil);
`;

function jalankanWorker(jobs, nomor) {
  return new Promise((resolve, reject) => {
    const worker = new Worker(kodeWorker, {
      eval: true,
      workerData: { jobs, nomor },
    });
    worker.on("message", resolve);
    worker.on("error", reject);
    worker.on("exit", (kode) => {
      if (kode !== 0) reject(new Error(`worker ${nomor} keluar dengan kode ${kode}`));
    });
  });
}

// -----------------------------------------------------------------------------
// 3. Pembagian kerja
// -----------------------------------------------------------------------------
function bagiRata(jobs, jumlah) {
  const bagian = Array.from({ length: jumlah }, () => []);
  jobs.forEach((job, i) => bagian[i % jumlah].push(job));
  return bagian;
}

async function jalankan(jobs, jumlahPekerja) {
  const bagian = bagiRata(jobs, jumlahPekerja);
  const hasil = await Promise.all(
    bagian.map((bagianJobs, i) => jalankanWorker(bagianJobs, i + 1))
  );
  return hasil.flat().sort((a, b) => a.id - b.id);
}

// -----------------------------------------------------------------------------
// 4. Ringkasan
// -----------------------------------------------------------------------------
function ringkasan(hasil) {
  const total = hasil.reduce((n, h) => n + h.nilai, 0);
  const dipakai = new Set(hasil.map((h) => h.pekerja)).size;
  console.log(`  job selesai    : ${hasil.length}`);
  console.log(`  worker dipakai : ${dipakai}`);
  console.log(`  total nilai    : ${total}`);
  console.log("  hasil (terurut):");
  hasil.forEach((h) => console.log(`    ${h.id} | ${h.nilai} | worker ${h.pekerja}`));
}

// -----------------------------------------------------------------------------
// 5. Demo & CLI
// -----------------------------------------------------------------------------
function ambilArg(args, nama, bawaan) {
  const i = args.indexOf(nama);
  return i < 0 ? bawaan : Number(args[i + 1]);
}

const args = process.argv.slice(2);
const workers = ambilArg(args, "--workers", 3);
const jobs = ambilArg(args, "--jobs", 10);

if (!Number.isInteger(workers) || workers < 1 ||
    !Number.isInteger(jobs) || jobs < 1) {
  console.error("--workers dan --jobs harus bilangan bulat > 0");
  process.exitCode = 1;
} else {
  console.log("=== Demo Task Worker ===");
  console.log(`  workers: ${workers}, jobs: ${jobs}`);
  const path = join(tmpdir(), `task-worker-${process.pid}.txt`);
  try {
    const hasil = await jalankan(buatJobs(jobs), workers);
    ringkasan(hasil);
    writeFileSync(path, hasil.map((h) => `${h.id}:${h.nilai}`).join("\n"), "utf8");
    console.log("\n  ringkasan ditulis:", existsSync(path));
  } catch (error) {
    console.error("worker gagal:", error);
    process.exitCode = 1;
  } finally {
    if (existsSync(path)) unlinkSync(path);
    console.log("  berkas dibersihkan:", !existsSync(path));
  }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Coba --workers 1 dan --workers 4, bandingkan hasilnya.
// 2. [Mudah]    Tampilkan urutan hasil sebelum di-sort.
// 3. [Sedang]   Kirim pekerjaan dari file JSON ke worker.
// 4. [Sedang]   Tambah job yang melempar error dan tangani di main thread.
// 5. [Tantangan] Buat worker pool yang bisa menerima job baru saat ada worker
//               selesai, tanpa menunggu semua batch.
// =============================================================================
