/*
 * =============================================================================
 * MATERI 16 - URL DAN QUERY STRING
 * =============================================================================
 *
 * PRASYARAT : materi 09 (string & encoding dasar)
 * ESTIMASI  : 40 menit
 * FILE      : 02_standar/16_url_query.js
 *
 * PETA BAGIAN:
 *   1. Membaca URL dengan `URL`
 *   2. Query string dengan `URLSearchParams`
 *   3. Menulis dan mengubah parameter
 *   4. Encoding otomatis
 *   5. Query berulang dan pengurutan hasil
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 02_standar/16_url_query.js
 *
 * CATATAN:
 *   `URL` dan `URLSearchParams` adalah API global (juga tersedia lewat
 *   `node:url`). Semua pasangan kunci–nilai diurutkan sebelum dicetak agar
 *   output deterministik.
 * =============================================================================
 */

import { URL, URLSearchParams } from "node:url";

// -----------------------------------------------------------------------------
// 1. Membaca URL dengan `URL`
// -----------------------------------------------------------------------------
// `new URL(string)` memecah URL menjadi bagian-bagian: protocol, host,
// pathname, search, dan hash. Bagian `search` masih berupa string; untuk
// memanipulasinya gunakan `searchParams`.

console.log("=== 1. Anatomi URL ===");
const alamat = new URL("https://contoh.test/cari?b=2&a=1&a=3&q=hello%20world#bagian");
console.log("  protocol  :", alamat.protocol);
console.log("  host      :", alamat.host);
console.log("  pathname  :", alamat.pathname);
console.log("  search    :", alamat.search);
console.log("  hash      :", alamat.hash);

// URL relatif dapat diselesaikan terhadap URL dasar.
const relatif = new URL("../dokumen", "https://contoh.test/a/b/");
console.log("  relatif   :", relatif.href);

// -----------------------------------------------------------------------------
// 2. Query string dengan `URLSearchParams`
// -----------------------------------------------------------------------------
// `get()` mengambil nilai pertama, `getAll()` mengambil semua nilai dengan
// kunci yang sama, `has()` mengecek keberadaan kunci.

console.log("\n=== 2. Membaca parameter ===");
const param = alamat.searchParams;
console.log("  get(a)     :", param.get("a"));
console.log("  getAll(a)  :", param.getAll("a").join(","));
console.log("  get(q)     :", param.get("q"));
console.log("  has(q)     :", param.has("q"));
console.log("  has(z)     :", param.has("z"));

// -----------------------------------------------------------------------------
// 3 & 4. Menulis, mengubah, dan encoding otomatis
// -----------------------------------------------------------------------------
// `set()` mengganti nilai, `append()` menambah nilai, `delete()` menghapus.
// Spasi ditulis sebagai `+`, sedangkan `&`, `=`, dan `#` di-escape sebagai `%..`.

console.log("\n=== 3. Mengubah parameter ===");
const ubah = new URLSearchParams("a=1&b=2");
ubah.set("a", "9");
ubah.append("a", "10");
ubah.delete("b");
console.log("  setelah diubah :", ubah.toString());

console.log("\n=== 4. Encoding ===");
const encode = new URLSearchParams({ q: "a b&c=d", k: "héllo" });
console.log("  hasil encode  :", encode.toString());
console.log("  get(q) kembali:", encode.get("q"));

// -----------------------------------------------------------------------------
// 5. Query berulang dan pengurutan hasil
// -----------------------------------------------------------------------------
// Iterasi langsung mengikuti urutan di URL. Kalau mau output stabil, salin
// ke array lalu urutkan dengan `localeCompare`.

console.log("\n=== 5. Pasangan kunci–nilai (diurutkan) ===");
const pasangan = [...alamat.searchParams.entries()]
  .map(([kunci, nilai]) => ({ kunci, nilai }))
  .sort((x, y) => x.kunci.localeCompare(y.kunci, "id") || x.nilai.localeCompare(y.nilai, "id"));
pasangan.forEach(({ kunci, nilai }) => {
  console.log(`  ${kunci} = ${nilai}`);
});

const diurutkan = new URLSearchParams("z=1&a=2&m=3");
diurutkan.sort();
console.log("  URLSearchParams.sort() :", diurutkan.toString());

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat URL dari `https://contoh.test/path?x=1` dan cetak host,
//               pathname, serta nilai `x`.
// 2. [Mudah]    Buat `URLSearchParams` dari string `a=1&b=2`, lalu tambahkan
//               `c=3` dan cetak `toString()`-nya.
// 3. [Sedang]   Buat URL dengan query `tag=a&tag=b&tag=a`, lalu cetak semua
//               nilai `tag` tanpa duplikat dan sudah diurutkan.
// 4. [Sedang]   Encode objek `{ q: "kopi panas", halaman: 2 }` menjadi query
//               string, lalu decode kembali dengan `get()`.
// 5. [Tantangan] Buat fungsi `queryKeObjek(url)` yang mengubah query string
//               menjadi objek biasa; jika sebuah kunci muncul berkali-kali,
//               simpan nilainya sebagai array yang diurutkan.
// =============================================================================
