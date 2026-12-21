/*
 * =============================================================================
 * MATERI 01 - HELLO WORLD
 * =============================================================================
 *
 * PRASYARAT : belum ada
 * ESTIMASI  : 30 menit
 * FILE      : 01_dasar/01_hello_world.java
 *
 * PETA BAGIAN:
 *   1. JDK, JVM, dan bytecode sekilas
 *   2. Struktur paling kecil: class + main
 *   3. System.out: print, println, printf
 *   4. Komentar dan escape sequence
 *   5. Nama file harus sama dengan nama public class
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 01_dasar/01_hello_world.java
 *   java -cp out HelloWorld
 *
 * CATATAN:
 *   Java adalah compiled language, tetapi tidak menghasilkan executable native.
 *   `javac` membuat file .class (bytecode), lalu `java` menjalankannya di JVM.
 *   Karena nama file diawali angka, file materi TIDAK memakai `public class`
 *   (nama public class wajib sama persis dengan nama file). Class di sini
 *   bersifat package-private; method `main`-nya tetap `public static`.
 *   Gunakan `-encoding UTF-8` supaya teks Indonesia aman.
 * =============================================================================
 */

class HelloWorld {
    // -------------------------------------------------------------------------
    // 1 & 2. Struktur paling kecil
    // -------------------------------------------------------------------------
    // Setiap program Java dimulai dari method `main`. Signature-nya tetap:
    //   public static void main(String[] args)
    // - public   : bisa dipanggil dari luar class (dibutuhkan JVM).
    // - static   : bisa dijalankan tanpa membuat objek HelloWorld.
    // - void     : tidak mengembalikan nilai.
    // - String[] args : argumen dari command line.
    public static void main(String[] args) {
        System.out.println("=== 1. Program pertama ===");
        System.out.println("Halo, Java!");

        // ---------------------------------------------------------------------
        // 3. System.out: print, println, printf
        // ---------------------------------------------------------------------
        System.out.println("\n=== 2. print vs println vs printf ===");
        System.out.print("print  : ");
        System.out.println("tanpa pindah baris");
        System.out.println("println: otomatis pindah baris");
        System.out.printf("printf : %s punya %d apel%n", "Budi", 3);

        // `printf` memakai format specifier seperti C:
        //   %s = String, %d = integer, %f = float, %n = newline portabel.
        double pi = 3.14159;
        System.out.printf("       : pi = %.2f%n", pi);

        // ---------------------------------------------------------------------
        // 4. Komentar & escape sequence
        // ---------------------------------------------------------------------
        System.out.println("\n=== 3. Escape sequence ===");
        System.out.println("Tab:\tbaris baru:\nKutip: \"teks\"");
        System.out.println("Backslash: \\ , single quote: '");
        // Komentar satu baris ini tidak ikut dikompilasi.
        /* Komentar
           beberapa baris
           juga diabaikan compiler. */

        // ---------------------------------------------------------------------
        // 5. args & ringkasan
        // ---------------------------------------------------------------------
        System.out.println("\n=== 4. Argumen command line ===");
        System.out.println("jumlah argumen: " + args.length);
        for (int i = 0; i < args.length; i++) {
            System.out.printf("  args[%d] = %s%n", i, args[i]);
        }
        System.out.println("\nCoba: java -cp out HelloWorld Java 21");
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Ubah pesan pertama menjadi "Halo, <nama Anda>!" lalu jalankan.
// 2. [Mudah]    Cetak tiga baris memakai `printf` dengan %s, %d, dan %f.
// 3. [Sedang]   Cetak segitiga bintang sederhana:
//                 *
//                ***
//               *****
//               dengan satu nested loop di dalam main.
// 4. [Sedang]   Tambahkan `public` pada `class HelloWorld`, kompilasi, lalu
//               baca pesan error `javac`. Jelaskan kenapa class itu tidak
//               boleh public di file bernama `01_hello_world.java`.
// 5. [Tantangan] Jalankan dengan tiga argumen, lalu cetak argumen dalam urutan
//               terbalik tanpa memakai array tambahan.
// =============================================================================
