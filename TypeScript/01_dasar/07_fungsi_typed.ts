/*
 * =============================================================================
 * MATERI 07 - FUNGSI BERTIPE
 * =============================================================================
 *
 * PRASYARAT : materi 06 (union & literal type)
 * ESTIMASI  : 35 menit
 * FILE      : 01_dasar/07_fungsi_typed.ts
 *
 * PETA BAGIAN:
 *   1. Parameter dan return type
 *   2. Parameter optional dan default
 *   3. Rest parameter dan callback
 *   4. Function overload
 *   5. Fungsi sebagai nilai
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 01_dasar/07_fungsi_typed.ts
 *
 * CATATAN:
 *   Anotasi fungsi ditulis setelah daftar parameter: `function f(a: T): U`.
 *   Overload hanya terdiri dari deklarasi tipe; implementasinya tetap satu.
 *   Semua itu erased, jadi tidak mengubah perilaku saat dijalankan node.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. Parameter dan return type
// -----------------------------------------------------------------------------
// Beri tipe setiap parameter dan nilai kembalian. Ini membuat kontrak fungsi
// jelas dan salah pemakaian bisa terdeteksi sebelum program jalan.
function luasPersegi(sisi: number): number {
    return sisi * sisi;
}

function sapa(nama: string): string {
    return `Halo, ${nama}!`;
}

console.log("=== 1. Parameter & return ===");
console.log("  " + sapa("Budi"));
console.log("  luas sisi 4 :", luasPersegi(4));

// -----------------------------------------------------------------------------
// 2. Parameter optional dan default
// -----------------------------------------------------------------------------
// Tanda `?` membuat parameter boleh tidak dikirim (nilainya undefined).
// Nilai default dipakai bila argumen tidak diberikan atau bernilai undefined.
function salam(nama: string, sapaan: string = "Halo"): string {
    return `${sapaan}, ${nama}!`;
}

function potong(teks: string, batas?: number): string {
    if (batas === undefined) {
        return teks;
    }
    return teks.slice(0, batas);
}

console.log("\n=== 2. Optional & default ===");
console.log("  " + salam("Sari"));
console.log("  " + salam("Sari", "Selamat pagi"));
console.log("  potong      :", potong("TypeScript menyenangkan", 10));
console.log("  utuh        :", potong("TypeScript"));

// -----------------------------------------------------------------------------
// 3. Rest parameter dan callback
// -----------------------------------------------------------------------------
// Rest parameter `...nilai: number[]` mengumpulkan argumen menjadi array.
// Callback juga bisa bertipe, sehingga bentuk argumennya jelas.
function jumlahkan(...nilai: number[]): number {
    return nilai.reduce((total, n) => total + n, 0);
}

function urutkan(data: string[], bandingkan: (a: string, b: string) => number): string[] {
    return [...data].sort(bandingkan);
}

console.log("\n=== 3. Rest & callback ===");
console.log("  jumlah  :", jumlahkan(2, 4, 6, 8));
console.log("  urut    :", urutkan(["Budi", "Ana", "Cici"], (a, b) => a.localeCompare(b)).join(", "));

// -----------------------------------------------------------------------------
// 4. Function overload
// -----------------------------------------------------------------------------
// Overload memberi beberapa tanda tangan untuk satu implementasi. Pemanggil
// melihat daftar tanda tangan, sedangkan runtime tetap menjalankan satu fungsi.
function format(nilai: number): string;
function format(nilai: string): string;
function format(nilai: number | string): string {
    if (typeof nilai === "number") {
        return nilai.toFixed(2);
    }
    return nilai.toUpperCase();
}

console.log("\n=== 4. Overload ===");
console.log("  angka :", format(7));
console.log("  teks  :", format("halo"));

// -----------------------------------------------------------------------------
// 5. Fungsi sebagai nilai
// -----------------------------------------------------------------------------
// Tipe fungsi ditulis `(parameter: T) => U`. Arrow function yang disimpan
// dalam variabel bisa diberi anotasi seperti nilai lainnya.
type Operasi = (a: number, b: number) => number;

const tambah: Operasi = (a, b) => a + b;
const kali: Operasi = (a, b) => a * b;

function hitung(a: number, b: number, op: Operasi): number {
    return op(a, b);
}

console.log("\n=== 5. Fungsi sebagai nilai ===");
console.log("  6 + 4 =", hitung(6, 4, tambah));
console.log("  6 * 4 =", hitung(6, 4, kali));

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat fungsi `kali(a: number, b: number): number`, lalu cetak
//               hasil kali(3, 5).
// 2. [Mudah]    Buat fungsi `ucap(nama: string, pembuka: string = "Hai")`
//               yang mengembalikan sapaan, lalu cetak dua pemanggilannya.
// 3. [Sedang]   Buat fungsi `rata(...nilai: number[]): number` yang menghitung
//               rata-rata, lalu cetak hasil untuk 4, 6, dan 8.
// 4. [Sedang]   Buat overload `gabung(a: string, b: string): string` dan
//               `gabung(a: number, b: number): number`, dengan satu
//               implementasi, lalu cetak kedua hasilnya.
// 5. [Tantangan] Buat type `Transformasi = (s: string) => string`, lalu
//               tulis dua fungsi bertipe itu (misalnya uppercase dan reverse)
//               dan terapkan keduanya pada "typescript".
// =============================================================================
