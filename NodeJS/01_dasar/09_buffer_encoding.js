/*
 * =============================================================================
 * MATERI 09 - BUFFER DAN ENCODING
 * =============================================================================
 *
 * PRASYARAT : materi 08 (error handling)
 * ESTIMASI  : 40 menit
 * FILE      : 01_dasar/09_buffer_encoding.js
 *
 * PETA BAGIAN:
 *   1. Membuat Buffer
 *   2. UTF-8 dan karakter multibyte
 *   3. Hex dan base64
 *   4. concat dan subarray
 *   5. Buffer vs string
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 01_dasar/09_buffer_encoding.js
 *
 * CATATAN:
 *   `Buffer` menyimpan data biner. Pakai `Buffer.alloc` (nol) atau
 *   `Buffer.from` (isi tetap); hindari `allocUnsafe` dalam demo deterministik.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. Membuat Buffer
// -----------------------------------------------------------------------------
// `Buffer.from(string, encoding)` mengubah teks jadi byte. `Buffer.from(array)`
// mengambil array angka 0-255. `Buffer.alloc(n)` membuat n byte berisi nol.
console.log("=== 1. Membuat Buffer ===");
const dariString = Buffer.from("Halo", "utf8");
const dariArray = Buffer.from([72, 105, 33]);
const kosong = Buffer.alloc(4);
console.log("  dari string (hex):", dariString.toString("hex"));
console.log("  dari array  (hex):", dariArray.toString("hex"));
console.log("  alloc(4)    (hex):", kosong.toString("hex"));
console.log("  panjang          :", dariString.length, dariArray.length, kosong.length);

// -----------------------------------------------------------------------------
// 2. UTF-8 dan karakter multibyte
// -----------------------------------------------------------------------------
// Satu karakter Unicode bisa memakai lebih dari satu byte. `length` pada string
// menghitung karakter, sedangkan `Buffer.byteLength` menghitung byte.
console.log("\n=== 2. UTF-8 & multibyte ===");
const teks = "héllo 🌍";
const buf = Buffer.from(teks, "utf8");
console.log("  teks       :", teks);
console.log("  panjang string  :", teks.length);
console.log("  byteLength      :", Buffer.byteLength(teks, "utf8"));
console.log("  hex             :", buf.toString("hex"));
console.log("  kembali ke teks :", buf.toString("utf8"));
console.log("  sama            :", buf.toString("utf8") === teks);

// -----------------------------------------------------------------------------
// 3. Hex dan base64
// -----------------------------------------------------------------------------
// Hex memakai 2 digit per byte; base64 memakai 4 karakter per 3 byte. Keduanya
// bisa dibolak-balik lewat `toString(encoding)` dan `Buffer.from(s, encoding)`.
console.log("\n=== 3. Hex & base64 ===");
const asli = "Node.js 24";
const hex = Buffer.from(asli, "utf8").toString("hex");
const base64 = Buffer.from(asli, "utf8").toString("base64");
console.log("  hex       :", hex);
console.log("  base64    :", base64);
console.log("  dari hex  :", Buffer.from(hex, "hex").toString("utf8"));
console.log("  dari base64:", Buffer.from(base64, "base64").toString("utf8"));

// -----------------------------------------------------------------------------
// 4. concat dan subarray
// -----------------------------------------------------------------------------
// `concat` menyambung beberapa Buffer. `subarray` mengambil bagian tanpa
// menyalin data (tetapi berbagi memori dengan Buffer aslinya).
console.log("\n=== 4. concat & subarray ===");
const a = Buffer.from("abc");
const b = Buffer.from("def");
const gabungan = Buffer.concat([a, b]);
console.log("  concat   :", gabungan.toString("utf8"));
console.log("  subarray :", gabungan.subarray(1, 4).toString("utf8"));
console.log("  indexOf  :", gabungan.indexOf("de"));

// -----------------------------------------------------------------------------
// 5. Buffer vs string
// -----------------------------------------------------------------------------
// String untuk teks, Buffer untuk data biner. `compare`, `equals`, dan
// `isBuffer` membantu memeriksa isi tanpa mengubahnya jadi string dulu.
console.log("\n=== 5. Buffer vs string ===");
console.log("  isBuffer          :", Buffer.isBuffer(a));
console.log("  string isBuffer   :", Buffer.isBuffer("abc"));
console.log("  compare a vs b    :", Buffer.compare(a, b));
console.log("  equals dari string:", Buffer.from("abc").equals(a));
console.log("  catatan: Buffer = byte, string = karakter");

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Buat `Buffer.from("Halo")`, lalu cetak `length` dan hasil
//               `toString("hex")`.
// 2. [Mudah]    Ubah string "Node" ke base64, lalu kembali ke utf8.
// 3. [Sedang]   Hitung `Buffer.byteLength` dan `length` dari "café 🚀",
//               lalu jelaskan kenapa keduanya berbeda.
// 4. [Sedang]   Sambung tiga Buffer, ambil `subarray(2, 5)`, lalu cetak
//               hasilnya sebagai utf8.
// 5. [Tantangan] Buat fungsi `hexDariString(teks)` dan `stringDariHex(hex)`
//               yang saling kebalik, lalu uji dengan string Unicode.
// =============================================================================
