/*
 * =============================================================================
 * PROYEK 36 - TASK QUEUE BER-TYPE
 * =============================================================================
 *
 * PRASYARAT : materi 09, 19, 26, 28
 * ESTIMASI  : 60 menit
 * FILE      : 04_proyek/36_proyek_task_queue.ts
 *
 * PETA BAGIAN:
 *   1. Model job & hasil
 *   2. Pekerja async
 *   3. Queue dengan batas concurrency
 *   4. Hasil deterministik & ringkasan
 *   5. Demo & argumen CLI
 *   +  Latihan
 *
 * CARA MENJALANKAN:
 *   node 04_proyek/36_proyek_task_queue.ts
 *   node 04_proyek/36_proyek_task_queue.ts --workers 2 --jobs 8
 *
 * CATATAN:
 *   Nilai job dibuat dari rumus tetap (bukan random) agar output identik.
 *   Hasil diurutkan sebelum dicetak, dan file ringkasan dibuat di folder
 *   sementara lalu dibersihkan.
 * =============================================================================
 */

import { existsSync, unlinkSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";

// -----------------------------------------------------------------------------
// 1. Model
// -----------------------------------------------------------------------------
type Job = {
  id: number;
  nilai: number;
};

type Hasil = {
  id: number;
  nilai: number;
  pekerja: number;
};

function buatJobs(jumlah: number): Job[] {
  return Array.from({ length: jumlah }, (_, i) => ({
    id: i + 1,
    nilai: ((i + 1) * 37) % 101,
  }));
}

// -----------------------------------------------------------------------------
// 2. Pekerja
// -----------------------------------------------------------------------------
async function kerjakan(job: Job, pekerja: number): Promise<Hasil> {
  await new Promise<void>((resolve) => setTimeout(resolve, 1));
  return { id: job.id, nilai: job.nilai * 2, pekerja };
}

// -----------------------------------------------------------------------------
// 3. Queue
// -----------------------------------------------------------------------------
async function jalankan(jobs: Job[], jumlahPekerja: number): Promise<Hasil[]> {
  const hasil: Hasil[] = [];
  let berikutnya = 0;
  const pekerja: Promise<void>[] = [];

  for (let p = 0; p < jumlahPekerja; p++) {
    const nomorPekerja = p + 1;
    pekerja.push((async () => {
      while (true) {
        const indeks = berikutnya++;
        if (indeks >= jobs.length) return;
        hasil.push(await kerjakan(jobs[indeks]!, nomorPekerja));
      }
    })());
  }

  await Promise.all(pekerja);
  return hasil.sort((a, b) => a.id - b.id);
}

// -----------------------------------------------------------------------------
// 4. Ringkasan
// -----------------------------------------------------------------------------
function ringkasan(hasil: Hasil[]): void {
  const total = hasil.reduce((n, h) => n + h.nilai, 0);
  const dipakai = new Set(hasil.map((h) => h.pekerja)).size;
  console.log(`  job selesai : ${hasil.length}`);
  console.log(`  pekerja dipakai: ${dipakai}`);
  console.log(`  total nilai : ${total}`);
  console.log("  hasil (terurut):");
  hasil.forEach((h) => console.log(`    ${h.id} | ${h.nilai} | worker ${h.pekerja}`));
}

// -----------------------------------------------------------------------------
// 5. Demo & CLI
// -----------------------------------------------------------------------------
function argumen(args: string[], nama: string, bawaan: number): number {
  const i = args.indexOf(nama);
  if (i < 0) return bawaan;
  return Number(args[i + 1]);
}

async function main(): Promise<void> {
  const args = process.argv.slice(2);
  const pekerja = argumen(args, "--workers", 3);
  const jumlah = argumen(args, "--jobs", 10);

  if (!Number.isInteger(pekerja) || pekerja < 1 ||
      !Number.isInteger(jumlah) || jumlah < 1) {
    console.error("--workers dan --jobs harus bilangan bulat > 0");
    process.exitCode = 1;
    return;
  }

  console.log("=== Demo Task Queue ===");
  console.log(`  workers: ${pekerja}, jobs: ${jumlah}`);
  const path = join(tmpdir(), `ts-task-hasil-${process.pid}.txt`);
  try {
    const hasil = await jalankan(buatJobs(jumlah), pekerja);
    ringkasan(hasil);
    writeFileSync(path, hasil.map((h) => `${h.id}:${h.nilai}`).join("\n"), "utf8");
    console.log("\n  ringkasan ditulis:", existsSync(path));
  } finally {
    if (existsSync(path)) unlinkSync(path);
    console.log("  berkas dibersihkan:", !existsSync(path));
  }
}

main().catch((error: unknown) => {
  console.error("task queue gagal:", error);
  process.exitCode = 1;
});

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Ubah jumlah workers dan jobs lewat argumen, amati hasilnya.
// 2. [Mudah]    Tampilkan urutan penyelesaian job (sebelum di-sort).
// 3. [Sedang]   Tambah job gagal bila nilai ganjil, lalu kumpulkan error-nya.
// 4. [Sedang]   Ganti `setTimeout` dengan perhitungan CPU sungguhan.
// 5. [Tantangan] Buat priority queue: job prioritas tinggi diproses lebih dulu
//               dengan tetap menjaga hasil akhir terurut.
// =============================================================================
