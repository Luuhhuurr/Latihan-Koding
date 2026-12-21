/*
 * =============================================================================
 * MATERI 13 - ABSTRACT CLASS vs INTERFACE
 * =============================================================================
 *
 * PRASYARAT : materi 12 (pewarisan)
 * ESTIMASI  : 40 menit
 * FILE      : 02_struktur/13_abstract_interface.ts
 *
 * PETA BAGIAN:
 *   1. Konsep abstract class
 *   2. Abstract method dan method konkret
 *   3. Interface sebagai kontrak
 *   4. implements beberapa interface
 *   5. Memilih abstract class atau interface
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 02_struktur/13_abstract_interface.ts
 *
 * CATATAN:
 *   `abstract` dan `interface` keduanya erased. Abstract class tetap menjadi
 *   class biasa saat runtime, tetapi tsc melarangnya dibuat langsung.
 *   Interface hanya berisi deklarasi: tidak ada field runtime dan tidak ada
 *   method yang bisa dipanggil tanpa implementasi.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. Konsep abstract class
// -----------------------------------------------------------------------------
// Abstract class adalah cetakan yang tidak boleh dibuat objeknya langsung.
// Ia bisa memuat field, constructor, method konkret, dan method abstract.
abstract class Bangun {
    readonly label: string;

    constructor(label: string) {
        this.label = label;
    }

    abstract luas(): number;
}

console.log("=== 1. Abstract class ===");
console.log("  dibuat subclass : Persegi dan Segitiga");
console.log("  larangan        : new Bangun(...) ditolak saat dicek tsc");
// const tidakBisa = new Bangun("x"); // error saat dicek tsc

// -----------------------------------------------------------------------------
// 2. Abstract method dan method konkret
// -----------------------------------------------------------------------------
// Method abstract wajib diimplementasikan subclass. Method konkret sudah
// punya tubuh dan bisa memanggil method abstract lewat `this`.
abstract class Bentuk implements BisaDicetak {
    readonly label: string;

    constructor(label: string) {
        this.label = label;
    }

    abstract luas(): number;

    cetak(): string {
        return `${this.label} = ${this.luas()}`;
    }
}

class Persegi extends Bentuk implements BisaLuas {
    private sisi: number;

    constructor(sisi: number) {
        super("persegi");
        this.sisi = sisi;
    }

    override luas(): number {
        return this.sisi ** 2;
    }
}

console.log("\n=== 2. Method abstract & konkret ===");
const persegi = new Persegi(4);
console.log("  luas  :", persegi.luas());
console.log("  cetak :", persegi.cetak());

// -----------------------------------------------------------------------------
// 3. Interface sebagai kontrak
// -----------------------------------------------------------------------------
// Interface menetapkan bentuk yang harus dipenuhi: nama field dan tanda
// tangan method. Ia tidak menghasilkan kode runtime sama sekali.
interface BisaDicetak {
    readonly label: string;
    cetak(): string;
}

interface BisaLuas {
    luas(): number;
}

console.log("\n=== 3. Interface ===");
console.log("  BisaDicetak: butuh label dan cetak()");
console.log("  BisaLuas   : butuh luas()");

// -----------------------------------------------------------------------------
// 4. implements beberapa interface
// -----------------------------------------------------------------------------
// Satu class boleh mengimplementasikan lebih dari satu interface, dipisah
// koma. Semua anggota dari setiap interface wajib ada di class.
class Segitiga extends Bentuk implements BisaLuas {
    private alas: number;
    private tinggi: number;

    constructor(alas: number, tinggi: number) {
        super("segitiga");
        this.alas = alas;
        this.tinggi = tinggi;
    }

    override luas(): number {
        return this.alas * this.tinggi / 2;
    }
}

const daftar: BisaDicetak[] = [persegi, new Segitiga(6, 4)];
console.log("\n=== 4. implements ganda ===");
daftar.forEach((item, indeks) => console.log(`  ${indeks + 1}. ${item.cetak()}`));

// -----------------------------------------------------------------------------
// 5. Memilih abstract class atau interface
// -----------------------------------------------------------------------------
// Pakai abstract class bila ada state/field bersama atau method konkret.
// Pakai interface bila hanya ingin kontrak, dan class boleh berasal dari
// mana saja. Satu class hanya bisa extends satu class, tetapi bisa
// mengimplementasikan banyak interface.
const panduan = [
    "butuh field + method konkret -> abstract class",
    "hanya butuh kontrak bentuk  -> interface",
    "butuh banyak kontrak        -> beberapa interface",
    "class hanya bisa extends satu, boleh implements banyak"
];
console.log("\n=== 5. Memilih ===");
panduan.forEach((baris, indeks) => console.log(`  ${indeks + 1}. ${baris}`));

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat abstract class `Bentuk` dengan method abstract `gambar()`
//               dan satu subclass konkret yang mengimplementasikannya.
// 2. [Mudah]    Buat interface `BisaBunyi { bunyi(): string }`, lalu class
//               `Bel` yang mengimplementasikannya dan cetak bunyinya.
// 3. [Sedang]   Tambahkan method konkret pada abstract class yang memanggil
//               method abstract, lalu cetak hasilnya lewat dua subclass.
// 4. [Sedang]   Buat dua interface dan satu class yang mengimplementasikan
//               keduanya, lalu simpan objek dalam array bertipe interface.
// 5. [Tantangan] Rancang hierarchy: abstract class `Kendaraan` dengan field
//               `roda`, interface `BisaMuat`, lalu dua subclass dengan
//               implementasi berbeda. Cetak semua lewat satu array kontrak.
// =============================================================================
