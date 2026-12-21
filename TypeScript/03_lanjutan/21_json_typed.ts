/*
 * =============================================================================
 * MATERI 21 - JSON BERTIPE
 * =============================================================================
 *
 * PRASYARAT : materi 08 (narrowing & type guard) & materi 15 (assertion)
 * ESTIMASI  : 45 menit
 * FILE      : 03_lanjutan/21_json_typed.ts
 *
 * PETA BAGIAN:
 *   1. JSON.parse mengembalikan `any`
 *   2. Type guard untuk memeriksa bentuk data
 *   3. Fungsi parse yang aman
 *   4. JSON.stringify & satisfies
 *   5. Pipeline validasi beberapa data
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 03_lanjutan/21_json_typed.ts
 *
 * CATATAN:
 *   `JSON.parse` dinyatakan mengembalikan `any` oleh library standar. Itu
 *   berarti compiler tidak membantu di sini. Solusinya: simpan hasilnya ke
 *   `unknown`, lalu periksa bentuknya dengan type guard sebelum dipakai.
 * =============================================================================
 */

type Pengguna = {
    id: number;
    nama: string;
    aktif: boolean;
};

// -----------------------------------------------------------------------------
// 1. JSON.parse mengembalikan `any`
// -----------------------------------------------------------------------------
// Karena hasilnya `any`, salah ketik nama field TIDAK dilaporkan `tsc`.
// Di bawah terlihat bahwa `nma` (typo) tetap bisa diakses dan hasilnya undefined.
console.log("=== 1. JSON.parse ===");
const hasilParse = JSON.parse('{"id": 1, "nama": "Budi", "aktif": true}');
console.log("  typeof hasil   :", typeof hasilParse);
console.log("  nama           :", hasilParse.nama);
console.log("  salah ketik nma:", hasilParse.nma);
console.log("  -> `any` tidak memberi perlindungan saat compile");

// -----------------------------------------------------------------------------
// 2. Type guard untuk memeriksa bentuk data
// -----------------------------------------------------------------------------
// Guard mengecek nilai asli saat runtime, lalu memberi tahu compiler bahwa
// nilai itu adalah `Pengguna` jika fungsi mengembalikan true.
function adalahPengguna(nilai: unknown): nilai is Pengguna {
    if (typeof nilai !== "object" || nilai === null) {
        return false;
    }
    const objek = nilai as Record<string, unknown>;
    return typeof objek.id === "number"
        && typeof objek.nama === "string"
        && typeof objek.aktif === "boolean";
}

console.log("\n=== 2. Type guard ===");
const contoh: unknown = { id: 2, nama: "Sari", aktif: true };
console.log("  objek valid :", adalahPengguna(contoh));
console.log("  array       :", adalahPengguna([1, 2, 3]));
console.log("  null        :", adalahPengguna(null));
console.log("  field kurang:", adalahPengguna({ id: 3, nama: "Andi" }));

// -----------------------------------------------------------------------------
// 3. Fungsi parse yang aman
// -----------------------------------------------------------------------------
// Simpan hasil parse ke `unknown`, tangani JSON rusak dengan try/catch, lalu
// kembalikan `null` kalau bentuknya tidak sesuai.
function parsePengguna(teks: string): Pengguna | null {
    let nilai: unknown;
    try {
        nilai = JSON.parse(teks) as unknown;
    } catch {
        return null;
    }
    return adalahPengguna(nilai) ? nilai : null;
}

console.log("\n=== 3. Parsing aman ===");
const valid = parsePengguna('{"id": 3, "nama": "Andi", "aktif": true}');
const tipeSalah = parsePengguna('{"id": "tiga", "nama": "Andi", "aktif": true}');
const jsonRusak = parsePengguna("{ ini bukan json }");
console.log("  valid     :", valid ? `${valid.id}:${valid.nama}` : "null");
console.log("  tipe salah:", tipeSalah);
console.log("  json rusak:", jsonRusak);

// -----------------------------------------------------------------------------
// 4. JSON.stringify & satisfies
// -----------------------------------------------------------------------------
// `satisfies` mengecek objek terhadap `Pengguna` tanpa mengubah tipe hasilnya.
// `JSON.stringify` mengubah objek menjadi teks yang bisa diparse lagi.
console.log("\n=== 4. JSON.stringify ===");
const keluar = { id: 4, nama: "Dewi", aktif: false } satisfies Pengguna;
const teks = JSON.stringify(keluar);
console.log("  teks :", teks);
console.log("  balik:", JSON.stringify(parsePengguna(teks)));

// -----------------------------------------------------------------------------
// 5. Pipeline validasi beberapa data
// -----------------------------------------------------------------------------
// Guard yang sama dipakai ulang lewat `filter` supaya array hasil benar-benar
// bertipe `Pengguna[]`.
const kandidat: unknown[] = [
    { id: 5, nama: "Eka", aktif: true },
    { id: 6, nama: 123, aktif: true },
    { id: 7, nama: "Fajar", aktif: false },
];

const validSemua = kandidat.filter((x): x is Pengguna => adalahPengguna(x));
console.log("\n=== 5. Pipeline validasi ===");
console.log("  lolos  :", validSemua.map((p) => p.nama).join(", "));
console.log("  ditolak:", kandidat.length - validSemua.length);

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Parse string '{"nama": "Budi"}' dengan JSON.parse, lalu cetak
//               `typeof`-nya dan jelaskan kenapa tipe hasilnya `any`.
// 2. [Mudah]    Buat type `{ skor: number }`, lalu tulis type guard sederhana
//               yang memeriksa `typeof objek.skor === "number"`.
// 3. [Sedang]   Tulis `function parseSkor(s: string): number | null` yang
//               mengembalikan null untuk JSON rusak atau field `skor` bukan
//               number. Uji dengan tiga string contoh.
// 4. [Sedang]   Buat objek `{ id: 1, nama: "A" } satisfies { id: number; nama: string }`,
//               lalu stringify dan parse kembali dengan guard buatan Anda.
// 5. [Tantangan] Buat array `unknown[]` berisi lima kandidat (tiga valid, dua
//               invalid). Saring dengan type predicate, urutkan berdasarkan
//               `id`, lalu cetak nama yang lolos dan jumlah yang ditolak.
// =============================================================================
