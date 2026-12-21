/*
 * =============================================================================
 * MATERI 06 - CONSOLE DAN UTIL
 * =============================================================================
 *
 * PRASYARAT : materi 05 (path, file, dan URL)
 * ESTIMASI  : 35 menit
 * FILE      : 01_dasar/06_console_util.js
 *
 * PETA BAGIAN:
 *   1. Method console.*
 *   2. console.table
 *   3. console.group / groupEnd
 *   4. util.format
 *   5. util.inspect dan util.debuglog
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 01_dasar/06_console_util.js
 *   NODE_DEBUG=MATERI06 node 01_dasar/06_console_util.js
 *
 * CATATAN:
 *   `console.log`/`info`/`debug` menulis ke stdout, sedangkan `warn`/`error`
 *   ke stderr. `util.debuglog` hanya mencetak saat NODE_DEBUG sesuai.
 * =============================================================================
 */

import { debuglog, format, inspect } from "node:util";

// -----------------------------------------------------------------------------
// 1. Method console.*
// -----------------------------------------------------------------------------
// `log`, `info`, dan `debug` pada dasarnya sama (stdout). `warn` dan `error`
// memakai stderr sehingga bisa dialihkan terpisah di terminal.
console.log("=== 1. console.* ===");
console.log("  log   : informasi biasa (stdout)");
console.info("  info  : alias log (stdout)");
console.warn("  warn  : peringatan (stderr)");
console.error("  error : galat (stderr)");
console.debug("  debug : alias log (stdout)");

// -----------------------------------------------------------------------------
// 2. console.table
// -----------------------------------------------------------------------------
// `console.table` menyajikan array of objects sebagai tabel. Berguna untuk
// membandingkan beberapa objek dengan kunci yang sama.
console.log("\n=== 2. console.table ===");
console.table([
    { modul: "node:fs", fungsi: "readFile" },
    { modul: "node:path", fungsi: "join" },
    { modul: "node:url", fungsi: "fileURLToPath" },
]);

// -----------------------------------------------------------------------------
// 3. console.group / groupEnd
// -----------------------------------------------------------------------------
// `group` membuat blok output yang bisa diindentasi. Pasangkan selalu dengan
// `groupEnd` supaya baris berikutnya kembali ke indentasi awal.
console.log("\n=== 3. group / groupEnd ===");
console.group("Grup contoh");
console.log("  baris di dalam grup");
console.log("  baris kedua di grup");
console.groupEnd();
console.log("  baris di luar grup");

// -----------------------------------------------------------------------------
// 4. util.format
// -----------------------------------------------------------------------------
// `util.format` mengganti placeholder `%s` (string), `%d` (angka), `%j`
// (JSON), dan `%o` (inspect). Pola ini mirip `printf` di bahasa lain.
console.log("\n=== 4. util.format ===");
console.log("  %s :", format("Halo %s!", "Node"));
console.log("  %d :", format("Jumlah: %d", 42));
console.log("  %j :", format("Objek: %j", { a: 1, b: [2, 3] }));
console.log("  %o :", format("Inspect: %o", { kunci: "nilai" }));

// -----------------------------------------------------------------------------
// 5. util.inspect dan util.debuglog
// -----------------------------------------------------------------------------
// `inspect` mengubah objek jadi string yang enak dibaca. Opsi `sorted`,
// `depth`, `colors`, dan `compact` mengatur hasilnya. `debuglog(nama)`
// mengembalikan fungsi yang cetak hanya bila NODE_DEBUG memuat `nama`.
console.log("\n=== 5. util.inspect & debuglog ===");
const data = { b: 2, a: 1, dalam: { y: 2, x: 1 } };
console.log("  default:", inspect(data));
console.log(
    "  sorted :",
    inspect(data, { sorted: true, depth: 2, colors: false, compact: true }),
);
const logDebug = debuglog("MATERI06");
logDebug("pesan debug (muncul jika NODE_DEBUG=MATERI06)");
console.log("  debuglog aktif:", (process.env.NODE_DEBUG ?? "").includes("MATERI06"));

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Cetak tiga string memakai `console.log`, `console.warn`, dan
//               `console.error`, lalu sebutkan mana yang ke stderr.
// 2. [Mudah]    Pakai `util.format("Nama: %s, skor: %d", "Andi", 90)` dan
//               cetak hasilnya.
// 3. [Sedang]   Buat `console.table` dari tiga objek `{ kota, suhu }`.
// 4. [Sedang]   Cetak objek bersarang dengan `util.inspect` dua kali: sekali
//               default dan sekali dengan `{ sorted: true, depth: 1 }`.
// 5. [Tantangan] Buat fungsi `rapi(obj)` yang mengembalikan `util.inspect`
//               dengan `colors: false`, `sorted: true`, `depth: null`, lalu
//               uji dengan objek yang memiliki array di dalamnya.
// =============================================================================
