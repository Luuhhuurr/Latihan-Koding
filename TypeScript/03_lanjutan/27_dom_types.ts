/*
 * =============================================================================
 * MATERI 27 - DOM TYPES DENGAN DEKLARASI TIRUAN (TETAP JALAN DI NODE)
 * =============================================================================
 *
 * PRASYARAT : materi 04 (interface), 08 (narrowing), 23 (deklarasi tipe)
 * ESTIMASI  : 45 menit
 * FILE      : 03_lanjutan/27_dom_types.ts
 *
 * PETA BAGIAN:
 *   1. Kenapa Node tidak punya DOM
 *   2. `declare` untuk bentuk yang hanya ada di dunia tipe
 *   3. Interface elemen & dokumen tiruan
 *   4. Query bertipe dan penanganan `null`
 *   5. Event tiruan dengan union type
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 03_lanjutan/27_dom_types.ts
 *
 * CATATAN:
 *   File ini TIDAK memakai DOM asli. Kita menulis `declare const document` dan
 *   `declare const window` supaya compiler tahu bentuknya, lalu membuat objek
 *   tiruan di runtime. Deklarasi `declare` dibuang saat type stripping, jadi
 *   variabel `document` tidak benar-benar dibuat oleh Node. Pola ini dipakai
 *   saat mengetik API eksternal sebelum paket tipe aslinya tersedia.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. Kenapa Node tidak punya DOM
// -----------------------------------------------------------------------------
// DOM (document, window, HTMLElement) adalah API browser, bukan bagian dari
// JavaScript inti. Di Node, `document` tidak ada. Karena itu demo ini memakai
// deklarasi ambient + objek tiruan, supaya tetap bisa dijalankan dengan node.
console.log("=== 1. Lingkungan Node vs browser ===");
console.log(`  process.version : ${process.version}`);
console.log("  document asli   : tidak tersedia di Node (dipakai tiruan)");
console.log("  tujuan          : mempelajari PENGETIKAN DOM, bukan rendering");

// -----------------------------------------------------------------------------
// 2. `declare` — bentuk yang hanya ada saat kompilasi
// -----------------------------------------------------------------------------
// `declare` mengatakan: "percayalah, nilai ini ada di lingkungan lain". Tidak
// ada kode runtime yang dihasilkan. Cocok untuk API browser, global, atau modul
// eksternal. Di sini kita mendeklarasikan dua global tiruan.
console.log("\n=== 2. Deklarasi ambient ===");

interface ElemenTiruan {
  readonly id: string;
  readonly tag: string;
  teks: string;
  readonly kelas: Set<string>;
  readonly anak: ElemenTiruan[];
  setTeks(nilai: string): void;
  tambahKelas(nama: string): void;
  tambah(anak: ElemenTiruan): void;
}

interface DokumenTiruan {
  readonly akar: ElemenTiruan;
  cari(id: string): ElemenTiruan | null;
  buat(tag: string, id: string): ElemenTiruan;
}

declare const document: DokumenTiruan;
declare const window: { readonly judul: string; readonly lebar: number };

console.log("  declare const document : DokumenTiruan  (hanya tipe)");
console.log("  declare const window   : { judul, lebar } (hanya tipe)");
console.log("  typeof document        : bisa dipakai di posisi tipe");
console.log("  document di runtime    : tidak dibuat oleh deklarasi ini");

// -----------------------------------------------------------------------------
// 3. Implementasi tiruan di runtime
// -----------------------------------------------------------------------------
// Objek nyata yang kita pakai diberi tipe `DokumenTiruan` lewat anotasi. Untuk
// menunjukkan hubungannya dengan deklarasi, kita simpan juga sebagai
// `typeof document` — ini tetap aman karena `typeof` di sini adalah operator
// tipe, bukan pembacaan nilai.
console.log("\n=== 3. Dokumen tiruan ===");

function buatElemen(tag: string, id: string): ElemenTiruan {
  const anak: ElemenTiruan[] = [];
  const kelas = new Set<string>();
  return {
    id,
    tag,
    teks: "",
    kelas,
    anak,
    setTeks(nilai: string): void {
      this.teks = nilai;
    },
    tambahKelas(nama: string): void {
      kelas.add(nama);
    },
    tambah(anakBaru: ElemenTiruan): void {
      anak.push(anakBaru);
    },
  };
}

const akar = buatElemen("div", "akar");
const dokumenAsli: DokumenTiruan = {
  akar,
  cari(id: string): ElemenTiruan | null {
    if (id === akar.id) return akar;
    return akar.anak.find((anak) => anak.id === id) ?? null;
  },
  buat: buatElemen,
};

const dom: typeof document = dokumenAsli;
const judulJendela: typeof window["judul"] = "Dokumen Tiruan";

console.log(`  akar        : <${dom.akar.tag} id="${dom.akar.id}">`);
console.log(`  judul       : ${judulJendela}`);
console.log(`  api         : ${Object.keys(dokumenAsli).sort().join(", ")}`);

// -----------------------------------------------------------------------------
// 4. Query bertipe dan penanganan `null`
// -----------------------------------------------------------------------------
// `cari` mengembalikan `ElemenTiruan | null`. Pengecek tipe memaksa kita
// menangani `null` sebelum memakai hasilnya — ini alasan utama memakai tipe DOM.
console.log("\n=== 4. Query & narrow ===");

const judul = dom.buat("h1", "judul");
judul.setTeks("Belajar DOM Types");
judul.tambahKelas("utama");
judul.tambahKelas("judul");
dom.akar.tambah(judul);

const ketemu = dom.cari("judul");
const tidakAda = dom.cari("tidak-ada");

if (ketemu === null) {
  console.log("  pencarian   : elemen tidak ditemukan");
} else {
  console.log(`  ditemukan   : <${ketemu.tag} id="${ketemu.id}"> "${ketemu.teks}"`);
  console.log(`  kelas       : ${[...ketemu.kelas].sort().join(", ")}`);
}
console.log(`  null aman   : ${tidakAda === null}`);
console.log(`  anak akar   : ${dom.akar.anak.map((a) => a.id).sort().join(", ")}`);

// -----------------------------------------------------------------------------
// 5. Event tiruan dengan union type
// -----------------------------------------------------------------------------
// Event DOM juga bisa dimodelkan sebagai discriminated union. Handler menerima
// union, lalu menyaring memakai `switch` pada field `tipe`.
console.log("\n=== 5. Event tiruan ===");

type EventTiruan =
  | { readonly tipe: "klik"; readonly target: ElemenTiruan }
  | { readonly tipe: "input"; readonly target: ElemenTiruan; readonly nilai: string };

function tangani(ev: EventTiruan): string {
  switch (ev.tipe) {
    case "klik":
      return `klik pada #${ev.target.id}`;
    case "input":
      return `input #${ev.target.id} = "${ev.nilai}"`;
  }
}

const events: EventTiruan[] = [
  { tipe: "klik", target: judul },
  { tipe: "input", target: judul, nilai: "teks baru" },
];
console.log(events.map(tangani).sort().map((s) => `  - ${s}`).join("\n"));

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Tambahkan `declare const localStorage: { getItem(k: string): string | null }`
//               lalu buat objek tiruannya dan cetak hasil `getItem("tema")`.
// 2. [Mudah]    Perluas `ElemenTiruan` dengan `readonly atribut: Record<string, string>`
//               dan isi dengan pasangan kunci/nilai di `buatElemen`.
// 3. [Sedang]   Tulis `cariSemua(kelas: string): ElemenTiruan[]` di `DokumenTiruan`,
//               implementasikan dengan filter bersarang, lalu urutkan hasilnya.
// 4. [Sedang]   Tambahkan varian event `"keyboard"` dengan field `kataKunci`, lalu
//               perluas `tangani` dan pastikan semua cabang mengembalikan string.
// 5. [Tantangan] Buat deklarasi `declare module "api-eksternal"` lengkap dengan
//               `export function ambil(): Promise<string>`, lalu tunjukkan bahwa
//               deklarasi itu hilang setelah type stripping dan file tetap jalan.
// =============================================================================
