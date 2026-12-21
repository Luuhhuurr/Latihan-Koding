/*
 * =============================================================================
 * MATERI 11 - CLASS BERTIPE
 * =============================================================================
 *
 * PRASYARAT : materi 10 (utility types dasar)
 * ESTIMASI  : 35 menit
 * FILE      : 02_struktur/11_class_typed.ts
 *
 * PETA BAGIAN:
 *   1. Field dan method bertipe
 *   2. Constructor tanpa parameter property
 *   3. public, private, protected, readonly
 *   4. Getter dan setter
 *   5. Anggota static
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 02_struktur/11_class_typed.ts
 *
 * CATATAN:
 *   Class adalah fitur JavaScript, jadi class tetap ada saat runtime. Yang
 *   dibuang hanyalah anotasi tipe dan modifier akses. DILARANG menulis
 *   `constructor(public x: T)` karena parameter property butuh kode runtime.
 *   Deklarasikan field biasa lalu isi di dalam constructor.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. Field dan method bertipe
// -----------------------------------------------------------------------------
// Field diberi tipe seperti variabel. Method ditulis seperti fungsi, dengan
// tipe parameter dan tipe kembalian.
class Buku {
    judul: string;
    halaman: number;

    constructor(judul: string, halaman: number) {
        this.judul = judul;
        this.halaman = halaman;
    }

    ringkas(): string {
        return `${this.judul} (${this.halaman} halaman)`;
    }
}

console.log("=== 1. Field & method ===");
const buku = new Buku("Laskar Pelangi", 528);
console.log("  judul  :", buku.judul);
console.log("  ringkas:", buku.ringkas());

// -----------------------------------------------------------------------------
// 2. Constructor tanpa parameter property
// -----------------------------------------------------------------------------
// Parameter property dilarang karena type stripping tidak bisa mengubahnya
// menjadi `this.sisi = sisi`. Tulis field lalu lakukan penugasan sendiri.
class Persegi {
    sisi: number;

    constructor(sisi: number) {
        this.sisi = sisi;
    }

    luas(): number {
        return this.sisi ** 2;
    }
}

console.log("\n=== 2. Constructor aman ===");
const persegi = new Persegi(4);
console.log("  luas:", persegi.luas());
console.log("  SALAH: constructor(public sisi: number) -> tidak bisa di-strip");
console.log("  BENAR: field `sisi` + `this.sisi = sisi` di constructor");

// -----------------------------------------------------------------------------
// 3. public, private, protected, readonly
// -----------------------------------------------------------------------------
// `public` boleh diakses dari mana saja, `private` hanya di dalam class,
// `protected` juga di subclass, dan `readonly` hanya boleh diisi sekali.
// Modifier ini erased, jadi bukan pengaman runtime.
class Akun {
    readonly id: number;
    public nama: string;
    private saldo: number;
    protected limit: number;

    constructor(id: number, nama: string, saldo: number, limit: number) {
        this.id = id;
        this.nama = nama;
        this.saldo = saldo;
        this.limit = limit;
    }

    setor(nominal: number): number {
        this.saldo += nominal;
        return this.saldo;
    }

    sisaLimit(): number {
        return this.limit - this.saldo;
    }
}

const akun = new Akun(1, "Rani", 100, 500);
console.log("\n=== 3. Modifier akses ===");
console.log("  id        :", akun.id);
console.log("  nama      :", akun.nama);
console.log("  setor 50  :", akun.setor(50));
console.log("  sisa limit:", akun.sisaLimit());
// akun.saldo = 0; // error saat dicek tsc

// -----------------------------------------------------------------------------
// 4. Getter dan setter
// -----------------------------------------------------------------------------
// Getter dibaca seperti properti, setter dipanggil saat properti diisi.
// Ini tempat yang baik untuk validasi nilai sebelum disimpan.
class Suhu {
    private _celsius: number;

    constructor(celsius: number) {
        this._celsius = celsius;
    }

    get celsius(): number {
        return this._celsius;
    }

    set celsius(nilai: number) {
        this._celsius = Math.max(nilai, -273);
    }

    get fahrenheit(): number {
        return this._celsius * 9 / 5 + 32;
    }
}

const suhu = new Suhu(100);
console.log("\n=== 4. Getter & setter ===");
console.log("  awal       :", suhu.celsius, "C =", suhu.fahrenheit, "F");
suhu.celsius = -300;
console.log("  setelah set:", suhu.celsius, "C (dibatasi -273)");

// -----------------------------------------------------------------------------
// 5. Anggota static
// -----------------------------------------------------------------------------
// Anggota static milik class, bukan milik instance. Dipanggil lewat nama
// class, misalnya untuk konstanta atau fungsi pembuat objek.
class Konversi {
    static readonly METER_PER_KM = 1000;

    static keMeter(km: number): number {
        return km * Konversi.METER_PER_KM;
    }
}

console.log("\n=== 5. Anggota static ===");
console.log("  2 km =", Konversi.keMeter(2), "meter");
console.log("  konstanta =", Konversi.METER_PER_KM);

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat class `Mobil` dengan field `merk: string` dan method
//               `suara(): string`, lalu buat satu objek dan cetak suaranya.
// 2. [Mudah]    Buat class `Lingkaran` dengan field `jari: number` dan method
//               `luas(): number`, lalu cetak luas untuk jari 3 (gunakan
//               toFixed(2)).
// 3. [Sedang]   Ubah contoh `Akun` di atas: tambahkan method `tarik(n)` yang
//               mengurangi saldo, lalu cetak saldo setelah dua transaksi.
// 4. [Sedang]   Buat class dengan field private `_persen`, getter `persen`,
//               dan setter yang membatasi nilai antara 0 sampai 100.
// 5. [Tantangan] Buat class `Penghitung` dengan field static `total` dan
//               method static `tambah()`. Buat tiga instance, lalu cetak
//               nilai total untuk membuktikan field static dibagi bersama.
// =============================================================================
