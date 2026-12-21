/*
 * =============================================================================
 * MATERI 23 - DEKLARASI TIPE
 * =============================================================================
 *
 * PRASYARAT : materi 04 (type vs interface) & materi 22 (modul bawaan)
 * ESTIMASI  : 40 menit
 * FILE      : 03_lanjutan/23_deklarasi_tipe.ts
 *
 * PETA BAGIAN:
 *   1. `type` versus `interface` saat dideklarasikan
 *   2. File `.d.ts` dibuat di folder sementara
 *   3. Ambient declaration dengan `declare`
 *   4. Augmentasi global
 *   5. Deklarasi dipakai di kode nyata
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 03_lanjutan/23_deklarasi_tipe.ts
 *
 * CATATAN:
 *   Deklarasi tipe hanya bicara ke compiler; tidak ada kode yang dihasilkan.
 *   File `.d.ts` dalam demo dibuat di folder sementara, dibaca sebagai teks,
 *   lalu foldernya dihapus di blok `finally` supaya repo tetap bersih.
 * =============================================================================
 */

import { existsSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";

// -----------------------------------------------------------------------------
// 1. `type` versus `interface` saat dideklarasikan
// -----------------------------------------------------------------------------
// Dua deklarasi `interface` dengan nama sama akan digabung (merged). `type`
// tidak boleh dideklarasikan dua kali. Keduanya lenyap saat type stripping.
interface Pengguna {
    id: number;
}

interface Pengguna {
    nama: string;
}

type Konfigurasi = {
    host: string;
};

console.log("=== 1. type vs interface ===");
const pengguna: Pengguna = { id: 1, nama: "Budi" };
console.log("  interface tergabung:", JSON.stringify(pengguna));
console.log("  type tidak bisa dideklarasikan ulang dengan nama sama");
console.log("  Konfigurasi.host    : string");

// -----------------------------------------------------------------------------
// 2. File `.d.ts` dibuat di folder sementara
// -----------------------------------------------------------------------------
// `.d.ts` berisi deklarasi tanpa implementasi. Di sini kita menulis salah satu
// ke folder sementara, lalu membacanya kembali sebagai teks untuk dipamerkan.
const isiDts = [
    'declare module "modul-lama" {',
    "    export function hitung(a: number, b: number): number;",
    "}",
    "",
    'declare const VERSI_APLIKASI: string;',
].join("\n");

console.log("\n=== 2. File .d.ts ===");
const folderSementara = mkdtempSync(join(tmpdir(), "ts23-"));
try {
    const berkasDts = join(folderSementara, "modul-lama.d.ts");
    writeFileSync(berkasDts, isiDts, "utf8");
    console.log(readFileSync(berkasDts, "utf8"));
    console.log("  (berkas dibaca sebagai teks, bukan dijalankan)");
} finally {
    rmSync(folderSementara, { recursive: true, force: true });
}
console.log("  folder dibersihkan:", !existsSync(folderSementara));

// -----------------------------------------------------------------------------
// 3. Ambient declaration dengan `declare`
// -----------------------------------------------------------------------------
// `declare module` menjelaskan bentuk modul yang tidak punya tipe bawaan.
// `declare const` memberi tahu compiler bahwa sebuah variabel "ada di luar".
console.log("\n=== 3. Ambient declaration ===");
console.log("  `declare module`  : bentuk modul tanpa implementasi");
console.log("  `declare const`   : nama variabel tanpa nilai di runtime");
console.log("  VERSI_APLIKASI sengaja TIDAK dipanggil (akan ReferenceError)");

// -----------------------------------------------------------------------------
// 4. Augmentasi global
// -----------------------------------------------------------------------------
// `declare global { ... }` menambah deklarasi ke global scope, misalnya saat
// library luar menyuntikkan method ke prototype. Itu tetap hanya tipe.
console.log("\n=== 4. Augmentasi global ===");
console.log("  pola: declare global { interface String { ... } }");
console.log("  menambah tipe, bukan mengubah String.prototype saat runtime");

// -----------------------------------------------------------------------------
// 5. Deklarasi dipakai di kode nyata
// -----------------------------------------------------------------------------
// Di dalam file .ts biasa, deklarasi `type`/`interface` dipakai seperti biasa.
// Nilai yang dihasilkan tetap objek JavaScript murni.
const konf: Konfigurasi = { host: "localhost" };
console.log("\n=== 5. Pakai di kode ===");
console.log("  pengguna :", JSON.stringify(pengguna));
console.log("  konfigurasi:", JSON.stringify(konf));
console.log("  semua deklarasi dihapus saat dijalankan dengan node");

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Deklarasikan `interface Buku { judul: string }` dua kali
//               (tambahkan `halaman: number` di deklarasi kedua), lalu buat
//               satu objek yang memakai keduanya.
// 2. [Mudah]    Buat `type Titik = { x: number; y: number }` dan cetak objek
//               contohnya; jelaskan dalam komentar kenapa `type` tidak bisa
//               dideklarasikan dua kali.
// 3. [Sedang]   Tulis string berisi `declare module "kalkulator" { export function tambah(a: number, b: number): number; }`,
//               tulis ke file `.d.ts` di folder sementara, baca kembali, lalu
//               hapus foldernya di `finally`.
// 4. [Sedang]   Tambahkan `declare const MODE: "dev" | "prod";` ke string
//               deklarasi di atas, lalu jelaskan kenapa memanggil `MODE` di
//               runtime akan error.
// 5. [Tantangan] Gabungkan semuanya: buat satu folder sementara berisi dua
//               file `.d.ts`, verifikasi keduanya terbaca, hapus folder di
//               `finally`, lalu cetak `existsSync(folder)` sebagai pembuktian.
// =============================================================================
