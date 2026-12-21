/*
 * =============================================================================
 * MATERI 17 - CONDITIONAL TYPES
 * =============================================================================
 *
 * PRASYARAT : materi 06 (union & literal) & materi 09 (generics dasar)
 * ESTIMASI  : 45 menit
 * FILE      : 02_struktur/17_conditional_types.ts
 *
 * PETA BAGIAN:
 *   1. Conditional type dasar
 *   2. `infer` untuk menangkap bagian tipe
 *   3. Sifat distributif pada union
 *   4. Conditional bertingkat
 *   5. Memakai hasilnya dalam fungsi generik
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 02_struktur/17_conditional_types.ts
 *
 * CATATAN:
 *   Conditional type adalah `if` di level tipe: `T extends U ? A : B`.
 *   Semua keputusan dibuat compiler dan tipe itu dihapus saat runtime, jadi
 *   tiap demo menyertakan fungsi runtime yang menghasilkan nilai yang sama.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. Conditional type dasar
// -----------------------------------------------------------------------------
// `T extends number ? "angka" : "bukan-angka"` dibaca: kalau T bisa ditugaskan
// ke number, hasilnya "angka", kalau tidak, "bukan-angka".
type Kategori<T> = T extends number ? "angka" : "bukan-angka";

type KategoriAngka = Kategori<number>; // "angka"
type KategoriTeks = Kategori<string>;  // "bukan-angka"

console.log("=== 1. Conditional dasar ===");
console.log("  Kategori<number> = 'angka'");
console.log("  Kategori<string> = 'bukan-angka'");

function kategoriRuntime(nilai: unknown): "angka" | "bukan-angka" {
    return typeof nilai === "number" ? "angka" : "bukan-angka";
}

console.log("  runtime          :", kategoriRuntime(10), "/", kategoriRuntime("10"));

// -----------------------------------------------------------------------------
// 2. `infer` untuk menangkap bagian tipe
// -----------------------------------------------------------------------------
// `infer U` meminta compiler "menekan" tipe di tengah pola. Di bawah kita
// mengambil tipe elemen array dan tipe kembalian fungsi.
type Elemen<T> = T extends (infer U)[] ? U : T;
type Kembalian<T> = T extends (...args: any[]) => infer R ? R : never;

type IsiAngka = Elemen<number[]>;          // number
type HasilTeks = Kembalian<() => string>;  // string

console.log("\n=== 2. infer ===");
console.log("  Elemen<number[]>       = number");
console.log("  Kembalian<() => string> = string");

function elemenPertama<T>(daftar: T[]): T {
    return daftar[0] as T;
}

function jalankanFungsi(fn: () => unknown): unknown {
    return fn();
}

console.log("  elemen pertama         :", elemenPertama([10, 20]));
console.log("  hasil fungsi           :", jalankanFungsi(() => "teks"));

// -----------------------------------------------------------------------------
// 3. Sifat distributif pada union
// -----------------------------------------------------------------------------
// Kalau T adalah union, conditional dijalankan untuk setiap anggota. Bungkus
// T dengan tuple `[T]` untuk MENCEGAH distribusi.
type Label<T> = T extends string ? "teks" : "lain";
type Campuran = Label<"a" | 1>;                    // "teks" | "lain"
type SatuKeputusan = ["a" | 1] extends [string] ? "teks" : "lain"; // "lain"

console.log("\n=== 3. Distributif ===");
console.log("  Label<'a' | 1>    = 'teks' | 'lain'");
console.log("  [T] extends [U]   = 'lain' (tidak didistribusikan)");
const campuran: Array<string | number> = ["a", 1];
console.log("  runtime           :", campuran
    .map((x) => (typeof x === "string" ? "teks" : "lain"))
    .join(", "));

// -----------------------------------------------------------------------------
// 4. Conditional bertingkat
// -----------------------------------------------------------------------------
// Cabang bisa berantai. Perhatikan `never`: conditional dengan `never` juga
// menghasilkan `never`, sedangkan `any` menghasilkan gabungan kedua cabang.
type KelasNilai<T> =
    T extends string ? "teks"
    : T extends number ? "angka"
    : T extends boolean ? "logika"
    : "lainnya";

function kelasRuntime(nilai: unknown): "teks" | "angka" | "logika" | "lainnya" {
    if (typeof nilai === "string") {
        return "teks";
    }
    if (typeof nilai === "number") {
        return "angka";
    }
    if (typeof nilai === "boolean") {
        return "logika";
    }
    return "lainnya";
}

console.log("\n=== 4. Bersarang ===");
console.log("  KelasNilai<string>  = 'teks'");
console.log("  KelasNilai<number>  = 'angka'");
console.log("  KelasNilai<boolean> = 'logika'");
const contoh: unknown[] = [true, 5, "x", null];
console.log("  runtime             :", contoh.map(kelasRuntime).join(", "));

// -----------------------------------------------------------------------------
// 5. Memakai hasilnya dalam fungsi generik
// -----------------------------------------------------------------------------
// Karena `KelasNilai<T>` belum bisa diputuskan di dalam fungsi generik, kita
// perlu assertion saat mengembalikan nilai runtime yang sudah sesuai.
function deskripsi<T>(nilai: T): KelasNilai<T> {
    return kelasRuntime(nilai) as KelasNilai<T>;
}

console.log("\n=== 5. Fungsi generik ===");
console.log("  deskripsi(7)   :", deskripsi(7));
console.log("  deskripsi('x') :", deskripsi("x"));
console.log("  deskripsi(true):", deskripsi(true));

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Tulis `type ApakahTeks<T> = T extends string ? true : false`
//               dan sebutkan hasil untuk `string` serta `number` di komentar.
// 2. [Mudah]    Buat fungsi runtime `apakahTeks(nilai: unknown): boolean` yang
//               sepadan dengan tipe di atas, lalu cetak dua contoh.
// 3. [Sedang]   Pakai `infer` untuk membuat `type Pertama<T> = T extends [infer A, ...unknown[]] ? A : never`,
//               lalu tunjukkan padanan runtime-nya dengan tuple `["a", 1, 2]`.
// 4. [Sedang]   Buat `type Warna<T> = T extends "merah" | "biru" ? "utama" : "lain"`,
//               terapkan pada union `"merah" | "hijau"`, lalu jelaskan hasil
//               distributifnya di komentar.
// 5. [Tantangan] Gabungkan conditional bertingkat dan `infer` untuk membuat
//               `type NamaFungsi<T> = T extends (...a: any[]) => infer R ? (R extends string ? "teks" : "lain") : "bukan-fungsi"`,
//               lalu buat fungsi runtime sepadan dan cetak tiga contoh.
// =============================================================================
