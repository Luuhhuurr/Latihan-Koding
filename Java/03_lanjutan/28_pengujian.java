/*
 * =============================================================================
 * MATERI 28 - PENGUJIAN TANPA JUNIT
 * =============================================================================
 *
 * PRASYARAT : materi 09 (metode), materi 18 (exception)
 * ESTIMASI  : 45 menit
 * FILE      : 03_lanjutan/28_pengujian.java
 *
 * PETA BAGIAN:
 *   1. Kenapa membuat harness sendiri
 *   2. Fungsi test() dan pencatat hasil
 *   3. check(), assertEquals(), assertTrue()
 *   4. assertThrows() untuk exception
 *   5. Test fungsi nyata: diskon, palindrome, parsing
 *   6. Keyword assert dan flag -ea
 *   7. Ringkasan jumlah test
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 03_lanjutan/28_pengujian.java
 *   java -cp out Pengujian
 *   java -ea -cp out Pengujian        (mengaktifkan keyword assert)
 *
 * CATATAN:
 *   JUnit bukan bagian dari JDK, jadi materi ini memakai harness
 *   mandiri: test() menjalankan satu kasus, check() melempar AssertionError,
 *   dan semua hasil dihitung sendiri. Semua test di file ini LULUS saat
 *   dijalankan. Keyword `assert` DINONAKTIFKAN secara default; aktifkan dengan
 *   -ea. Jangan samakan `assert` JVM dengan fungsi assertThrows buatan kita.
 * =============================================================================
 */

import java.util.Locale;
import java.util.Objects;

class Pengujian {
    private static int lolos = 0;
    private static int gagal = 0;

    // -------------------------------------------------------------------------
    // 1 & 2. Harness: pencatat hasil dan fungsi test()
    // -------------------------------------------------------------------------
    // test() menerima nama test dan Runnable berisi pemeriksaan. Bila tidak
    // ada exception, test lolos. AssertionError berarti expectations tidak
    // terpenuhi; RuntimeException berarti ada bug/keadaan tak terduga.
    // Keduanya dicatat, tidak dihempaskan, supaya program tetap lanjut ke test
    // berikutnya dan bisa membuat ringkasan.
    private static void test(String nama, Runnable kasus) {
        try {
            kasus.run();
            lolos++;
            System.out.println("  [LOLOS] " + nama);
        } catch (AssertionError e) {
            gagal++;
            System.out.println("  [GAGAL] " + nama + " -> " + e.getMessage());
        } catch (RuntimeException e) {
            gagal++;
            System.out.println("  [GAGAL] " + nama + " -> "
                    + e.getClass().getSimpleName() + ": " + e.getMessage());
        }
    }

    // check() adalah "jantung" harness: bila kondisi false, lempar AssertionError.
    private static void check(boolean kondisi, String pesan) {
        if (!kondisi) {
            throw new AssertionError(pesan);
        }
    }

    private static void assertEquals(Object diharapkan, Object aktual) {
        check(Objects.equals(diharapkan, aktual),
                "diharapkan <" + diharapkan + "> tetapi dapat <" + aktual + ">");
    }

    private static void assertTrue(boolean kondisi, String pesan) {
        check(kondisi, pesan);
    }

    // assertThrows() menjalankan aksi, lalu memastikan exception bertipe tertentu
    // benar-benar dilempar. Fungsi mengembalikan exception supaya pesannya bisa
    // diperiksa lebih lanjut.
    private static <T extends Throwable> T assertThrows(Class<T> tipe, Runnable aksi) {
        try {
            aksi.run();
        } catch (Throwable t) {
            if (tipe.isInstance(t)) {
                return tipe.cast(t);
            }
            throw new AssertionError("diharapkan " + tipe.getSimpleName()
                    + " tetapi dapat " + t.getClass().getSimpleName());
        }
        throw new AssertionError("diharapkan " + tipe.getSimpleName()
                + " tetapi tidak ada exception yang dilempar");
    }

    // -------------------------------------------------------------------------
    // Fungsi nyata yang akan diuji (tanpa JUnit)
    // -------------------------------------------------------------------------
    private static int hargaDiskon(int harga, int persen) {
        if (persen < 0 || persen > 100) {
            throw new IllegalArgumentException("persen harus di rentang 0..100");
        }
        return harga - (harga * persen / 100);
    }

    private static boolean isPalindrome(String teks) {
        String bersih = teks.toLowerCase(Locale.ROOT).replaceAll("[^a-z0-9]", "");
        return bersih.equals(new StringBuilder(bersih).reverse().toString());
    }

    private static int parseAngka(String teks) {
        return Integer.parseInt(teks.trim());
    }

    private static void validasiPositif(int nilai) {
        assert nilai > 0 : "nilai harus positif";
        assertTrue(nilai > 0, "nilai tetap positif");
    }

    public static void main(String[] args) {
        System.out.println("=== 1. Harness uji mandiri ===");
        System.out.println("  JUnit bukan bawaan JDK -> kita buat test(), check(),");
        System.out.println("  assertEquals(), assertTrue(), dan assertThrows() sendiri.");

        // ---------------------------------------------------------------------
        // 2. Fungsi test() dan pencatat hasil
        // ---------------------------------------------------------------------
        System.out.println("\n=== 2. test() & pencatat hasil ===");
        test("test yang lolos tercatat", () -> {
            System.out.println("    (di dalam test: 1 + 1 = " + (1 + 1) + ")");
        });
        // Kegagalan sengaja dibungkus supaya tetap LOLOS: ini mendemonstrasikan
        // bahwa test() benar-benar menangkap AssertionError, bukan mengabaikannya.
        test("test() menangkap AssertionError", () -> {
            AssertionError error = assertThrows(AssertionError.class,
                    () -> check(false, "sengaja gagal"));
            assertEquals("sengaja gagal", error.getMessage());
        });

        // ---------------------------------------------------------------------
        // 3. check(), assertEquals(), assertTrue()
        // ---------------------------------------------------------------------
        System.out.println("\n=== 3. check / assertEquals / assertTrue ===");
        test("check menerima kondisi benar", () -> check(3 > 2, "3 harus lebih besar dari 2"));
        test("assertEquals membandingkan nilai", () -> assertEquals(8, 4 + 4));
        test("assertTrue memeriksa boolean", () -> assertTrue("java".startsWith("ja"),
                "awalan string harus 'ja'"));

        // ---------------------------------------------------------------------
        // 4. assertThrows() untuk exception
        // ---------------------------------------------------------------------
        System.out.println("\n=== 4. assertThrows ===");
        test("assertThrows mendeteksi NumberFormatException", () -> {
            NumberFormatException e = assertThrows(NumberFormatException.class,
                    () -> Integer.parseInt("bukan-angka"));
            assertTrue(e.getMessage() != null, "pesan exception tidak boleh null");
        });
        test("assertThrows gagal bila tipe salah", () -> {
            AssertionError e = assertThrows(AssertionError.class, () ->
                    assertThrows(IllegalStateException.class, () -> {
                        throw new IllegalArgumentException("tipe lain");
                    }));
            assertTrue(e.getMessage().contains("IllegalStateException"),
                    "pesan harus menyebut tipe yang diharapkan");
        });

        // ---------------------------------------------------------------------
        // 5. Test fungsi nyata
        // ---------------------------------------------------------------------
        System.out.println("\n=== 5. Test fungsi nyata ===");
        test("diskon 10 persen", () -> assertEquals(90000, hargaDiskon(100000, 10)));
        test("diskon 0 persen", () -> assertEquals(5000, hargaDiskon(5000, 0)));
        test("diskon 100 persen", () -> assertEquals(0, hargaDiskon(5000, 100)));
        test("diskon persen di luar rentang", () -> {
            IllegalArgumentException e = assertThrows(IllegalArgumentException.class,
                    () -> hargaDiskon(1000, 120));
            assertTrue(e.getMessage().contains("0..100"), "pesan error harus jelas");
        });
        test("palindrome sederhana", () -> assertTrue(isPalindrome("katak"), "'katak' palindrome"));
        test("palindrome abaikan huruf besar", () -> assertTrue(isPalindrome("KATAK"),
                "huruf besar tetap palindrome"));
        test("palindrome dengan tanda baca", () -> assertTrue(
                isPalindrome("A man, a plan, a canal: Panama"), "kalimat klasik"));
        test("bukan palindrome", () -> assertTrue(!isPalindrome("java"), "'java' bukan palindrome"));
        test("parse angka biasa", () -> assertEquals(42, parseAngka("42")));
        test("parse angka dengan spasi", () -> assertEquals(-7, parseAngka(" -7 ")));
        test("parse teks bukan angka", () -> assertThrows(NumberFormatException.class,
                () -> parseAngka("xyz")));

        // ---------------------------------------------------------------------
        // 6. Keyword assert dan -ea
        // ---------------------------------------------------------------------
        // `assert kondisi : pesan;` adalah fitur JVM, beda dengan assertThrows()
        // buatan kita. Secara default JVM MENONAKTIFKAN assert, jadi ekspresi
        // di dalamnya bahkan tidak dievaluasi. Aktifkan dengan `java -ea`.
        System.out.println("\n=== 6. Keyword assert & -ea ===");
        test("validasiPositif dengan nilai benar", () -> validasiPositif(5));
        boolean assertAktif = false;
        assert (assertAktif = true);
        System.out.println("  status assert JVM: "
                + (assertAktif ? "aktif (-ea)" : "nonaktif (default)"));
        System.out.println("  tanpa -ea, assert yang salah pun diabaikan JVM");

        // ---------------------------------------------------------------------
        // 7. Ringkasan
        // ---------------------------------------------------------------------
        System.out.println("\n=== 7. Ringkasan ===");
        System.out.println("  total test : " + (lolos + gagal));
        System.out.println("  lolos      : " + lolos);
        System.out.println("  gagal      : " + gagal);
        System.out.println("  status     : " + (gagal == 0 ? "SEMUA LOLOS" : "ADA YANG GAGAL"));
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tambahkan test untuk hargaDiskon(20000, 25) dan cek hasilnya.
// 2. [Mudah]    Tambahkan test palindrome untuk string kosong, lalu jelaskan
//               kenapa hasilnya bisa benar atau salah tergantung definisi Anda.
// 3. [Sedang]   Buat fungsi luasLingkaran(double jari) dan 3 test memakai
//               assertEquals dengan toleransi (delta) kecil.
// 4. [Sedang]   Tambahkan fungsi bagi(a, b) yang melempar ArithmeticException
//               untuk b == 0, lalu uji dengan assertThrows.
// 5. [Tantangan] Ubah test() supaya mencatat durasi tiap test dalam nanodetik
//               dan mencetak test terlama di ringkasan. Semua test tetap lulus.
// =============================================================================
