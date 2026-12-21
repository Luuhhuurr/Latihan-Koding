/*
 * =============================================================================
 * MATERI 20 - LAMBDA DAN FUNCTIONAL INTERFACE
 * =============================================================================
 *
 * PRASYARAT : materi 13 (interface), materi 19 (generics)
 * ESTIMASI  : 45 menit
 * FILE      : 03_lanjutan/20_lambda.java
 *
 * PETA BAGIAN:
 *   1. Functional interface & @FunctionalInterface
 *   2. Sintaks lambda: parameter, body, dan return
 *   3. Menangkap variabel effectively-final
 *   4. Predicate, Function, Consumer, Supplier
 *   5. Method reference `::`
 *   6. Lambda sebagai Comparator
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 03_lanjutan/20_lambda.java
 *   java -cp out LambdaDemo
 *
 * CATATAN:
 *   Lambda hanya bisa mengganti interface yang punya tepat satu abstract method
 *   (functional interface). Variabel lokal yang dipakai lambda harus
 *   effectively-final: nilainya tidak boleh diubah setelah dipakai. Method
 *   reference `::` adalah bentuk pendek lambda yang hanya memanggil method yang
 *   sudah ada. Class tidak memakai `public` karena nama file diawali angka.
 * =============================================================================
 */

import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;
import java.util.Random;
import java.util.function.Consumer;
import java.util.function.Function;
import java.util.function.Predicate;
import java.util.function.Supplier;

class LambdaDemo {
    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. Functional interface & @FunctionalInterface
        // ---------------------------------------------------------------------
        // Interface dengan satu abstract method disebut functional interface.
        // Anotasi @FunctionalInterface membuat compiler mengecek syarat itu;
        // bila ada dua abstract method, kompilasi langsung gagal.
        System.out.println("=== 1. Functional interface ===");
        Operasi tambah = (a, b) -> a + b;
        Operasi kali = (a, b) -> {
            return a * b;
        };
        System.out.println("  tambah(3, 4) = " + tambah.hitung(3, 4));
        System.out.println("  kali(3, 4)   = " + kali.hitung(3, 4));
        System.out.println("  @FunctionalInterface -> satu abstract method");

        // ---------------------------------------------------------------------
        // 2. Sintaks lambda
        // ---------------------------------------------------------------------
        // Bentuk umum: (parameter) -> ekspresi, atau (parameter) -> { blok }.
        // Tanda kurung bisa dihapus bila parameter hanya satu dan tipenya
        // dibiarkan infer. Body blok wajib memakai `return` bila ada hasil.
        System.out.println("\n=== 2. Sintaks lambda ===");
        Function<Integer, Integer> kuadrat = x -> x * x;
        Operasi kurang = (a, b) -> a - b;
        Supplier<String> sapaan = () -> "Halo";
        System.out.println("  x -> x * x        : " + kuadrat.apply(5));
        System.out.println("  (a, b) -> a - b   : " + kurang.hitung(9, 4));
        System.out.println("  () -> \"Halo\"    : " + sapaan.get());

        // ---------------------------------------------------------------------
        // 3. Menangkap variabel effectively-final
        // ---------------------------------------------------------------------
        // Lambda boleh memakai variabel lokal di luar body, tetapi variabel itu
        // tidak boleh diubah lagi. Mencoba `faktor = 4;` setelah ini akan jadi
        // error kompilasi.
        System.out.println("\n=== 3. Capture effectively-final ===");
        int faktor = 3;
        Function<Integer, Integer> kalikan = x -> x * faktor;
        System.out.println("  faktor = " + faktor + ", kalikan(7) = " + kalikan.apply(7));
        System.out.println("  variabel tangkapan tidak boleh diubah lagi");

        // ---------------------------------------------------------------------
        // 4. Empat functional interface bawaan
        // ---------------------------------------------------------------------
        // java.util.function menyediakan interface umum: Predicate (benar/salah),
        // Function (input -> output), Consumer (effek samping), Supplier (hasil).
        System.out.println("\n=== 4. Predicate / Function / Consumer / Supplier ===");
        Predicate<String> cukupPanjang = s -> s.length() > 3;
        Function<String, Integer> panjang = s -> s.length();
        Consumer<String> cetak = s -> System.out.println("    Consumer menerima: " + s);
        Random acak = new Random(7);
        Supplier<Integer> angka = () -> acak.nextInt(10);

        System.out.println("  Predicate \"api\"   : " + cukupPanjang.test("api"));
        System.out.println("  Predicate \"apel\"  : " + cukupPanjang.test("apel"));
        System.out.println("  Function  \"apel\"  : " + panjang.apply("apel"));
        cetak.accept("Budi");
        System.out.println("  Supplier (seed 7) : " + angka.get() + ", " + angka.get());

        // ---------------------------------------------------------------------
        // 5. Method reference
        // ---------------------------------------------------------------------
        // `::` memendekkan lambda yang isinya hanya memanggil sebuah method.
        // Ada empat bentuk: static, instance dari objek tertentu, instance dari
        // argumen pertama, dan constructor.
        System.out.println("\n=== 5. Method reference ::");
        Function<String, Integer> keInt = Integer::parseInt;
        Function<String, String> kecilkan = String::toLowerCase;
        Supplier<List<String>> buatList = ArrayList::new;
        Function<Integer, Integer> duakan = LambdaDemo::duaKalikan;
        System.out.println("  Integer::parseInt  : " + keInt.apply("12"));
        System.out.println("  String::toLowerCase: " + kecilkan.apply("HALO"));
        System.out.println("  ArrayList::new     : " + buatList.get());
        System.out.println("  LambdaDemo::dua... : " + duakan.apply(6));

        // ---------------------------------------------------------------------
        // 6. Lambda sebagai Comparator
        // ---------------------------------------------------------------------
        // Comparator adalah functional interface, jadi bisa ditulis lambda.
        // `Comparator.comparing` memakai method reference untuk memilih kunci.
        System.out.println("\n=== 6. Lambda sebagai Comparator ===");
        List<String> nama = new ArrayList<>(List.of("Budi", "Ani", "Rani", "Dewi"));
        nama.sort((a, b) -> a.compareTo(b));
        System.out.println("  urut abjad  : " + nama);
        nama.sort(Comparator.comparing((String s) -> s.length()).thenComparing(s -> s));
        System.out.println("  urut panjang: " + nama);
    }

    private static int duaKalikan(int nilai) {
        return nilai * 2;
    }
}

@FunctionalInterface
interface Operasi {
    int hitung(int a, int b);
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tulis lambda `Operasi` baru untuk pembagian integer, lalu uji
//               dengan `hitung(20, 4)`.
// 2. [Mudah]    Buat `Predicate<String>` yang bernilai benar untuk teks berakhir
//               dengan ".java", lalu uji dengan dua contoh nama file.
// 3. [Sedang]   Buat `Function<String, String>` yang membalik huruf pertama ke
//               huruf kapital memakai `substring` dan `toUpperCase` (tanpa regex).
// 4. [Sedang]   Ubah lambda Comparator di bagian 6 menjadi `Comparator.comparing`
//               dengan method reference `String::length`, lalu bandingkan hasilnya.
// 5. [Tantangan] Buat functional interface `Penjumlah<T>` dengan method
//               `T gabung(T a, T b)`, lalu pakai untuk `Integer` dan `String`
//               dalam satu `main` (Class tetap package-private).
// =============================================================================
