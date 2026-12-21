/*
 * =============================================================================
 * MATERI 26 - DEBUGGING DI NODE.JS
 * =============================================================================
 *
 * PRASYARAT : materi 08 (error handling), materi 06 (console & util)
 * ESTIMASI  : 45 menit
 * FILE      : 03_lanjutan/26_debugging.js
 *
 * PETA BAGIAN:
 *   1. Stack trace saat error
 *   2. console.trace dan jejak pemanggilan
 *   3. process.emitWarning dan event warning
 *   4. debugger, --inspect, dan --inspect-brk
 *   5. Pola penanganan error yang deterministik
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 03_lanjutan/26_debugging.js
 *   node --inspect 03_lanjutan/26_debugging.js        (lalu buka chrome://inspect)
 *   node --inspect-brk 03_lanjutan/26_debugging.js
 *
 * CATATAN:
 *   Stack asli memuat path absolut mesin, jadi demo menyaring path menjadi
 *   `<sumber>` supaya output tetap deterministik. Perintah `--inspect` hanya
 *   ditampilkan, tidak dinyalakan di demo karena inspector menunggu klien
 *   dan dapat menggantung proses.
 * =============================================================================
 */

import { EventEmitter } from "node:events";

// -----------------------------------------------------------------------------
// 1. Stack trace saat error
// -----------------------------------------------------------------------------
// Ketika `throw` terjadi, objek Error menyimpan `stack`: baris pesan diikuti
// oleh frame pemanggilan. Path tiap frame bergantung pada mesin, jadi kita
// ringkas dulu supaya hasil cetak sama di komputer mana pun.
console.log("=== 1. Stack trace ===");

function ringkasStack(stack) {
  return stack
    .split("\n")
    .slice(1)
    .map((baris) => baris.trim())
    .map((baris) => baris.replace(/\(.*\)/, "(<sumber>)"))
    .map((baris) => baris.replace(/node:internal\/[^\s)]+/g, "<internal>"))
    .map((baris) => (baris.startsWith("at file:") ? "at <sumber>" : baris));
}

function hitungBagi(a, b) {
  if (b === 0) throw new Error("pembagi tidak boleh nol");
  return a / b;
}

try {
  hitungBagi(8, 0);
} catch (kesalahan) {
  console.log("  pesan :", kesalahan.message);
  console.log("  stack :");
  for (const frame of ringkasStack(kesalahan.stack)) {
    console.log("   ", frame);
  }
}

// -----------------------------------------------------------------------------
// 2. console.trace dan jejak pemanggilan
// -----------------------------------------------------------------------------
// `console.trace(label)` mencetak label beserta stack ke stderr. Karena path
// aslinya tidak deterministik, kita tunjukkan bentuknya memakai stack buatan
// yang sudah disaring, lalu sebutkan perintah aslinya di bawah.
console.log("\n=== 2. console.trace ===");

function jejak(label) {
  const stack = new Error(label).stack;
  console.log(`  ${label}`);
  for (const frame of ringkasStack(stack)) console.log("   ", frame);
}

function panggilTingkatDua() {
  jejak("jejak dari panggilTingkatDua");
}

panggilTingkatDua();
console.log("  perintah asli: console.trace('jejak') -> stderr");

// -----------------------------------------------------------------------------
// 3. process.emitWarning dan event warning
// -----------------------------------------------------------------------------
// Peringatan berbeda dari error: program tetap berjalan. Di aplikasi nyata
// dipakai `process.emitWarning(...)`, yang mencetak `(node:PID)` ke stderr.
// Karena PID berubah tiap proses, demo memakai EventEmitter biasa dengan pola
// event yang sama supaya output tetap deterministik.
console.log("\n=== 3. Warning & event ===");

const pemancar = new EventEmitter();
await new Promise((selesai) => {
  pemancar.once("warning", (peringatan) => {
    console.log("  nama  :", peringatan.name);
    console.log("  kode  :", peringatan.code);
    console.log("  pesan :", peringatan.message);
    selesai();
  });
  // Di aplikasi nyata:
  // process.emitWarning("konfigurasi lama akan dihapus", {
  //   type: "DemoWarning", code: "DEMO_001",
  // });
  const peringatan = new Error("konfigurasi lama akan dihapus");
  peringatan.name = "DemoWarning";
  peringatan.code = "DEMO_001";
  pemancar.emit("warning", peringatan);
});

// -----------------------------------------------------------------------------
// 4. debugger, --inspect, dan --inspect-brk
// -----------------------------------------------------------------------------
// Pernyataan `debugger` adalah breakpoint: diabaikan tanpa inspector dan
// berhenti saat Node dijalankan dengan --inspect. Inspector tidak dinyalakan
// di demo supaya program tetap selesai tanpa menunggu koneksi klien.
console.log("\n=== 4. Inspector ===");
debugger;
console.log("  breakpoint aktif hanya dengan: node --inspect <file>.js");
console.log("  --inspect-brk  : berhenti di baris pertama sebelum kode jalan");
console.log("  buka chrome://inspect di browser untuk memasang debugger");
console.log("  NODE_OPTIONS=--inspect : aktifkan inspector untuk semua proses node");

// -----------------------------------------------------------------------------
// 5. Pola penanganan error yang deterministik
// -----------------------------------------------------------------------------
// Ringkasan praktik: tangkap error di batas program, cetak pesan plus stack
// yang sudah disaring, lalu tetapkan exit code tanpa `process.exit()` mendadak.
console.log("\n=== 5. Pola penanganan ===");

function laporkanError(kesalahan) {
  console.log("  [ERROR]", kesalahan.message);
  console.log("  [STACK]", ringkasStack(kesalahan.stack).join(" | "));
}

function bacaKonfigurasi() {
  throw new TypeError("format konfigurasi tidak dikenal");
}

try {
  bacaKonfigurasi();
} catch (kesalahan) {
  laporkanError(kesalahan);
}
console.log("  di aplikasi nyata: process.exitCode = 1 (tidak dipakai di demo)");
console.log("  akhir demo: program selesai dengan exit code 0.");

// ===== LATIHAN =====
// 1. [Mudah]    Tambahkan `console.log("langkah A")` sebelum dan sesudah
//               pemanggilan fungsi untuk melihat urutan eksekusi.
// 2. [Mudah]    Jalankan `node --inspect 03_lanjutan/26_debugging.js`, buka
//               chrome://inspect, lalu lihat di mana `debugger;` berhenti.
// 3. [Sedang]   Ubah `ringkasStack` supaya menyimpan nomor baris saja,
//               misalnya `at hitungBagi:45:9`, tanpa nama file sama sekali.
// 4. [Sedang]   Ganti `process.emitWarning` dengan tiga peringatan berbeda,
//               lalu cetak semuanya setelah diurutkan berdasarkan `code`.
// 5. [Tantangan] Bangun fungsi `jejakAsync(label)` yang memakai
//               `AsyncLocalStorage` agar ID permintaan ikut ke semua log
//               dalam satu rantai `async/await`.
// =============================================================================
