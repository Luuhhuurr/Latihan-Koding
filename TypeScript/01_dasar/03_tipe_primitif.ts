/*
 * =============================================================================
 * MATERI 03 - TIPE PRIMITIF
 * =============================================================================
 *
 * PRASYARAT : materi 02 (tooling Node & TypeScript)
 * ESTIMASI  : 30 menit
 * FILE      : 01_dasar/03_tipe_primitif.ts
 *
 * PETA BAGIAN:
 *   1. string, number, boolean
 *   2. null dan undefined
 *   3. Inference vs anotasi
 *   4. Konversi tipe yang aman
 *   5. Kapan menulis anotasi
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 01_dasar/03_tipe_primitif.ts
 *
 * CATATAN:
 *   Tipe primitif adalah tipe paling dasar dan tidak bisa dipecah lagi.
 *   `typeof null` menghasilkan "object" di JavaScript — ini keanehan warisan,
 *   bukan berarti null adalah objek. Cek null memakai `=== null`.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. string, number, boolean
// -----------------------------------------------------------------------------
// Tiga tipe yang paling sering dipakai: teks, angka, dan nilai benar/salah.
// Sintaks anotasinya adalah `namaVariabel: tipe = nilai`.
console.log("=== 1. Tiga tipe utama ===");
const nama: string = "Sari";
const umur: number = 20;
const lulus: boolean = true;

console.log(`  nama  : ${nama}  (${typeof nama})`);
console.log(`  umur  : ${umur}  (${typeof umur})`);
console.log(`  lulus : ${lulus} (${typeof lulus})`);

// -----------------------------------------------------------------------------
// 2. null dan undefined
// -----------------------------------------------------------------------------
// `null` berarti "sengaja kosong", `undefined` berarti "belum ada nilainya".
// Keduanya bisa digabung dengan tipe lain memakai union `|`.
console.log("\n=== 2. null & undefined ===");
const kosong: null = null;
const belum: undefined = undefined;
let kota: string | null = null;

console.log("  kosong    :", kosong, "| typeof:", typeof kosong);
console.log("  belum     :", belum, "| typeof:", typeof belum);
console.log("  kota awal :", kota);
kota = "Bandung";
console.log("  kota kini :", kota);
console.log("  aneh tapi benar: typeof null ===", typeof null);

// -----------------------------------------------------------------------------
// 3. Inference vs anotasi
// -----------------------------------------------------------------------------
// Bila nilai awal sudah jelas, TypeScript menyimpulkan tipenya sendiri
// (inference). Anotasi tetap berguna saat variabel belum berisi nilai.
console.log("\n=== 3. Inference ===");
const warna = "biru"; // inferred string
const total = 7; // inferred number
const siap = false; // inferred boolean

console.log(`  warna : ${warna} (${typeof warna})`);
console.log(`  total : ${total} (${typeof total})`);
console.log(`  siap  : ${siap} (${typeof siap})`);

let skor: number; // belum ada nilai, jadi perlu anotasi
skor = 90;
console.log("  skor  :", skor);

// -----------------------------------------------------------------------------
// 4. Konversi tipe yang aman
// -----------------------------------------------------------------------------
// Konversi eksplisit memakai fungsi Number(), String(), dan Boolean().
// Hindari `==` karena melakukan konversi otomatis; pakai `===`.
console.log("\n=== 4. Konversi ===");
const teksAngka = "25";
console.log('  Number("25")  =', Number(teksAngka));
console.log('  Number("abc") =', Number("abc"));
console.log('  String(25)    =', String(25));
console.log('  Boolean(0)    =', Boolean(0));
console.log('  Boolean("0")  =', Boolean("0"));
console.log("  25 + 3        =", Number(teksAngka) + 3);
console.log('  "25" == 25    ?', "25" == 25);
console.log('  "25" === 25   ?', "25" === 25);

// -----------------------------------------------------------------------------
// 5. Kapan menulis anotasi
// -----------------------------------------------------------------------------
// Pakai inference untuk variabel lokal yang langsung diisi. Pakai anotasi
// untuk kontrak fungsi, data dari luar, dan variabel yang diisi belakangan.
console.log("\n=== 5. Pedoman singkat ===");
const pedoman = [
    "langsung diisi nilai jelas -> biarkan inference",
    "nilai dari input/API       -> beri anotasi",
    "parameter & return fungsi -> selalu beri anotasi",
    "bandingkan nilai           -> pakai ===, bukan =="
];
pedoman.forEach((baris, indeks) => console.log(`  ${indeks + 1}. ${baris}`));

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat variabel bertipe string, number, dan boolean, lalu cetak
//               nilai beserta typeof masing-masing.
// 2. [Mudah]    Buat variabel `status: string | null`, isi dengan null, lalu
//               ganti dengan "aktif" dan cetak keduanya.
// 3. [Sedang]   Cetak hasil Number("12.5"), String(true), dan Boolean("").
// 4. [Sedang]   Jelaskan dalam komentar beda `==` dan `===`, lalu tunjukkan
//               dua perbandingan yang hasilnya berbeda.
// 5. [Tantangan] Buat fungsi `konversiSatuan(nilai: string): number` yang
//               mengubah teks angka jadi number dan mengembalikan 0 bila teks
//               bukan angka. Cetak hasil untuk "40" dan "xyz".
// =============================================================================
