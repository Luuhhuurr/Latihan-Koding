/*
 * =============================================================================
 * MATERI 12 - PEWARISAN
 * =============================================================================
 *
 * PRASYARAT : materi 11 (class bertipe)
 * ESTIMASI  : 35 menit
 * FILE      : 02_struktur/12_pewarisan.ts
 *
 * PETA BAGIAN:
 *   1. extends dasar
 *   2. super() dan inisialisasi field induk
 *   3. override method
 *   4. Akses protected di subclass
 *   5. Polimorfisme lewat tipe induk
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 02_struktur/12_pewarisan.ts
 *
 * CATATAN:
 *   `extends` dan `super` adalah JavaScript asli, sedangkan `override` dan
 *   modifier akses hanyalah anotasi yang dibuang saat type stripping.
 *   Class turunan wajib memanggil `super()` sebelum memakai `this`.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. extends dasar
// -----------------------------------------------------------------------------
// Class turunan mewarisi field dan method induk. Tanpa constructor sendiri,
// constructor induk dipakai otomatis.
class Hewan {
    nama = "hewan";

    info(): string {
        return `aku adalah ${this.nama}`;
    }
}

class Kucing extends Hewan {}

console.log("=== 1. extends ===");
const kucing = new Kucing();
console.log("  " + kucing.info());
console.log("  nama warisan:", kucing.nama);

// -----------------------------------------------------------------------------
// 2. super() dan inisialisasi field induk
// -----------------------------------------------------------------------------
// Saat subclass punya constructor, panggil `super(...)` lebih dulu untuk
// mengisi field induk. Setelah itu baru isi field milik sendiri.
class BangunDatar {
    protected readonly nama: string;

    constructor(nama: string) {
        this.nama = nama;
    }

    info(): string {
        return this.nama;
    }
}

class Persegi extends BangunDatar {
    private sisi: number;

    constructor(sisi: number) {
        super("persegi");
        this.sisi = sisi;
    }

    luas(): number {
        return this.sisi ** 2;
    }
}

console.log("\n=== 2. super() ===");
const persegi = new Persegi(4);
console.log("  info:", persegi.info());
console.log("  luas:", persegi.luas());

// -----------------------------------------------------------------------------
// 3. override method
// -----------------------------------------------------------------------------
// `override` menandakan method sengaja mengganti method induk. Ia erased,
// tetapi membantu tsc memberi tahu bila method induknya dihapus atau diubah.
class Lingkaran extends BangunDatar {
    private jari: number;

    constructor(jari: number) {
        super("lingkaran");
        this.jari = jari;
    }

    override info(): string {
        return `${super.info()} (jari ${this.jari})`;
    }

    luas(): number {
        return Math.PI * this.jari ** 2;
    }
}

console.log("\n=== 3. override ===");
const lingkaran = new Lingkaran(3);
console.log("  info:", lingkaran.info());
console.log("  luas:", lingkaran.luas().toFixed(2));

// -----------------------------------------------------------------------------
// 4. Akses protected di subclass
// -----------------------------------------------------------------------------
// Field protected bisa dipakai di dalam subclass, tetapi tidak bisa diakses
// dari luar class. Di sini method baru membaca `this.nama` warisan.
class Segitiga extends BangunDatar {
    private alas: number;
    private tinggi: number;

    constructor(alas: number, tinggi: number) {
        super("segitiga");
        this.alas = alas;
        this.tinggi = tinggi;
    }

    namaSaya(): string {
        return this.nama;
    }

    luas(): number {
        return this.alas * this.tinggi / 2;
    }
}

console.log("\n=== 4. protected ===");
const segitiga = new Segitiga(6, 4);
console.log("  nama   :", segitiga.namaSaya());
console.log("  luas   :", segitiga.luas());
console.log("  catatan: segitiga.nama ditolak tsc (protected)");

// -----------------------------------------------------------------------------
// 5. Polimorfisme lewat tipe induk
// -----------------------------------------------------------------------------
// Objek subclass bisa disimpan dalam array bertipe induk. Method yang
// dipanggil tetap method milik objek aslinya (dynamic dispatch).
const daftar: BangunDatar[] = [persegi, lingkaran, segitiga];
console.log("\n=== 5. Polimorfisme ===");
daftar.forEach((b, indeks) => console.log(`  ${indeks + 1}. ${b.info()}`));

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat class `Induk` dengan method `sapa()`, lalu class `Anak`
//               yang mewarisinya tanpa constructor. Cetak hasil sapa().
// 2. [Mudah]    Buat class `Petugas` dengan constructor yang memanggil
//               `super("petugas")` dari induk bernama `Pegawai`.
// 3. [Sedang]   Buat method `info()` di induk, lalu override di anak dengan
//               memanggil `super.info()` juga. Cetak keduanya.
// 4. [Sedang]   Tambahkan field protected di induk dan akses dari method
//               subclass, lalu jelaskan kenapa akses dari luar ditolak.
// 5. [Tantangan] Buat tiga subclass dari satu class induk, simpan dalam array
//               bertipe induk, lalu cetak method yang di-override masing-masing.
// =============================================================================
