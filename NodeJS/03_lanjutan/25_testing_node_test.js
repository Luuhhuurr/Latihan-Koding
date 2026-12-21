/*
 * =============================================================================
 * MATERI 25 - TESTING DENGAN node:test
 * =============================================================================
 *
 * PRASYARAT : materi 08 (error handling)
 * ESTIMASI  : 40 menit
 * FILE      : 03_lanjutan/25_testing_node_test.js
 *
 * PETA BAGIAN:
 *   1. Test runner bawaan Node
 *   2. assert strict
 *   3. Test sinkron & asinkron
 *   4. Subtest & before/after
 *   5. Menjalankan test
 *   +  Latihan
 *
 * CARA MENJALANKAN:
 *   node 03_lanjutan/25_testing_node_test.js
 *   node --test 03_lanjutan/25_testing_node_test.js
 *
 * CATATAN:
 *   `node:test` sudah bawaan Node 24, jadi tidak perlu Jest/Mocha.
 *   File bisa dijalankan dengan `node file.js` biasa. Reporter `dot` dipakai
 *   supaya tidak ada durasi (ms) yang berubah-ubah di output; exit code 0
 *   berarti semua test lolos.
 * =============================================================================
 */

import test from "node:test";
import assert from "node:assert/strict";
import { spawnSync } from "node:child_process";
import { fileURLToPath } from "node:url";

// Reporter bawaan mencantumkan durasi (ms) yang berubah tiap kali dijalankan.
// Supaya output deterministik, file memanggil ulang dirinya dengan reporter
// `dot`. Penanda TEST_DOT mencegah proses anak melakukan hal yang sama.
if (!process.env.TEST_DOT) {
  const child = spawnSync(
    process.execPath,
    ["--test-reporter=dot", fileURLToPath(import.meta.url)],
    { stdio: "inherit", env: { ...process.env, TEST_DOT: "1" } }
  );
  process.exit(child.status ?? 1);
}

console.log("=== 1. Test runner bawaan ===");
console.log("  modul: node:test + node:assert/strict");

// -----------------------------------------------------------------------------
// 2. Fungsi yang diuji
// -----------------------------------------------------------------------------
function tambah(a, b) {
  return a + b;
}

function bagi(a, b) {
  if (b === 0) throw new Error("pembagi tidak boleh nol");
  return a / b;
}

async function nilaiAsync(x) {
  await new Promise((resolve) => setTimeout(resolve, 1));
  return x * 2;
}

console.log("\n=== 2. Fungsi siap diuji ===");
console.log("  tambah, bagi, nilaiAsync");

// -----------------------------------------------------------------------------
// 3. Test sinkron & asinkron
// -----------------------------------------------------------------------------
test("tambah menjumlahkan dua bilangan", () => {
  assert.equal(tambah(2, 3), 5);
  assert.equal(tambah(-1, 1), 0);
});

test("bagi menolak pembagi nol", () => {
  assert.throws(() => bagi(1, 0), /pembagi tidak boleh nol/);
});

test("nilaiAsync mengembalikan dua kali nilai", async () => {
  assert.equal(await nilaiAsync(21), 42);
});

// -----------------------------------------------------------------------------
// 4. Subtest
// -----------------------------------------------------------------------------
test("validasi input", async (t) => {
  await t.test("teks kosong ditolak", () => {
    assert.equal("".trim().length > 0, false);
  });
  await t.test("teks berisi diterima", () => {
    assert.equal("Belajar".trim().length > 0, true);
  });
});

console.log("\n=== 3 & 4. Test terdaftar ===");
console.log("  3 test utama + 2 subtest");

// -----------------------------------------------------------------------------
// 5. Ringkasan manual
// -----------------------------------------------------------------------------
test("ringkasan", () => {
  assert.equal(typeof test, "function");
  console.log("\n=== 5. Ringkasan ===");
  console.log("  jalankan: node --test 03_lanjutan/25_testing_node_test.js");
});

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tambah test untuk perkalian dua bilangan.
// 2. [Mudah]    Tambah test `assert.notEqual` untuk membedakan nilai.
// 3. [Sedang]   Buat test yang memakai `assert.deepEqual` pada array.
// 4. [Sedang]   Tambah `before()` dan `after()` untuk menyiapkan data.
// 5. [Tantangan] Buat test yang gagal sengaja, lihat outputnya, lalu perbaiki.
// =============================================================================
