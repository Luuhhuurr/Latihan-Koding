/*
 * =============================================================================
 * MATERI 27 - PACKAGE.JSON, SCRIPT, DAN DEPENDENCY OFFLINE
 * =============================================================================
 *
 * PRASYARAT : materi 02 (tooling node & npm), materi 05 (path & file)
 * ESTIMASI  : 45 menit
 * FILE      : 03_lanjutan/27_npm_package.js
 *
 * PETA BAGIAN:
 *   1. Anatomi package.json
 *   2. Field type: module dan ESM
 *   3. Script npm
 *   4. Lockfile dan reproducible install
 *   5. Dependency offline & standard library
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 03_lanjutan/27_npm_package.js
 *
 * CATATAN:
 *   Materi ini TIDAK menjalankan `npm install` dan tidak memakai dependency
 *   apa pun. Demo menulis package.json contoh ke folder sementara, lalu
 *   membersihkannya di blok finally supaya repo tetap bersih.
 * =============================================================================
 */

import { spawnSync } from "node:child_process";
import fs from "node:fs";
import os from "node:os";
import path from "node:path";

// Bantu cetak objek dengan urutan kunci tetap agar output deterministik.
function jsonStabil(nilai) {
  if (Array.isArray(nilai)) return `[${nilai.map(jsonStabil).join(", ")}]`;
  if (nilai !== null && typeof nilai === "object") {
    const kunci = Object.keys(nilai).sort();
    return `{${kunci
      .map((k) => `${JSON.stringify(k)}: ${jsonStabil(nilai[k])}`)
      .join(", ")}}`;
  }
  return JSON.stringify(nilai);
}

// -----------------------------------------------------------------------------
// 1. Anatomi package.json
// -----------------------------------------------------------------------------
// package.json adalah kartu identitas proyek: nama, versi, titik masuk,
// scripts, dan batasan runtime. Kita tampilkan field yang paling sering dipakai.
console.log("=== 1. Anatomi package.json ===");

const paket = {
  name: "latihan-node",
  version: "1.0.0",
  private: true,
  type: "module",
  main: "index.js",
  scripts: { start: "node index.js", test: "node --test" },
  engines: { node: ">=24" },
};

for (const kunci of Object.keys(paket).sort()) {
  console.log(`  ${kunci}: ${jsonStabil(paket[kunci])}`);
}

// -----------------------------------------------------------------------------
// 2. Field type: module dan ESM
// -----------------------------------------------------------------------------
// Tanpa `type`, file .js dibaca sebagai CommonJS. Dengan `type: "module"`,
// file .js memakai ESM (`import`/`export`). Alternatif lain adalah .mjs dan
// .cjs yang menentukan format lewat ekstensi, tanpa melihat package.json.
console.log("\n=== 2. type: module ===");
console.log("  ESM      : import/export; aktif lewat type=module atau .mjs");
console.log("  CommonJS : require/module.exports; default untuk .js tanpa type");
console.log("  Kurikulum ini memakai ESM di seluruh file .js (Node 24 mendeteksi)");

// -----------------------------------------------------------------------------
// 3. Script npm
// -----------------------------------------------------------------------------
// `npm run <nama>` menjalankan string di `scripts` lewat shell. Di demo kita
// memanggil binary Node langsung dengan spawnSync supaya tidak bergantung
// pada npm terpasang, lalu menunjukkan status keluar perintah tersebut.
console.log("\n=== 3. Script npm ===");

let folderSementara = null;
try {
  folderSementara = fs.mkdtempSync(path.join(os.tmpdir(), "npmdemo-"));
  const pathPaket = path.join(folderSementara, "package.json");
  fs.writeFileSync(pathPaket, `${JSON.stringify(paket, null, 2)}\n`, "utf8");

  const hasil = spawnSync(
    process.execPath,
    ["-e", "console.log('script test berjalan')"],
    { cwd: folderSementara, encoding: "utf8" },
  );
  console.log("  npm run test ->", hasil.stdout.trim());
  console.log("  status       :", hasil.status);
  console.log("  package.json ditulis di folder sementara (path tidak dicetak)");
} finally {
  if (folderSementara) {
    fs.rmSync(folderSementara, { recursive: true, force: true });
  }
}

// -----------------------------------------------------------------------------
// 4. Lockfile dan reproducible install
// -----------------------------------------------------------------------------
// package-lock.json mengunci versi pasti setiap dependency. `npm ci`
// memakai lockfile ini sehingga dua mesin mendapat pohon dependency identik.
console.log("\n=== 4. Lockfile ===");

const lockfile = {
  name: "latihan-node",
  version: "1.0.0",
  lockfileVersion: 3,
  packages: {
    "": { name: "latihan-node", version: "1.0.0" },
    "node_modules/contoh": { version: "1.2.3", integrity: "<sha512>" },
  },
};
console.log("  lockfileVersion:", lockfile.lockfileVersion);
for (const nama of Object.keys(lockfile.packages).sort()) {
  const label = nama === "" ? "<root>" : nama;
  console.log(`  ${label} -> ${jsonStabil(lockfile.packages[nama])}`);
}

// -----------------------------------------------------------------------------
// 5. Dependency offline & standard library
// -----------------------------------------------------------------------------
// Modul `node:*` sudah ikut bersama runtime, jadi tidak perlu di-install.
// Untuk dependency pihak ketiga, `npm ci --offline` memakai cache lokal.
console.log("\n=== 5. Dependency offline ===");

const graf = {
  aplikasi: ["intisari"],
  intisari: ["warna"],
  warna: [],
};

function urutanTopologis(peta) {
  const selesai = new Set();
  const hasil = [];
  const semua = Object.keys(peta).sort();
  while (hasil.length < semua.length) {
    const siap = semua
      .filter((nama) => !selesai.has(nama))
      .filter((nama) => peta[nama].every((d) => selesai.has(d)))
      .sort();
    if (!siap.length) throw new Error("dependency melingkar");
    for (const nama of siap) {
      hasil.push(nama);
      selesai.add(nama);
    }
  }
  return hasil;
}

console.log("  urutan resolusi :", urutanTopologis(graf).join(" -> "));
console.log("  node:*          : stdlib, tanpa npm install");
console.log("  npm ci --offline: pakai cache, gagal bila belum pernah diunduh");
console.log("  npm ls --all    : tampilkan pohon dependency yang terpasang");
console.log("  repo ini        : sengaja bebas dependency pihak ketiga.");

// ===== LATIHAN =====
// 1. [Mudah]    Tambahkan field `description` dan `license` ke objek `paket`,
//               lalu cetak lagi semua kuncinya secara terurut.
// 2. [Mudah]    Ganti perintah di script demo menjadi `console.log(1 + 2)`
//               dan periksa nilai `status` yang dihasilkan.
// 3. [Sedang]   Tulis fungsi `urutanTopologis(graf)` yang mengembalikan dependency
//               sebelum dependent, dengan hasil diurutkan secara stabil.
// 4. [Sedang]   Buat dua package.json di folder sementara yang berbeda
//               versi, lalu bandingkan output `jsonStabil`-nya.
// 5. [Tantangan] Implementasikan parser `package.json` minimal yang menolak
//               field `scripts` memuat `rm -rf` dan mengembalikan error codes.
// =============================================================================
