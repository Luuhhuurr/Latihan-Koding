/*
 * =============================================================================
 * MATERI 05 - ARRAY & TUPLE
 * =============================================================================
 *
 * PRASYARAT : materi 04 (objek & interface)
 * ESTIMASI  : 35 menit
 * FILE      : 01_dasar/05_array_tuple.ts
 *
 * PETA BAGIAN:
 *   1. Array bertipe
 *   2. Array readonly
 *   3. Tuple
 *   4. Tuple optional dan rest
 *   5. Spread dan manipulasi tanpa mutasi
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 01_dasar/05_array_tuple.ts
 *
 * CATATAN:
 *   `T[]` dan `Array<T>` sama persis. `readonly T[]` melarang push/pop lewat
 *   pengecek tipe. Tuple punya panjang dan tipe per posisi yang tetap,
 *   sehingga cocok untuk pasangan data seperti [x, y].
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. Array bertipe
// -----------------------------------------------------------------------------
// Cara penulisan `number[]` atau `Array<number>` keduanya valid. Semua elemen
// harus mengikuti tipe yang sama, termasuk saat memakai metode array.
const nilai: number[] = [80, 90, 75];
const nama: Array<string> = ["Ana", "Budi"];

console.log("=== 1. Array bertipe ===");
console.log("  nilai :", nilai.join(", "));
console.log("  nama  :", nama.join(", "));
console.log("  jumlah:", nilai.length);
nilai.push(95);
console.log("  setelah push:", nilai.join(", "));

// -----------------------------------------------------------------------------
// 2. Array readonly
// -----------------------------------------------------------------------------
// `readonly` mencegah perubahan struktur array. Gunakan untuk data konstan
// seperti daftar pilihan yang tidak boleh ditambah atau dihapus.
const pilihan: readonly string[] = ["merah", "hijau", "biru"];
console.log("\n=== 2. Array readonly ===");
console.log("  pilihan:", pilihan.join(" | "));
console.log("  pertama:", pilihan[0]);
// pilihan.push("kuning"); // error saat dicek tsc

// -----------------------------------------------------------------------------
// 3. Tuple
// -----------------------------------------------------------------------------
// Tuple adalah array dengan jumlah elemen dan tipe tetap per posisi.
// Destructuring membuatnya nyaman dibaca.
const titik: [number, number] = [3, 4];
const [x, y] = titik;

console.log("\n=== 3. Tuple ===");
console.log("  titik :", JSON.stringify(titik));
console.log("  x     :", x);
console.log("  y     :", y);
console.log("  jarak :", Math.sqrt(x * x + y * y));

// -----------------------------------------------------------------------------
// 4. Tuple optional dan rest
// -----------------------------------------------------------------------------
// Elemen ke-2 boleh tidak ada memakai `?`. Rest `...T[]` menandakan sisa elemen
// berjenis sama, sehingga tuple bisa memiliki akhiran yang fleksibel.
const baris: [string, number?] = ["A"];
const barisLengkap: [string, number?] = ["B", 2];
const deret: [string, ...number[]] = ["total", 10, 20, 30];

console.log("\n=== 4. Tuple lanjutan ===");
console.log("  baris      :", JSON.stringify(baris));
console.log("  lengkap    :", JSON.stringify(barisLengkap));
console.log("  deret      :", JSON.stringify(deret));
console.log("  sisa angka :", deret.slice(1).join("+"));

// -----------------------------------------------------------------------------
// 5. Spread dan manipulasi tanpa mutasi
// -----------------------------------------------------------------------------
// Spread `...` membuat salinan dangkal. `sort()` mengubah array asal, jadi
// salin dulu dengan `[...arr]` bila data awal ingin dipertahankan.
const semuaNama = [...nama, "Cici"];
const nilaiMentah = [80, 90, 75, 95];
const nilaiUrut = [...nilaiMentah].sort((a, b) => a - b);

console.log("\n=== 5. Spread & manipulasi ===");
console.log("  semua nama   :", semuaNama.join(", "));
console.log("  mentah       :", nilaiMentah.join(", "));
console.log("  urut         :", nilaiUrut.join(", "));
console.log("  mentah utuh  :", nilaiMentah.join(", "));
console.log("  filter >= 90 :", nilaiMentah.filter((n) => n >= 90).join(", "));

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat array `number[]` berisi lima nilai, lalu cetak jumlah
//               elemennya dan nilai terakhirnya.
// 2. [Mudah]    Buat tuple `[string, number]` berisi nama dan umur, lalu
//               destructuring keduanya dan cetak hasilnya.
// 3. [Sedang]   Buat array readonly berisi tiga warna, cetak semua warna,
//               lalu jelaskan dalam komentar kenapa `push` ditolak tsc.
// 4. [Sedang]   Buat tuple rest `[string, ...number[]]`, isi dengan tiga
//               angka, lalu hitung total angka tersebut.
// 5. [Tantangan] Buat fungsi `urutanUnik(data: number[]): number[]` yang
//               mengembalikan angka unik terurut tanpa mengubah array asal.
//               Uji dengan [3, 1, 2, 3] dan cetak hasil serta data awal.
// =============================================================================
