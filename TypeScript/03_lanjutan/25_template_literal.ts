/*
 * =============================================================================
 * MATERI 25 - TEMPLATE LITERAL TYPE
 * =============================================================================
 *
 * PRASYARAT : materi 06 (union & literal)
 * ESTIMASI  : 35 menit
 * FILE      : 03_lanjutan/25_template_literal.ts
 *
 * PETA BAGIAN:
 *   1. Template literal type itu pola string
 *   2. Menggabungkan union di dalam pola
 *   3. infer untuk menangkap bagian pola
 *   4. Membuat rute API bertipe
 *   5. Batasan saat runtime
 *   +  Latihan
 *
 * CARA MENJALANKAN:
 *   node 03_lanjutan/25_template_literal.ts
 *
 * CATATAN:
 *   Tipe ini hanya membatasi string saat penulisan kode. Nilai yang dicetak
 *   tetap string biasa; template literal type tidak mengubah runtime.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. Pola string sebagai tipe
// -----------------------------------------------------------------------------
console.log("=== 1. Pola dasar ===");
type Rute = `/api/${string}`;
type KelasTombol = `btn-${"primary" | "danger"}`;

const rute: Rute = "/api/buku";
const kelas: KelasTombol = "btn-primary";
console.log(`  rute  : ${rute}`);
console.log(`  kelas : ${kelas}`);
// const salah: Rute = "/buku"; // error: tidak diawali /api/

// -----------------------------------------------------------------------------
// 2. Union di dalam pola
// -----------------------------------------------------------------------------
console.log("\n=== 2. Kombinasi union ===");
type Metode = "GET" | "POST";
type Aksi = `${Metode}_${"Buku" | "Penulis"}`;
const aksi: Aksi[] = ["GET_Buku", "POST_Buku", "GET_Penulis", "POST_Penulis"];
aksi.sort().forEach((a) => console.log(`  ${a}`));

// -----------------------------------------------------------------------------
// 3. infer menangkap bagian pola
// -----------------------------------------------------------------------------
console.log("\n=== 3. infer ===");
type AmbilId<T> = T extends `item-${infer Id}` ? Id : never;
type Id = AmbilId<"item-42">; // "42"

const id: Id = "42";
console.log(`  id tertangkap: ${id}`);

// -----------------------------------------------------------------------------
// 4. Rute API bertipe
// -----------------------------------------------------------------------------
console.log("\n=== 4. Rute bertipe ===");
type Entitas = "buku" | "penulis";
type RuteApi = `/${Entitas}/${string}`;

function buatRute(entitas: Entitas, id: string): RuteApi {
  return `/${entitas}/${id}`;
}

console.log(" ", buatRute("buku", "1"));
console.log(" ", buatRute("penulis", "7"));

// -----------------------------------------------------------------------------
// 5. Runtime tetap string
// -----------------------------------------------------------------------------
console.log("\n=== 5. Runtime ===");
const pola: RuteApi = buatRute("buku", "3");
console.log("  tipe pola : RuteApi (hanya saat compile)");
console.log("  nilai     :", pola);
console.log("  typeof    :", typeof pola);

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat tipe `Warna = `bg-${"merah" | "biru"}`` dan dua nilai.
// 2. [Mudah]    Buat tipe `V1 = `v1/${string}`` dan cetak dua rute contoh.
// 3. [Sedang]   Buat tipe `Pasangan = `${Entitas}-${Entitas}`` dan tampilkan
//               semua kombinasi dengan array literal.
// 4. [Sedang]   Pakai `infer` untuk mengambil bagian setelah `user:` pada
//               `user:42`.
// 5. [Tantangan] Gabungkan dengan keyof (materi 24): buat tipe
//               `Getter = `get_${keyof Buku}`` dan tulis fungsi yang menerima
//               hanya getter yang valid.
// =============================================================================
