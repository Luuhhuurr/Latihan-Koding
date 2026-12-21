/*
 * =============================================================================
 * MATERI 18 - NODE:OS DAN INFORMASI SISTEM
 * =============================================================================
 *
 * PRASYARAT : materi 05 (path & file URL), materi 12 (fs lanjutan)
 * ESTIMASI  : 40 menit
 * FILE      : 02_standar/18_os_sistem.js
 *
 * PETA BAGIAN:
 *   1. Informasi platform
 *   2. CPU dan memori
 *   3. Waktu aktif & konstanta sistem
 *   4. folder sementara dengan `os.tmpdir()`
 *   5. Ringkasan deterministik
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 02_standar/18_os_sistem.js
 *
 * CATATAN:
 *   Nilai seperti jumlah CPU, ukuran memori, dan alamat IP berbeda antar
 *   mesin. Demo hanya menampilkan nilai yang stabil (platform, arsitektur,
 *   EOL, konstanta) atau bentuk perbandingan boolean untuk data yang berubah.
 *   File sementara dibuat di `os.tmpdir()` dan dihapus di akhir.
 * =============================================================================
 */

import os from "node:os";
import { existsSync, readFileSync, writeFileSync, unlinkSync } from "node:fs";
import { join } from "node:path";

// -----------------------------------------------------------------------------
// 1. Informasi platform
// -----------------------------------------------------------------------------
// `os.platform()` mengembalikan "win32", "linux", atau "darwin". `os.type()`
// lebih spesifik, misalnya "Windows_NT". `os.EOL` adalah karakter newline
// sesuai sistem operasi (ditampilkan dengan JSON.stringify agar terlihat).

console.log("=== 1. Platform ===");
console.log("  platform :", os.platform());
console.log("  arch     :", os.arch());
console.log("  type     :", os.type());
console.log("  release  :", os.release());
console.log("  EOL      :", JSON.stringify(os.EOL));

// -----------------------------------------------------------------------------
// 2. CPU dan memori
// -----------------------------------------------------------------------------
// `os.cpus()` dan `os.totalmem()` bergantung mesin. Agar output tetap sama
// di setiap kali dijalankan, kita hanya menampilkan bentuk boolean/proporsi
// yang tidak berubah dalam satu sesi.

console.log("\n=== 2. CPU dan memori ===");
const cpu = os.cpus();
console.log("  cpus() adalah array   :", Array.isArray(cpu));
console.log("  jumlah CPU lebih dari 0 :", cpu.length > 0);
console.log("  totalmem() adalah angka :", typeof os.totalmem() === "number");
console.log("  totalmem() lebih dari 0 :", os.totalmem() > 0);
console.log("  freemem() adalah angka  :", typeof os.freemem() === "number");

// -----------------------------------------------------------------------------
// 3. Waktu aktif & konstanta sistem
// -----------------------------------------------------------------------------
// `os.uptime()` menghitung detik sejak sistem boot. Nilainya selalu berubah,
// jadi kita hanya mengecek bahwa hasilnya positif. `os.constants` memuat
// konstanta POSIX yang stabil seperti sinyal dan errno.

console.log("\n=== 3. Uptime & konstanta ===");
console.log("  uptime() positif      :", os.uptime() > 0);
console.log("  SIGTERM               :", os.constants.signals.SIGTERM);
console.log("  ENOENT (errno)        :", os.constants.errno.ENOENT);
const kunciUserInfo = Object.keys(os.userInfo()).sort((a, b) => a.localeCompare(b, "id"));
console.log("  kunci userInfo()      :", kunciUserInfo.join(", "));

// -----------------------------------------------------------------------------
// 4. Folder sementara dengan `os.tmpdir()`
// -----------------------------------------------------------------------------
// `os.tmpdir()` memberi lokasi yang aman untuk berkas sementara. Selalu hapus
// berkas yang dibuat supaya repo tetap bersih.

console.log("\n=== 4. Folder sementara ===");
const berkas = join(os.tmpdir(), "kurikulum_node_materi18.txt");
let berhasilDibersihkan = false;
try {
  writeFileSync(berkas, "contoh data sementara", "utf8");
  console.log("  berkas dibuat         :", existsSync(berkas));
  console.log("  isi dibaca sesuai     :", readFileSync(berkas, "utf8") === "contoh data sementara");
} finally {
  if (existsSync(berkas)) unlinkSync(berkas);
  berhasilDibersihkan = !existsSync(berkas);
}
console.log("  berkas dibersihkan    :", berhasilDibersihkan);

// -----------------------------------------------------------------------------
// 5. Ringkasan deterministik
// -----------------------------------------------------------------------------
console.log("\n=== 5. Ringkasan ===");
const ringkasan = [
  { kunci: "arsitektur", nilai: os.arch() },
  { kunci: "platform", nilai: os.platform() },
  { kunci: "tipe", nilai: os.type() },
  { kunci: "tmpdir dipakai", nilai: typeof os.tmpdir() === "string" },
].sort((a, b) => a.kunci.localeCompare(b.kunci, "id"));
ringkasan.forEach(({ kunci, nilai }) => {
  console.log(`  ${kunci.padEnd(16)} : ${nilai}`);
});

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Cetak `os.platform()`, `os.arch()`, dan `os.release()`.
// 2. [Mudah]    Cetak `JSON.stringify(os.EOL)` dan hitung panjangnya.
// 3. [Sedang]   Tulis sebuah berkas di `os.tmpdir()` memakai `node:fs`, lalu
//               hapus di blok `finally` dan verifikasi dengan `existsSync`.
// 4. [Sedang]   Hitung persentase memori bebas dari `os.freemem()` dan
//               `os.totalmem()`, lalu bulatkan ke dua angka desimal.
// 5. [Tantangan] Buat fungsi `infoSistem()` yang mengembalikan objek dengan
//               kunci `platform`, `arch`, `cpu`, dan `tmpdir`; urutkan kuncinya
//               sebelum dicetak sebagai ringkasan.
// =============================================================================
