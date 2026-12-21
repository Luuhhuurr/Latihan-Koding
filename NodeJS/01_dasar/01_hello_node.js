/*
 * =============================================================================
 * MATERI 01 - HELLO NODE.JS
 * =============================================================================
 *
 * PRASYARAT : pernah menulis JavaScript dasar (jalur JS/)
 * ESTIMASI  : 30 menit
 * FILE      : 01_dasar/01_hello_node.js
 *
 * PETA BAGIAN:
 *   1. Node.js = JavaScript di luar browser
 *   2. Menjalankan file & REPL
 *   3. console & process
 *   4. Argumen command line
 *   5. Event loop sekilas
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 01_dasar/01_hello_node.js
 *   node 01_dasar/01_hello_node.js Java 21
 *
 * CATATAN:
 *   Kurikulum ini memakai Node 24 dan HANYA standard library (modul `node:*`).
 *   Tidak ada `npm install`. Satu file = satu program mandiri; kalau butuh
 *   membagi kode, gunakan ESM `import`/`export` (materi 03).
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1 & 2. Node.js = JavaScript di luar browser
// -----------------------------------------------------------------------------
// Di browser, objek globalnya `window` dan `document`. Di Node, objek globalnya
// `globalThis`, `process`, `Buffer`, dan modul bawaan seperti `node:fs`.
console.log("=== 1. Program pertama ===");
console.log("Halo, Node.js!");

console.log("\n=== 2. Lingkungan ===");
console.log("  versi Node   :", process.version);
console.log("  platform     :", process.platform);
console.log("  arsitektur   :", process.arch);
console.log("  REPL         : ketik `node` tanpa argumen di terminal");

// -----------------------------------------------------------------------------
// 3. console & process
// -----------------------------------------------------------------------------
console.log("\n=== 3. console ===");
console.log("log   : output biasa");
console.warn("warn  : peringatan (stderr)");
console.error("error : error (stderr)");
console.table([
  { bahasa: "JavaScript", runtime: "browser / Node" },
  { bahasa: "TypeScript", runtime: "Node 24 type stripping" },
]);

// -----------------------------------------------------------------------------
// 4. Argumen command line
// -----------------------------------------------------------------------------
// process.argv[0] = path ke executable node
// process.argv[1] = path ke file yang dijalankan
// process.argv[2..] = argumen pengguna
console.log("\n=== 4. process.argv ===");
console.log("  jumlah argumen pengguna :", process.argv.length - 2);
process.argv.slice(2).forEach((arg, index) => {
  console.log(`  argv[${index + 2}] = ${arg}`);
});

// -----------------------------------------------------------------------------
// 5. Event loop sekilas
// -----------------------------------------------------------------------------
console.log("\n=== 5. Event loop ===");
console.log("1. kode synchronous jalan dulu");
console.log("2. baris synchronous terakhir");
setTimeout(() => {
  console.log("4. callback setTimeout jalan setelah microtask");
}, 0);
queueMicrotask(() => {
  console.log("3. microtask jalan sebelum timer");
});

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Cetak `process.version`, `process.platform`, dan `process.arch`.
// 2. [Mudah]    Jalankan dengan tiga argumen dan cetak semua argumen memakai
//               `forEach`.
// 3. [Sedang]   Buat tiga `setTimeout` dengan delay 0, 10, 0 ms. Prediksi
//               urutannya, lalu cocokkan dengan output.
// 4. [Sedang]   Ubah `console.log` menjadi `console.error`, lalu arahkan stderr
//               ke file (`2> error.txt`) dan lihat isinya.
// 5. [Tantangan] Buat fungsi `tunda(ms)` yang mengembalikan Promise, lalu pakai
//               `async/await` untuk mencetak "mulai", "selesai" berurutan.
// =============================================================================
