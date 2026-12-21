/*
 * =============================================================================
 * MATERI 08 - ERROR HANDLING
 * =============================================================================
 *
 * PRASYARAT : materi 07 (timer dan event loop)
 * ESTIMASI  : 40 menit
 * FILE      : 01_dasar/08_error_handling.js
 *
 * PETA BAGIAN:
 *   1. try / catch / finally
 *   2. Properti objek Error
 *   3. Error buatan sendiri
 *   4. Jenis Error bawaan
 *   5. Error async, uncaught error, dan exit code
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 01_dasar/08_error_handling.js
 *
 * CATATAN:
 *   Semua error di demo ini sengaja ditangkap, termasuk yang berasal dari Promise.
 *   Program berakhir dengan exit code 0. Baris pertama `stack` yang dicetak
 *   sudah dipangkas supaya tidak memuat path mesin.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. try / catch / finally
// -----------------------------------------------------------------------------
// `try` berisi kode yang mungkin gagal. `catch` menangani error. `finally`
// selalu dijalankan, cocok untuk membersihkan sumber daya.
console.log("=== 1. try / catch / finally ===");
try {
    const angka = Number("bukan angka");
    if (Number.isNaN(angka)) {
        throw new Error("input bukan angka");
    }
    console.log("  hasil:", angka);
} catch (err) {
    console.log("  tertangkap:", err.message);
} finally {
    console.log("  finally selalu jalan");
}

// -----------------------------------------------------------------------------
// 2. Properti objek Error
// -----------------------------------------------------------------------------
// Setiap Error punya `name`, `message`, dan `stack`. `stack` berguna untuk
// melacak asal error; di sini hanya baris pertama yang ditampilkan.
console.log("\n=== 2. Properti Error ===");
const err = new TypeError("tipe tidak sesuai");
console.log("  name               :", err.name);
console.log("  message            :", err.message);
console.log("  instanceof Error   :", err instanceof Error);
console.log("  instanceof TypeError:", err instanceof TypeError);
console.log("  baris pertama stack:", err.stack.split("\n")[0]);

// -----------------------------------------------------------------------------
// 3. Error buatan sendiri
// -----------------------------------------------------------------------------
// Mewarisi `Error` dan mengganti `name` membuat error lebih spesifik. Pola ini
// memudahkan pemanggil membedakan jenis kegagalan lewat `instanceof`.
class ValidasiError extends Error {
    constructor(pesan) {
        super(pesan);
        this.name = "ValidasiError";
    }
}
console.log("\n=== 3. Error buatan sendiri ===");
try {
    throw new ValidasiError("umur harus positif");
} catch (e) {
    console.log("  name      :", e.name);
    console.log("  message   :", e.message);
    console.log("  instance  :", e instanceof ValidasiError);
}

// -----------------------------------------------------------------------------
// 4. Jenis Error bawaan
// -----------------------------------------------------------------------------
// Error, TypeError, RangeError, dan SyntaxError adalah subclass bawaan.
// Semuanya `instanceof Error`, tetapi namanya berbeda-beda.
console.log("\n=== 4. Jenis Error bawaan ===");
const daftar = [
    new Error("e"),
    new TypeError("t"),
    new RangeError("r"),
    new SyntaxError("s"),
];
for (const e of daftar) {
    console.log(`  ${e.name.padEnd(12)} instanceof Error:`, e instanceof Error);
}

// -----------------------------------------------------------------------------
// 5. Error async, uncaught error, dan exit code
// -----------------------------------------------------------------------------
// Promise yang reject harus ditangani dengan `try/catch` pada `await`, atau
// dengan `.catch()`. Error yang sama sekali tidak ditangani membuat proses
// berhenti dengan kode bukan nol.
console.log("\n=== 5. Error async & exit code ===");
try {
    await Promise.reject(new Error("gagal di async"));
} catch (e) {
    console.log("  async tertangkap:", e.message);
}
process.exitCode = 0;
console.log("  exitCode akhir  :", process.exitCode);
console.log("  listener uncaughtException:", process.listenerCount("uncaughtException"));
console.log("  error tanpa penangan -> proses berhenti dengan kode bukan 0");

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Bungkus `JSON.parse("{")` dengan try/catch dan cetak
//               `err.name` serta `err.message`.
// 2. [Mudah]    Cetak baris pertama dari `new Error("contoh").stack`.
// 3. [Sedang]   Buat kelas `GagalInput extends Error` yang mengisi `name` dan
//               punya properti `kode`, lalu lemparkan dan tangkap.
// 4. [Sedang]   Buat empat error bawaan, urutkan `name`-nya, lalu cetak
//               satu per satu.
// 5. [Tantangan] Buat fungsi `aman(fn)` yang menjalankan fungsi async,
//               mengembalikan `{ ok: true, nilai }` saat berhasil dan
//               `{ ok: false, pesan }` saat gagal tanpa melempar error.
// =============================================================================
