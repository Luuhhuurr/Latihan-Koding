/*
 * =============================================================================
 * MATERI 02 - TOOLING NODE DAN NPM
 * =============================================================================
 *
 * PRASYARAT : materi 01 (hello Node.js)
 * ESTIMASI  : 35 menit
 * FILE      : 01_dasar/02_tooling_node_npm.js
 *
 * PETA BAGIAN:
 *   1. Perintah `node` dan REPL
 *   2. npm dan package.json
 *   3. Field penting package.json
 *   4. ESM vs CommonJS
 *   5. Modul bawaan vs paket npm
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 01_dasar/02_tooling_node_npm.js
 *
 * CATATAN:
 *   Kurikulum ini memakai Node 24 dan ESM. Kalaupun butuh memanggil modul
 *   CommonJS, gunakan `createRequire(import.meta.url)`. Tidak ada `npm install`
 *   di seluruh materi: semua modul berasal dari standard library (`node:*`).
 * =============================================================================
 */

import { builtinModules, createRequire } from "node:module";

// -----------------------------------------------------------------------------
// 1. Perintah `node` dan REPL
// -----------------------------------------------------------------------------
// `node` adalah runtime JavaScript. Dipanggil tanpa argumen ia membuka REPL
// (baca-eval-print-loop) untuk mencoba kode baris per baris. Dipanggil dengan
// nama file, ia menjalankan file tersebut sampai selesai.
console.log("=== 1. Perintah node ===");
console.log("  versi Node           :", process.version);
console.log("  nama executable      :", process.execPath.split(/[\\/]/).pop());
console.log("  node                 : buka REPL interaktif");
console.log("  node <file>.js       : jalankan satu file");
console.log("  node --check <file>  : cek sintaks tanpa menjalankan");

// -----------------------------------------------------------------------------
// 2. npm dan package.json
// -----------------------------------------------------------------------------
// npm adalah pengelola paket yang datang bersama Node. `package.json` adalah
// kartu identitas sebuah proyek: nama, versi, perintah pintas, dan daftar
// dependency. Di kurikulum ini kita tidak mengunduh paket apa pun.
console.log("\n=== 2. npm dan package.json ===");
console.log("  npm = Node Package Manager (terpasang bersama Node)");
console.log("  perintah umum: npm init, npm run <script>, npm install");
const contohPackage = {
    name: "belajar-node",
    version: "1.0.0",
    private: true,
    type: "module",
};
console.log("  contoh isi:", JSON.stringify(contohPackage));

// -----------------------------------------------------------------------------
// 3. Field penting package.json
// -----------------------------------------------------------------------------
// Field `type: "module"` membuat file .js dibaca sebagai ESM. Tanpa field itu,
// .js dianggap CommonJS. Karena kurikulum ini tidak punya package.json,
// Node 24 mendeteksi sintaks ESM secara otomatis dari `import`/`export`.
console.log("\n=== 3. Field package.json ===");
const field = {
    name: "nama paket (wajib)",
    version: "versi semver",
    type: '"module" -> ..js jadi ESM',
    main: "titik masuk CommonJS",
    exports: "peta ekspor modern",
    scripts: "perintah pintas npm run",
    license: "lisensi paket",
};
for (const kunci of Object.keys(field).sort()) {
    console.log(`  ${kunci.padEnd(8)}: ${field[kunci]}`);
}

// -----------------------------------------------------------------------------
// 4. ESM vs CommonJS
// -----------------------------------------------------------------------------
// ESM memakai `import`/`export` dan bersifat async. CommonJS memakai
// `require()`/`module.exports` dan sinkron. Di file ESM, `require` masih bisa
// dipanggil lewat `createRequire(import.meta.url)` untuk modul lama.
console.log("\n=== 4. ESM vs CommonJS ===");
console.log('  ESM      : import { join } from "node:path"');
console.log('  CommonJS : const { join } = require("node:path")');
const require = createRequire(import.meta.url);
const { basename: basenameCjs } = require("node:path");
console.log("  hasil require('node:path').basename =", basenameCjs("a/b/c.txt"));
console.log("  file ini ESM                       =", typeof import.meta.url === "string");

// -----------------------------------------------------------------------------
// 5. Modul bawaan vs paket npm
// -----------------------------------------------------------------------------
// `builtinModules` berisi daftar modul standard library. Paket npm adalah kode
// pihak ketiga yang dipasang ke folder node_modules; kita tidak memakainya.
console.log("\n=== 5. Modul bawaan vs paket npm ===");
const bawaan = builtinModules.filter((nama) => !nama.startsWith("_")).sort();
console.log("  jumlah modul bawaan:", bawaan.length);
for (const nama of bawaan.slice(0, 8)) {
    console.log("   -", nama);
}
console.log("  paket npm dipakai   : 0 (standard library saja)");

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Cetak `process.version` dan nama file executable memakai
//               `process.execPath.split(/[\\/]/).pop()`.
// 2. [Mudah]    Buat objek `package.json` tiruan dengan field `name`, `version`,
//               dan `type: "module"`, lalu cetak dengan `JSON.stringify`.
// 3. [Sedang]   Cetak 10 modul bawaan pertama setelah diurutkan dengan `.sort()`.
// 4. [Sedang]   Pakai `createRequire(import.meta.url)` untuk memanggil
//               `require("node:path").extname("x/y/z.txt")`.
// 5. [Tantangan] Buat fungsi `ringkasModul(daftar)` yang menerima array nama
//               modul, membuang yang diawali "_", mengurutkannya, lalu
//               mengembalikan string yang digabung dengan ", ".
// =============================================================================
