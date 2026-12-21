/*
 * =============================================================================
 * MATERI 10 - STRING
 * =============================================================================
 *
 * PRASYARAT : materi 03 & 08 (tipe data, array)
 * ESTIMASI  : 55 menit
 * FILE      : 01_dasar/10_string.java
 *
 * PETA BAGIAN:
 *   1. String itu immutable
 *   2. Literal vs `new String`
 *   3. `equals` vs `==`
 *   4. length, charAt, substring, indexOf
 *   5. replace, trim, strip
 *   6. split & join
 *   7. String.format
 *   8. StringBuilder
 *   9. Regex dasar sekilas
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 01_dasar/10_string.java
 *   java -cp out StringDemo
 *
 * CATATAN:
 *   String tidak bisa diubah: operasi seperti `concat` atau `+` membuat objek
 *   baru. Karena itu, bandingkan isi dengan `equals`, bukan `==` (yang hanya
 *   membandingkan alamat). Untuk banyak konkatenasi dalam loop, pakai
 *   StringBuilder agar tidak banyak objek sementara.
 * =============================================================================
 */

import java.util.Arrays;
import java.util.Locale;

class StringDemo {
    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. String itu immutable
        // ---------------------------------------------------------------------
        // Objek String tidak bisa diubah setelah dibuat. `a = a + " 21"`
        // sebenarnya membuat String baru lalu menyimpan alamatnya ke `a`;
        // `b` tetap menunjuk ke objek lama.
        System.out.println("=== 1. Immutable ===");
        String a = "Java";
        String b = a;
        a = a + " 21";
        System.out.println("a = " + a);
        System.out.println("b = " + b);
        System.out.println("apakah objek lama berubah? " + b.equals("Java"));

        // ---------------------------------------------------------------------
        // 2. Literal vs `new String`
        // ---------------------------------------------------------------------
        // Literal masuk string pool: teks sama -> objek sama. `new String`
        // selalu membuat objek baru di heap meski isinya sama.
        System.out.println("\n=== 2. Literal vs new ===");
        String lit1 = "Java";
        String lit2 = "Java";
        String baru = new String("Java");
        System.out.println("lit1 == lit2  : " + (lit1 == lit2));
        System.out.println("lit1 == baru  : " + (lit1 == baru));
        System.out.println("lit1.equals(baru): " + lit1.equals(baru));

        // ---------------------------------------------------------------------
        // 3. `equals` vs `==`
        // ---------------------------------------------------------------------
        // `==` membandingkan referensi (alamat) untuk objek. `equals`
        // membandingkan isi. Untuk perbandingan tanpa peduli huruf:
        // `equalsIgnoreCase`. Hindari `==` untuk String.
        System.out.println("\n=== 3. equals vs == ===");
        String s1 = new String("apel");
        String s2 = new String("apel");
        System.out.println("s1 == s2              : " + (s1 == s2));
        System.out.println("s1.equals(s2)         : " + s1.equals(s2));
        System.out.println("\"APEL\".equalsIgnoreCase(\"apel\") : "
                + "APEL".equalsIgnoreCase("apel"));

        // ---------------------------------------------------------------------
        // 4. length, charAt, substring, indexOf
        // ---------------------------------------------------------------------
        // `length()` method (beda dengan array `.length`). charAt mulai dari 0.
        // substring(awal) sampai akhir; substring(awal, akhir) eksklusif akhir.
        // indexOf mengembalikan -1 bila tidak ketemu.
        System.out.println("\n=== 4. Method umum ===");
        String teks = "Belajar Java";
        System.out.println("length()           : " + teks.length());
        System.out.println("charAt(0)          : " + teks.charAt(0));
        System.out.println("substring(8)       : " + teks.substring(8));
        System.out.println("substring(0,7)     : " + teks.substring(0, 7));
        System.out.println("indexOf(\"Java\")    : " + teks.indexOf("Java"));
        System.out.println("indexOf(\"x\")       : " + teks.indexOf("x"));

        // ---------------------------------------------------------------------
        // 5. replace, trim, strip
        // ---------------------------------------------------------------------
        // `replace` mengganti karakter/teks (bukan regex). `trim` membuang
        // spasi ASCII di ujung (<= U+0020). `strip` (Java 11+) memakai
        // Character.isWhitespace, sehingga juga membuang U+2003 (em space).
        System.out.println("\n=== 5. replace / trim / strip ===");
        System.out.println("replace            : " + "apel apel".replace("apel", "jeruk"));
        String spasiBiasa = "  halo  ";
        System.out.println("trim(\"  halo  \")  : [" + spasiBiasa.trim() + "]");
        System.out.println("strip             : [" + spasiBiasa.strip() + "]");
        String emSpace = "\u2003halo\u2003";
        System.out.println("trim(em space)     : panjang " + emSpace.trim().length()
                + " (em space tidak dibuang)");
        System.out.println("strip(em space)    : [" + emSpace.strip() + "] panjang "
                + emSpace.strip().length());

        // ---------------------------------------------------------------------
        // 6. split & join
        // ---------------------------------------------------------------------
        // `split(regex)` memecah String menjadi String[]. Argumen kedua -1
        // mempertahankan elemen kosong di akhir. `join` adalah kebalikannya.
        System.out.println("\n=== 6. split & join ===");
        String[] bagian = "a,b,c".split(",");
        System.out.println("split(\",\")      : " + Arrays.toString(bagian));
        String[] kata = "  a  b   c ".trim().split("\\s+");
        System.out.println("split(\"\\\\s+\") : " + Arrays.toString(kata));
        System.out.println("join(\"-\")       : " + String.join("-", bagian));
        System.out.println("join(\"/\")       : " + String.join("/", "a", "b"));

        // ---------------------------------------------------------------------
        // 7. String.format
        // ---------------------------------------------------------------------
        // Sama seperti printf, tetapi mengembalikan String. Locale.ROOT
        // menjamin pemisah desimal titik di semua komputer.
        System.out.println("\n=== 7. String.format ===");
        String hasil = String.format(Locale.ROOT, "%s = %.2f", "pi", 3.14159);
        System.out.println(hasil);
        System.out.println(String.format(Locale.ROOT, "[%05d] [%10s]", 7, "Java"));

        // ---------------------------------------------------------------------
        // 8. StringBuilder
        // ---------------------------------------------------------------------
        // StringBuilder bisa diubah (mutable). Lebih hemat daripada `+`
        // berulang kali di dalam loop. Method utama: append, insert, delete,
        // reverse, toString.
        System.out.println("\n=== 8. StringBuilder ===");
        StringBuilder sb = new StringBuilder("Java");
        sb.append(" 21").append(" ").append("LTS");
        sb.insert(0, "Belajar ");
        System.out.println("setelah append/insert: " + sb);
        System.out.println("reverse             : " + new StringBuilder("abc").reverse());
        System.out.println("toString            : " + sb.toString());

        // ---------------------------------------------------------------------
        // 9. Regex dasar sekilas
        // ---------------------------------------------------------------------
        // `matches` mencocokkan seluruh teks. `replaceAll` dan `split`
        // menerima regular expression. Ini hanya sekilas; materi 24 membahas
        // Pattern/Matcher lebih dalam.
        System.out.println("\n=== 9. Regex sekilas ===");
        System.out.println("\"abc123\".matches(\"[a-z]+[0-9]+\") = "
                + "abc123".matches("[a-z]+[0-9]+"));
        System.out.println("\"abc123\".matches(\"[a-z]+\")        = "
                + "abc123".matches("[a-z]+"));
        System.out.println("replaceAll digit  : " + "abc123".replaceAll("[0-9]", "#"));
        System.out.println("split dengan -1   : " + Arrays.toString("a,b,,c".split(",", -1)));
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Cetak panjang, karakter pertama, dan substring akhir dari nama.
// 2. [Mudah]    Buat dua String dengan isi sama memakai `new`, lalu bandingkan
//               dengan `==` dan `equals`.
// 3. [Sedang]   Pecah kalimat "satu dua tiga" memakai split("\\s+"), lalu
//               gabung lagi dengan `String.join("|", ...)`.
// 4. [Sedang]   Bersihkan `"  halo   dunia  "` dengan trim dan strip, lalu
//               ganti semua spasi beruntun dengan satu spasi.
// 5. [Tantangan] Balik sebuah kalimat per kata (bukan per karakter) hanya
//               memakai split, StringBuilder, dan join.
// =============================================================================
