/*
 * =============================================================================
 * MATERI 06 - UNION & LITERAL TYPE
 * =============================================================================
 *
 * PRASYARAT : materi 05 (array & tuple)
 * ESTIMASI  : 35 menit
 * FILE      : 01_dasar/06_union_literal.ts
 *
 * PETA BAGIAN:
 *   1. Union type
 *   2. Literal type
 *   3. Discriminated union
 *   4. `as const` dan inferred literal
 *   5. Pengecekan tuntas (exhaustive check)
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 01_dasar/06_union_literal.ts
 *
 * CATATAN:
 *   Union `A | B` berarti nilai boleh salah satu dari tipe itu. Literal type
 *   membatasi nilai ke satu atau beberapa nilai tepat, misalnya "utara".
 *   `as const` mengunci nilai dan membuat array/objek menjadi readonly.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. Union type
// -----------------------------------------------------------------------------
// Union dipakai saat satu variabel sah dalam beberapa bentuk. Akses anggota
// harus aman untuk semua kemungkinan, atau harus dipersempit dulu (materi 08).
type Id = string | number;

function cetakId(id: Id): string {
    return `id=${id}`;
}

console.log("=== 1. Union ===");
console.log("  " + cetakId("A-12"));
console.log("  " + cetakId(27));

// -----------------------------------------------------------------------------
// 2. Literal type
// -----------------------------------------------------------------------------
// Literal type adalah union dari nilai-nilai tepat. Ini mencegah salah ketik
// dan memberi daftar pilihan yang jelas di editor.
type Arah = "utara" | "selatan" | "timur" | "barat";

const arah: Arah = "utara";
function lawan(a: Arah): Arah {
    if (a === "utara") return "selatan";
    if (a === "selatan") return "utara";
    if (a === "timur") return "barat";
    return "timur";
}

console.log("\n=== 2. Literal type ===");
console.log("  arah  :", arah);
console.log("  lawan :", lawan(arah));
console.log("  lawan :", lawan("timur"));

// -----------------------------------------------------------------------------
// 3. Discriminated union
// -----------------------------------------------------------------------------
// Pola ini menggabungkan literal type sebagai "penanda" dengan data yang
// berbeda tiap cabang. Cek penanda dulu, baru akses field cabang itu.
type Hasil =
    | { sukses: true; data: string }
    | { sukses: false; pesan: string };

function tampilkan(h: Hasil): string {
    if (h.sukses) {
        return `OK: ${h.data}`;
    }
    return `GAGAL: ${h.pesan}`;
}

const berhasil: Hasil = { sukses: true, data: "tersimpan" };
const gagal: Hasil = { sukses: false, pesan: "jaringan putus" };
console.log("\n=== 3. Discriminated union ===");
console.log("  " + tampilkan(berhasil));
console.log("  " + tampilkan(gagal));

// -----------------------------------------------------------------------------
// 4. as const dan inferred literal
// -----------------------------------------------------------------------------
// Tanpa `as const`, properti objek disimpulkan sebagai string. Dengan
// `as const`, nilainya terkunci literal dan objek menjadi readonly.
const biasa = { mode: "gelap" };
const terkunci = { mode: "gelap" } as const;
const daftar = ["utara", "selatan"] as const;

console.log("\n=== 4. as const ===");
console.log("  biasa.mode   :", biasa.mode);
console.log("  terkunci.mode:", terkunci.mode);
console.log("  daftar       :", JSON.stringify(daftar));
console.log("  daftar[0]    :", daftar[0]);

// -----------------------------------------------------------------------------
// 5. Pengecekan tuntas
// -----------------------------------------------------------------------------
// Bila semua cabang union sudah ditangani, `default` tidak akan terjangkau.
// Menugaskan nilai ke `never` membuat tsc mengingatkan kita kalau ada cabang
// baru yang lupa ditambahkan.
type Segitiga =
    | { jenis: "sama sisi" }
    | { jenis: "sama kaki" }
    | { jenis: "skalene" };

function jumlahSisi(s: Segitiga): number {
    switch (s.jenis) {
        case "sama sisi":
            return 3;
        case "sama kaki":
            return 2;
        case "skalene":
            return 0;
        default: {
            const tuntas: never = s;
            return tuntas;
        }
    }
}

console.log("\n=== 5. Exhaustive check ===");
const contoh: Segitiga[] = [
    { jenis: "sama sisi" },
    { jenis: "sama kaki" },
    { jenis: "skalene" }
];
contoh.forEach((s) => console.log(`  ${s.jenis}: ${jumlahSisi(s)} sisi sama`));

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat type `Kontak = string | number` dan cetak dua nilai
//               contoh dengan label.
// 2. [Mudah]    Buat literal type `Status = "baru" | "proses" | "selesai"`,
//               lalu buat variabel bertipe Status dan cetak nilainya.
// 3. [Sedang]   Buat discriminated union `Respons` dengan penanda `ok` dan
//               field berbeda tiap cabang, lalu tampilkan keduanya.
// 4. [Sedang]   Bandingkan `const a = { role: "admin" }` dengan
//               `const b = { role: "admin" } as const`, lalu jelaskan bedanya
//               dalam komentar.
// 5. [Tantangan] Buat fungsi `labelCuaca(c: Cuaca): string` dengan union
//               `{ kind: "cerah" } | { kind: "hujan"; mm: number }`, lalu
//               tambahkan exhaustive check memakai `never` di cabang default.
// =============================================================================
