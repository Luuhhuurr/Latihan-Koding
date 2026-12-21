/*
 * =============================================================================
 * MATERI 04 - OBJEK & INTERFACE
 * =============================================================================
 *
 * PRASYARAT : materi 03 (tipe primitif)
 * ESTIMASI  : 35 menit
 * FILE      : 01_dasar/04_objek_interface.ts
 *
 * PETA BAGIAN:
 *   1. Type alias untuk objek
 *   2. Interface dan extends
 *   3. Properti optional dan readonly
 *   4. Index signature
 *   5. Memilih type atau interface
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 01_dasar/04_objek_interface.ts
 *
 * CATATAN:
 *   `type` dan `interface` sama-sama erased: tidak menghasilkan kode runtime.
 *   Perbedaan utamanya: interface bisa digabung (declaration merging) dan
 *   cocok untuk kontrak objek, sedangkan type lebih fleksibel untuk union.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. Type alias untuk objek
// -----------------------------------------------------------------------------
// Type alias memberi nama pada bentuk objek. Anggota dipisah dengan `;` atau
// koma, dan setiap anggota punya nama properti serta tipe.
type Buku = {
    judul: string;
    halaman: number;
};

const favorit: Buku = { judul: "Laskar Pelangi", halaman: 528 };
console.log("=== 1. Type alias ===");
console.log("  judul   :", favorit.judul);
console.log("  halaman :", favorit.halaman);
console.log("  objek   :", JSON.stringify(favorit));

// -----------------------------------------------------------------------------
// 2. Interface dan extends
// -----------------------------------------------------------------------------
// Interface mendeskripsikan bentuk objek. Satu interface bisa mewarisi
// anggota interface lain dengan kata kunci `extends`.
interface Makhluk {
    nama: string;
}

interface Manusia extends Makhluk {
    profesi: string;
}

const dokter: Manusia = { nama: "Rani", profesi: "dokter" };
console.log("\n=== 2. Interface & extends ===");
console.log("  nama    :", dokter.nama);
console.log("  profesi :", dokter.profesi);

// -----------------------------------------------------------------------------
// 3. Properti optional dan readonly
// -----------------------------------------------------------------------------
// Tanda `?` membuat properti boleh tidak ada. `readonly` mencegah penulisan
// ulang setelah objek dibuat (dicegah oleh pengecek tipe, bukan runtime).
interface Pengaturan {
    readonly tema: string;
    bahasa?: string;
}

const pengaturan: Pengaturan = { tema: "gelap" };
console.log("\n=== 3. Optional & readonly ===");
console.log("  tema   :", pengaturan.tema);
console.log("  bahasa :", pengaturan.bahasa ?? "(tidak diisi)");
// pengaturan.tema = "terang"; // error saat dicek tsc
const kedua: Pengaturan = { tema: "terang", bahasa: "id" };
console.log("  lengkap:", JSON.stringify(kedua));

// -----------------------------------------------------------------------------
// 4. Index signature
// -----------------------------------------------------------------------------
// Index signature dipakai bila nama kuncinya tidak diketahui sebelumnya,
// tetapi tipe nilainya seragam. Di sini semua nilai harus number.
interface DaftarNilai {
    [mataKuliah: string]: number;
}

const nilai: DaftarNilai = { Matematika: 90, Fisika: 85, Kimia: 88 };
console.log("\n=== 4. Index signature ===");
console.log("  semua   :", JSON.stringify(nilai));
console.log("  Fisika  :", nilai["Fisika"]);
console.log("  kunci   :", Object.keys(nilai).sort().join(", "));

// -----------------------------------------------------------------------------
// 5. Memilih type atau interface
// -----------------------------------------------------------------------------
// Pakai interface untuk kontrak objek yang mungkin dikembangkan atau
// diimplementasikan class. Pakai type untuk union, tuple, atau kombinasi.
// Interface dengan nama sama akan digabung menjadi satu definisi.
interface Titik {
    x: number;
}

interface Titik {
    y: number;
}

const titik: Titik = { x: 3, y: 4 };
console.log("\n=== 5. type vs interface ===");
console.log("  titik digabung :", JSON.stringify(titik));
console.log("  panduan 1      : kontrak objek -> interface");
console.log("  panduan 2      : union/tuple   -> type");
console.log("  panduan 3      : keduanya erased, tidak ada kode runtime");

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat type alias `Mobil { merk: string; tahun: number }`, isi
//               satu objek, lalu cetak merk dan tahunnya.
// 2. [Mudah]    Buat interface `Pegawai` dengan field `nama` dan `divisi`,
//               lalu buat objek contoh dan cetak JSON-nya.
// 3. [Sedang]   Tambahkan `gaji?: number` pada interface Pegawai, buat dua
//               objek (satu dengan gaji, satu tanpa), lalu cetak keduanya.
// 4. [Sedang]   Buat interface `Stok { [kode: string]: number }`, isi tiga
//               barang, lalu cetak kunci yang sudah diurutkan.
// 5. [Tantangan] Gabungkan dua interface bernama sama menjadi satu objek yang
//               memiliki semua field dari keduanya, lalu jelaskan dalam
//               komentar apa yang terjadi saat pengecekan tipe dijalankan.
// =============================================================================
