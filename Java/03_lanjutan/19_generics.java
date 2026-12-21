/*
 * =============================================================================
 * MATERI 19 - GENERICS
 * =============================================================================
 *
 * PRASYARAT : materi 13 (interface), materi 16 (List & Set)
 * ESTIMASI  : 45 menit
 * FILE      : 03_lanjutan/19_generics.java
 *
 * PETA BAGIAN:
 *   1. Kenapa generics: aman tanpa cast
 *   2. Generic class & type parameter
 *   3. Generic method dan bound `extends Number`
 *   4. Wildcard `? extends` dan `? super`
 *   5. Type erasure vs raw type
 *   6. `List<T>` dalam praktik
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 03_lanjutan/19_generics.java
 *   java -cp out GenericsDemo
 *
 * CATATAN:
 *   Generics hanya pemeriksaan saat kompilasi. Saat runtime informasi `<T>`
 *   dibuang (type erasure), jadi `Box<String>` dan `Box<Integer>` punya class
 *   yang sama. Wildcard `? extends T` dipakai untuk mengambil nilai, `? super T`
 *   untuk memasukkan nilai (PECS: Producer Extends, Consumer Super). Hindari
 *   raw type karena cast baru gagal di runtime. Class tidak memakai `public`
 *   karena nama file diawali angka.
 * =============================================================================
 */

import java.util.ArrayList;
import java.util.List;

class GenericsDemo {
    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. Kenapa generics
        // ---------------------------------------------------------------------
        // Tanpa generics, koleksi menyimpan Object sehingga setiap pengambilan
        // perlu cast. Dengan generics, tipe dicek compiler: salah tipe langsung
        // jadi error saat kompilasi, bukan saat program berjalan.
        System.out.println("=== 1. Kenapa generics ===");
        List<String> kata = new ArrayList<>();
        kata.add("apel");
        kata.add("pisang");
        String pertama = kata.get(0); // tidak perlu cast
        System.out.println("  ambil tanpa cast : " + pertama);
        System.out.println("  compiler menolak : kata.add(123) -> incompatible types");

        // ---------------------------------------------------------------------
        // 2. Generic class & type parameter
        // ---------------------------------------------------------------------
        // `T` adalah type parameter: placeholder yang diisi saat objek dibuat.
        // Boleh lebih dari satu parameter, misalnya PairBox<A, B>.
        System.out.println("\n=== 2. Generic class ===");
        Box<String> boxTeks = new Box<>("Halo");
        Box<Integer> boxAngka = new Box<>(42);
        System.out.println("  Box<String>  -> " + boxTeks.get());
        System.out.println("  Box<Integer> -> " + boxAngka.get());
        PairBox<String, Integer> pasangan = new PairBox<>("apel", 3);
        System.out.println("  PairBox<A,B> -> " + pasangan);
        System.out.println("  NumberBox    -> " + new NumberBox<>(7).sebagaiDouble());

        // ---------------------------------------------------------------------
        // 3. Generic method + bound
        // ---------------------------------------------------------------------
        // Method boleh punya type parameter sendiri: `<T>` ditulis sebelum tipe
        // kembalian. Bound `<T extends Number>` membatasi T hanya turunan Number,
        // sehingga method boleh memanggil doubleValue().
        System.out.println("\n=== 3. Generic method & bound ===");
        System.out.println("  firstOf        -> " + firstOf(List.of("merah", "putih")));
        System.out.println("  jumlahkan int  -> " + jumlahkan(List.of(1, 2, 3, 4)));
        System.out.println("  jumlahkan dbl  -> " + jumlahkan(List.of(1.5, 2.5)));
        System.out.println("  jumlahkan(String) -> error saat kompilasi (bukan Number)");

        // ---------------------------------------------------------------------
        // 4. Wildcard
        // ---------------------------------------------------------------------
        // `? extends Number` berarti "sejenis Number atau turunannya": aman
        // dibaca. `? super Integer` berarti "Integer atau induknya": aman untuk
        // memasukkan Integer. Ini dikenal sebagai aturan PECS.
        System.out.println("\n=== 4. Wildcard ===");
        List<Integer> bulat = List.of(2, 4, 6);
        List<Double> pecahan = List.of(1.5, 2.5);
        System.out.println("  ? extends bulat   -> " + totalSemua(bulat));
        System.out.println("  ? extends pecahan -> " + totalSemua(pecahan));
        List<Number> wadah = new ArrayList<>();
        wadah.add(0.5);
        serapKe(wadah, bulat);
        System.out.println("  ? super Integer   -> " + wadah);

        // ---------------------------------------------------------------------
        // 5. Type erasure vs raw type
        // ---------------------------------------------------------------------
        // Compiler mengganti T dengan batasnya (Object bila tak ada batas), lalu
        // membuang informasi generics. Raw type menonaktifkan pemeriksaan, jadi
        // cast bisa gagal di runtime. Demo ini sengaja memakai SuppressWarnings.
        System.out.println("\n=== 5. Type erasure vs raw type ===");
        System.out.println("  nama parameter T   : " + Box.class.getTypeParameters()[0].getName());
        System.out.println("  class Box<String>  : " + boxTeks.getClass().getSimpleName());
        System.out.println("  class Box<Integer> : " + boxAngka.getClass().getSimpleName());
        System.out.println("  -> class runtime sama: informasi <T> dibuang");
        demoRawType();

        // ---------------------------------------------------------------------
        // 6. List<T> dalam praktik
        // ---------------------------------------------------------------------
        // Deklarasi memakai interface List, implementasinya ArrayList. Supaya
        // output deterministik, isi list diurutkan sebelum dicetak.
        System.out.println("\n=== 6. List<T> dalam praktik ===");
        List<String> daftar = new ArrayList<>(List.of("Rani", "Ani", "Budi"));
        daftar.sort(String::compareTo);
        System.out.println("  isi terurut : " + daftar);
        List<String> salinan = salin(daftar);
        System.out.println("  salinan     : " + salinan);
        System.out.println("  objek sama  : " + (daftar == salinan));
    }

    private static <T> T firstOf(List<T> items) {
        return items.get(0);
    }

    private static <T extends Number> double jumlahkan(List<T> values) {
        double total = 0;
        for (T value : values) {
            total += value.doubleValue();
        }
        return total;
    }

    private static double totalSemua(List<? extends Number> values) {
        double total = 0;
        for (Number value : values) {
            total += value.doubleValue();
        }
        return total;
    }

    private static void serapKe(List<? super Integer> target, List<Integer> sumber) {
        for (Integer value : sumber) {
            target.add(value);
        }
    }

    private static <T> List<T> salin(List<T> sumber) {
        return new ArrayList<>(sumber);
    }

    @SuppressWarnings({"rawtypes", "unchecked"})
    private static void demoRawType() {
        Box mentah = new Box("teks");
        System.out.println("  raw type terima String : " + mentah.get());
        mentah.set(123);
        try {
            String nilai = (String) mentah.get();
            System.out.println("  " + nilai);
        } catch (ClassCastException e) {
            System.out.println("  raw type -> ClassCastException saat cast ke String");
        }
    }
}

class Box<T> {
    private T isi;

    Box(T isi) {
        this.isi = isi;
    }

    T get() {
        return isi;
    }

    void set(T isi) {
        this.isi = isi;
    }
}

class PairBox<A, B> {
    private final A kiri;
    private final B kanan;

    PairBox(A kiri, B kanan) {
        this.kiri = kiri;
        this.kanan = kanan;
    }

    @Override
    public String toString() {
        return "(" + kiri + ", " + kanan + ")";
    }
}

class NumberBox<T extends Number> {
    private final T nilai;

    NumberBox(T nilai) {
        this.nilai = nilai;
    }

    double sebagaiDouble() {
        return nilai.doubleValue();
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat `Box<Long>` baru, isi dengan 10L, lalu cetak hasil `get()`.
// 2. [Mudah]    Tambahkan method generic `<T> boolean sama(T a, T b)` yang
//               memakai `equals`, lalu uji dengan dua String dan dua Integer.
// 3. [Sedang]   Buat generic class `Tumpukan<T>` dengan `push`, `pop`, dan
//               `kosong`; demonya harus memakai `Tumpukan<String>`.
// 4. [Sedang]   Tulis method `<T extends Comparable<T>> T terbesar(List<T>)`
//               tanpa memakai `Collections.max`, lalu uji dengan `List<Integer>`.
// 5. [Tantangan] Buat method `salinAman(List<? extends Number>, List<? super Number>)`
//               yang menyalin semua nilai, lalu jelaskan dengan kata-kata Anda
//               kenapa parameter pertama memakai `extends` dan kedua `super`.
// =============================================================================
