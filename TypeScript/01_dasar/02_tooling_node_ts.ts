/*
 * =============================================================================
 * MATERI 02 - TOOLING NODE & TYPESCRIPT
 * =============================================================================
 *
 * PRASYARAT : materi 01 (hello TypeScript, anotasi tipe)
 * ESTIMASI  : 30 menit
 * FILE      : 01_dasar/02_tooling_node_ts.ts
 *
 * PETA BAGIAN:
 *   1. Node 24 menjalankan .ts langsung
 *   2. Apa yang dibuang saat type stripping
 *   3. tsc sebagai pengecek tipe opsional
 *   4. tsconfig.json minimal
 *   5. Alur kerja sehari-hari
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 01_dasar/02_tooling_node_ts.ts
 *
 * CATATAN:
 *   `node file.ts` membuang anotasi tipe lebih dulu, lalu menjalankan kode JS.
 *   Karena itu error tipe tidak muncul saat `node`, melainkan saat `tsc --noEmit`.
 *   Demo tsconfig menulis file ke folder sementara di os.tmpdir() dan
 *   membersihkannya lagi di akhir. Jangan menaruh file percobaan di repo.
 * =============================================================================
 */

import fs from "node:fs";
import os from "node:os";
import path from "node:path";

// -----------------------------------------------------------------------------
// 1. Node 24 menjalankan .ts langsung
// -----------------------------------------------------------------------------
// Sejak Node 22.6 dan stabil di Node 24, file .ts bisa dijalankan tanpa tooling
// tambahan. Perintahnya tetap `node`, bukan `ts-node` ataupun `tsx`.
console.log("=== 1. Menjalankan .ts ===");
console.log("  versi Node :", process.version);
console.log("  perintah   : node 01_dasar/02_tooling_node_ts.ts");
console.log("  hasil      : file .ts dibaca, distrip, lalu dijalankan sebagai JS");

// -----------------------------------------------------------------------------
// 2. Apa yang dibuang saat type stripping
// -----------------------------------------------------------------------------
// Anotasi, type alias, dan interface hanya informasi untuk pengecek tipe.
// Saat dijalankan, semuanya hilang sehingga runtime melihat JavaScript biasa.
type Mahasiswa = {
    nama: string;
    angkatan: number;
};

const m: Mahasiswa = { nama: "Andi", angkatan: 2024 };
console.log("\n=== 2. Type stripping ===");
console.log("  ditulis  : const m: Mahasiswa = { nama: \"Andi\", angkatan: 2024 }");
console.log("  dijalankan: const m = { nama: \"Andi\", angkatan: 2024 }");
console.log("  data     :", m.nama, m.angkatan);
console.log("  typeof   :", typeof m.nama, typeof m.angkatan);

// Baris berikut sengaja dikomentari supaya demo tetap jalan:
//   const salah: number = "tiga";
// `node` tetap menerimanya, tetapi `tsc --noEmit` akan menolak.

// -----------------------------------------------------------------------------
// 3. tsc sebagai pengecek tipe opsional
// -----------------------------------------------------------------------------
// `tsc` adalah compiler TypeScript resmi. Untuk belajar cukup pakai `node`,
// tetapi sebelum produksi sebaiknya jalankan pengecekan tipe dengan flag
// --noEmit agar tidak menghasilkan file .js tambahan.
console.log("\n=== 3. tsc (opsional) ===");
const perintah = [
    "tsc --init            : membuat tsconfig.json",
    "tsc --noEmit          : cek tipe tanpa menulis file",
    "tsc --noEmit --strict : cek dengan aturan paling ketat",
    "tsc file.ts           : kompilasi ke file .js (tidak dipakai di sini)"
];
perintah.forEach((baris) => console.log("  " + baris));
console.log("  catatan : node tidak memanggil tsc secara otomatis");

// -----------------------------------------------------------------------------
// 4. tsconfig.json minimal
// -----------------------------------------------------------------------------
// Berkas tsconfig.json memberi tahu tsc: target JS, sistem modul, tingkat
// keketatan, dan file mana yang diperiksa. Opsi erasableSyntaxOnly mengingatkan
// kita agar tidak memakai enum, namespace, atau parameter property.
const contohConfig = {
    compilerOptions: {
        target: "ES2022",
        module: "NodeNext",
        moduleResolution: "NodeNext",
        strict: true,
        noEmit: true,
        erasableSyntaxOnly: true
    },
    include: ["**/*.ts"]
};

console.log("\n=== 4. Contoh tsconfig.json ===");
console.log(JSON.stringify(contohConfig, null, 2));

// Praktikkan menulis dan membaca berkas, tetapi di folder sementara saja.
let tempDir = "";
try {
    tempDir = fs.mkdtempSync(path.join(os.tmpdir(), "materi-ts02-"));
    const filePath = path.join(tempDir, "tsconfig.json");
    fs.writeFileSync(filePath, JSON.stringify(contohConfig, null, 2), "utf8");
    const dibaca = JSON.parse(fs.readFileSync(filePath, "utf8")) as {
        compilerOptions: Record<string, unknown>;
    };
    console.log("  ditulis   : tsconfig.json di folder sementara");
    console.log("  dibaca    :", Object.keys(dibaca.compilerOptions).join(", "));
    console.log("  strict    :", dibaca.compilerOptions.strict);
} finally {
    if (tempDir !== "") {
        fs.rmSync(tempDir, { recursive: true, force: true });
        console.log("  dibersihkan: folder sementara dihapus");
    }
}

// -----------------------------------------------------------------------------
// 5. Alur kerja sehari-hari
// -----------------------------------------------------------------------------
// Tulis tipe dengan jelas, jalankan demo dengan node, lalu pakai tsc hanya
// sebagai pemeriksa tambahan. Urutan ini membuat belajar tetap ringan.
console.log("\n=== 5. Alur kerja ===");
const langkah = [
    "tulis file .ts dengan anotasi tipe",
    "jalankan: node 01_dasar/nama_file.ts",
    "jika ragu, cek: tsc --noEmit",
    "perbaiki error tipe, lalu jalankan lagi",
    "baru lanjut ke build/deploy setelah bersih"
];
langkah.forEach((baris, indeks) => console.log(`  ${indeks + 1}. ${baris}`));

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Cetak process.version dan perintah untuk menjalankan file ini.
// 2. [Mudah]    Buat type alias `Barang { nama: string; harga: number }`, lalu
//               buat satu objek contoh dan cetak harganya.
// 3. [Sedang]   Salin contoh tsconfig di atas ke variabel baru, ubah `target`
//               menjadi "ES2020", lalu cetak hanya nilai `target` tersebut.
// 4. [Sedang]   Tulis string `const salah: number = "tiga";` di komentar,
//               jelaskan dengan kata-katamu kenapa `node` tetap bisa jalan.
// 5. [Tantangan] Buat program kecil yang menulis "hello.txt" ke folder
//               sementara os.tmpdir(), membacanya kembali, lalu menghapus
//               folder tersebut di blok finally. Pastikan repo tetap bersih.
// =============================================================================
