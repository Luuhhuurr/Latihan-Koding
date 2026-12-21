/*
 * =============================================================================
 * MATERI 31 - TSCONFIG.JSON, MODULE RESOLUTION, DAN STRUKTUR PROYEK
 * =============================================================================
 *
 * PRASYARAT : materi 02 (tooling), 22 (modul bawaan), 29 (import type)
 * ESTIMASI  : 45 menit
 * FILE      : 03_lanjutan/31_tsconfig_modul.ts
 *
 * PETA BAGIAN:
 *   1. Apa itu tsconfig.json dan siapa yang memakainya
 *   2. Membaca contoh konfigurasi (output terurut)
 *   3. Module resolution: relatif, bare, dan alias `paths`
 *   4. `include`, `exclude`, dan struktur folder
 *   5. Node type stripping vs `tsc`
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 03_lanjutan/31_tsconfig_modul.ts
 *
 * CATATAN:
 *   File ini TIDAK membuat tsconfig.json di repo. Konfigurasi contoh disimpan
 *   sebagai string lalu di-parse supaya demo tetap mandiri dan deterministik.
 *   Ingat pembagian peran: Node 24 membuang tipe saat menjalankan `.ts`,
 *   sedangkan `tsc` MEMERIKSA tipe memakai aturan di tsconfig.json. Keduanya
 *   tidak saling menggantikan.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. Peran tsconfig.json
// -----------------------------------------------------------------------------
// tsconfig.json memberi tahu `tsc`: target JavaScript, sistem modul, cara
// mencari modul, tingkat kekakuan, dan file mana yang diperiksa. Node tidak
// membaca file ini saat type stripping.
console.log("=== 1. Siapa memakai tsconfig.json ===");
console.log("  tsc   : ya — mengatur pemeriksaan tipe & hasil kompilasi");
console.log("  node  : tidak — cukup membuang anotasi lalu menjalankan kode");
console.log("  editor: ya — memberi autocomplete & inline error");

// -----------------------------------------------------------------------------
// 2. Contoh konfigurasi
// -----------------------------------------------------------------------------
// Kita simpan contoh sebagai teks, lalu parse. Kunci ditampilkan lewat
// `Object.keys(...).sort()` supaya urutannya tidak berubah antar mesin.
console.log("\n=== 2. Contoh tsconfig.json ===");

interface TsConfig {
  compilerOptions: Record<string, string | boolean | Record<string, string[]>>;
  include: string[];
  exclude: string[];
}

const teksConfig = `{
  "compilerOptions": {
    "target": "ES2023",
    "module": "NodeNext",
    "moduleResolution": "NodeNext",
    "strict": true,
    "noEmit": true,
    "allowImportingTsExtensions": true,
    "paths": { "@/*": ["src/*"] }
  },
  "include": ["src/**/*.ts"],
  "exclude": ["node_modules", "out"]
}`;

const config = JSON.parse(teksConfig) as TsConfig;

console.log("  compilerOptions (terurut):");
for (const kunci of Object.keys(config.compilerOptions).sort()) {
  console.log(`    ${kunci} = ${JSON.stringify(config.compilerOptions[kunci])}`);
}
console.log(`  include : ${[...config.include].sort().join(", ")}`);
console.log(`  exclude : ${[...config.exclude].sort().join(", ")}`);

// -----------------------------------------------------------------------------
// 3. Module resolution
// -----------------------------------------------------------------------------
// Saat menulis `import`, compiler mencari modul dengan tiga cara:
//   - relatif  : "./..." atau "../..." -> file di dekat penulis
//   - bare     : "node:fs" atau "zod"    -> builtin / node_modules
//   - alias    : "@/*"                    -> dipetakan lewat `paths`
// Fungsi kecil di bawah meniru keputusan itu untuk keperluan demo.
console.log("\n=== 3. Module resolution ===");

type JenisResolusi = "relatif" | "bawaan" | "paket" | "alias";

interface HasilResolusi {
  readonly spesifier: string;
  readonly jenis: JenisResolusi;
  readonly target: string;
}

const petaAlias: Record<string, string> = { "@/*": "src/*" };

function resolusi(spesifier: string, alias: Record<string, string>): HasilResolusi {
  if (spesifier.startsWith("./") || spesifier.startsWith("../")) {
    return { spesifier, jenis: "relatif", target: spesifier };
  }
  if (spesifier.startsWith("node:")) {
    return { spesifier, jenis: "bawaan", target: spesifier };
  }
  for (const [pola, tujuan] of Object.entries(alias).sort(([a], [b]) => a.localeCompare(b))) {
    const awalan = pola.replace("*", "");
    if (spesifier.startsWith(awalan)) {
      const sisa = spesifier.slice(awalan.length);
      return { spesifier, jenis: "alias", target: tujuan.replace("*", sisa) };
    }
  }
  return { spesifier, jenis: "paket", target: `node_modules/${spesifier}` };
}

const contohSpesifier = [
  "./util.ts",
  "../model/buku.ts",
  "node:fs",
  "@/config/app.ts",
  "librari-tiped",
];

const hasil: HasilResolusi[] = contohSpesifier
  .map((s) => resolusi(s, petaAlias))
  .sort((a, b) => a.spesifier.localeCompare(b.spesifier));

for (const h of hasil) {
  console.log(`  ${h.spesifier.padEnd(22)} -> ${h.jenis.padEnd(8)} ${h.target}`);
}

// -----------------------------------------------------------------------------
// 4. include/exclude dan struktur folder
// -----------------------------------------------------------------------------
// `include` memilih file yang diperiksa; `exclude` mengecualikan folder hasil
// build dan dependency. Struktur yang rapi membuat resolusi relatif mudah.
console.log("\n=== 4. Struktur proyek ===");

const struktur = [
  "tsconfig.json",
  "src/index.ts",
  "src/config/app.ts",
  "src/util/string.ts",
  "test/index.test.ts",
];

console.log(struktur.sort().map((s) => `  ${s}`).join("\n"));
console.log("  aturan      : impor relatif hanya untuk file satu proyek");
console.log("  aturan      : pakai @/ untuk menghindari ../../../ berlebihan");

// -----------------------------------------------------------------------------
// 5. Node type stripping vs tsc
// -----------------------------------------------------------------------------
// Ringkasan perbedaan yang paling sering bikin bingung:
console.log("\n=== 5. Dua alur kerja ===");

const perbandingan = [
  { alat: "node", tugas: "menjalankan", cekTipe: false },
  { alat: "tsc", tugas: "memeriksa", cekTipe: true },
];

for (const b of [...perbandingan].sort((a, z) => a.alat.localeCompare(z.alat))) {
  console.log(`  ${b.alat.padEnd(5)} : ${b.tugas.padEnd(10)} cekTipe=${b.cekTipe}`);
}
console.log("  alur aman   : jalankan demo dengan node, sebelum rilis jalankan tsc --noEmit");
console.log("  catatan     : tsc bukan dependency npm di kurikulum ini (opsional)");

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Tambahkan opsi `"noUncheckedIndexedAccess": true` ke `teksConfig`
//               dan pastikan kunci tetap tercetak dalam urutan abjad.
// 2. [Mudah]    Ubah `"module": "NodeNext"` menjadi `"ESNext"`, jalankan lagi,
//               dan jelaskan kenapa hasil demo tidak berubah (Node tetap strip).
// 3. [Sedang]   Tambahkan alias `"@util/*": ["src/util/*"]` ke `petaAlias`, lalu
//               uji resolusi untuk `"@util/string.ts"`.
// 4. [Sedang]   Buat fungsi `termasuk(path: string, config: TsConfig): boolean`
//               yang mengecek apakah `path` cocok dengan pola di `include`.
// 5. [Tantangan] Tulis resolver yang mengubah ekstensi `.ts` menjadi `.js` untuk
//               hasil kompilasi, lalu bandingkan outputnya dengan mode `noEmit`.
// =============================================================================
