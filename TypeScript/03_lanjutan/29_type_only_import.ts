/*
 * =============================================================================
 * MATERI 29 - IMPORT TYPE: MEMISAHKAN RUNTIME DAN COMPILE-TIME
 * =============================================================================
 *
 * PRASYARAT : materi 22 (modul bawaan), 23 (deklarasi tipe), 18 (utility type)
 * ESTIMASI  : 35 menit
 * FILE      : 03_lanjutan/29_type_only_import.ts
 *
 * PETA BAGIAN:
 *   1. Dua dunia: nilai runtime vs tipe kompilasi
 *   2. `import type` dari modul bawaan
 *   3. Perbandingan: value import vs type-only import
 *   4. Memakai tipe impor di fungsi generik
 *   5. Kapan `import type` wajib dan kapan tidak
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 03_lanjutan/29_type_only_import.ts
 *
 * CATATAN:
 *   `import type` selalu dihapus saat type stripping. Karena itu nama yang
 *   diimpor dengan cara ini TIDAK bisa dipakai sebagai nilai (dipanggil,
 *   dibuat, atau dibaca). Ciri khasnya: tidak ada baris `require`/`import`
 *   yang tersisa untuk tipe tersebut di runtime. Ini menghindari impor modul
 *   yang sebenarnya tidak diperlukan dan memutus siklus dependensi.
 * =============================================================================
 */

import { basename } from "node:path";
import type { ParsedPath } from "node:path";
import { existsSync } from "node:fs";
import type { Stats } from "node:fs";
import { tmpdir } from "node:os";

// -----------------------------------------------------------------------------
// 1. Dua dunia: nilai runtime vs tipe kompilasi
// -----------------------------------------------------------------------------
// `basename` adalah NILAI: ia menjadi fungsi nyata saat program jalan.
// `ParsedPath` adalah TIPE: ia hanya dipakai oleh pengecek tipe, lalu hilang.
console.log("=== 1. Runtime vs compile-time ===");
console.log("  nilai (runtime)   : basename, existsSync, tmpdir");
console.log("  tipe (kompilasi)  : ParsedPath, Stats");
console.log(`  bukti nilai       : basename("src/buku.ts") = ${basename("src/buku.ts")}`);
console.log("  bukti tipe        : ParsedPath dipakai sebagai anotasi di bawah");

// -----------------------------------------------------------------------------
// 2. `import type` dari modul bawaan
// -----------------------------------------------------------------------------
// Sintaksnya: `import type { Nama } from "modul"`. Boleh juga
// `import type * as fs from "node:fs"`. Keduanya tidak menghasilkan kode.
console.log("\n=== 2. import type dari node:* ===");

const info: ParsedPath = {
  root: "/",
  dir: "/data",
  base: "buku.ts",
  ext: ".ts",
  name: "buku",
};

console.log(`  tipe ParsedPath   : ${info.name}${info.ext}`);
console.log("  setelah stripping: baris import type untuk ParsedPath hilang");
console.log("  akibatnya        : `new ParsedPath()` tidak mungkin (bukan nilai)");

// -----------------------------------------------------------------------------
// 3. Value import vs type-only import
// -----------------------------------------------------------------------------
// Keduanya bisa berasal dari modul yang sama. Value import dipertahankan,
// type-only import dibuang. Kita pakai keduanya dari `node:fs` di bawah.
console.log("\n=== 3. Dua import dari modul yang sama ===");
console.log("  import { existsSync } from 'node:fs'      -> tetap di runtime");
console.log("  import type { Stats } from 'node:fs'      -> hilang di runtime");
console.log(`  existsSync(tmpdir()) : ${existsSync(tmpdir())}`);

// -----------------------------------------------------------------------------
// 4. Tipe impor dipakai di fungsi
// -----------------------------------------------------------------------------
// Kita hanya butuh beberapa field `Stats`, jadi pakai `Pick<Stats, ...>`.
// Objek tiruan cukup untuk demo; tidak perlu membuat file sungguhan.
console.log("\n=== 4. Tipe impor dalam fungsi ===");

type RingkasanBerkas = Pick<Stats, "size" | "isFile">;

function gambarBerkas(nama: string, s: RingkasanBerkas): string {
  return `${nama}: ${s.size} byte, file=${s.isFile()}`;
}

const statsTiruan: RingkasanBerkas = {
  size: 512,
  isFile: () => true,
};

console.log(`  ${gambarBerkas("buku.ts", statsTiruan)}`);
console.log("  `Stats` tidak pernah dibaca sebagai nilai di sini");

// -----------------------------------------------------------------------------
// 5. Kapan `import type` dipakai
// -----------------------------------------------------------------------------
// Pakai `import type` kalau nama yang diimpor hanya muncul di posisi tipe.
// Biarkan import biasa kalau nama itu dipanggil/dibuat. Aturan ini penting
// ketika modul hanya berisi deklarasi atau ketika dua modul saling mengimpor.
console.log("\n=== 5. Pedoman pemakaian ===");
console.log("  tipe saja      -> import type { X } from '...'");
console.log("  nilai saja     -> import { x } from '...'");
console.log("  keduanya       -> dua baris import terpisah (jelas & aman)");
console.log("  inline modifier -> import { x, type X } from '...' (butuh dukungan compiler)");

// Contoh tipe lokal yang hanya ada di kompilasi (bukan hasil import).
type NamaModul = "node:fs" | "node:path" | "node:os";
const dipakai: NamaModul[] = ["node:fs", "node:os", "node:path"];
console.log(`  modul dipakai  : ${[...dipakai].sort().join(", ")}`);

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Tambahkan `import type { IncomingMessage } from "node:http"` dan
//               tulis fungsi `metode(req: IncomingMessage): string` (tidak perlu
//               dipanggil), lalu jalankan file tetap seperti biasa.
// 2. [Mudah]    Coba ubah `import type { ParsedPath }` menjadi import biasa dan
//               lihat apakah hasil cetak berubah (seharusnya tidak).
// 3. [Sedang]   Buat tipe `Pick<Stats, "size" | "mtime">` dan cetak ukuran serta
//               `mtime.toISOString()` dari objek tiruan bertipe tersebut.
// 4. [Sedang]   Tulis dua modul imajiner A dan B dalam komentar yang saling
//               mengimpor tipe, lalu jelaskan kenapa `import type` memutus loop.
// 5. [Tantangan] Gunakan `import type * as path from "node:path"` dan turunkan
//               `type Parser = typeof path.parse`, lalu panggil fungsi nyata
//               `parse` lewat value import terpisah pada string tetap.
// =============================================================================
