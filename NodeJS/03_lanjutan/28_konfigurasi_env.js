/*
 * =============================================================================
 * MATERI 28 - KONFIGURASI LEWAT FILE .ENV
 * =============================================================================
 *
 * PRASYARAT : materi 04 (process.argv & env), materi 11 (fs)
 * ESTIMASI  : 45 menit
 * FILE      : 03_lanjutan/28_konfigurasi_env.js
 *
 * PETA BAGIAN:
 *   1. Format file .env
 *   2. Parser .env manual
 *   3. Prioritas: process.env > .env > default
 *   4. Validasi dan konversi tipe
 *   5. Demo membaca .env dari folder sementara
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 03_lanjutan/28_konfigurasi_env.js
 *
 * CATATAN:
 *   Parser di sini sengaja dibuat sendiri dengan standard library agar
 *   mudah dipelajari; untuk produksi pakai paket terpercaya. Nilai demo
 *   memakai data tetap, bukan `process.env` mesin, supaya output deterministik.
 * =============================================================================
 */

import fs from "node:fs";
import os from "node:os";
import path from "node:path";

// -----------------------------------------------------------------------------
// 1. Format file .env
// -----------------------------------------------------------------------------
// Satu baris = satu pasangan KUNCI=nilai. Baris kosong dan yang diawali `#`
// diabaikan. Awalan `export ` dibolehkan. Nilai boleh berkutip, dan komentar
// inline dikenali hanya bila diawali spasi-koma (` #`).
console.log("=== 1. Format .env ===");
console.log("  PORT=3000             -> nilai tanpa kutip");
console.log('  HOST="localhost"      -> kutip ganda, escape \\n diterjemahkan');
console.log("  NAMA='Latihan Node'   -> kutip tunggal, backslash apa adanya");
console.log("  DEBUG=true # catatan  -> komentar inline setelah spasi");
console.log("  export MODE=demo      -> awalan export dibolehkan");

// -----------------------------------------------------------------------------
// 2. Parser .env manual
// -----------------------------------------------------------------------------
// Fungsi di bawah membaca teks baris demi baris, memisahkan kunci sebelum
// tanda `=`, lalu membersihkan nilai. Kunci yang tidak sah dilewati.
function parseEnv(teks) {
  const hasil = {};
  for (const barisMentah of teks.split(/\r?\n/)) {
    const baris = barisMentah.trim();
    if (!baris || baris.startsWith("#")) continue;

    const isi = baris.startsWith("export ")
      ? baris.slice(7).trimStart()
      : baris;
    const posisiSama = isi.indexOf("=");
    if (posisiSama < 0) continue;

    const kunci = isi.slice(0, posisiSama).trim();
    if (!/^[A-Za-z_][A-Za-z0-9_]*$/.test(kunci)) continue;

    let nilai = isi.slice(posisiSama + 1).trim();
    const kutip = nilai[0];
    const berkutip =
      (kutip === '"' || kutip === "'") &&
      nilai.length >= 2 &&
      nilai.at(-1) === kutip;

    if (berkutip) {
      nilai = nilai.slice(1, -1);
      if (kutip === '"') {
        nilai = nilai
          .replace(/\\n/g, "\n")
          .replace(/\\"/g, '"')
          .replace(/\\\\/g, "\\");
      }
    } else {
      const indeksKomentar = nilai.indexOf(" #");
      if (indeksKomentar >= 0) nilai = nilai.slice(0, indeksKomentar).trimEnd();
    }
    hasil[kunci] = nilai;
  }
  return hasil;
}

const contoh = `# konfigurasi contoh
PORT=3000
HOST="localhost"
DEBUG=true
export NAMA='Latihan Node'
KATEGORI=umum # komentar inline
baris tanpa tanda sama

BARIS_KOSONG=`;

const hasilParse = parseEnv(contoh);
console.log("\n=== 2. Parser .env ===");
for (const kunci of Object.keys(hasilParse).sort()) {
  console.log(`  ${kunci} = ${JSON.stringify(hasilParse[kunci])}`);
}

// -----------------------------------------------------------------------------
// 3. Prioritas: process.env > .env > default
// -----------------------------------------------------------------------------
// Variabel lingkungan menang karena bisa di-set oleh sistem deployment.
// Berikutnya nilai file .env, terakhir nilai bawaan di kode. Tanda `??`
// memilih nilai yang bukan null/undefined, sehingga string kosong tetap valid.
console.log("\n=== 3. Prioritas ===");
console.log("  process.env > file .env > nilai default");

const dariLingkungan = { PORT: "4000", MODE: "produksi" };
const dariBerkas = hasilParse;
const bawaan = {
  PORT: "8080",
  HOST: "127.0.0.1",
  MODE: "development",
  DEBUG: "false",
};

const semuaKunci = [
  ...new Set([
    ...Object.keys(bawaan),
    ...Object.keys(dariBerkas),
    ...Object.keys(dariLingkungan),
  ]),
].sort();

for (const kunci of semuaKunci) {
  const nilai =
    dariLingkungan[kunci] ?? dariBerkas[kunci] ?? bawaan[kunci];
  const sumber =
    kunci in dariLingkungan
      ? "env"
      : kunci in dariBerkas
        ? ".env"
        : "default";
  console.log(`  ${kunci}: ${JSON.stringify(nilai)} (${sumber})`);
}

// -----------------------------------------------------------------------------
// 4. Validasi dan konversi tipe
// -----------------------------------------------------------------------------
// Semua nilai .env berupa string. Konversi ke angka/boolean harus dilakukan
// sekali di awal, dengan error yang jelas bila formatnya tidak dikenal.
console.log("\n=== 4. Validasi & konversi ===");

function keAngka(nilai, nama) {
  const angka = Number(nilai);
  if (!Number.isInteger(angka)) {
    throw new Error(`${nama} harus bilangan bulat`);
  }
  return angka;
}

function keBoolean(nilai) {
  const teks = String(nilai).trim().toLowerCase();
  if (["1", "true", "yes", "on"].includes(teks)) return true;
  if (["0", "false", "no", "off"].includes(teks)) return false;
  throw new Error(`nilai boolean tidak dikenal: ${teks}`);
}

const konfigurasi = {
  PORT: keAngka(dariLingkungan.PORT ?? dariBerkas.PORT ?? bawaan.PORT, "PORT"),
  DEBUG: keBoolean(dariLingkungan.DEBUG ?? dariBerkas.DEBUG ?? bawaan.DEBUG),
  HOST: dariLingkungan.HOST ?? dariBerkas.HOST ?? bawaan.HOST,
};

for (const kunci of Object.keys(konfigurasi).sort()) {
  console.log(`  ${kunci}: ${JSON.stringify(konfigurasi[kunci])}`);
}
try {
  keBoolean("mungkin");
} catch (kesalahan) {
  console.log("  error:", kesalahan.message);
}

// -----------------------------------------------------------------------------
// 5. Demo membaca .env dari folder sementara
// -----------------------------------------------------------------------------
// File contoh dibuat di bawah os.tmpdir() lalu dihapus di finally. String
// yang sensitif sengaja tidak dimasukkan supaya demo aman dibagikan.
console.log("\n=== 5. Demo file .env ===");

let folderSementara = null;
try {
  folderSementara = fs.mkdtempSync(path.join(os.tmpdir(), "envdemo-"));
  const pathEnv = path.join(folderSementara, ".env");
  fs.writeFileSync(
    pathEnv,
    "APP_MODE='demo'\nAPP_PORT=9100\n# baris dikomentari\n",
    "utf8",
  );
  const isi = parseEnv(fs.readFileSync(pathEnv, "utf8"));
  for (const kunci of Object.keys(isi).sort()) {
    console.log(`  ${kunci} = ${JSON.stringify(isi[kunci])}`);
  }
  console.log("  file dibaca dari folder sementara (path tidak dicetak)");
} finally {
  if (folderSementara) {
    fs.rmSync(folderSementara, { recursive: true, force: true });
  }
}

// ===== LATIHAN =====
// 1. [Mudah]    Tambahkan baris `TIMEOUT=5000` ke `contoh`, lalu cetak hasil
//               parse dalam urutan kunci terurut.
// 2. [Mudah]    Ubah `export MODE=demo` menjadi `MODE=prod` dan amati sumber
//               prioritas yang tercetak di bagian 3.
// 3. [Sedang]   Perbaiki parser agar `KUNCI=value #komentar` (tanpa spasi
//               sebelum `#`) juga dikenali sebagai komentar inline.
// 4. [Sedang]   Tambahkan fungsi `wajib(nilai, nama)` yang melempar error
//               bila nilai kosong, lalu pakai untuk field HOST.
// 5. [Tantangan] Buat loader `muatConfig(pathFile)` yang menggabungkan file
//               .env, process.env, dan default, lalu mengembalikan objek
//               tervalidasi dengan kunci terurut.
// =============================================================================
