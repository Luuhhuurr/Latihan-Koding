/*
 * =============================================================================
 * MATERI 13 - ABSTRACT CLASS DAN INTERFACE
 * =============================================================================
 *
 * PRASYARAT : materi 12 (extends, super, @Override)
 * ESTIMASI  : 50 menit
 * FILE      : 02_oop/13_abstrak_interface.java
 *
 * PETA BAGIAN:
 *   1. Abstract class
 *   2. Interface dan implements
 *   3. Method abstract, default, dan static
 *   4. final method dan final class
 *   5. Kapan pakai abstract class vs interface
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 02_oop/13_abstrak_interface.java
 *   java -cp out AbstrakInterface
 *
 * CATATAN:
 *   Abstract class tidak bisa dibuat objeknya langsung; ia jadi fondasi yang
 *   boleh punya field dan method konkret. Interface berisi kontrak ("apa yang
 *   harus bisa dilakukan") dan sejak Java 8 boleh punya method `default` &
 *   `static`. Satu class hanya `extends` satu class, tetapi boleh `implements`
 *   banyak interface. `final` menutup class/method dari pewarisan.
 * =============================================================================
 */

class AbstrakInterface {
    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. Abstract class
        // ---------------------------------------------------------------------
        // `Bentuk` tidak bisa di-`new`. Ia dipakai sebagai tipe referensi;
        // objek nyata berasal dari subclass konkret.
        System.out.println("=== 1. Abstract class ===");
        Bentuk b1 = new Persegi(4);
        Bentuk b2 = new Lingkaran(2);
        System.out.println("  new Bentuk() -> error: abstract tidak bisa dibuat objeknya");
        b1.deskripsi();
        b2.deskripsi();

        // ---------------------------------------------------------------------
        // 2. Interface dan implements
        // ---------------------------------------------------------------------
        // `implements` menyatakan class memenuhi kontrak interface: semua method
        // abstract-nya harus diimplementasikan.
        System.out.println("\n=== 2. Interface & implements ===");
        BisaDihitung hitung = new Persegi(4);
        System.out.println("  Persegi implements BisaDihitung -> nilai() = "
                + hitung.nilai());

        // ---------------------------------------------------------------------
        // 3. Method abstract, default, dan static
        // ---------------------------------------------------------------------
        // abstract = wajib diimplementasikan subclass.
        // default  = punya isi, bisa dipakai atau dioverride oleh implementor.
        // static   = dipanggil lewat nama interface, bukan lewat objek.
        System.out.println("\n=== 3. abstract vs default vs static ===");
        System.out.println("  abstract nilai()  -> " + hitung.nilai());
        System.out.println("  default  ringkas()-> " + hitung.ringkas());
        System.out.println("  static   satuan() -> " + BisaDihitung.satuan());

        // ---------------------------------------------------------------------
        // 4. final method dan final class
        // ---------------------------------------------------------------------
        // Method `final` tidak boleh dioverride. Class `final` tidak bisa
        // dijadikan induk. Keduanya dipakai untuk "mengunci" perilaku.
        System.out.println("\n=== 4. final method & final class ===");
        b1.infoKelas();
        System.out.println("  class Persegi final -> tidak boleh: class X extends Persegi");
        System.out.println("  method infoKelas() final -> tidak boleh dioverride.");

        // ---------------------------------------------------------------------
        // 5. Kapan pakai mana
        // ---------------------------------------------------------------------
        System.out.println("\n=== 5. Kapan pakai mana ===");
        System.out.println("  Ada field/state bersama + method konkret -> abstract class");
        System.out.println("  Ingin 'bisa melakukan apa' lintas class   -> interface");
        System.out.println("  Butuh banyak kontrak sekaligus            -> implements A, B");
        System.out.println("  Ingin melarang perubahan perilaku         -> final");
    }
}

// Abstract class: fondasi berisi state (field) + method konkret + method abstract.
abstract class Bentuk {
    protected final String nama;

    Bentuk(String nama) {
        this.nama = nama;
    }

    // Abstract: tidak punya isi, WAJIB diimplementasikan subclass konkret.
    abstract double luas();

    // Method konkret: bisa langsung dipakai semua subclass.
    void deskripsi() {
        System.out.println("  " + nama + " punya luas " + luas());
    }

    // final: boleh dipanggil, tidak boleh dioverride.
    final void infoKelas() {
        System.out.println("  " + nama + " memakai method final dari Bentuk.");
    }
}

// Interface: kontrak + method default + method static.
interface BisaDihitung {
    // Di interface, method tanpa badan otomatis public abstract.
    double nilai();

    default String ringkas() {
        return String.format("%.2f", nilai());
    }

    static String satuan() {
        return "unit luas";
    }
}

// final class + implementasi dua kontrak sekaligus (dari class dan interface).
final class Persegi extends Bentuk implements BisaDihitung {
    private final double sisi;

    Persegi(double sisi) {
        super("Persegi");
        this.sisi = sisi;
    }

    @Override
    double luas() {
        return sisi * sisi;
    }

    @Override
    public double nilai() {
        return luas();
    }
}

class Lingkaran extends Bentuk implements BisaDihitung {
    private final double jari;

    Lingkaran(double jari) {
        super("Lingkaran");
        this.jari = jari;
    }

    @Override
    double luas() {
        return Math.PI * jari * jari;
    }

    @Override
    public double nilai() {
        return luas();
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat abstract class `Bangun` dengan method abstract `volume()`,
//               lalu class `Kubus extends Bangun` yang mengimplementasikannya.
// 2. [Mudah]    Tambahkan method `static String info()` pada interface Anda
//               dan panggil lewat nama interface di `main`.
// 3. [Sedang]   Tambahkan method `default String label()` pada interface, lalu
//               override di salah satu implementasi dan bandingkan hasilnya.
// 4. [Sedang]   Buat class `final Tombak` yang mengimplementasikan dua interface
//               buatan Anda sendiri, lalu tunjukkan pemanggilannya.
// 5. [Tantangan] Rancang hierarchy: abstract class `Pegawai` + interface
//               `BisaDibayar`. Buat dua subclass dengan cara hitung gaji
//               berbeda, lalu cetak semuanya lewat array `Pegawai[]`.
// =============================================================================
