/*
 * =============================================================================
 * MATERI 15 - ASSERTION & SATISFIES
 * =============================================================================
 *
 * PRASYARAT : materi 03 (tipe primitif) & materi 04 (type vs interface)
 * ESTIMASI  : 40 menit
 * FILE      : 02_struktur/15_assertion_satisfies.ts
 *
 * PETA BAGIAN:
 *   1. Apa itu type assertion
 *   2. `as` dan bentuk `<T>` yang tidak erasable
 *   3. `satisfies`: memeriksa tanpa mengubah tipe
 *   4. `as const`: literal & readonly
 *   5. Double assertion dan bahayanya
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 02_struktur/15_assertion_satisfies.ts
 *
 * CATATAN:
 *   Assertion hanya meyakinkan compiler; nilai saat runtime tidak berubah.
 *   Node 24 type strip menolak bentuk `<T>nilai`, jadi pakai `nilai as T`.
 *   `satisfies` mengecek kecocokan tanpa melebarkan (widen) tipe hasil,
 *   sehingga informasi literal tetap tersimpan.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. Apa itu type assertion
// -----------------------------------------------------------------------------
// Kadang kita tahu lebih banyak daripada compiler. Assertion mengatakan
// "percayakan aku, nilai ini bertipe X" tanpa konversi apa pun di runtime.
console.log("=== 1. Type assertion ===");
const nilai: unknown = "TypeScript";
const sebagaiTeks = nilai as string;
console.log("  nilai asli   :", nilai, `(${typeof nilai})`);
console.log("  setelah as   :", sebagaiTeks.toUpperCase());

// -----------------------------------------------------------------------------
// 2. `as` dan bentuk `<T>` yang tidak erasable
// -----------------------------------------------------------------------------
// Cara modern: `nilai as T`. Cara lama: `<T>nilai` — DITOLAK oleh mode strip
// Node 24, jadi hanya disebut di komentar ini, tidak dipakai sebagai kode.
console.log("\n=== 2. Bentuk assertion ===");
const data: string | number = "123";
const sebagaiString = data as string;
console.log("  `data as string` :", sebagaiString, `(${typeof sebagaiString})`);
console.log("  `<T>nilai`       : tidak didukung type strip; gunakan `nilai as T`");

// -----------------------------------------------------------------------------
// 3. `satisfies`: memeriksa tanpa mengubah tipe
// -----------------------------------------------------------------------------
// `satisfies Konfigurasi` mengecek objek terhadap tipe itu, TAPI hasilnya
// tetap tipe objek aslinya. Bandingkan dengan `: Konfigurasi` yang melebarkan
// `mode` menjadi string biasa.
type Konfigurasi = {
    host: string;
    port: number;
    mode?: "dev" | "prod";
};

const konf = {
    host: "localhost",
    port: 8080,
    mode: "dev",
} satisfies Konfigurasi;

console.log("\n=== 3. satisfies ===");
console.log("  hasil :", JSON.stringify(konf));
console.log("  mode tetap literal 'dev' (bukan sekadar string) di mata compiler");
// const salah = { host: "localhost", port: "8080" } satisfies Konfigurasi;
// ^ akan dilaporkan `tsc`; di sengaja tidak dijalankan (nilainya tetap string).

// -----------------------------------------------------------------------------
// 4. `as const`: literal & readonly
// -----------------------------------------------------------------------------
// `as const` membuat string/number menjadi literal type dan array/objek menjadi
// readonly. Ini juga hanya info compiler; runtime tetap array/objek biasa.
console.log("\n=== 4. as const ===");
const warna = ["merah", "biru"] as const;
const titik = { x: 1, y: 2 } as const;
console.log("  warna :", warna.join(", "));
console.log("  titik :", JSON.stringify(titik));
console.log("  catatan: readonly mencegah perubahan di `tsc`, bukan mengunci runtime");

// -----------------------------------------------------------------------------
// 5. Double assertion dan bahayanya
// -----------------------------------------------------------------------------
// `x as unknown as T` bisa memaksa tipe apa pun. Karena runtime tidak ikut
// berubah, nilai "number" palsu di bawah tetap sebuah string.
console.log("\n=== 5. Double assertion ===");
const palsu = "21" as unknown as number;
console.log("  dinyatakan : number");
console.log("  typeof asli:", typeof palsu);
console.log("  .toFixed() akan melempar TypeError jika dipanggil di runtime");
const aman = Number("21"); // konversi nyata, bukan sekadar assertion
console.log("  konversi aman:", aman, `(${typeof aman})`);

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Tulis `const kota = "Bandung" as string;` lalu cetak kota dan
//               `typeof`-nya. Jelaskan dengan satu kalimat apa yang diubah
//               assertion.
// 2. [Mudah]    Buat objek `{ host: "127.0.0.1", port: 3000 }` lalu beri
//               `satisfies { host: string; port: number }` dan cetak hasilnya.
// 3. [Sedang]   Bandingkan `const a = { mode: "dev" } as { mode: string }`
//               dengan `const b = { mode: "dev" } satisfies { mode: string }`;
//               jelaskan mana yang tetap menyimpan literal `"dev"`.
// 4. [Sedang]   Buat array `const angka = [1, 2, 3] as const`, cetak isinya,
//               lalu jelaskan kenapa `angka.push(4)` ditolak oleh `tsc`
//               walaupun runtime Array memiliki method push.
// 5. [Tantangan] Buat fungsi `function keAngle(s: string): number` yang
//               mengembalikan `s as unknown as number`, lalu tunjukkan dengan
//               `typeof` bahwa hasilnya tetap string. Perbaiki dengan konversi
//               `Number(s)` dan jelaskan bedanya di komentar singkat.
// =============================================================================
