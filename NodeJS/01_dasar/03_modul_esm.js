/*
 * =============================================================================
 * MATERI 03 - MODUL ESM
 * =============================================================================
 *
 * PRASYARAT : materi 02 (tooling Node dan npm)
 * ESTIMASI  : 40 menit
 * FILE      : 01_dasar/03_modul_esm.js
 *
 * PETA BAGIAN:
 *   1. export / import named dan default
 *   2. Modul bawaan `node:*`
 *   3. Dynamic import()
 *   4. import.meta.url dan fileURLToPath
 *   5. Aturan modul ESM
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 01_dasar/03_modul_esm.js
 *
 * CATATAN:
 *   File `.mjs` selalu ESM; file `.js` di kurikulum ini terdeteksi sebagai ESM
 *   karena memakai `import`. Berkas contoh untuk dynamic import ditulis di
 *   folder sementara dan dihapus di blok `finally`.
 * =============================================================================
 */

import { mkdtempSync, rmSync, writeFileSync } from "node:fs";
import { EOL, tmpdir } from "node:os";
import { basename, join } from "node:path";
import { fileURLToPath, pathToFileURL } from "node:url";

// -----------------------------------------------------------------------------
// 1. export / import named dan default
// -----------------------------------------------------------------------------
// `export` membuka nilai agar bisa dipakai file lain; `import` mengambilnya.
// named import memakai nama persis, sedangkan default bebas diberi nama apa pun.
console.log("=== 1. export / import ===");
const direktori = mkdtempSync(join(tmpdir(), "nodejs-03-"));
const berkasModul = join(direktori, "pembantu.mjs");
try {
    writeFileSync(
        berkasModul,
        [
            'export const Salam = "Halo dari modul";',
            "export function kali(a, b) { return a * b; }",
            'export default { versi: "1.0" };',
        ].join("\n"),
        "utf8",
    );
    const modul = await import(pathToFileURL(berkasModul).href);
    console.log("  named   :", modul.Salam);
    console.log("  fungsi  :", modul.kali(6, 7));
    console.log("  default :", modul.default.versi);
    console.log("  kunci   :", Object.keys(modul).sort().join(", "));
} finally {
    rmSync(direktori, { recursive: true, force: true });
}

// -----------------------------------------------------------------------------
// 2. Modul bawaan `node:*`
// -----------------------------------------------------------------------------
// Awalan `node:` menegaskan bahwa modul berasal dari standard library, bukan
// paket npm. Contoh: node:path, node:os, node:fs, node:url.
console.log("\n=== 2. Modul bawaan node:* ===");
console.log("  node:path -> basename:", basename("/data/buku/catatan.txt"));
console.log("  node:os   -> EOL      :", JSON.stringify(EOL));

// -----------------------------------------------------------------------------
// 3. Dynamic import()
// -----------------------------------------------------------------------------
// `import()` dipanggil seperti fungsi dan mengembalikan Promise, jadi bisa
// dipakai di dalam blok async/await atau saat nama modul baru diketahui saat
// runtime.
console.log("\n=== 3. Dynamic import() ===");
const modulOs = await import("node:os");
console.log("  hasil adalah objek   :", typeof modulOs === "object");
console.log("  ada fungsi platform():", typeof modulOs.platform === "function");
console.log("  ada fungsi tmpdir()  :", typeof modulOs.tmpdir === "function");

// -----------------------------------------------------------------------------
// 4. import.meta.url dan fileURLToPath
// -----------------------------------------------------------------------------
// Di ESM, lokasi file saat ini tersedia sebagai `import.meta.url` berupa file
// URL. `fileURLToPath` mengubahnya menjadi path biasa yang dipahami `node:fs`.
console.log("\n=== 4. import.meta.url & fileURLToPath ===");
console.log("  awalan import.meta.url :", import.meta.url.slice(0, 5));
console.log("  nama file ini          :", basename(fileURLToPath(import.meta.url)));
const urlRelatif = new URL("./data/contoh.txt", import.meta.url);
console.log("  nama dari URL relatif  :", basename(fileURLToPath(urlRelatif)));

// -----------------------------------------------------------------------------
// 5. Aturan modul ESM
// -----------------------------------------------------------------------------
// Import ESM bersifat statis (harus di top level), live binding, dan punya
// strict mode secara default. Urutan eksekusi modul mengikuti graph import.
console.log("\n=== 5. Aturan modul ESM ===");
console.log("  - import/export dinyatakan di top level (atau pakai import())");
console.log("  - binding bersifat live, bukan salinan nilai");
console.log("  - strict mode aktif otomatis");
console.log("  - setiap modul punya scope sendiri");

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Impor `node:path` dan cetak `basename("/a/b/c.txt")`.
// 2. [Mudah]    Cetak `import.meta.url.slice(0, 5)` dan nama file ini lewat
//               `fileURLToPath`.
// 3. [Sedang]   Buat berkas `.mjs` sementara berisi `export const nilai = 7`,
//               dynamic-import berkas itu, cetak `nilai`, lalu hapus berkasnya.
// 4. [Sedang]   Impor modul `node:os` secara dinamis dan cetak tiga nama fungsi
//               yang tersedia setelah diurutkan.
// 5. [Tantangan] Buat satu modul `.mjs` sementara yang mengekspor `tambah`,
//               `kali`, dan default object. Impor semuanya, cetak hasilnya,
//               lalu pastikan folder sementara benar-benar terhapus.
// =============================================================================
