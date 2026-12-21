/*
 * =============================================================================
 * MATERI 24 - KEYOF & INDEXED ACCESS TYPE
 * =============================================================================
 *
 * PRASYARAT : materi 04 (objek/interface) & 09 (generics)
 * ESTIMASI  : 35 menit
 * FILE      : 03_lanjutan/24_keyof_indexed.ts
 *
 * PETA BAGIAN:
 *   1. keyof mengambil kunci objek sebagai union
 *   2. Indexed access: T["kunci"]
 *   3. typeof untuk menangkap tipe nilai
 *   4. Generic key yang aman
 *   5. Kunci dinamis dengan Record
 *   +  Latihan
 *
 * CARA MENJALANKAN:
 *   node 03_lanjutan/24_keyof_indexed.ts
 *
 * CATATAN:
 *   Semua tipe di sini hanya untuk pengecekan. Saat dijalankan Node membuang
 *   anotasi, sehingga yang tersisa adalah console.log biasa.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. keyof
// -----------------------------------------------------------------------------
// `keyof T` menghasilkan union dari semua kunci T.
console.log("=== 1. keyof ===");
type Buku = {
  judul: string;
  halaman: number;
  tersedia: boolean;
};

type KunciBuku = keyof Buku; // "judul" | "halaman" | "tersedia"
const kunci: KunciBuku[] = ["judul", "halaman", "tersedia"];
console.log("  kunci:", kunci.join(", "));
// const salah: KunciBuku = "penulis"; // error: bukan kunci Buku

// -----------------------------------------------------------------------------
// 2. Indexed access
// -----------------------------------------------------------------------------
// T[K] mengambil tipe dari properti K. Bisa dipakai dengan union kunci.
console.log("\n=== 2. Indexed access ===");
type Judul = Buku["judul"]; // string
type Isi = Buku["judul" | "halaman"]; // string | number
const contohJudul: Judul = "Belajar TypeScript";
const contohIsi: Isi = 42;
console.log(`  judul: ${contohJudul}`);
console.log(`  isi  : ${contohIsi}`);

// -----------------------------------------------------------------------------
// 3. typeof
// -----------------------------------------------------------------------------
// `typeof nilai` menangkap tipe dari sebuah konstanta, berguna untuk objek
// konfigurasi yang tidak mau ditulis ulang tipenya.
console.log("\n=== 3. typeof ===");
const konfigurasi = {
  host: "127.0.0.1",
  port: 8080,
  aman: true,
};

type Konfigurasi = typeof konfigurasi;
type Port = Konfigurasi["port"]; // number
const port: Port = 3000;
console.log(`  host: ${konfigurasi.host}`);
console.log(`  port baru: ${port}`);

// -----------------------------------------------------------------------------
// 4. Generic key yang aman
// -----------------------------------------------------------------------------
// `K extends keyof T` mencegah pemanggilan dengan kunci yang tidak ada.
console.log("\n=== 4. Generic key ===");
function ambil<T, K extends keyof T>(objek: T, kunci: K): T[K] {
  return objek[kunci];
}

const buku: Buku = { judul: "SQL Dasar", halaman: 180, tersedia: true };
console.log("  judul    :", ambil(buku, "judul"));
console.log("  halaman  :", ambil(buku, "halaman"));
console.log("  tersedia :", ambil(buku, "tersedia"));
// ambil(buku, "penulis"); // error pada pengecekan tipe

// -----------------------------------------------------------------------------
// 5. Kunci dinamis dengan Record
// -----------------------------------------------------------------------------
console.log("\n=== 5. Kunci dinamis ===");
type NamaHari = "Senin" | "Selasa" | "Rabu";
type Jadwal = Record<NamaHari, string>;
const jadwal: Jadwal = {
  Senin: "TypeScript",
  Selasa: "Node.js",
  Rabu: "SQL",
};

(Object.keys(jadwal) as NamaHari[])
  .sort()
  .forEach((hari) => console.log(`  ${hari}: ${jadwal[hari]}`));

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tambahkan properti `penulis: string` pada Buku, then cetak
//               semua kunci memakai keyof.
// 2. [Mudah]    Buat tipe `Halaman = Buku["halaman"]` dan satu nilai contoh.
// 3. [Sedang]   Buat fungsi `setNilai<T, K extends keyof T>` yang mengubah
//               properti objek, lalu uji dengan Buku.
// 4. [Sedang]   Pakai `typeof` pada objek config Anda sendiri dan ambil tipe
//               salah satu field dengan indexed access.
// 5. [Tantangan] Gabungkan keyof + template literal (materi 25) untuk membuat
//               tipe kunci `get_${keyof Buku}` dan cetak semua kuncinya.
// =============================================================================
