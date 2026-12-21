/*
 * =============================================================================
 * MATERI 08 - NARROWING & TYPE GUARD
 * =============================================================================
 *
 * PRASYARAT : materi 07 (fungsi bertipe)
 * ESTIMASI  : 35 menit
 * FILE      : 01_dasar/08_narrowing_guard.ts
 *
 * PETA BAGIAN:
 *   1. Narrowing dengan typeof
 *   2. Truthiness dan operator in
 *   3. Narrowing dengan instanceof
 *   4. Type guard buatan sendiri
 *   5. Narrowing union bermarker
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 01_dasar/08_narrowing_guard.ts
 *
 * CATATAN:
 *   Narrowing berarti mempersempit tipe yang luas menjadi lebih spesifik
 *   lewat pemeriksaan runtime. `unknown` adalah tipe aman untuk data dari
 *   luar: harus dipersempit dulu sebelum dipakai.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. Narrowing dengan typeof
// -----------------------------------------------------------------------------
// Operator `typeof` membantu memilih cabang untuk tipe primitif. Di dalam
// cabang itu, TypeScript tahu tipe variabelnya sudah lebih sempit.
function duakan(nilai: string | number): string | number {
    if (typeof nilai === "string") {
        return nilai.repeat(2);
    }
    return nilai * 2;
}

console.log("=== 1. typeof ===");
console.log("  teks :", duakan("ha"));
console.log("  angka:", duakan(21));

// -----------------------------------------------------------------------------
// 2. Truthiness dan operator in
// -----------------------------------------------------------------------------
// Pemeriksaan `if (nilai)` membuang null/undefined/string kosong. Operator
// `in` mengecek keberadaan properti, cocok untuk membedakan bentuk objek.
function ringkas(teks: string | undefined): string {
    if (teks) {
        return teks;
    }
    return "(kosong)";
}

type Mobil = { roda: number; merk: string };
type Sepeda = { roda: number; bel: boolean };

function deskripsi(kendaraan: Mobil | Sepeda): string {
    if ("merk" in kendaraan) {
        return `mobil ${kendaraan.merk}`;
    }
    return `sepeda dengan bel=${kendaraan.bel}`;
}

console.log("\n=== 2. Truthiness & in ===");
console.log("  terisi :", ringkas("Ada"));
console.log("  kosong :", ringkas(undefined));
console.log("  " + deskripsi({ roda: 4, merk: "Avanza" }));
console.log("  " + deskripsi({ roda: 2, bel: true }));

// -----------------------------------------------------------------------------
// 3. Narrowing dengan instanceof
// -----------------------------------------------------------------------------
// `instanceof` cocok untuk instance class bawaan seperti Date atau RegExp.
// Di cabang yang benar, anggota khusus class itu jadi bisa diakses.
function jenisNilai(nilai: Date | RegExp | string): string {
    if (nilai instanceof Date) {
        return "tanggal";
    }
    if (nilai instanceof RegExp) {
        return "pola regex";
    }
    return "teks biasa";
}

console.log("\n=== 3. instanceof ===");
console.log("  Date   :", jenisNilai(new Date(0)));
console.log("  RegExp :", jenisNilai(/abc/));
console.log("  string :", jenisNilai("abc"));

// -----------------------------------------------------------------------------
// 4. Type guard buatan sendiri
// -----------------------------------------------------------------------------
// Fungsi yang mengembalikan `x is T` disebut type guard. Di dalamnya kita
// memeriksa bentuk nilai, lalu TypeScript mempercayai hasilnya di pemanggil.
type Pengguna = { nama: string };

function isPengguna(nilai: unknown): nilai is Pengguna {
    if (typeof nilai !== "object" || nilai === null) {
        return false;
    }
    const calon = nilai as { nama?: unknown };
    return typeof calon.nama === "string";
}

const data: unknown = { nama: "Rani", umur: 25 };
console.log("\n=== 4. Custom type guard ===");
console.log("  terdeteksi:", isPengguna(data));
if (isPengguna(data)) {
    console.log("  nama      :", data.nama);
}
console.log("  angka     :", isPengguna(42));

// -----------------------------------------------------------------------------
// 5. Narrowing union bermarker
// -----------------------------------------------------------------------------
// Penanda literal seperti `ok` memudahkan narrowing dengan if/switch.
// Ini pola yang sama dengan discriminated union di materi 06.
type Hasil = { ok: true; nilai: number } | { ok: false; pesan: string };

function ambil(h: Hasil): string {
    return h.ok ? `nilainya ${h.nilai}` : `error: ${h.pesan}`;
}

console.log("\n=== 5. Union bermarker ===");
console.log("  " + ambil({ ok: true, nilai: 42 }));
console.log("  " + ambil({ ok: false, pesan: "gagal" }));

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat fungsi `tigaKali(n: string | number)` yang mengulang
//               teks tiga kali atau mengalikan angka dengan tiga.
// 2. [Mudah]    Buat fungsi `isi(teks?: string)` yang mengembalikan "(kosong)"
//               bila tidak ada isi, memakai pengecekan truthiness.
// 3. [Sedang]   Buat union `{ tipe: "buku"; halaman: number } |
//               { tipe: "video"; menit: number }`, lalu persempit dengan `in`.
// 4. [Sedang]   Tulis type guard `isArrayOfString(x: unknown): x is string[]`
//               yang mengecek Array.isArray dan typeof tiap elemen.
// 5. [Tantangan] Buat fungsi `parseAman(input: unknown): number` yang
//               mengembalikan angka bila input number, string angka, atau 0
//               untuk sisanya. Pakai typeof dan Number() dengan aman.
// =============================================================================
