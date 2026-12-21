/*
 * =============================================================================
 * MATERI 11 - FS SYNC DAN ASYNC
 * =============================================================================
 *
 * PRASYARAT : materi 10 (stream dasar)
 * ESTIMASI  : 45 menit
 * FILE      : 02_standar/11_fs_sync_async.js
 *
 * PETA BAGIAN:
 *   1. Tiga gaya API `node:fs`
 *   2. writeFileSync + readFileSync
 *   3. Callback API
 *   4. Promise API dan promisify
 *   5. Menangani error ENOENT
 *   6. Cleanup
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 02_standar/11_fs_sync_async.js
 *
 * CATATAN:
 *   `node:fs` menyediakan tiga gaya: sync, callback, dan promise. Pakai promise
 *   untuk kode async modern. Semua berkas dibuat di `os.tmpdir()` dan dihapus.
 * =============================================================================
 */

import * as fs from "node:fs";
import { mkdtempSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import * as fsp from "node:fs/promises";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { promisify } from "node:util";

const direktori = mkdtempSync(join(tmpdir(), "nodejs-11-"));
const berkas = join(direktori, "data.txt");

try {
    // -------------------------------------------------------------------------
    // 1. Tiga gaya API `node:fs`
    // -------------------------------------------------------------------------
    // Versi sync memblokir event loop sampai selesai. Versi callback memakai
    // fungsi `(err, hasil)`. Versi promise bisa di-await dan paling rapi.
    console.log("=== 1. Tiga gaya API fs ===");
    console.log("  sync    : readFileSync(path) -> blokir");
    console.log("  callback: fs.readFile(path, (err, data) => ...)");
    console.log("  promise : await fsp.readFile(path)");

    // -------------------------------------------------------------------------
    // 2. writeFileSync + readFileSync
    // -------------------------------------------------------------------------
    // Ini cocok untuk skrip kecil yang memang ingin berurutan dan sederhana.
    console.log("\n=== 2. writeFileSync + readFileSync ===");
    writeFileSync(berkas, "isi awal", "utf8");
    console.log("  dibaca:", readFileSync(berkas, "utf8"));

    // -------------------------------------------------------------------------
    // 3. Callback API
    // -------------------------------------------------------------------------
    // Callback dipanggil setelah operasi selesai. Kita membungkusnya dengan
    // Promise agar bisa di-await di demo ini.
    console.log("\n=== 3. Callback API ===");
    await new Promise((resolve, reject) => {
        fs.writeFile(berkas, "isi callback", "utf8", (err) => {
            if (err) {
                reject(err);
                return;
            }
            fs.readFile(berkas, "utf8", (err2, data) => {
                if (err2) {
                    reject(err2);
                    return;
                }
                console.log("  dibaca:", data);
                resolve();
            });
        });
    });

    // -------------------------------------------------------------------------
    // 4. Promise API dan promisify
    // -------------------------------------------------------------------------
    // `node:fs/promises` sudah adalah versi promise. Fungsi callback lama juga bisa
    // diubah jadi promise dengan `util.promisify`.
    console.log("\n=== 4. Promise API & promisify ===");
    await fsp.writeFile(berkas, "isi promise", "utf8");
    console.log("  fsp.readFile:", await fsp.readFile(berkas, "utf8"));
    const bacaAsync = promisify(fs.readFile);
    console.log("  promisify   :", await bacaAsync(berkas, "utf8"));

    // -------------------------------------------------------------------------
    // 5. Menangani error ENOENT
    // -------------------------------------------------------------------------
    // Membaca berkas yang tidak ada melempar error dengan `code` ENOENT.
    // Tangani dengan try/catch seperti error async lainnya.
    console.log("\n=== 5. Error ENOENT ===");
    try {
        await fsp.readFile(join(direktori, "tidak_ada.txt"), "utf8");
    } catch (err) {
        console.log("  kode       :", err.code);
        console.log("  tertangkap :", true);
    }
} finally {
    // -------------------------------------------------------------------------
    // 6. Cleanup
    // -------------------------------------------------------------------------
    // finally tetap jalan walaupun ada error di tengah demo.
    rmSync(direktori, { recursive: true, force: true });
    console.log("\n=== 6. Cleanup ===");
    console.log("  folder sementara dihapus:", true);
}

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Tulis "halo" ke berkas sementara dengan `writeFileSync`, lalu
//               baca memakai `readFileSync`.
// 2. [Mudah]    Baca berkas yang tidak ada dengan `fs.readFile` callback dan
//               cetak `err.code`.
// 3. [Sedang]   Tulis lalu baca berkas memakai `node:fs/promises` dan `await`.
// 4. [Sedang]   Ubah `fs.stat` menjadi promise dengan `util.promisify`, lalu
//               cetak `isFile()`.
// 5. [Tantangan] Buat fungsi `tulisBaca(path, isi)` memakai promise API yang
//               menulis isi, membacanya kembali, dan menghapus berkas di
//               `finally`, lalu kembalikan isi yang terbaca.
// =============================================================================
