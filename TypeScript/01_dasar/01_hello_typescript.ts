/*
 * =============================================================================
 * MATERI 01 - HELLO TYPESCRIPT
 * =============================================================================
 *
 * PRASYARAT : kita sudah pernah melihat JavaScript dasar (jalur JS/)
 * ESTIMASI  : 30 menit
 * FILE      : 01_dasar/01_hello_typescript.ts
 *
 * PETA BAGIAN:
 *   1. TypeScript = JavaScript + tipe
 *   2. Menjalankan .ts dengan Node
 *   3. Type annotation dasar
 *   4. Type inference
 *   5. Sintaks yang boleh & tidak boleh
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 01_dasar/01_hello_typescript.ts
 *
 * CATATAN:
 *   Node 24 menjalankan file .ts langsung dengan membuang anotasi tipe
 *   (type stripping). Itu sebabnya demo ini tidak perlu `tsc` atau `npm`.
 *   `tsc` tetap dipakai untuk MEMERIKSA tipe sebelum produksi, dijelaskan
 *   di materi 02. Hindari `enum`, `namespace`, dan parameter property karena
 *   sintaks itu tidak bisa dihapus begitu saja saat runtime.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1 & 2. TypeScript = JavaScript + tipe
// -----------------------------------------------------------------------------
// Semua kode JavaScript sah di TypeScript. Yang ditambahkan adalah ANOTASI
// TIPE: informasi untuk manusia & compiler, bukan perilaku runtime.
console.log("=== 1. Program pertama ===");
console.log("Halo, TypeScript!");

console.log("\n=== 2. Menjalankan .ts ===");
console.log("perintah : node 01_dasar/01_hello_typescript.ts");
console.log("versi Node:", process.version);

// -----------------------------------------------------------------------------
// 3. Type annotation dasar
// -----------------------------------------------------------------------------
// Sintaksnya: `let nama: tipe = nilai`. Anotasi dihapus saat dijalankan.
console.log("\n=== 3. Anotasi tipe ===");
let nama: string = "Budi";
let umur: number = 21;
let aktif: boolean = true;

console.log(`  nama  : ${nama} (string)`);
console.log(`  umur  : ${umur} (number)`);
console.log(`  aktif : ${aktif} (boolean)`);

// Anotasi juga bisa dipakai pada type alias untuk membuat "nama tipe" baru.
type Pengguna = {
  nama: string;
  umur: number;
};

const pengguna: Pengguna = { nama: "Sari", umur: 19 };
console.log(`  objek : ${pengguna.nama}, ${pengguna.umur}`);

// -----------------------------------------------------------------------------
// 4. Type inference
// -----------------------------------------------------------------------------
// Kalau nilai awal sudah jelas, TypeScript menyimpulkan tipe sendiri.
console.log("\n=== 4. Inference ===");
const kota = "Bandung"; // inferred string
const jumlah = 3; // inferred number
console.log(`  kota   : ${kota}`);
console.log(`  jumlah : ${jumlah}`);

// -----------------------------------------------------------------------------
// 5. Sintaks yang boleh & tidak boleh
// -----------------------------------------------------------------------------
console.log("\n=== 5. Batasan type stripping ===");
console.log("  BOLEH : type, interface, as, satisfies, generic, import type");
console.log("  TIDAK : enum, namespace, parameter property, decorator");
console.log("  alasan: fitur di atas butuh kode runtime yang dihasilkan compiler.");

// SALAH (tidak akan bisa dijalankan langsung dengan node file.ts):
// enum Warna { Merah, Biru }
// class User { constructor(public nama: string) {} }
// Ganti dengan union type / field biasa seperti di materi 06 & 11.
console.log("\nGunakan union type sebagai pengganti enum:", "Merah" as "Merah" | "Biru");

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tambahkan tiga variabel bertipe string, number, boolean lalu
//               cetak masing-masing dengan label.
// 2. [Mudah]    Buat type alias `Buku { judul: string; halaman: number }`
//               dan satu objek contoh, lalu cetak judulnya.
// 3. [Sedang]   Coba hapus anotasi `: string` pada `nama`, jalankan lagi, lalu
//               jelaskan apa itu type inference.
// 4. [Sedang]   Tulis `const label = "TS" as string;` dan bandingkan dengan
//               `const label = "TS" as const;` (lihat materi 15 & 26).
// 5. [Tantangan] Sengaja tulis `let x: number = "tiga";`, jalankan dengan node,
//               lalu jelaskan kenapa error tipe baru muncul jika memakai `tsc`.
// =============================================================================
