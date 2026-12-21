/*
 * =============================================================================
 * MATERI 09 - GENERICS DASAR
 * =============================================================================
 *
 * PRASYARAT : materi 08 (narrowing & type guard)
 * ESTIMASI  : 35 menit
 * FILE      : 01_dasar/09_generics_dasar.ts
 *
 * PETA BAGIAN:
 *   1. Fungsi generik
 *   2. Beberapa parameter dan constraint
 *   3. Generic type alias dan interface
 *   4. Inference vs argumen tipe eksplisit
 *   5. Helper generik untuk array
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 01_dasar/09_generics_dasar.ts
 *
 * CATATAN:
 *   Generic memakai variabel tipe seperti `T` supaya satu fungsi bisa dipakai
 *   banyak tipe tanpa kehilangan informasi tipe. Semua sintaks generic
 *   sepenuhnya erased saat dijalankan dengan node.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. Fungsi generik
// -----------------------------------------------------------------------------
// Formatnya `function nama<T>(...)`. Tipe T diisi otomatis oleh TypeScript
// berdasarkan argumen yang dikirim pemanggil.
function identitas<T>(nilai: T): T {
    return nilai;
}

console.log("=== 1. Fungsi generik ===");
console.log("  angka :", identitas(7));
console.log("  teks  :", identitas("tujuh"));
console.log("  objek :", JSON.stringify(identitas({ a: 1 })));

// -----------------------------------------------------------------------------
// 2. Beberapa parameter dan constraint
// -----------------------------------------------------------------------------
// Boleh lebih dari satu variabel tipe. Constraint `extends` membatasi T
// hanya pada tipe yang memiliki anggota tertentu.
function pasangkan<A, B>(pertama: A, kedua: B): [A, B] {
    return [pertama, kedua];
}

function panjangDari<T extends { length: number }>(nilai: T): number {
    return nilai.length;
}

console.log("\n=== 2. Constraint ===");
console.log("  pasangan:", JSON.stringify(pasangkan("umur", 20)));
console.log("  panjang teks :", panjangDari("TypeScript"));
console.log("  panjang array:", panjangDari([1, 2, 3, 4]));

// -----------------------------------------------------------------------------
// 3. Generic type alias dan interface
// -----------------------------------------------------------------------------
// Variabel tipe juga bisa dipakai di `type` dan `interface`. Ini berguna
// untuk wadah data seperti kotak atau kumpulan.
type Kotak<T> = {
    isi: T;
};

interface Kumpulan<T> {
    items: T[];
    tambah(item: T): void;
}

const kotakAngka: Kotak<number> = { isi: 42 };
const daftarNama: Kumpulan<string> = {
    items: ["Ana"],
    tambah(item: string): void {
        this.items.push(item);
    }
};
daftarNama.tambah("Budi");

console.log("\n=== 3. Generic type & interface ===");
console.log("  kotak :", kotakAngka.isi);
console.log("  items :", daftarNama.items.join(", "));

// -----------------------------------------------------------------------------
// 4. Inference vs argumen tipe eksplisit
// -----------------------------------------------------------------------------
// Biasanya biarkan TypeScript menyimpulkan T. Tulis `<T>` eksplisit bila
// hasil inference tidak sesuai, misalnya saat ingin tipe yang lebih luas.
const a = identitas(5); // T disimpulkan sebagai number
const b = identitas<string>("5"); // T dipaksa string

console.log("\n=== 4. Inference vs eksplisit ===");
console.log("  a :", a, typeof a);
console.log("  b :", b, typeof b);
console.log("  note: keduanya berisi '5' tapi tipenya berbeda di pengecek tipe");

// -----------------------------------------------------------------------------
// 5. Helper generik untuk array
// -----------------------------------------------------------------------------
// Fungsi kecil yang generik bisa dipakai ulang untuk banyak jenis data.
function pertama<T>(data: T[]): T | undefined {
    return data[0];
}

function terakhir<T>(data: T[]): T | undefined {
    return data[data.length - 1];
}

console.log("\n=== 5. Helper generik ===");
console.log("  pertama angka :", pertama([10, 20, 30]));
console.log("  terakhir teks :", terakhir(["a", "b", "c"]));
console.log("  array kosong  :", pertama([]));

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat fungsi generik `kotak<T>(nilai: T): { isi: T }` lalu
//               cetak hasil untuk angka dan string.
// 2. [Mudah]    Panggil fungsi `identitas` dengan argumen boolean, lalu cetak
//               nilai dan typeof-nya.
// 3. [Sedang]   Buat fungsi `panjang<T extends { length: number }>(x: T)`
//               yang mengembalikan panjang, lalu uji dengan string dan array.
// 4. [Sedang]   Buat interface generik `Pasangan<A, B>` dengan field `first`
//               dan `second`, isi satu objek, lalu cetak keduanya.
// 5. [Tantangan] Buat fungsi generik `unik<T>(data: T[]): T[]` yang
//               mengembalikan elemen unik dengan urutan kemunculan pertama.
//               Uji dengan [3, 1, 3, 2, 1] dan cetak hasilnya.
// =============================================================================
