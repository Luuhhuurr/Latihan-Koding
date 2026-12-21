/*
 * =============================================================================
 * MATERI 07 - TIMER DAN EVENT LOOP
 * =============================================================================
 *
 * PRASYARAT : materi 06 (console dan util)
 * ESTIMASI  : 45 menit
 * FILE      : 01_dasar/07_timer_event_loop.js
 *
 * PETA BAGIAN:
 *   1. Urutan sync -> microtask -> timer
 *   2. process.nextTick vs queueMicrotask
 *   3. setTimeout bertingkat
 *   4. setInterval dan clearInterval
 *   5. Ringkasan fase event loop
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 01_dasar/07_timer_event_loop.js
 *
 * CATATAN:
 *   Semua timer di demo ini dijalankan sampai selesai atau dibersihkan, jadi
 *   program keluar sendiri dengan exit code 0. Tidak ada input yang memblokir.
 * =============================================================================
 */

// Fungsi bantu: mengubah setTimeout menjadi Promise yang bisa di-await.
const tunda = (ms) => new Promise((resolve) => setTimeout(resolve, ms));

// -----------------------------------------------------------------------------
// 1. Urutan sync -> microtask -> timer
// -----------------------------------------------------------------------------
// Kode synchronous selesai lebih dulu. Setelah itu antrean microtask
// (queueMicrotask, Promise) dikuras, baru kemudian callback timer.
console.log("=== 1. Urutan sync -> microtask -> timer ===");
console.log("  1. baris synchronous pertama");
queueMicrotask(() => console.log("  3. microtask (queueMicrotask)"));
setTimeout(() => console.log("  4. timer (setTimeout 0)"), 0);
console.log("  2. baris synchronous terakhir");
await tunda(5);

// -----------------------------------------------------------------------------
// 2. process.nextTick vs queueMicrotask
// -----------------------------------------------------------------------------
// Antrean `process.nextTick` dikuras sebelum antrean microtask. Itulah sebabnya
// "nextTick" muncul lebih dulu walaupun `queueMicrotask` ditulis lebih awal.
console.log("\n=== 2. nextTick sebelum microtask ===");
console.log("  awal");
queueMicrotask(() => console.log("  microtask"));
process.nextTick(() => console.log("  nextTick"));
await tunda(0);
console.log("  setelah timer");

// -----------------------------------------------------------------------------
// 3. setTimeout bertingkat
// -----------------------------------------------------------------------------
// setTimeout menjalankan callback paling cepat setelah delay tertentu, bukan
// tepat pada delay itu. Menjadikannya Promise memudahkan penulisan berurutan.
console.log("\n=== 3. setTimeout bertingkat ===");
await new Promise((resolve) => {
    setTimeout(() => {
        console.log("  tingkat 1");
        setTimeout(() => {
            console.log("  tingkat 2");
            resolve();
        }, 0);
    }, 0);
});
console.log("  selesai");

// -----------------------------------------------------------------------------
// 4. setInterval dan clearInterval
// -----------------------------------------------------------------------------
// setInterval mengulang callback. Tanpa `clearInterval`, event loop tetap
// hidup dan program tidak akan berhenti. Di sini interval dihentikan setelah
// tiga kali berjalan.
console.log("\n=== 4. setInterval & clearInterval ===");
await new Promise((resolve) => {
    let hitungan = 0;
    const id = setInterval(() => {
        hitungan += 1;
        console.log(`  tick ke-${hitungan}`);
        if (hitungan === 3) {
            clearInterval(id);
            resolve();
        }
    }, 2);
});
console.log("  interval sudah dibersihkan");

// -----------------------------------------------------------------------------
// 5. Ringkasan fase event loop
// -----------------------------------------------------------------------------
// Urutan umum: synchronous -> nextTick -> microtask -> timer -> I/O -> check
// -> close. Satu callback yang lama bisa memblokir seluruh antrean.
console.log("\n=== 5. Ringkasan event loop ===");
console.log("  sync -> nextTick -> microtask -> timer -> I/O -> check -> close");
console.log("  selalu bersihkan interval/timeout yang tidak dipakai");
console.log("  hindari kerja berat di dalam callback karena memblokir antrean");
console.log("  semua timer demo sudah selesai -> program keluar dengan kode 0");

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Cetak "awal", lalu jadwalkan `setTimeout` 0 ms yang mencetak
//               "akhir". Prediksi urutannya sebelum menjalankan.
// 2. [Mudah]    Tambahkan `queueMicrotask` di antara keduanya dan jelaskan
//               kenapa posisinya di tengah.
// 3. [Sedang]   Buat fungsi `tunda(ms)` mengembalikan Promise, lalu pakai
//               `async/await` untuk mencetak "mulai", "tunda", "selesai".
// 4. [Sedang]   Jalankan `setInterval` 5 ms yang berhenti setelah 4 tick
//               memakai `clearInterval`.
// 5. [Tantangan] Buat fungsi `timeoutPromise(p, ms)` yang membatalkan Promise
//               yang terlalu lama dengan `setTimeout`, lalu pastikan timer
//               pembatal dibersihkan saat Promise selesai lebih dulu.
// =============================================================================
