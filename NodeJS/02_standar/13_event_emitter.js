/*
 * =============================================================================
 * MATERI 13 - EVENT EMITTER
 * =============================================================================
 *
 * PRASYARAT : materi 12 (fs lanjutan)
 * ESTIMASI  : 40 menit
 * FILE      : 02_standar/13_event_emitter.js
 *
 * PETA BAGIAN:
 *   1. on dan emit
 *   2. Beberapa listener dan argumen
 *   3. once
 *   4. off / removeListener
 *   5. Event error dan eventNames
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 02_standar/13_event_emitter.js
 *
 * CATATAN:
 *   Pola EventEmitter dipakai oleh banyak modul Node (stream, fs, process).
 *   Event `error` perlu listener; bila tidak ada, emit akan melempar error.
 * =============================================================================
 */

import { EventEmitter } from "node:events";

const em = new EventEmitter();

// -----------------------------------------------------------------------------
// 1. on dan emit
// -----------------------------------------------------------------------------
// `on(nama, callback)` mendaftarkan listener. `emit(nama, ...argumen)` memanggil
// semua listener untuk nama itu secara berurutan.
console.log("=== 1. on & emit ===");
em.on("sapa", (nama) => {
    console.log("  mendengar 'sapa':", nama);
});
console.log("  emit pertama");
em.emit("sapa", "Andi");
console.log("  emit kedua");
em.emit("sapa", "Budi");

// -----------------------------------------------------------------------------
// 2. Beberapa listener dan argumen
// -----------------------------------------------------------------------------
// Satu event boleh punya banyak listener. `emit` mengembalikan `true` bila
// event tersebut punya minimal satu listener pada saat dipanggil.
console.log("\n=== 2. Beberapa listener & argumen ===");
em.on("hitung", (a, b) => console.log("  listener 1:", a + b));
em.on("hitung", (a, b) => console.log("  listener 2:", a * b));
console.log("  hasil emit:", em.emit("hitung", 3, 4));

// -----------------------------------------------------------------------------
// 3. once
// -----------------------------------------------------------------------------
// `once` hanya dipanggil untuk emit pertama kali, lalu listener otomatis
// dihapus. Cocok untuk inisialisasi sekali jalan.
console.log("\n=== 3. once ===");
let dipanggil = 0;
em.once("sekali", () => {
    dipanggil += 1;
    console.log(`  once terpanggil ke-${dipanggil}`);
});
em.emit("sekali");
em.emit("sekali");
console.log("  total pemanggilan:", dipanggil);

// -----------------------------------------------------------------------------
// 4. off / removeListener
// -----------------------------------------------------------------------------
// `off` (alias `removeListener`) menghapus listener tertentu. `listenerCount`
// memberi jumlah listener yang masih terdaftar untuk sebuah event.
console.log("\n=== 4. off / removeListener ===");
const listenerTetap = () => console.log("  listener tetap jalan");
em.on("hapus", listenerTetap);
console.log("  sebelum off:", em.listenerCount("hapus"));
em.off("hapus", listenerTetap);
console.log("  sesudah off :", em.listenerCount("hapus"));
console.log("  emit sesudah off:", em.emit("hapus"));

// -----------------------------------------------------------------------------
// 5. Event error dan eventNames
// -----------------------------------------------------------------------------
// Event `error` adalah konvensi khusus: tanpa listener, `emit("error", err)`
// melempar error. `eventNames()` mengembalikan nama event yang masih punya
// listener; kita urutkan agar stabil.
console.log("\n=== 5. Event error & eventNames ===");
em.on("error", (err) => console.log("  error tertangkap:", err.message));
em.emit("error", new Error("contoh galat"));
console.log("  eventNames:", em.eventNames().sort().join(", "));
try {
    const kosong = new EventEmitter();
    kosong.emit("error", new Error("tanpa listener"));
} catch (err) {
    console.log("  tanpa listener -> melempar:", err.name);
}
em.removeAllListeners();
console.log("  setelah removeAllListeners:", em.eventNames().length);

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Buat EventEmitter, daftarkan `on("start", ...)`, lalu emit
//               dengan satu argumen.
// 2. [Mudah]    Cetak `listenerCount` sebelum dan sesudah `once` dipanggil.
// 3. [Sedang]   Daftarkan dua listener untuk event yang sama, lalu cetak
//               nilai yang dikembalikan `emit`.
// 4. [Sedang]   Hapus salah satu listener dengan `off`, lalu tunjukkan bahwa
//               listener lain tetap berjalan.
// 5. [Tantangan] Buat fungsi `kumpulkan(em, nama, jumlah)` yang mendengarkan
//               sebuah event sampai `jumlah` kali dipanggil, mengembalikan
//               Promise berisi array argumen yang sudah diurutkan, dan
//               melepaskan listener setelah selesai.
// =============================================================================
