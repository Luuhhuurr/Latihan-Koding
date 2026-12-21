/*
 * =============================================================================
 * MATERI 22 - MODUL BAWAAN & IMPORT TYPE
 * =============================================================================
 *
 * PRASYARAT : materi 02 (tooling Node) & materi 15 (assertion & satisfies)
 * ESTIMASI  : 40 menit
 * FILE      : 03_lanjutan/22_modul_bawaan.ts
 *
 * PETA BAGIAN:
 *   1. ESM dan awalan `node:`
 *   2. `node:path` untuk jalur berkas
 *   3. `node:util` untuk format & inspect
 *   4. `node:url` untuk URL & query
 *   5. `import type` yang hilang saat runtime
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 03_lanjutan/22_modul_bawaan.ts
 *
 * CATATAN:
 *   Awalan `node:` menandakan modul bawaan, bukan paket npm — tidak perlu
 *   instal apa pun. `import` biasa menghasilkan kode runtime, sedangkan
 *   `import type` dibuang oleh type stripping dan hanya dipakai compiler.
 * =============================================================================
 */

import { basename, extname, posix } from "node:path";
import { format, inspect } from "node:util";
import { URL } from "node:url";
import type { InspectOptions } from "node:util";

// -----------------------------------------------------------------------------
// 1. ESM dan awalan `node:`
// -----------------------------------------------------------------------------
// File .ts yang memakai `import` dimuat Node sebagai ESM. Awalan `node:`
// memastikan kita memang memanggil modul bawaan, bukan paket dari npm.
console.log("=== 1. ESM & node:* ===");
console.log("  `import` di .ts -> ESM, dijalankan langsung oleh Node 24");
console.log("  `node:path`     -> modul bawaan, tanpa instalasi");
console.log("  dependency      : tidak ada");

// -----------------------------------------------------------------------------
// 2. `node:path` untuk jalur berkas
// -----------------------------------------------------------------------------
// `basename` mengambil nama berkas, `extname`ekstensinya. Untuk output yang
// sama di semua sistem operasi, pakai `posix.join` secara eksplisit.
console.log("\n=== 2. node:path ===");
const jalur = "/data/materi/catatan.txt";
console.log("  basename  :", basename(jalur));
console.log("  extname   :", extname(jalur));
console.log("  posix.join:", posix.join("data", "materi", "catatan.txt"));

// -----------------------------------------------------------------------------
// 3. `node:util` untuk format & inspect
// -----------------------------------------------------------------------------
// `format` mirip printf; `inspect` mengubah objek jadi string yang rapi.
// Opsi bertipe `InspectOptions` diimpor dengan `import type` di atas.
const opsi: InspectOptions = { colors: false, depth: 2 };
console.log("\n=== 3. node:util ===");
console.log("  format :", format("file %s baris %d", "a.ts", 12));
console.log("  inspect:", inspect({ a: 1, b: [2, 3] }, opsi));

// -----------------------------------------------------------------------------
// 4. `node:url` untuk URL & query
// -----------------------------------------------------------------------------
// `URL` dan `URLSearchParams` memudahkan membaca bagian URL serta parameter
// query tanpa regex.
const alamat = new URL("https://contoh.test/buku?hal=2&q=ts");
console.log("\n=== 4. node:url ===");
console.log("  host     :", alamat.host);
console.log("  pathname :", alamat.pathname);
console.log("  hal      :", alamat.searchParams.get("hal"));
console.log("  query    :", alamat.searchParams.toString());

// -----------------------------------------------------------------------------
// 5. `import type` yang hilang saat runtime
// -----------------------------------------------------------------------------
// `InspectOptions` hanya dipakai sebagai anotasi. Setelah type stripping,
// baris `import type`-nya hilang, jadi tidak ada beban runtime sama sekali.
console.log("\n=== 5. import type ===");
console.log("  `import type` hanya dipakai compiler, dihapus saat dijalankan");
console.log("  contoh anotasi: opsi: InspectOptions");
console.log("  opsi.colors   :", opsi.colors);

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Impor `join` dari `node:path` dan cetak `join("a", "b")`.
// 2. [Mudah]    Impor `basename` dari `node:path` dan cetak nama berkas dari
//               jalur "/x/y/data.json".
// 3. [Sedang]   Pakai `new URL("https://contoh.test/a?x=1&y=2")` lalu cetak
//               `searchParams.get("x")` dan `searchParams.has("y")`.
// 4. [Sedang]   Gunakan `format` dari `node:util` untuk mencetak tiga nilai
//               dengan placeholder %s, %d, dan %s.
// 5. [Tantangan] Buat `import type { InspectOptions } from "node:util"`,
//               lalu tulis fungsi `function lihat(nilai: unknown, opsi: InspectOptions): string`
//               yang mengembalikan `inspect(nilai, opsi)`. Panggil dengan tiga
//               nilai berbeda (objek, array, string) dan cetak hasilnya.
// =============================================================================
