/*
 * =============================================================================
 * MATERI 28 - PENGUJIAN BERTIPE DENGAN NODE:TEST DAN NODE:ASSERT
 * =============================================================================
 *
 * PRASYARAT : materi 07 (fungsi bertipe), 08 (narrowing & type guard),
 *             20 (error bertipe)
 * ESTIMASI  : 45 menit
 * FILE      : 03_lanjutan/28_testing_typed.ts
 *
 * PETA BAGIAN:
 *   1. `node:test` berjalan otomatis dengan `node file.ts`
 *   2. Assert dasar: equal, deepEqual, ok
 *   3. Table-driven test dari array bertipe
 *   4. Menguji type guard dan error
 *   5. `t.test` (subtest) dan ringkasan keluaran
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 03_lanjutan/28_testing_typed.ts
 *
 * CATATAN:
 *   Tidak perlu `npm test`, `tsc`, atau framework. `node:test` otomatis
 *   berjalan saat file dieksekusi. Karena reporter bawaan mencetak durasi yang
 *   berubah-ubah, file memakai reporter `dot` agar output deterministik.
 *   Anotasi tipe pada data uji dibuang saat runtime, jadi test yang sama bisa
 *   ditulis dalam JavaScript biasa — bedanya, `tsc` menangkap salah tipe awal.
 * =============================================================================
 */

import test from "node:test";
import assert from "node:assert/strict";
import { spawnSync } from "node:child_process";
import { fileURLToPath } from "node:url";

// Reporter `spec` bawaan mencantumkan durasi (ms) yang berubah tiap kali dijalankan.
// Agar output deterministik, file menjalankan ulang dirinya sekali dengan reporter
// `dot` (cukup titik per test). Penanda TEST_DOT mencegah rekursi tak berujung.
if (!process.env.TEST_DOT) {
  const child = spawnSync(
    process.execPath,
    ["--test-reporter=dot", fileURLToPath(import.meta.url)],
    { stdio: "inherit", env: { ...process.env, TEST_DOT: "1" } }
  );
  process.exit(child.status ?? 1);
}

// -----------------------------------------------------------------------------
// Fungsi-fungsi kecil yang akan diuji
// -----------------------------------------------------------------------------
// Fungsi ini sengaja dibuat murni (tanpa efek samping) supaya hasil test
// deterministik dan bisa diulang berkali-kali.
type Kelas = "tinggi" | "sedang" | "rendah";

interface Tugas {
  readonly id: number;
  readonly judul: string;
  readonly kelas: Kelas;
  readonly selesai: boolean;
}

function ringkas(tugas: Tugas): string {
  const penanda = tugas.selesai ? "x" : " ";
  return `#${tugas.id} [${penanda}] ${tugas.judul} (${tugas.kelas})`;
}

function bagi(a: number, b: number): number {
  if (b === 0) throw new Error("pembagi tidak boleh nol");
  return a / b;
}

function adalahAngka(nilai: unknown): nilai is number {
  return typeof nilai === "number" && Number.isFinite(nilai);
}

function urutkan(daftar: readonly Tugas[]): Tugas[] {
  return [...daftar].sort((a, b) => a.id - b.id || a.judul.localeCompare(b.judul));
}

// -----------------------------------------------------------------------------
// 1. `node:test` berjalan otomatis
// -----------------------------------------------------------------------------
console.log("=== 1. Menjalankan test dengan node biasa ===");
console.log("  perintah : node 03_lanjutan/28_testing_typed.ts");
console.log("  keluaran : laporan TAP di bawah ini (pass/fail)");

test("lingkungan pengujian aktif", () => {
  assert.equal(typeof test, "function");
  assert.equal(typeof assert.equal, "function");
});

// -----------------------------------------------------------------------------
// 2. Assert dasar
// -----------------------------------------------------------------------------
// `assert.equal` memakai `===`, `assert.deepEqual` membandingkan struktur,
// sedangkan `assert.ok` memeriksa kebenaran. Gunakan `node:assert/strict` agar
// perbandingan tidak melakukan koersi tipe.
console.log("\n=== 2. Assert dasar ===");

const contoh: Tugas = { id: 2, judul: "Baca materi", kelas: "tinggi", selesai: false };

test("ringkas menghasilkan format yang diharapkan", () => {
  assert.equal(ringkas(contoh), "#2 [ ] Baca materi (tinggi)");
});

test("deepEqual untuk objek hasil", () => {
  assert.deepEqual(urutkan([contoh]), [contoh]);
  assert.ok(urutkan([contoh]).length === 1);
});

test("assert.notEqual menghindari koersi", () => {
  assert.notEqual("1", 1);
});

// -----------------------------------------------------------------------------
// 3. Table-driven test
// -----------------------------------------------------------------------------
// Satu fungsi diuji dengan banyak kasus dari sebuah array bertipe. Ini lebih
// ringkas daripada menulis puluhan `test()` hampir identik.
console.log("\n=== 3. Table-driven test ===");

interface KasusBagi {
  readonly nama: string;
  readonly a: number;
  readonly b: number;
  readonly hasil: number;
}

const kasus: readonly KasusBagi[] = [
  { nama: "bilangan bulat", a: 10, b: 2, hasil: 5 },
  { nama: "bilangan desimal", a: 9, b: 4, hasil: 2.25 },
  { nama: "pembagi negatif", a: -6, b: 3, hasil: -2 },
];

for (const k of [...kasus].sort((a, b) => a.nama.localeCompare(b.nama))) {
  test(`bagi: ${k.nama}`, () => {
    assert.equal(bagi(k.a, k.b), k.hasil);
  });
}

// -----------------------------------------------------------------------------
// 4. Menguji type guard dan error
// -----------------------------------------------------------------------------
// Type guard mengembalikan boolean + predikat tipe. Kita uji dua arah: nilai
// yang lolos dan nilai yang ditolak. Untuk error, pakai `assert.throws`.
console.log("\n=== 4. Type guard & error ===");

test("adalahAngka menerima angka hingga", () => {
  const nilai: unknown = 12;
  assert.equal(adalahAngka(nilai), true);
  if (adalahAngka(nilai)) assert.equal(nilai.toFixed(0), "12");
});

test("adalahAngka menolak string, NaN, dan null", () => {
  assert.equal(adalahAngka("12"), false);
  assert.equal(adalahAngka(Number.NaN), false);
  assert.equal(adalahAngka(null), false);
});

test("bagi melempar error untuk pembagi nol", () => {
  assert.throws(() => bagi(1, 0), { message: "pembagi tidak boleh nol" });
});

// -----------------------------------------------------------------------------
// 5. Subtest dan ringkasan
// -----------------------------------------------------------------------------
// `t.test` membuat test bertingkat di dalam satu test induk. Cocok untuk
// mengelompokkan beberapa aspek dari satu fitur.
console.log("\n=== 5. Subtest ===");

test("urutkan: beberapa sifat sekaligus", (t) => {
  const mentah: Tugas[] = [
    { id: 3, judul: "C", kelas: "rendah", selesai: true },
    { id: 1, judul: "A", kelas: "sedang", selesai: false },
    { id: 2, judul: "B", kelas: "tinggi", selesai: false },
  ];

  t.test("mengurutkan berdasarkan id", () => {
    assert.deepEqual(
      urutkan(mentah).map((x) => x.id),
      [1, 2, 3],
    );
  });

  t.test("tidak memutasi array asli", () => {
    urutkan(mentah);
    assert.deepEqual(
      mentah.map((x) => x.id),
      [3, 1, 2],
    );
  });
});

console.log("\n=== Selesai: lihat baris # pass / # fail pada laporan TAP ===");

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Tambahkan test untuk `ringkas` dengan tugas yang `selesai: true`
//               dan pastikan penandanya berubah menjadi `[x]`.
// 2. [Mudah]    Tambahkan dua kasus baru ke `kasus` (pembagian dengan 1 dan 0,5),
//               lalu jalankan lagi dan hitung jumlah test yang lolos.
// 3. [Sedang]   Tulis fungsi `valid<T>(nilai: unknown, pred: (x: unknown) => boolean)`
//               dan uji dengan tiga tipe berbeda memakai table-driven test.
// 4. [Sedang]   Buat test yang memastikan `urutkan` stabil untuk dua tugas dengan
//               `id` sama tetapi `judul` berbeda.
// 5. [Tantangan] Ubah salah satu test sengaja menjadi gagal, amati format TAP,
//               lalu perbaiki kembali dan jelaskan beda `assert.equal` dengan
//               `assert.deepEqual` untuk objek bersarang.
// =============================================================================
