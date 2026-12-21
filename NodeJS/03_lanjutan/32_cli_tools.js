/*
 * =============================================================================
 * MATERI 32 - CLI TOOLS
 * =============================================================================
 *
 * PRASYARAT : materi 04, 10, 08
 * ESTIMASI  : 40 menit
 * FILE      : 03_lanjutan/32_cli_tools.js
 *
 * PETA BAGIAN:
 *   1. Argumen CLI
 *   2. Parser flag sederhana
 *   3. stdin/stdout pipe
 *   4. Exit code
 *   5. Mode demo & nyata
 *   +  Latihan
 *
 * CARA MENJALANKAN:
 *   node 03_lanjutan/32_cli_tools.js
 *   node 03_lanjutan/32_cli_tools.js --nama Budi --verbose dua tiga
 *
 * CATATAN:
 *   Demo tidak membaca stdin agar tidak menggantung di terminal interaktif.
 *   Cara pipe asli dijelaskan di bagian 3 dan blok LATIHAN.
 * =============================================================================
 */

import { createReadStream, existsSync, unlinkSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { pipeline } from "node:stream/promises";

// -----------------------------------------------------------------------------
// 1 & 2. Parser argumen
// -----------------------------------------------------------------------------
console.log("=== 1. Argumen CLI ===");
const args = process.argv.slice(2);
console.log("  process.argv[0]:", process.argv[0]?.split(/[\\/]/).pop());
console.log("  argumen pengguna:", args.length);

function parseArgv(daftar) {
  const flag = {};
  const posisi = [];
  for (let i = 0; i < daftar.length; i++) {
    const token = daftar[i];
    if (token.startsWith("--")) {
      const kunci = token.slice(2);
      const berikutnya = daftar[i + 1];
      if (berikutnya !== undefined && !berikutnya.startsWith("--")) {
        flag[kunci] = berikutnya;
        i++;
      } else {
        flag[kunci] = true;
      }
    } else {
      posisi.push(token);
    }
  }
  return { flag, posisi };
}

const hasil = parseArgv(args);
console.log("\n=== 2. Parser flag ===");
console.log("  flag  :", JSON.stringify(hasil.flag));
console.log("  posisi:", JSON.stringify(hasil.posisi));

// -----------------------------------------------------------------------------
// 3. stdin/stdout pipe
// -----------------------------------------------------------------------------
console.log("\n=== 3. Pipe ===");
const path = join(tmpdir(), `pipe-${process.pid}.txt`);
try {
  writeFileSync(path, "baris satu\nbaris dua\n", "utf8");
  process.stdout.write("  isi file lewat pipeline:\n");
  await pipeline(createReadStream(path), process.stdout);
  console.log("  pipe selesai");
} finally {
  if (existsSync(path)) unlinkSync(path);
}

// -----------------------------------------------------------------------------
// 4 & 5. Exit code & mode
// -----------------------------------------------------------------------------
console.log("\n=== 4. Exit code ===");
if (hasil.flag.verbose === true || hasil.flag.verbose === "true") {
  console.log("  mode verbose aktif");
}
if (hasil.flag.nama !== undefined) {
  console.log(`  halo, ${hasil.flag.nama}`);
}
console.log("  exitCode saat ini:", process.exitCode ?? 0);
console.log("  gunakan process.exitCode = 1 untuk menandai gagal");

console.log("\n=== 5. Mode ===");
if (args.length === 0) {
  console.log("  demo selesai (tanpa argumen)");
} else {
  console.log("  argumen diterima, diproses seperti contoh di atas");
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Jalankan dengan `--nama Budi --verbose` dan amati flag.
// 2. [Mudah]    Tambah flag `--help` yang mencetak daftar perintah.
// 3. [Sedang]   Coba `echo halo | node 03_lanjutan/32_cli_tools.js` dan
//               baca stdin hanya bila `!process.stdin.isTTY`.
// 4. [Sedang]   Ubah parser agar mendukung `-n` sebagai alias `--nama`.
// 5. [Tantangan] Buat perintah `balik` yang membalik tiap baris stdin lalu
//               menulisnya ke stdout dengan exit code 0.
// =============================================================================
