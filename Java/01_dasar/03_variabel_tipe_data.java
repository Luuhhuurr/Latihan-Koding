/*
 * =============================================================================
 * MATERI 03 - VARIABEL & TIPE DATA
 * =============================================================================
 *
 * PRASYARAT : materi 01-02 (class, main, javac, java)
 * ESTIMASI  : 45 menit
 * FILE      : 01_dasar/03_variabel_tipe_data.java
 *
 * PETA BAGIAN:
 *   1. Delapan tipe primitif
 *   2. Tipe referensi vs primitif
 *   3. `var` dan `final`
 *   4. Literal angka: 0x, 0b, _, 1e3
 *   5. Konversi widening & narrowing
 *   6. Autoboxing & unboxing
 *   7. Scope variabel
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 01_dasar/03_variabel_tipe_data.java
 *   java -cp out VariabelTipeData
 *
 * CATATAN:
 *   Tipe primitif menyimpan nilai langsung, sedangkan tipe referensi
 *   menyimpan alamat objek. `var` hanya boleh untuk variabel lokal yang
 *   langsung diberi nilai; `final` membuat nilainya tidak bisa diubah lagi.
 *   Karena nama file diawali angka, class tidak boleh `public`.
 * =============================================================================
 */

class VariabelTipeData {
    // Variabel class (static field): hidup selama class dimuat, dipakai di bagian 7.
    static int hitungGlobal = 5;

    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. Delapan tipe primitif
        // ---------------------------------------------------------------------
        // Java punya 8 tipe primitif: 4 bilangan bulat, 2 bilangan desimal,
        // 1 karakter, 1 boolean. Primitif bukan objek dan tidak punya method.
        //     byte(1) short(2) int(4) long(8) | float(4) double(8) | char(2) boolean
        System.out.println("=== 1. Delapan tipe primitif ===");
        byte b = 100;
        short s = 1000;
        int i = 100000;
        long l = 10000000000L;   // suffix L wajib untuk literal long besar
        float f = 3.14f;         // suffix f wajib untuk literal float
        double d = 3.14159;
        char c = 'A';            // char memakai tanda kutip tunggal
        boolean benar = true;
        System.out.println("byte    = " + b);
        System.out.println("short   = " + s);
        System.out.println("int     = " + i);
        System.out.println("long    = " + l);
        System.out.println("float   = " + f);
        System.out.println("double  = " + d);
        System.out.println("char    = " + c);
        System.out.println("boolean = " + benar);

        // ---------------------------------------------------------------------
        // 2. Tipe referensi vs primitif
        // ---------------------------------------------------------------------
        // Tipe referensi (String, array, objek) menyimpan referensi ke objek di heap.
        // Nilai awalnya bisa null; primitif tidak pernah null.
        System.out.println("\n=== 2. Tipe referensi vs primitif ===");
        String teks = "Java";
        int[] angka = {1, 2, 3};
        String kosong = null;
        System.out.println("String teks   = " + teks);
        System.out.println("int[] angka   = panjang " + angka.length);
        System.out.println("String kosong = " + kosong);
        System.out.println("kosong == null? " + (kosong == null));

        // ---------------------------------------------------------------------
        // 3. `var` dan `final`
        // ---------------------------------------------------------------------
        // `var` (Java 10+) menyuruh compiler menyimpulkan tipe dari nilai awal.
        // Syarat: variabel lokal, harus langsung diinisialisasi, bukan field/parameter.
        // `final` membuat variabel hanya bisa diisi sekali; mengubahnya = error compiler.
        System.out.println("\n=== 3. var & final ===");
        var nama = "Java";
        var versi = 21;
        final int BATAS = 3;
        System.out.println("var nama   = " + nama);
        System.out.println("var versi  = " + versi);
        System.out.println("final BATAS = " + BATAS);
        // BATAS = 4;  // <-- error: cannot assign a value to final variable
        // var belumDiisi; // <-- error: var membutuhkan initializer

        // ---------------------------------------------------------------------
        // 4. Literal angka: 0x, 0b, _, 1e3
        // ---------------------------------------------------------------------
        // 0x = heksadesimal, 0b = biner, _ = pemisah ribuan (boleh di tengah angka),
        // 1e3 = notasi ilmiah = 1000.0 (bertipe double, bukan int).
        System.out.println("\n=== 4. Literal angka ===");
        int heksa = 0xFF;           // 255
        int biner = 0b1010;         // 10
        int juta = 1_000_000;       // 1000000
        double ilmiah = 1e3;        // 1000.0
        long ribuanLong = 1_000L;
        System.out.println("0xFF       = " + heksa);
        System.out.println("0b1010     = " + biner);
        System.out.println("1_000_000  = " + juta);
        System.out.println("1e3        = " + ilmiah);
        System.out.println("1_000L     = " + ribuanLong);

        // ---------------------------------------------------------------------
        // 5. Konversi widening & narrowing
        // ---------------------------------------------------------------------
        // Widening (nilai ke tipe yang lebih besar) terjadi otomatis:
        //   byte -> short -> int -> long -> float -> double
        // Narrowing (ke tipe lebih kecil) wajib pakai cast dan bisa memotong nilai.
        System.out.println("\n=== 5. Widening & narrowing ===");
        int bulat = 42;
        long lebar = bulat;              // widening, aman
        double palingLebar = lebar;      // widening, aman
        int kembali = (int) palingLebar; // narrowing, eksplisit
        byte terpotong = (byte) 130;     // 130 - 256 = -126
        System.out.println("int 42 -> long   = " + lebar);
        System.out.println("long -> double   = " + palingLebar);
        System.out.println("double -> int    = " + kembali);
        System.out.println("(byte) 130       = " + terpotong);

        // ---------------------------------------------------------------------
        // 6. Autoboxing & unboxing
        // ---------------------------------------------------------------------
        // Setiap primitif punya wrapper class (int -> Integer, double -> Double, ...).
        // Autoboxing: primitif -> objek. Unboxing: objek -> primitif.
        // Java melakukan keduanya otomatis, tapi waspadai wrapper bernilai null.
        System.out.println("\n=== 6. Autoboxing & unboxing ===");
        Integer kotak = 10;          // autoboxing
        Double kotakPi = 3.14;       // autoboxing
        int isi = kotak;             // unboxing
        System.out.println("Integer kotak   = " + kotak);
        System.out.println("Double kotakPi  = " + kotakPi);
        System.out.println("int isi         = " + isi);

        // ---------------------------------------------------------------------
        // 7. Scope variabel
        // ---------------------------------------------------------------------
        // Scope = area di mana sebuah nama dikenal. Variabel lokal hanya hidup
        // di dalam blok `{ ... }` tempatnya dideklarasikan. Variabel class
        // (field) bisa dipakai semua method di dalam class yang sama.
        System.out.println("\n=== 7. Scope variabel ===");
        int lokal = 3;
        System.out.println("field hitungGlobal = " + hitungGlobal);
        System.out.println("lokal (di main)    = " + lokal);
        {
            int dalamBlok = 9;
            System.out.println("dalam blok: dalamBlok = " + dalamBlok
                    + ", lokal masih terlihat = " + lokal);
        }
        // System.out.println(dalamBlok); // <-- error: dalamBlok di luar scope
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Deklarasikan kelima tipe bilangan primitif lalu cetak nilainya.
// 2. [Mudah]    Tulis ulang `1_000_000` memakai literal heksadesimal dan biner
//               yang bernilai sama, lalu cocokkan hasil cetaknya.
// 3. [Sedang]   Cetak hasil `(byte) 200`, `(short) 70_000`, dan `(int) 3.9`,
//               lalu jelaskan mengapa nilainya berubah.
// 4. [Sedang]   Buat variabel `final double HARGA = 12.5`, lalu coba ubah di
//               baris komentar dan catat pesan error compiler-nya.
// 5. [Tantangan] Tanpa menjalankan program, tentukan output dari tiga blok
//               scope bersarang yang saling menimpa nama variabel, lalu buktikan.
// =============================================================================
