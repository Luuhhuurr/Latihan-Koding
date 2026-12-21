/*
 * =============================================================================
 * MATERI 23 - ZLIB (GZIP, DEFLATE, DAN BROTLI)
 * =============================================================================
 *
 * PRASYARAT : materi 09 (Buffer), materi 19 (Promise)
 * ESTIMASI  : 45 menit
 * FILE      : 03_lanjutan/23_zlib.js
 *
 * PETA BAGIAN:
 *   1. Kompresi deterministik dengan gzipSync
 *   2. Dekompresi dengan gunzipSync
 *   3. deflate/inflate dan perbandingan ukuran
 *   4. Brotli dan versi async dengan promisify
 *   5. Ringkasan hasil yang diurutkan
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 03_lanjutan/23_zlib.js
 *
 * CATATAN:
 *   Node menulis header gzip dengan `mtime = 0`, sehingga output gzip untuk
 *   input yang sama selalu identik. Semua hasil dikompres/didekompres di
 *   memori; tidak ada berkas sementara yang dibuat.
 * =============================================================================
 */

import { brotliCompressSync, brotliDecompressSync, deflateSync, gunzipSync, gzip, gzipSync, inflateSync } from "node:zlib";
import { promisify } from "node:util";

const gzipAsync = promisify(gzip);
const hasil = [];
function catat(label, nilai) {
  hasil.push({ label, nilai });
}

// Data tetap supaya perbandingan ukuran tidak berubah.
const data = "materi zlib di node.js ".repeat(10);
const bufferData = Buffer.from(data, "utf8");

// -----------------------------------------------------------------------------
// 1. Kompresi deterministik dengan gzipSync
// -----------------------------------------------------------------------------
// `gzipSync(input)` mengembalikan Buffer terkompresi. Hex-nya stabil selama
// inputnya sama karena header waktu diisi nol.

console.log("=== 1. gzipSync ===");
const gz = gzipSync("abc");
catat("gzip('abc') hex", gz.toString("hex"));
catat("gzip deterministik", gz.equals(gzipSync("abc")));
catat("ukuran data asli", bufferData.length);
catat("ukuran gzip", gzipSync(bufferData).length);

// -----------------------------------------------------------------------------
// 2. Dekompresi dengan gunzipSync
// -----------------------------------------------------------------------------
console.log("\n=== 2. gunzipSync ===");
const gzData = gzipSync(bufferData);
const kembali = gunzipSync(gzData).toString("utf8");
catat("gzip -> gunzip sama", kembali === data);
catat("rasio (2 desimal)", (gzData.length / bufferData.length).toFixed(2));

// -----------------------------------------------------------------------------
// 3. deflate/inflate dan perbandingan ukuran
// -----------------------------------------------------------------------------
// `deflate` memakai format zlib (tanpa header gzip), sehingga hasilnya lebih
// ringkas. `inflateSync` adalah kebalikannya.

console.log("\n=== 3. deflate / inflate ===");
const deflateHex = deflateSync("abc").toString("hex");
catat("deflate('abc') hex", deflateHex);
catat("deflate lebih kecil", deflateSync(bufferData).length <= gzData.length);
catat("inflate sama", inflateSync(deflateSync(bufferData)).toString("utf8") === data);

// -----------------------------------------------------------------------------
// 4. Brotli dan versi async dengan promisify
// -----------------------------------------------------------------------------
// Brotli umumnya menghasilkan ukuran lebih kecil untuk teks. Versi callback
// bisa diubah menjadi Promise dengan `promisify` dari `node:util`.

console.log("\n=== 4. Brotli & async ===");
const br = brotliCompressSync(bufferData);
catat("brotli -> dekompresi sama", brotliDecompressSync(br).toString("utf8") === data);
catat("brotli lebih kecil dari gzip", br.length <= gzData.length);
const gzAsync = await gzipAsync(bufferData);
catat("gzip async sama", gzAsync.equals(gzData));

// -----------------------------------------------------------------------------
// 5. Ringkasan deterministik
// -----------------------------------------------------------------------------
console.log("\n=== 5. Ringkasan (diurutkan) ===");
hasil.sort((a, b) => a.label.localeCompare(b.label, "id"));
hasil.forEach(({ label, nilai }) => {
  console.log(`  ${label.padEnd(28)} : ${nilai}`);
});

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Kompres string "halo halo halo" dengan gzipSync dan cetak
//               panjang Buffer-nya.
// 2. [Mudah]    Dekompres hasil tersebut dengan gunzipSync lalu cetak isinya.
// 3. [Sedang]   Bandingkan ukuran gzipSync dan deflateSync untuk string yang
//               sama; cetak mana yang lebih kecil.
// 4. [Sedang]   Gunakan brotliCompressSync dan brotliDecompressSync, lalu
//               buktikan hasil akhir sama dengan input.
// 5. [Tantangan] Buat fungsi `kompresBersama(data)` yang menjalankan gzipSync
//               dan brotliCompressSync secara paralel lewat `Promise.all`
//               (bungkus dengan `Promise.resolve`), lalu kembalikan objek
//               berisi panjang kedua hasil yang sudah diurutkan.
// =============================================================================
