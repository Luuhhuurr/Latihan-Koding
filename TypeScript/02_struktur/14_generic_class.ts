/*
 * =============================================================================
 * MATERI 14 - GENERIC CLASS
 * =============================================================================
 *
 * PRASYARAT : materi 09 (generics dasar) & materi 11 (class bertipe)
 * ESTIMASI  : 40 menit
 * FILE      : 02_struktur/14_generic_class.ts
 *
 * PETA BAGIAN:
 *   1. Kenapa class perlu generic
 *   2. Class generic sederhana
 *   3. Constraint pada type parameter
 *   4. Default type parameter
 *   5. Generic method di dalam class
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 02_struktur/14_generic_class.ts
 *
 * CATATAN:
 *   Type parameter (misal `T`) hanya ada di compiler; saat dijalankan Node
 *   membuangnya lewat type stripping. Karena itu demo memakai field biasa,
 *   BUKAN parameter property (`constructor(public nilai: T)`) yang tidak
 *   erasable. Satu class generic bisa dipakai untuk banyak tipe berbeda.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. Kenapa class perlu generic
// -----------------------------------------------------------------------------
// Bayangkan sebuah "kotak" yang bisa menyimpan apa saja. Tanpa generic kita
// harus memilih `any` (informasi tipe hilang) atau membuat banyak class kembar.
console.log("=== 1. Kenapa generic ===");
console.log("  tanpa generic : KotakString, KotakAngka, ... (duplikat kode)");
console.log("  dengan generic: satu class Kotak<T> untuk semua tipe");

// -----------------------------------------------------------------------------
// 2. Class generic sederhana
// -----------------------------------------------------------------------------
// Tulis `<T>` setelah nama class, lalu pakai `T` seperti tipe biasa. Field
// dideklarasikan dan diisi di dalam constructor (bukan parameter property).
class Kotak<T> {
    nilai: T;

    constructor(nilai: T) {
        this.nilai = nilai;
    }

    baca(): T {
        return this.nilai;
    }

    ganti(nilaiBaru: T): void {
        this.nilai = nilaiBaru;
    }
}

console.log("\n=== 2. Class generic ===");
const kotakTeks = new Kotak<string>("Halo");
const kotakAngka = new Kotak<number>(42);
console.log("  kotakTeks  :", kotakTeks.baca(), `(${typeof kotakTeks.baca()})`);
console.log("  kotakAngka :", kotakAngka.baca(), `(${typeof kotakAngka.baca()})`);
kotakAngka.ganti(7);
console.log("  setelah ganti:", kotakAngka.baca());

// -----------------------------------------------------------------------------
// 3. Constraint pada type parameter
// -----------------------------------------------------------------------------
// `T extends ...` membatasi tipe yang boleh masuk. Di sini setiap item wajib
// punya field `id: number`, sehingga method `cari` aman memakai `.id`.
type BerId = {
    id: number;
};

class Registri<T extends BerId> {
    daftar: T[];

    constructor(daftar: T[]) {
        this.daftar = daftar;
    }

    cari(id: number): T | undefined {
        return this.daftar.find((item) => item.id === id);
    }
}

console.log("\n=== 3. Constraint ===");
const registri = new Registri([
    { id: 1, nama: "Budi" },
    { id: 2, nama: "Sari" },
]);
console.log("  cari id 2 :", registri.cari(2)?.nama ?? "tidak ada");
console.log("  cari id 9 :", registri.cari(9)?.nama ?? "tidak ada");

// -----------------------------------------------------------------------------
// 4. Default type parameter
// -----------------------------------------------------------------------------
// `T = string` dipakai kalau pemanggil tidak menyebut tipe secara eksplisit.
// Ini berbeda dengan inference: inference tetap membaca nilai constructor.
class Daftar<T = string> {
    isi: T[];

    constructor(isi: T[] = []) {
        this.isi = isi;
    }

    tambah(item: T): void {
        this.isi.push(item);
    }

    semua(): T[] {
        return [...this.isi];
    }
}

console.log("\n=== 4. Default type parameter ===");
const daftarDefault = new Daftar();        // T = string (default)
const daftarAngka = new Daftar<number>();  // T = number (eksplisit)
daftarDefault.tambah("apel");
daftarAngka.tambah(3);
console.log("  default   :", daftarDefault.semua().join(", "));
console.log("  eksplisit :", daftarAngka.semua().join(", "));

// -----------------------------------------------------------------------------
// 5. Generic method di dalam class
// -----------------------------------------------------------------------------
// Type parameter juga boleh melekat hanya pada method, bukan pada class.
// Method di bawah membungkus nilai dengan tipe apa pun yang dikirim pemanggil.
class Pembungkus {
    bungkus<U>(nilai: U): { nilai: U } {
        return { nilai: nilai };
    }
}

console.log("\n=== 5. Generic method ===");
const pembungkus = new Pembungkus();
console.log("  teks :", JSON.stringify(pembungkus.bungkus("abc")));
console.log("  angka:", JSON.stringify(pembungkus.bungkus(123)));
console.log("  objek:", JSON.stringify(pembungkus.bungkus({ aktif: true })));

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Buat class generic `Pasangan<A, B>` dengan field `pertama: A`
//               dan `kedua: B`, isi lewat constructor, lalu cetak keduanya.
// 2. [Mudah]    Turunkan class `Kotak<T>` di atas menjadi `KotakTersegel<T>`
//               dengan method `bacaRahasia()` yang mengembalikan nilai kotak.
// 3. [Sedang]   Buat `class Tabel<T extends { id: number }>` dengan method
//               `hapus(id: number): boolean`, lalu uji dengan dua objek contoh.
// 4. [Sedang]   Tambahkan default type parameter pada `class Antrian<T = number>`
//               dan tunjukkan beda pemakaian `new Antrian()` vs `new Antrian<string>()`.
// 5. [Tantangan] Gabungkan constraint dan generic method: buat class
//               `class Koleksi<T extends { id: number }>` dengan method
//               `grup<U extends string>(kunci: U): Array<{ kunci: U; item: T }>`
//               yang mengelompokkan semua item di bawah satu kunci.
// =============================================================================
