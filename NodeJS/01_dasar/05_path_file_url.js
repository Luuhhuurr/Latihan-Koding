/*
 * =============================================================================
 * MATERI 05 - PATH, FILE, DAN URL
 * =============================================================================
 *
 * PRASYARAT : materi 04 (process, argv, dan env)
 * ESTIMASI  : 35 menit
 * FILE      : 01_dasar/05_path_file_url.js
 *
 * PETA BAGIAN:
 *   1. join dan resolve dengan path.posix
 *   2. basename, extname, dirname
 *   3. path.sep, path.delimiter, win32 vs posix
 *   4. import.meta.url dan fileURLToPath
 *   5. pathToFileURL
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 01_dasar/05_path_file_url.js
 *
 * CATATAN:
 *   Contoh memakai `path.posix` agar output tetap sama di semua sistem.
 *   `path` biasa mengikuti platform (di Windows memakai backslash).
 * =============================================================================
 */

import { basename, delimiter, posix, sep, win32 } from "node:path";
import { fileURLToPath, pathToFileURL } from "node:url";

// -----------------------------------------------------------------------------
// 1. join dan resolve dengan path.posix
// -----------------------------------------------------------------------------
// `join` menyambung segmen dan merapikan pemisah ganda serta `..`.
// `resolve` mengubah path relatif menjadi absolut berdasarkan folder kerja.
// Kita memakai `posix` supaya contoh tidak berubah antara Windows dan Linux.
console.log("=== 1. join & resolve (posix) ===");
console.log("  join    :", posix.join("data", "buku", "..", "catatan.txt"));
console.log("  join // :", posix.join("a//b///c"));
console.log("  resolve :", posix.resolve("/home/user", "data", "./file.js"));

// -----------------------------------------------------------------------------
// 2. basename, extname, dirname
// -----------------------------------------------------------------------------
// `basename` mengambil nama file, `extname` ekstensi, dan `dirname` folder
// induknya. `basename` bisa menerima sufiks kedua untuk memotong ekstensi.
console.log("\n=== 2. basename, extname, dirname ===");
const contohPath = "/proyek/src/app.util.js";
console.log("  basename              :", posix.basename(contohPath));
console.log("  basename tanpa '.js'  :", posix.basename(contohPath, ".js"));
console.log("  extname               :", posix.extname(contohPath));
console.log("  dirname               :", posix.dirname(contohPath));

// -----------------------------------------------------------------------------
// 3. path.sep, path.delimiter, win32 vs posix
// -----------------------------------------------------------------------------
// `sep` adalah pemisah folder (`\\` di Windows, `/` di POSIX). `delimiter`
// memisahkan entri dalam variabel seperti PATH (`;` di Windows, `:` di POSIX).
console.log("\n=== 3. sep, delimiter, win32 vs posix ===");
console.log("  sep       :", JSON.stringify(sep));
console.log("  delimiter :", JSON.stringify(delimiter));
console.log("  win32.join:", win32.join("data", "buku", "file.txt"));
console.log("  posix.join:", posix.join("data", "buku", "file.txt"));

// -----------------------------------------------------------------------------
// 4. import.meta.url dan fileURLToPath
// -----------------------------------------------------------------------------
// `import.meta.url` adalah URL file tempat modul ini berada. `new URL(...)`
// bisa membangun URL relatif terhadapnya, lalu `fileURLToPath` mengubahnya
// menjadi path lokal.
console.log("\n=== 4. import.meta.url & fileURLToPath ===");
console.log("  awalan import.meta.url :", import.meta.url.slice(0, 5));
console.log("  nama file ini          :", basename(fileURLToPath(import.meta.url)));
const urlRelatif = new URL("./data/contoh.txt", import.meta.url);
console.log("  nama dari URL relatif  :", basename(fileURLToPath(urlRelatif)));

// -----------------------------------------------------------------------------
// 5. pathToFileURL
// -----------------------------------------------------------------------------
// Kebalikannya, `pathToFileURL` mengubah path lokal menjadi file URL. Ini
// diperlukan saat memberi path ke `import()`, karena dynamic import menerima URL.
console.log("\n=== 5. pathToFileURL ===");
const urlDariPath = pathToFileURL(fileURLToPath(import.meta.url));
console.log("  protocol :", urlDariPath.protocol);
console.log("  hostname :", JSON.stringify(urlDariPath.hostname));
console.log("  nama file:", decodeURIComponent(urlDariPath.pathname).split(/[\\/]/).pop());
console.log("  href awal:", urlDariPath.href.slice(0, 5));

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Cetak hasil `posix.join("a", "b", "..", "c.txt")`.
// 2. [Mudah]    Cetak `basename`, `extname`, dan `dirname` dari
//               "/projek/lib/utils.mjs" memakai `path.posix`.
// 3. [Sedang]   Bandingkan `win32.join("a","b")` dan `posix.join("a","b")`,
//               lalu tampilkan keduanya dengan `JSON.stringify`.
// 4. [Sedang]   Bangun `new URL("../data/x.json", import.meta.url)`, ubah ke
//               path dengan `fileURLToPath`, lalu cetak namanya saja.
// 5. [Tantangan] Buat fungsi `namaDariUrl(url)` yang menerima file URL,
//               mengubahnya ke path, lalu mengembalikan nama file tanpa
//               ekstensi terakhir. Uji dengan URL buatan sendiri.
// =============================================================================
