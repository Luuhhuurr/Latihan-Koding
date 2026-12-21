/*
 * =============================================================================
 * MATERI 10 - UTILITY TYPES DASAR
 * =============================================================================
 *
 * PRASYARAT : materi 09 (generics dasar)
 * ESTIMASI  : 35 menit
 * FILE      : 01_dasar/10_utility_dasar.ts
 *
 * PETA BAGIAN:
 *   1. Partial
 *   2. Required dan Readonly
 *   3. Pick dan Omit
 *   4. Record
 *   5. Menggabungkan utility
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 01_dasar/10_utility_dasar.ts
 *
 * CATATAN:
 *   Utility type adalah tipe bawaan TypeScript yang dibentuk dari tipe lain.
 *   Semuanya hanya berupa transformasi saat pengecekan tipe; tidak ada
 *   fungsi runtime yang dipanggil, jadi aman untuk type stripping.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. Partial
// -----------------------------------------------------------------------------
// `Partial<T>` membuat semua properti T menjadi optional. Cocok untuk data
// pembaruan yang hanya mengirim beberapa field.
type Pengguna = {
    id: number;
    nama: string;
    email: string;
};

const pembaruan: Partial<Pengguna> = { nama: "Budi" };
console.log("=== 1. Partial ===");
console.log("  pembaruan:", JSON.stringify(pembaruan));

// -----------------------------------------------------------------------------
// 2. Required dan Readonly
// -----------------------------------------------------------------------------
// `Required<T>` menghapus sifat optional, sementara `Readonly<T>` membuat
// semua properti tidak bisa ditulis ulang setelah dibuat.
type Syarat = {
    nama?: string;
    aktif?: boolean;
};

const lengkap: Required<Syarat> = { nama: "Sari", aktif: true };
const beku: Readonly<Pengguna> = { id: 1, nama: "Ani", email: "ani@example.com" };

console.log("\n=== 2. Required & Readonly ===");
console.log("  lengkap :", JSON.stringify(lengkap));
console.log("  beku    :", JSON.stringify(beku));
// beku.nama = " lain"; // error saat dicek tsc

// -----------------------------------------------------------------------------
// 3. Pick dan Omit
// -----------------------------------------------------------------------------
// `Pick<T, K>` mengambil hanya kunci yang disebut, sedangkan `Omit<T, K>`
// membuang kunci yang disebut. Keduanya memakai union literal untuk kunci.
type PenggunaRingkas = Pick<Pengguna, "id" | "nama">;
type PenggunaTanpaId = Omit<Pengguna, "id">;

const ringkas: PenggunaRingkas = { id: 2, nama: "Rani" };
const tanpaId: PenggunaTanpaId = { nama: "Rani", email: "rani@example.com" };

console.log("\n=== 3. Pick & Omit ===");
console.log("  ringkas :", JSON.stringify(ringkas));
console.log("  tanpaId :", JSON.stringify(tanpaId));

// -----------------------------------------------------------------------------
// 4. Record
// -----------------------------------------------------------------------------
// `Record<K, V>` membuat objek dengan kunci bertipe K dan nilai bertipe V.
// Berguna untuk peta, misalnya kunci string dan nilai number.
type Skor = Record<string, number>;
const skor: Skor = { Ana: 90, Budi: 85, Cici: 92 };

console.log("\n=== 4. Record ===");
console.log("  skor  :", JSON.stringify(skor));
console.log("  kunci :", Object.keys(skor).sort().join(", "));
console.log("  Ana   :", skor["Ana"]);

// -----------------------------------------------------------------------------
// 5. Menggabungkan utility
// -----------------------------------------------------------------------------
// Utility bisa bersarang. Di sini nama dan email diambil, dibuat optional, lalu
// dikunci agar tidak bisa diubah.
type NamaSaja = Partial<Readonly<Pick<Pengguna, "nama" | "email">>>;
const namaSaja: NamaSaja = { nama: "Dewi" };

console.log("\n=== 5. Kombinasi ===");
console.log("  namaSaja:", JSON.stringify(namaSaja));
console.log("  panduan : Partial -> optional");
console.log("  panduan : Required -> wajib");
console.log("  panduan : Readonly -> tidak bisa diubah");
console.log("  panduan : Pick/Omit -> pilih kunci");
console.log("  panduan : Record -> peta kunci-nilai");

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat type `Produk { id: number; nama: string }`, lalu buat
//               objek `Partial<Produk>` hanya berisi `nama`.
// 2. [Mudah]    Buat type dengan field optional, lalu ubah menjadi
//               `Required<T>` dan isi semua fieldnya.
// 3. [Sedang]   Pakai `Pick` untuk mengambil dua field dari type buatanmu,
//               lalu pakai `Omit` untuk membuang field yang sama.
// 4. [Sedang]   Buat `Record<string, number>` berisi tiga pasangan kunci-nilai,
//               lalu cetak kunci dalam urutan terurut.
// 5. [Tantangan] Gabungkan `Readonly`, `Pick`, dan `Partial` menjadi satu type
//               baru dari objek pegawai, lalu buat dua objek contoh (lengkap
//               dan sebagian) dan cetak keduanya.
// =============================================================================
