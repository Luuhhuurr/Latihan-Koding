/*
 * =============================================================================
 * MATERI 32 - PUSTAKA TIPED: MAP, FILTER, GROUPBY GENERIK
 * =============================================================================
 *
 * PRASYARAT : materi 09 (generics), 10 (utility type), 16 (mapped type),
 *             24 (keyof & indexed access)
 * ESTIMASI  : 50 menit
 * FILE      : 03_lanjutan/32_pustaka_tiped.ts
 *
 * PETA BAGIAN:
 *   1. Fungsi generik `peta` dan `filter`
 *   2. `reduce` dengan tipe akumulator
 *   3. `groupBy` dengan `Record<K, T[]>`
 *   4. `uniq`, `chunk`, dan `sortBy`
 *   5. Merangkai pipeline dan mencetak hasil terurut
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 03_lanjutan/32_pustaka_tiped.ts
 *
 * CATATAN:
 *   Pustaka kecil ini sengaja ditulis di dalam satu file agar mandiri — tidak
 *   ada paket npm. Semua fungsi menerima `readonly T[]`, mengembalikan array
 *   baru, dan tidak memutasi input. Kunci object hasil `groupBy` selalu diurutkan
 *   sebelum dicetak supaya keluarannya deterministik.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. `peta` dan `filter` generik
// -----------------------------------------------------------------------------
// Generics menghubungkan tipe input dengan tipe output. Di sini `U` boleh beda
// dari `T`, sehingga `peta` bisa mengubah bentuk elemen tanpa kehilangan tipe.
console.log("=== 1. peta & filter generik ===");

function peta<T, U>(data: readonly T[], fn: (item: T, indeks: number) => U): U[] {
  return data.map(fn);
}

function filter<T>(data: readonly T[], pred: (item: T) => boolean): T[] {
  return data.filter(pred);
}

const bilangan: readonly number[] = [3, 1, 4, 1, 5];
const teks: string[] = peta(bilangan, (n) => `n=${n}`);
const ganjil: number[] = filter(bilangan, (n) => n % 2 === 1);

console.log(`  bilangan : [${bilangan.join(", ")}]`);
console.log(`  peta     : [${teks.join(", ")}]`);
console.log(`  filter   : [${ganjil.join(", ")}]`);
console.log("  jaminan  : array asli tidak diubah");

// -----------------------------------------------------------------------------
// 2. `reduce` dengan akumulator bertipe
// -----------------------------------------------------------------------------
// Tipe akumulator ditulis eksplisit sebagai parameter generik kedua supaya
// `reduce` tidak menyimpulkan `never` saat awalnya adalah objek kosong.
console.log("\n=== 2. reduce bertipe ===");

function jumlahkan<T>(data: readonly T[], nilai: (item: T) => number): number {
  return data.reduce<number>((akum, item) => akum + nilai(item), 0);
}

type Prioritas = "tinggi" | "sedang" | "rendah";

interface Tugas {
  readonly id: number;
  readonly judul: string;
  readonly prioritas: Prioritas;
  readonly selesai: boolean;
}

const tugas: readonly Tugas[] = [
  { id: 3, judul: "Tulis test", prioritas: "tinggi", selesai: false },
  { id: 1, judul: "Baca materi", prioritas: "sedang", selesai: true },
  { id: 5, judul: "Rapikan kode", prioritas: "tinggi", selesai: false },
  { id: 2, judul: "Minum kopi", prioritas: "rendah", selesai: true },
  { id: 4, judul: "Commit", prioritas: "sedang", selesai: false },
];

console.log(`  total id : ${jumlahkan(tugas, (t) => t.id)}`);
console.log(`  selesai  : ${filter(tugas, (t) => t.selesai).length} dari ${tugas.length}`);

// -----------------------------------------------------------------------------
// 3. groupBy dengan Record<K, T[]>
// -----------------------------------------------------------------------------
// `K extends PropertyKey` membatasi kunci menjadi string/number/symbol. Kita
// mengembalikan `Record<K, T[]>`, jadi `hasil["tinggi"]` bertipe `Tugas[]`.
console.log("\n=== 3. groupBy ===");

function groupBy<T, K extends PropertyKey>(
  data: readonly T[],
  kunci: (item: T) => K,
): Record<K, T[]> {
  const hasil = {} as Record<K, T[]>;
  for (const item of data) {
    const k = kunci(item);
    (hasil[k] ??= []).push(item);
  }
  return hasil;
}

const kelompok = groupBy(tugas, (t) => t.prioritas);
const urutanGrup = Object.keys(kelompok).sort();

for (const k of urutanGrup) {
  const anggota = kelompok[k as Prioritas].map((t) => t.judul).sort();
  console.log(`  ${k.padEnd(7)}: ${anggota.join(", ")}`);
}
console.log(`  jumlah grup : ${urutanGrup.length}`);

// -----------------------------------------------------------------------------
// 4. uniq, chunk, dan sortBy
// -----------------------------------------------------------------------------
// `uniq` memakai `Set` lalu mengembalikan array baru. `chunk` memotong menjadi
// bagian-bagian berukuran tetap. `sortBy` menyalin dulu agar input tidak mutable.
console.log("\n=== 4. uniq, chunk, sortBy ===");

function uniq<T>(data: readonly T[]): T[] {
  return [...new Set(data)];
}

function chunk<T>(data: readonly T[], ukuran: number): T[][] {
  if (ukuran <= 0) throw new Error("ukuran harus positif");
  const hasil: T[][] = [];
  for (let i = 0; i < data.length; i += ukuran) hasil.push(data.slice(i, i + ukuran));
  return hasil;
}

function sortBy<T, K extends string | number>(
  data: readonly T[],
  kunci: (item: T) => K,
): T[] {
  return [...data].sort((a, b) => {
    const ka = kunci(a);
    const kb = kunci(b);
    if (ka < kb) return -1;
    if (ka > kb) return 1;
    return 0;
  });
}

const angka: readonly number[] = [3, 1, 4, 1, 5, 9, 2, 6];
console.log(`  uniq  : [${uniq(angka).sort((a, b) => a - b).join(", ")}]`);
console.log(`  chunk : ${JSON.stringify(chunk([1, 2, 3, 4, 5], 2))}`);
console.log(
  `  sortBy: [${sortBy(tugas, (t) => t.judul).map((t) => t.judul).join(", ")}]`,
);

// -----------------------------------------------------------------------------
// 5. Merangkai pipeline
// -----------------------------------------------------------------------------
// Pipeline = beberapa fungsi kecil dipanggil berurutan. Karena tiap fungsi
// mengembalikan array baru, tipe tetap jelas di setiap tahap.
console.log("\n=== 5. Pipeline ===");

const selesai = filter(tugas, (t) => t.selesai);
const ringkasan = peta(sortBy(selesai, (t) => t.id), (t) => `#${t.id} ${t.judul}`);

console.log(ringkasan.map((s) => `  ${s}`).join("\n"));
console.log(`  hasil : ${ringkasan.length} tugas selesai (diurutkan berdasarkan id)`);
console.log("  pola  : filter -> sortBy -> peta, semua bertipe & murni");

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Tambahkan fungsi `terakhir<T>(data: readonly T[]): T | undefined`
//               bertipe generik, lalu cetak elemen terakhir `bilangan`.
// 2. [Mudah]    Pakai `peta` untuk mengubah setiap `Tugas` menjadi `${id}:${judul}`
//               dan cetak hasilnya setelah diurutkan.
// 3. [Sedang]   Tulis `countBy<T, K extends PropertyKey>(data, kunci): Record<K, number>`
//               dan tampilkan jumlah tugas per `prioritas`.
// 4. [Sedang]   Buat `flatMapTiped<T, U>(data: readonly T[], fn: (x: T) => readonly U[])`
//               lalu gunakan untuk memecah kalimat menjadi kata-kata.
// 5. [Tantangan] Tulis `pipe<T>(...fns: Array<(x: T) => T>)` yang menggabungkan
//               beberapa transformer bertipe identik, lalu terapkan ke array
//               dan pastikan hasil akhir tetap terurut.
// =============================================================================
