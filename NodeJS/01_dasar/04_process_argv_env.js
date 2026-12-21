/*
 * =============================================================================
 * MATERI 04 - PROCESS, ARGV, DAN ENV
 * =============================================================================
 *
 * PRASYARAT : materi 03 (modul ESM)
 * ESTIMASI  : 35 menit
 * FILE      : 01_dasar/04_process_argv_env.js
 *
 * PETA BAGIAN:
 *   1. process.argv
 *   2. Mengurai argumen
 *   3. process.env dan fallback
 *   4. process.cwd()
 *   5. exitCode
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 01_dasar/04_process_argv_env.js
 *   node 01_dasar/04_process_argv_env.js apel --jumlah=3 --verbose
 *
 * CATATAN:
 *   Demo utama sengaja memakai contoh argumen tetap supaya outputnya
 *   deterministik. Variabel lingkungan yang dibaca hanya yang dibuat sendiri.
 * =============================================================================
 */

import { basename } from "node:path";

// -----------------------------------------------------------------------------
// 1. process.argv
// -----------------------------------------------------------------------------
// `process.argv` adalah array: indeks 0 = executable node, indeks 1 = path
// file, indeks 2 dan seterusnya = argumen pengguna. Di demo ini tidak ada
// argumen pengguna, jadi jumlahnya nol.
console.log("=== 1. process.argv ===");
console.log("  argv[0] executable :", basename(process.argv[0]));
console.log("  argv[1] file       :", basename(process.argv[1] ?? ""));
console.log("  argumen pengguna   :", process.argv.length - 2);
console.log("  contoh             : node ...04_process_argv_env.js apel --verbose");

// -----------------------------------------------------------------------------
// 2. Mengurai argumen
// -----------------------------------------------------------------------------
// Argumen masih berupa string. Kita ubah menjadi objek agar mudah dipakai:
// nilai biasa, flag `--verbose`, dan opsi `--jumlah=N`.
function parseArgv(argv) {
    const hasil = { nama: "default", jumlah: 1, verbose: false };
    for (const arg of argv) {
        if (arg === "--verbose") {
            hasil.verbose = true;
        } else if (arg.startsWith("--jumlah=")) {
            hasil.jumlah = Number(arg.slice("--jumlah=".length));
        } else if (!arg.startsWith("--")) {
            hasil.nama = arg;
        }
    }
    return hasil;
}
console.log("\n=== 2. Mengurai argumen ===");
const contohArgv = ["apel", "--jumlah=3", "--verbose"];
console.log("  input:", contohArgv.join(" "));
console.log("  hasil:", JSON.stringify(parseArgv(contohArgv)));

// -----------------------------------------------------------------------------
// 3. process.env dan fallback
// -----------------------------------------------------------------------------
// `process.env` berisi variabel lingkungan. Nilainya selalu string atau
// undefined, jadi sering perlu fallback. Di sini kita menulis env var sendiri
// agar hasilnya tidak bergantung pada mesin.
console.log("\n=== 3. process.env ===");
process.env.MATERI_NODE_DEMO = "nilai-demo";
function bacaEnv(nama, fallback) {
    const nilai = process.env[nama];
    return nilai === undefined || nilai === "" ? fallback : nilai;
}
console.log("  dibaca sendiri       :", bacaEnv("MATERI_NODE_DEMO", "kosong"));
console.log("  tidak ada -> fallback:", bacaEnv("MATERI_TIDAK_ADA", "kosong"));
console.log(
    "  PATH terdefinisi     :",
    Object.keys(process.env).some((kunci) => kunci.toUpperCase() === "PATH"),
);

// -----------------------------------------------------------------------------
// 4. process.cwd()
// -----------------------------------------------------------------------------
// `process.cwd()` mengembalikan folder kerja tempat perintah `node` dijalankan.
// Ini berbeda dengan lokasi file sumber (lihat `import.meta.url` di materi 03).
console.log("\n=== 4. process.cwd() ===");
const cwdAwal = process.cwd();
console.log("  nama folder kerja  :", basename(cwdAwal));
process.chdir("..");
console.log("  chdir('..') berubah :", process.cwd() !== cwdAwal);
process.chdir(cwdAwal);
console.log("  kembali ke awal     :", process.cwd() === cwdAwal);

// -----------------------------------------------------------------------------
// 5. exitCode
// -----------------------------------------------------------------------------
// `process.exitCode` menentukan kode keluar saat program berakhir secara alami.
// Nol berarti sukses. `process.exit(kode)` menghentikan program seketika dan
// bisa memotong output yang belum selesai, jadi hindari bila tidak perlu.
console.log("\n=== 5. exitCode ===");
console.log("  exitCode awal :", process.exitCode);
process.exitCode = 0;
console.log("  exitCode akhir:", process.exitCode);
console.log("  listener uncaughtException:", process.listenerCount("uncaughtException"));
console.log("  error tanpa penangan -> exit code bukan 0");

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Cetak `basename(process.argv[0])` dan `basename(process.argv[1])`.
// 2. [Mudah]    Jalankan file dengan tiga argumen, lalu cetak jumlah
//               `process.argv.length - 2`.
// 3. [Sedang]   Ubah `parseArgv` di atas supaya mengenali flag `--help` dan
//               cetak hasilnya untuk contoh `["--help", "apel"]`.
// 4. [Sedang]   Buat fungsi `bacaEnv(nama, fallback)` yang menganggap string
//               kosong sama seperti tidak ada, lalu uji dengan dua contoh.
// 5. [Tantangan] Buat fungsi `parseArgv` yang juga mengumpulkan argumen
//               berulang `--tag=a --tag=b` menjadi array `tag` yang diurutkan.
// =============================================================================
