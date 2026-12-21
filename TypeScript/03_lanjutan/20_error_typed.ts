/*
 * =============================================================================
 * MATERI 20 - ERROR BERTIPE
 * =============================================================================
 *
 * PRASYARAT : materi 08 (narrowing) & materi 11 (class bertipe)
 * ESTIMASI  : 45 menit
 * FILE      : 03_lanjutan/20_error_typed.ts
 *
 * PETA BAGIAN:
 *   1. `any` versus `unknown`
 *   2. Narrowing error dengan typeof & instanceof
 *   3. Subclass Error buatan sendiri
 *   4. Type predicate untuk error khusus
 *   5. Alur try/catch yang aman
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 03_lanjutan/20_error_typed.ts
 *
 * CATATAN:
 *   Sejak TypeScript 4.4, variabel `catch` bertipe `unknown` (bukan `any`).
 *   Itu bagus: kita dipaksa menyempitkan tipe sebelum membaca propertinya.
 *   `instanceof Error` bekerja di runtime; `err is T` hanya untuk compiler.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. `any` versus `unknown`
// -----------------------------------------------------------------------------
// `any` mematikan pemeriksaan tipe. `unknown` juga "bisa apa saja", tetapi
// tidak bisa dipakai sebelum disempitkan — lebih aman untuk data dari luar.
console.log("=== 1. any vs unknown ===");
const bebas: any = "abc";
const aman: unknown = "abc";
console.log("  any    :", bebas.toUpperCase());
console.log("  unknown:", typeof aman === "string" ? aman.toUpperCase() : "bukan string");
console.log("  unknown harus disempitkan dulu (typeof / instanceof)");

// -----------------------------------------------------------------------------
// 2. Narrowing error dengan typeof & instanceof
// -----------------------------------------------------------------------------
// Fungsi ini menerima apa pun dan mengembalikan string. Setiap cabang
// menyempitkan `err` supaya propertinya boleh dibaca.
function ringkasError(err: unknown): string {
    if (err instanceof Error) {
        return `${err.name}: ${err.message}`;
    }
    if (typeof err === "string") {
        return `teks: ${err}`;
    }
    return "error tidak dikenal";
}

console.log("\n=== 2. Narrowing ===");
console.log("  Error  :", ringkasError(new Error("jaringan putus")));
console.log("  string :", ringkasError("gagal"));
console.log("  angka  :", ringkasError(42));

// -----------------------------------------------------------------------------
// 3. Subclass Error buatan sendiri
// -----------------------------------------------------------------------------
// Gunakan `extends Error` dan field biasa. Jangan memakai parameter property;
// panggil `super(pesan)` lalu isi field satu per satu di constructor.
class ValidasiError extends Error {
    field: string;

    constructor(field: string, pesan: string) {
        super(pesan);
        this.name = "ValidasiError";
        this.field = field;
    }
}

console.log("\n=== 3. Custom Error ===");
const validasi = new ValidasiError("umur", "harus antara 0 dan 120");
console.log("  instanceof Error :", validasi instanceof Error);
console.log("  name             :", validasi.name);
console.log("  field            :", validasi.field);
console.log("  message          :", validasi.message);

// -----------------------------------------------------------------------------
// 4. Type predicate untuk error khusus
// -----------------------------------------------------------------------------
// `err is ValidasiError` memberi tahu compiler bahwa jika fungsi bernilai true,
// `err` boleh diperlakukan sebagai ValidasiError di cabang tersebut.
function adalahValidasiError(err: unknown): err is ValidasiError {
    return err instanceof ValidasiError;
}

console.log("\n=== 4. Type predicate ===");
console.log("  cocok :", adalahValidasiError(validasi));
console.log("  field :", adalahValidasiError(validasi) ? validasi.field : "-");
console.log("  Error biasa cocok:", adalahValidasiError(new Error("biasa")));

// -----------------------------------------------------------------------------
// 5. Alur try/catch yang aman
// -----------------------------------------------------------------------------
// `catch (err: unknown)` memaksa kita mengecek dulu jenis errornya. Blok
// `finally` tetap berjalan baik validasi berhasil maupun gagal.
function validasiUmur(umur: number): void {
    if (umur < 0 || umur > 120) {
        throw new ValidasiError("umur", "harus antara 0 dan 120");
    }
}

console.log("\n=== 5. Alur try/catch ===");
for (const u of [20, -1, 200]) {
    try {
        validasiUmur(u);
        console.log(`  umur ${u}: ok`);
    } catch (err: unknown) {
        if (adalahValidasiError(err)) {
            console.log(`  umur ${u}: ${err.field} -> ${err.message}`);
        } else {
            console.log(`  umur ${u}: ${ringkasError(err)}`);
        }
    } finally {
        console.log(`  umur ${u}: selesai dicek`);
    }
}

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Buat `const x: unknown = "halo";` lalu cetak `x` hanya setelah
//               mengecek `typeof x === "string"`.
// 2. [Mudah]    Buat `new Error("boom")` dan cetak `name` serta `message`-nya.
// 3. [Sedang]   Tulis `class EmailError extends Error` dengan field `email`,
//               lalu buat satu objek dan cek `instanceof Error`-nya.
// 4. [Sedang]   Buat `function aman(err: unknown): string` yang membedakan
//               `Error`, string, dan tipe lain memakai typeof/instanceof.
// 5. [Tantangan] Buat fungsi `function parseUmur(s: string): number` yang
//               melempar `ValidasiError("umur", ...)` untuk input bukan angka
//               atau di luar 0-120. Panggil dengan tiga input (satu valid,
//               dua invalid) di dalam `try/catch (err: unknown)` dan cetak
//               hasilnya secara deterministik.
// =============================================================================
