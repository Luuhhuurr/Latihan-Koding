/*
 * =============================================================================
 * MATERI 19 - PROMISE, async/await, Promise.all, DAN allSettled
 * =============================================================================
 *
 * PRASYARAT : materi 07 (event loop), materi 08 (error handling)
 * ESTIMASI  : 50 menit
 * FILE      : 03_lanjutan/19_promise_async.js
 *
 * PETA BAGIAN:
 *   1. Promise dan `.then()`
 *   2. `async/await`
 *   3. Berurutan vs paralel dengan `Promise.all`
 *   4. `Promise.allSettled` saat sebagian gagal
 *   5. Menangani error dengan try/catch
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 03_lanjutan/19_promise_async.js
 *
 * CATATAN:
 *   Delay memakai nilai tetap (10/20/30 ms) sehingga urutan hasil dapat
 *   diprediksi. `Promise.all` menghentikan seluruh proses saat ada yang gagal;
 *   `Promise.allSettled` menunggu semua selesai dan melaporkan statusnya.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. Promise dan `.then()`
// -----------------------------------------------------------------------------
// Promise adalah objek yang mewakili nilai yang akan tersedia di masa depan.
// Statusnya: pending -> fulfilled, atau pending -> rejected.

console.log("=== 1. Promise dasar ===");
const tunda = (ms, nilai) => new Promise((resolve) => setTimeout(() => resolve(nilai), ms));

tunda(10, "selesai")
  .then((nilai) => console.log("  then menerima :", nilai));

// -----------------------------------------------------------------------------
// 2. async/await
// -----------------------------------------------------------------------------
// Fungsi `async` selalu mengembalikan Promise. `await` menunggu Promise selesai
// dan mengambil nilainya. Karena file ini ESM, top-level await diperbolehkan.

async function ambilBerurutan() {
  const a = await tunda(20, "A");
  const b = await tunda(10, "B");
  return [a, b];
}

const berurutan = await ambilBerurutan();
console.log("\n=== 2. async/await ===");
console.log("  hasil berurutan :", berurutan.join(" -> "));

// -----------------------------------------------------------------------------
// 3. Berurutan vs paralel dengan Promise.all
// -----------------------------------------------------------------------------
// `Promise.all` menjalankan semua Promise bersamaan, tetapi hasil tetap
// mengikuti urutan array input—bukan urutan selesai.

console.log("\n=== 3. Promise.all ===");
const paralel = await Promise.all([
  tunda(30, "lambat"),
  tunda(10, "cepat"),
  tunda(20, "sedang"),
]);
console.log("  hasil sesuai urutan input :", paralel.join(", "));
console.log("  jumlah hasil              :", paralel.length);

// -----------------------------------------------------------------------------
// 4. Promise.allSettled saat sebagian gagal
// -----------------------------------------------------------------------------
// `allSettled` tidak pernah menolak. Setiap entri berisi `status` beserta
// `value` (fulfilled) atau `reason` (rejected).

console.log("\n=== 4. Promise.allSettled ===");
const gagal = new Promise((_, reject) => reject(new Error("boom")));
const semua = await Promise.allSettled([tunda(10, "ok"), gagal]);
const ringkasan = semua
  .map((item, indeks) => ({
    label: `tugas-${indeks + 1}`,
    status: item.status,
    nilai: item.status === "fulfilled" ? item.value : item.reason.message,
  }))
  .sort((a, b) => a.label.localeCompare(b.label, "id"));
ringkasan.forEach((item) => {
  console.log(`  ${item.label} : ${item.status} (${item.nilai})`);
});

// -----------------------------------------------------------------------------
// 5. Menangani error dengan try/catch
// -----------------------------------------------------------------------------
console.log("\n=== 5. try/catch ===");
try {
  await Promise.reject(new Error("gagal disengaja"));
} catch (err) {
  console.log("  error tertangkap :", err.message);
} finally {
  console.log("  finally tetap jalan : true");
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat Promise yang resolve setelah 10 ms dengan nilai "halo",
//               lalu cetak nilainya memakai `.then()`.
// 2. [Mudah]    Buat fungsi async `sapa(nama)` yang mengembalikan
//               `"Halo, " + nama`, lalu panggil dengan `await`.
// 3. [Sedang]   Jalankan tiga `tunda()` secara paralel dengan `Promise.all`
//               dan cetak hasilnya dalam urutan input.
// 4. [Sedang]   Gunakan `Promise.allSettled` pada dua Promise, satu berhasil
//               dan satu gagal, lalu cetak status keduanya.
// 5. [Tantangan] Buat fungsi `retry(fn, n)` yang mencoba ulang sebuah fungsi
//               async hingga `n` kali; hentikan lebih awal jika berhasil dan
//               lempar error terakhir jika semua gagal.
// =============================================================================
