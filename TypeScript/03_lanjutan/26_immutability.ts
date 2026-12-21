/*
 * =============================================================================
 * MATERI 26 - IMMUTABILITY: READONLY, READONLYARRAY, AS CONST, DEEP READONLY
 * =============================================================================
 *
 * PRASYARAT : materi 04 (objek & interface), 05 (array & tuple), 15 (as & satisfies)
 * ESTIMASI  : 40 menit
 * FILE      : 03_lanjutan/26_immutability.ts
 *
 * PETA BAGIAN:
 *   1. `readonly` pada properti objek
 *   2. `ReadonlyArray<T>` dan array yang tidak bisa diubah
 *   3. `as const`: nilai menjadi literal & tuple
 *   4. Deep readonly dengan mapped type
 *   5. Compile-time vs runtime: `Object.freeze`
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 03_lanjutan/26_immutability.ts
 *
 * CATATAN:
 *   `readonly`, `ReadonlyArray<T>`, dan `as const` HANYA berlaku saat pengecekan
 *   tipe. Node membuangnya lewat type stripping, jadi objek tetap bisa diubah
 *   kalau dijalankan langsung. Kalau butuh jaminan runtime, pakai `Object.freeze`
 *   (dangkal) atau recursive freeze. `Readonly<T>` juga dangkal: properti bersarang
 *   masih bisa ditulis sampai kita memakai `DeepReadonly<T`.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. `readonly` pada properti objek
// -----------------------------------------------------------------------------
// `readonly` melarang penulisan ulang properti SETELAH objek dibuat. Ini beda
// dengan `const`: `const` mengunci referensi variabel, bukan isi objeknya.
// Cetakan di bawah memperlihatkan bahwa anotasi ini tidak mengubah runtime.
console.log("=== 1. readonly pada properti ===");

interface Titik {
  readonly x: number;
  readonly y: number;
}

const titik: Titik = { x: 3, y: 4 };
// titik.x = 10;            // <- ditolak oleh pengecek tipe (bukan oleh Node)
console.log(`  titik       : (${titik.x}, ${titik.y})`);
console.log(`  const beda  : const mengunci variabel, readonly mengunci properti`);

// Properti readonly bisa ditulis di constructor/class field, tapi di materi ini
// kita cukup memakai object literal.
console.log("  aturan      : boleh dibaca, tidak boleh ditulis ulang");

// -----------------------------------------------------------------------------
// 2. ReadonlyArray<T>
// -----------------------------------------------------------------------------
// `ReadonlyArray<T>` (bisa ditulis `readonly T[]`) adalah array tanpa metode
// mutasi seperti `push`, `pop`, atau `splice`. Metode yang menghasilkan array
// baru (`map`, `filter`, `slice`) tetap boleh dipakai.
console.log("\n=== 2. ReadonlyArray<T> ===");

const angka: ReadonlyArray<number> = [4, 1, 3, 1];
// angka.push(9);           // <- ditolak: Property 'push' does not exist
const naik: number[] = angka.map((n) => n + 1);
console.log(`  asli        : [${angka.join(", ")}]`);
console.log(`  dari map    : [${naik.join(", ")}] (array baru, boleh dimutasi)`);
console.log(`  urut        : [${[...angka].sort((a, b) => a - b).join(", ")}]`);
console.log("  catatan     : Spread [...] membuat array biasa dari array readonly");

// -----------------------------------------------------------------------------
// 3. `as const` — literal type + tuple
// -----------------------------------------------------------------------------
// `as const` melakukan tiga hal sekaligus: array jadi readonly tuple, string/
// number jadi tipe literal (bukan string/number umum), dan objek jadi readonly.
// Ini sangat berguna untuk konstanta konfigurasi dan discriminated union.
console.log("\n=== 3. as const ===");

const arah = ["utara", "selatan", "timur", "barat"] as const;
type Arah = (typeof arah)[number]; // "utara" | "selatan" | "timur" | "barat"

const konfigurasi = {
  host: "localhost",
  port: 8080,
  ulang: 3,
} as const;

console.log(`  arah        : ${[...arah].sort().join(", ")}`);
console.log(`  tipe Arah   : union dari 4 literal (ditentukan dari nilai)`);
console.log(
  `  konfigurasi : ${konfigurasi.host}:${konfigurasi.port}, ulang=${konfigurasi.ulang}`,
);
// konfigurasi.port = 9090; // <- ditolak: tipe literal 8080 tidak menerima 9090

// `satisfies` berbeda dengan `as const`: satisfies MENGECEK tanpa mengubah tipe.
const petaPort = { http: 80, https: 443 } satisfies Record<string, number>;
console.log(`  satisfies   : http=${petaPort.http}, https=${petaPort.https}`);

// -----------------------------------------------------------------------------
// 4. Deep readonly dengan mapped type
// -----------------------------------------------------------------------------
// `Readonly<T>` hanya mendalam satu level. Untuk struktur bersarang, buat tipe
// rekursif: setiap objek dipetakan ulang menjadi `readonly`, tiap array jadi
// `ReadonlyArray`, sedangkan fungsi dibiarkan apa adanya.
console.log("\n=== 4. DeepReadonly<T> ===");

type DeepReadonly<T> = T extends (...args: never[]) => unknown
  ? T
  : T extends readonly (infer U)[]
    ? ReadonlyArray<DeepReadonly<U>>
    : T extends object
      ? { readonly [K in keyof T]: DeepReadonly<T[K]> }
      : T;

interface Pengaturan {
  tema: { warna: string; gelap: boolean };
  daftar: number[];
  label: string;
}

const pengaturan: DeepReadonly<Pengaturan> = {
  tema: { warna: "biru", gelap: true },
  daftar: [2, 1],
  label: "utama",
};
// pengaturan.tema.warna = "merah";  // <- ditolak hanya dengan DeepReadonly
// pengaturan.daftar.push(3);        // <- ditolak juga

console.log(`  tema        : warna=${pengaturan.tema.warna}, gelap=${pengaturan.tema.gelap}`);
console.log(`  daftar      : [${[...pengaturan.daftar].sort((a, b) => a - b).join(", ")}]`);
console.log("  jaminan     : semua level bersarang ikut readonly saat dicek tsc");

// -----------------------------------------------------------------------------
// 5. Compile-time vs runtime: Object.freeze
// -----------------------------------------------------------------------------
// Karena Node membuang anotasi, `readonly` tidak mencegah mutasi saat runtime.
// `Object.freeze` melakukan itu, tetapi hanya dangkal: objek di dalamnya tetap
// bisa diubah. Kita tulis helper rekursif kecil untuk contoh deterministik.
console.log("\n=== 5. Compile-time vs runtime ===");

function bekuDalam<T extends object>(nilai: T): T {
  for (const kunci of Object.keys(nilai) as Array<keyof T>) {
    const anak = nilai[kunci];
    if (typeof anak === "object" && anak !== null) bekuDalam(anak as object);
  }
  return Object.freeze(nilai);
}

const dangkal = Object.freeze({ tema: { warna: "hijau" } });
const dalam = bekuDalam({ tema: { warna: "hijau" } });

console.log(`  Object.freeze dangkal : isFrozen=${Object.isFrozen(dangkal)}, isi=${Object.isFrozen(dangkal.tema)}`);
console.log(`  bekuDalam rekursif   : isFrozen=${Object.isFrozen(dalam)}, isi=${Object.isFrozen(dalam.tema)}`);
console.log("  ringkas     : readonly = waktu kompilasi; freeze = waktu jalan");

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Buat interface `Mobil { readonly merek: string; tahun: number }`,
//               lalu cetak satu objek contoh. Coba tulis ulang `merek` dan lihat
//               apa yang terjadi saat dicek dengan `tsc`.
// 2. [Mudah]    Ubah `const angka: ReadonlyArray<number>` menjadi `readonly
//               number[]`, jalankan lagi, dan pastikan hasil cetaknya sama.
// 3. [Sedang]   Buat `const warna = ["merah", "biru"] as const`, lalu turunkan
//               `type Warna = (typeof warna)[number]` dan cetak semua anggotanya.
// 4. [Sedang]   Terapkan `DeepReadonly<T>` ke objek bersarang tiga level, lalu
//               jelaskan kenapa `Readonly<T>` saja tidak cukup.
// 5. [Tantangan] Tulis helper `freezeRekursif<T>(x: T): Readonly<T>` yang
//               membekukan array dan objek di dalamnya, lalu buktikan dengan
//               `Object.isFrozen` pada dua level kedalaman.
// =============================================================================
