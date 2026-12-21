/*
 * =============================================================================
 * MATERI 24 - REGULAR EXPRESSION
 * =============================================================================
 *
 * PRASYARAT : materi 10 (String), materi 18 (exception sekilas)
 * ESTIMASI  : 45 menit
 * FILE      : 03_lanjutan/24_regex.java
 *
 * PETA BAGIAN:
 *   1. Pattern & Matcher
 *   2. matches vs find vs lookingAt
 *   3. Group dan named group
 *   4. replaceAll & replaceFirst
 *   5. split
 *   6. Flag CASE_INSENSITIVE & MULTILINE
 *   7. Validasi email sederhana (bukan sempurna)
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 03_lanjutan/24_regex.java
 *   java -cp out RegexDemo
 *
 * CATATAN:
 *   Di Java, backslash pada regex harus ditulis dua kali: `\d` menjadi "\\d"
 *   di dalam string. `matches()` mencocokkan seluruh teks, `find()` mencari
 *   substring, `lookingAt()` hanya dari awal. `Pattern.compile()` mahal, jadi
 *   kompilasi sekali bila pola dipakai berulang. Pola email di sini hanya untuk
 *   belajar: validator email yang benar jauh lebih kompleks.
 * =============================================================================
 */

import java.util.Arrays;
import java.util.List;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

class RegexDemo {
    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. Pattern & Matcher
        // ---------------------------------------------------------------------
        // Pattern adalah regex yang sudah dikompilasi; Matcher adalah mesin
        // yang menjalankan pola pada satu teks. Satu Pattern bisa dipakai untuk
        // banyak Matcher (dan aman dipakai bersama thread).
        System.out.println("=== 1. Pattern & Matcher ===");
        Pattern polaAngka = Pattern.compile("\\d+");
        System.out.println("  pola        : " + polaAngka.pattern());
        System.out.println("  cocok \"ab12\": " + polaAngka.matcher("ab12").find());
        System.out.println("  cocok \"ab\"  : " + polaAngka.matcher("ab").find());
        System.out.println("  compile sekali -> pakai Matcher per teks");

        // ---------------------------------------------------------------------
        // 2. matches vs find vs lookingAt
        // ---------------------------------------------------------------------
        // matches: seluruh teks harus cocok. find: cari substring di mana saja.
        // lookingAt: harus cocok tepat di awal, tetapi boleh tidak sampai akhir.
        System.out.println("\n=== 2. matches vs find vs lookingAt ===");
        System.out.println("  matches(\"abc123xyz\")  : "
                + polaAngka.matcher("abc123xyz").matches());
        System.out.println("  find(\"abc123xyz\")     : "
                + polaAngka.matcher("abc123xyz").find());
        System.out.println("  lookingAt(\"123abc\")   : "
                + polaAngka.matcher("123abc").lookingAt());
        System.out.println("  lookingAt(\"abc123\")   : "
                + polaAngka.matcher("abc123").lookingAt());

        Matcher pencari = polaAngka.matcher("ab12cd345");
        while (pencari.find()) {
            System.out.println("    find -> " + pencari.group()
                    + " pada [" + pencari.start() + ", " + pencari.end() + ")");
        }

        // ---------------------------------------------------------------------
        // 3. Group & named group
        // ---------------------------------------------------------------------
        // Tanda kurung membuat capturing group. group(0) = seluruh kecocokan,
        // group(1), group(2), ... = bagian dalam kurung. Named group memakai
        // `(?<nama>...)` dan dibaca dengan group("nama").
        System.out.println("\n=== 3. Group & named group ===");
        Pattern polaEmail = Pattern.compile(
                "(?<user>[\\w.]+)@(?<host>[\\w.]+)\\.(?<tld>id|com)");
        Matcher g = polaEmail.matcher("rani.budi@contoh.id");
        if (g.matches()) {
            System.out.println("  groupCount  : " + g.groupCount());
            System.out.println("  group(0)    : " + g.group(0));
            System.out.println("  group(1)    : " + g.group(1));
            System.out.println("  group(user) : " + g.group("user"));
            System.out.println("  group(host) : " + g.group("host"));
            System.out.println("  group(tld)  : " + g.group("tld"));
        }

        // ---------------------------------------------------------------------
        // 4. replaceAll & replaceFirst
        // ---------------------------------------------------------------------
        // replaceAll mengganti semua kecocokan, replaceFirst hanya yang pertama.
        // Teks pengganti boleh memakai `$1` untuk menyisipkan isi group.
        System.out.println("\n=== 4. replaceAll & replaceFirst ===");
        String berantakan = "a  b\tc   d";
        System.out.println("  asli         : " + berantakan.replace("\t", "\\t"));
        System.out.println("  replaceAll   : "
                + Pattern.compile("\\s+").matcher(berantakan).replaceAll(" "));
        System.out.println("  replaceFirst : "
                + Pattern.compile("\\d+").matcher("ab12cd34").replaceFirst("#"));
        System.out.println("  pakai $1     : "
                + Pattern.compile("(\\w+)@(\\w+)").matcher("budi@contoh")
                        .replaceAll("$2 - $1"));

        // ---------------------------------------------------------------------
        // 5. split
        // ---------------------------------------------------------------------
        // Pattern.split memotong teks. Argumen limit -1 menyimpan string kosong
        // di akhir; tanpa itu, trailing empty string dibuang. String kosong di
        // AWAL tetap disimpan, karena itu hasil `\\s+` diawali "" (lihat output).
        System.out.println("\n=== 5. split ===");
        System.out.println("  [,;] limit -1 : "
                + Arrays.toString(Pattern.compile("[,;]").split("a,b;c,,d", -1)));
        System.out.println("  [,;] default  : "
                + Arrays.toString(Pattern.compile("[,;]").split("a,b;c,,d")));
        System.out.println("  \\s+          : "
                + Arrays.toString(Pattern.compile("\\s+").split("  a b  c ")));

        // ---------------------------------------------------------------------
        // 6. Flag CASE_INSENSITIVE & MULTILINE
        // ---------------------------------------------------------------------
        // Flag di-passing ke compile(). CASE_INSENSITIVE mengabaikan huruf;
        // MULTILINE membuat ^ dan $ bekerja di awal/akhir setiap baris.
        System.out.println("\n=== 6. Flag CASE_INSENSITIVE & MULTILINE ===");
        Pattern abaHuruf = Pattern.compile("java", Pattern.CASE_INSENSITIVE);
        System.out.println("  CASE_INSENSITIVE \"JaVa\" : " + abaHuruf.matcher("JaVa").matches());
        System.out.println("  tanpa flag               : "
                + Pattern.compile("java").matcher("JaVa").matches());

        Pattern awalBaris = Pattern.compile("^Baris \\d+", Pattern.MULTILINE);
        Matcher baris = awalBaris.matcher("Baris 1\ntengah\nBaris 2");
        while (baris.find()) {
            System.out.println("  MULTILINE find : " + baris.group());
        }
        System.out.println("  tanpa MULTILINE: "
                + Pattern.compile("^Baris \\d+").matcher("Baris 1\ntengah\nBaris 2").find()
                + " (hanya baris pertama)");

        // ---------------------------------------------------------------------
        // 7. Validasi email sederhana
        // ---------------------------------------------------------------------
        // Pola ini hanya demonstrations: menolak spasi/@ ganda dan mengharuskan
        // titik plus TLD minimal dua huruf. Email sah seperti "a+b@x.travel"
        // atau alamat dengan domain IP tetap bisa ditolak.
        System.out.println("\n=== 7. Validasi email sederhana ===");
        Pattern email = Pattern.compile("^[^\\s@]+@[^\\s@]+\\.[A-Za-z]{2,}$");
        List<String> contoh = List.of("rani@contoh.id", "rani@contoh",
                "rani di contoh.id", "a.b+x@contoh.co.id");
        for (String alamat : contoh) {
            System.out.println("  " + alamat + " -> " + email.matcher(alamat).matches());
        }
        System.out.println("  ingat: ini bukan validator email yang sempurna");
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat pola `\\d{4}` dan uji `matches()` pada "2026" dan "26".
// 2. [Mudah]    Pakai `find()` untuk menghitung kata "java" (abaikan huruf)
//               dalam kalimat "Java dan JAVA itu java".
// 3. [Sedang]   Tulis named group `(?<jam>\\d{2}):(?<menit>\\d{2})`, lalu cetak
//               bagian jam dan menit dari "09:45".
// 4. [Sedang]   Pakai `replaceAll` dengan `$1` untuk menukar format "nama,tahun"
//               menjadi "tahun: nama".
// 5. [Tantangan] Gabungkan flag CASE_INSENSITIVE | MULTILINE untuk mencari
//               baris yang diawali "todo " (huruf apa pun), lalu cetak barisnya.
// =============================================================================
