/*
 * =============================================================================
 * MATERI 02 - JDK, JAVAC, DAN ALAT JAVA
 * =============================================================================
 *
 * PRASYARAT : materi 01 (struktur class & main)
 * ESTIMASI  : 35 menit
 * FILE      : 01_dasar/02_tooling_jdk.java
 *
 * PETA BAGIAN:
 *   1. JDK, JRE, JVM, dan bytecode
 *   2.javac: dari .java ke .class
 *   3. java: menjalankan class & classpath
 *   4. jar: mengemas banyak .class
 *   5. Membaca pesan error compiler
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 01_dasar/02_tooling_jdk.java
 *   java -cp out ToolingJdk
 *   java -cp out ToolingJdk argumen pertama argumen kedua
 *
 * CATATAN:
 *   `javac` hanya menerjemahkan sumber menjadi bytecode; `java` yang menjalankan.
 *   Flag `-d out` mengarahkan berkas .class ke folder `out` supaya repo tetap
 *   bersih. `-cp out` (classpath) memberi tahu JVM tempat mencari class.
 *   Karena nama file diawali angka, class tidak boleh `public`; cukup class
 *   package-private dengan `public static void main`.
 *   Kurikulum ini memakai Java 21 (LTS) dan standard library saja.
 * =============================================================================
 */

class ToolingJdk {
    public static void main(String[] args) {
        System.out.println("=== 1. JDK / JVM ===");
        System.out.println("versi Java (feature): " + Runtime.version().feature());
        System.out.println("vendor JVM         : " + System.getProperty("java.vm.vendor"));
        System.out.println("classpath diset    : " + (System.getProperty("java.class.path") != null));

        // ---------------------------------------------------------------------
        // 2. javac: compiler
        // ---------------------------------------------------------------------
        // Perintah yang dipakai kurikulum ini:
        //   javac -encoding UTF-8 -d out 01_dasar/02_tooling_jdk.java
        // Hasilnya: out/ToolingJdk.class. File .class TIDAK bisa dibaca seperti
        // teks, tetapi bisa dibongkar dengan `javap -c out/ToolingJdk.class`.
        System.out.println("\n=== 2. javac ===");
        System.out.println("  .java  -> teks sumber, ditulis manusia");
        System.out.println("  .class -> bytecode, dibaca JVM");

        // ---------------------------------------------------------------------
        // 3. java + classpath + argumen
        // ---------------------------------------------------------------------
        System.out.println("\n=== 3. java & classpath ===");
        System.out.println("  java -cp out ToolingJdk        -> menjalankan class");
        System.out.println("  argumen diteruskan ke String[] args");
        System.out.println("  jumlah argumen diterima: " + args.length);
        for (int i = 0; i < args.length; i++) {
            System.out.printf("  args[%d] = %s%n", i, args[i]);
        }

        // ---------------------------------------------------------------------
        // 4. jar
        // ---------------------------------------------------------------------
        System.out.println("\n=== 4. jar ===");
        System.out.println("  jar --create --file app.jar -C out .");
        System.out.println("  java -cp app.jar ToolingJdk");
        System.out.println("  jar = zip berisi .class + manifest (Main-Class)");

        // ---------------------------------------------------------------------
        // 5. Membaca pesan error
        // ---------------------------------------------------------------------
        System.out.println("\n=== 5. Contoh error umum ===");
        System.out.println("  E0001? Tidak ada: Java memakai pesan deskriptif, bukan kode E.");
        System.out.println("  'cannot find symbol' -> nama salah / belum di-import.");
        System.out.println("  'class X is public, should be declared in X.java' -> nama file salah.");
        System.out.println("  'non-static variable cannot be referenced from static context'");
        System.out.println("     -> method main adalah static; buat objek dulu atau tambahkan static.");
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Kompilasi dengan `javac -d out`, lalu lihat isi folder `out`.
// 2. [Mudah]    Jalankan dengan dua argumen dan cocokkan dengan output `args`.
// 3. [Sedang]   Coba `javap -c out.ToolingJdk` (dari folder out) dan lihat
//               bytecode dari method `main`.
// 4. [Sedang]   Sengaja hapus satu tanda `;` pada baris `System.out.println`,
//               kompilasi, lalu catat pesan errornya. Perbaiki kembali.
// 5. [Tantangan] Buat dua class package-private di satu file, kompilasi, lalu
//               jalankan `main` dari masing-masing class dengan `java -cp out`.
// =============================================================================
