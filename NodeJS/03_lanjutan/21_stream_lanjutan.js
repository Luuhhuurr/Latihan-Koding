/*
 * =============================================================================
 * MATERI 21 - STREAM LANJUTAN: pipeline, Transform, DAN BACKPRESSURE
 * =============================================================================
 *
 * PRASYARAT : materi 10 (stream dasar), materi 19 (Promise)
 * ESTIMASI  : 50 menit
 * FILE      : 03_lanjutan/21_stream_lanjutan.js
 *
 * PETA BAGIAN:
 *   1. Readable, Transform, Writable
 *   2. Pipeline dengan `node:stream/promises`
 *   3. Backpressure
 *   4. Menangani error pipeline
 *   5. Ringkasan hasil yang diurutkan
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 03_lanjutan/21_stream_lanjutan.js
 *
 * CATATAN:
 *   Semua stream di sini berjalan di memori (tanpa berkas), sehingga tidak
 *   ada artefak yang ditinggalkan. `pipeline` otomatis mematikan semua tahap
 *   ketika salah satu gagal.
 * =============================================================================
 */

import { Readable, Transform, Writable } from "node:stream";
import { pipeline } from "node:stream/promises";

// -----------------------------------------------------------------------------
// 1. Readable, Transform, Writable
// -----------------------------------------------------------------------------
// `Readable.from(iterable` membuat stream dari array. `Transform` mengubah
// potongan data saat lewat. `Writable` menjadi tujuan akhir.

console.log("=== 1. Tiga jenis stream ===");

class HurufBesar extends Transform {
  constructor() {
    super();
    this.jumlahPotongan = 0;
  }
  _transform(chunk, _encoding, selesai) {
    this.jumlahPotongan += 1;
    selesai(null, chunk.toString().toUpperCase());
  }
}

const kumpulan = [];
class Penampung extends Writable {
  _write(chunk, _encoding, selesai) {
    kumpulan.push(chunk.toString());
    selesai();
  }
}

console.log("  transform :", typeof HurufBesar === "function");
console.log("  writable  :", typeof Penampung === "function");

// -----------------------------------------------------------------------------
// 2. Pipeline dengan node:stream/promises
// -----------------------------------------------------------------------------
// `pipeline` versi promise mengembalikan Promise yang selesai ketika aliran
// berakhir. Ia juga membersihkan stream jika terjadi error.

const ubah = new HurufBesar();
await pipeline(Readable.from(["alfa", "beta", "gamma"]), ubah, new Penampung());

console.log("\n=== 2. Hasil pipeline ===");
console.log("  potongan masuk  :", ubah.jumlahPotongan);
console.log("  hasil (urutan asli):", kumpulan.join(" | "));
console.log("  hasil (diurutkan)  :", kumpulan.slice().sort((a, b) => a.localeCompare(b, "id")).join(", "));

// -----------------------------------------------------------------------------
// 3. Backpressure
// -----------------------------------------------------------------------------
// Backpressure terjadi ketika penulis lebih cepat dari pembaca. `write()`
// mengembalikan `false` saat buffer penuh; penulis harus menunggu event
// `drain` sebelum menulis lagi.

console.log("\n=== 3. Backpressure ===");
const lambat = new Writable({
  highWaterMark: 1,
  write(chunk, _encoding, selesai) {
    kumpulan.push(`lambat:${chunk.toString()}`);
    setTimeout(selesai, 5);
  },
});
const sumber = Readable.from(["1", "2", "3"]);
let sinyalPenuh = 0;
sumber.on("data", (bagian) => {
  if (lambat.write(bagian) === false) sinyalPenuh += 1;
});
await new Promise((resolve, reject) => {
  sumber.on("end", resolve);
  sumber.on("error", reject);
  lambat.on("finish", resolve);
});
console.log("  pernah penuh   :", sinyalPenuh > 0);
console.log("  tugas selesai  :", kumpulan.filter((x) => x.startsWith("lambat:")).length);

// -----------------------------------------------------------------------------
// 4. Menangani error pipeline
// -----------------------------------------------------------------------------
class Gagal extends Transform {
  _transform(chunk, _encoding, selesai) {
    selesai(new Error("transform gagal pada " + chunk.toString()));
  }
}

console.log("\n=== 4. Error pipeline ===");
let pesanError = "";
try {
  await pipeline(Readable.from(["boom"]), new Gagal(), new Penampung());
} catch (err) {
  pesanError = err.message;
}
console.log("  error tertangkap :", pesanError);

// -----------------------------------------------------------------------------
// 5. Ringkasan deterministik
// -----------------------------------------------------------------------------
console.log("\n=== 5. Ringkasan ===");
const ringkasan = [
  { kunci: "error tertangkap", nilai: pesanError === "transform gagal pada boom" },
  { kunci: "jumlah potongan", nilai: ubah.jumlahPotongan },
  { kunci: "pipeline selesai", nilai: kumpulan.length >= ubah.jumlahPotongan },
].sort((a, b) => a.kunci.localeCompare(b.kunci, "id"));
ringkasan.forEach(({ kunci, nilai }) => {
  console.log(`  ${kunci.padEnd(20)} : ${nilai}`);
});

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat `Readable.from(["a","b"])` dan cetak setiap potongan
//               lewat event `data`.
// 2. [Mudah]    Buat Transform yang menambahkan awalan ">" pada setiap potongan.
// 3. [Sedang]   Rangkai pipeline `Readable.from([...]) -> Transform -> Writable`
//               dan cetak hasil akhir setelah pipeline selesai.
// 4. [Sedang]   Buat Writable dengan `highWaterMark: 1` dan amati kapan
//               `write()` mengembalikan `false`.
// 5. [Tantangan] Buat Transform yang memecah kalimat menjadi kata-kata, lalu
//               pipelinekan ke Writable penghitung frekuensi; cetak kata beserta
//               jumlahnya yang sudah diurutkan.
// =============================================================================
