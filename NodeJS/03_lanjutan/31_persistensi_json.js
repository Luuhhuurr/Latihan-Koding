/*
 * =============================================================================
 * MATERI 31 - PERSISTENSI JSON
 * =============================================================================
 *
 * PRASYARAT : materi 11, 12, 19
 * ESTIMASI  : 40 menit
 * FILE      : 03_lanjutan/31_persistensi_json.js
 *
 * PETA BAGIAN:
 *   1. Masalah file separuh tertulis
 *   2. Atomic write: temp + rename
 *   3. Lock sederhana
 *   4. Uji round-trip
 *   5. Cleanup
 *   +  Latihan
 *
 * CARA MENJALANKAN:
 *   node 03_lanjutan/31_persistensi_json.js
 *
 * CATATAN:
 *   Semua berkas dibuat di os.tmpdir() dan dihapus di `finally`.
 *   `rename` bersifat atomik di satu filesystem, sehingga pembaca tidak
 *   pernah melihat JSON separuh.
 * =============================================================================
 */

import { existsSync, readFileSync, renameSync, unlinkSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";

// -----------------------------------------------------------------------------
// 1. Masalah
// -----------------------------------------------------------------------------
console.log("=== 1. Masalah ===");
console.log("  writeFileSync bisa terputus di tengah -> JSON rusak");
console.log("  solusi: tulis ke file sementara, lalu rename");

// -----------------------------------------------------------------------------
// 2. Atomic write
// -----------------------------------------------------------------------------
function tulisAtomik(path, data) {
  const sementara = `${path}.${process.pid}.tmp`;
  try {
    writeFileSync(sementara, JSON.stringify(data, null, 2), "utf8");
    renameSync(sementara, path);
    return true;
  } catch (error) {
    if (existsSync(sementara)) unlinkSync(sementara);
    throw error;
  }
}

function bacaAman(path, bawaan) {
  if (!existsSync(path)) return bawaan;
  try {
    const hasil = JSON.parse(readFileSync(path, "utf8"));
    return hasil;
  } catch {
    return bawaan;
  }
}

console.log("\n=== 2. Atomic write ===");
console.log("  ditulis:", typeof tulisAtomik);
console.log("  dibaca :", typeof bacaAman);

// -----------------------------------------------------------------------------
// 3. Lock sederhana
// -----------------------------------------------------------------------------
function denganLock(path, kerja) {
  const lock = `${path}.lock`;
  if (existsSync(lock)) {
    console.log("  lock sudah ada -> ditolak");
    return false;
  }
  writeFileSync(lock, String(process.pid), "utf8");
  try {
    kerja();
    return true;
  } finally {
    unlinkSync(lock);
  }
}

console.log("\n=== 3. Lock ===");
const dasar = join(tmpdir(), `persistensi-${process.pid}`);
const file = `${dasar}.json`;

try {
  console.log("  transaksi 1:", denganLock(dasar, () => {
    tulisAtomik(file, { versi: 1, nama: "Belajar Node" });
  }));

  console.log("  lihat lock saat dipakai:");
  writeFileSync(`${dasar}.lock`, String(process.pid), "utf8");
  console.log("  transaksi 2:", denganLock(dasar, () => {
    tulisAtomik(file, { versi: 2 });
  }));
  unlinkSync(`${dasar}.lock`);

  // ---------------------------------------------------------------------------
  // 4. Round-trip
  // ---------------------------------------------------------------------------
  console.log("\n=== 4. Round-trip ===");
  const data = bacaAman(file, {});
  console.log("  isi:", JSON.stringify(data));
  console.log("  sementara tersisa:", existsSync(`${file}.${process.pid}.tmp`));
  console.log("  JSON rusak ditoleransi:", JSON.stringify(bacaAman(`${dasar}-tidak-ada.json`, { aman: true })));
} finally {
  // ---------------------------------------------------------------------------
  // 5. Cleanup
  // ---------------------------------------------------------------------------
  for (const p of [file, `${dasar}.lock`, `${file}.${process.pid}.tmp`]) {
    if (existsSync(p)) unlinkSync(p);
  }
  console.log("\n=== 5. Cleanup ===");
  console.log("  berkas dibersihkan:", !existsSync(file));
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tambah field `diubah` berisi ISO date pada setiap tulisan.
// 2. [Mudah]    Cetak ukuran file sebelum dan sesudah atomic write.
// 3. [Sedang]   Tangani lock yang ternyata dari proses yang sudah mati.
// 4. [Sedang]   Tambah backup: salin file lama ke `.bak` sebelum rename.
// 5. [Tantangan] Buat antrian tulis async sehingga banyak write tidak saling
//               menimpa lock.
// =============================================================================
