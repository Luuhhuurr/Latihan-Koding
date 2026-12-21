/*
 * =============================================================================
 * MATERI 04 - OPERATOR
 * =============================================================================
 *
 * PRASYARAT : materi 03 (variabel & tipe data)
 * ESTIMASI  : 45 menit
 * FILE      : 01_dasar/04_operator.java
 *
 * PETA BAGIAN:
 *   1. Aritmetika: + - * / %
 *   2. Division integer vs floating
 *   3. Operator perbandingan
 *   4. Logika && || ! dan short-circuit
 *   5. Bitwise & | ^ ~ << >>
 *   6. Operator ternary ? :
 *   7. Prioritas operator
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 01_dasar/04_operator.java
 *   java -cp out OperatorDemo
 *
 * CATATAN:
 *   `7 / 2` menghasilkan 3 karena kedua operand int; `7 / 2.0` menghasilkan 3.5.
 *   `&&` dan `||` bersifat short-circuit: sisi kanan tidak dievaluasi bila hasil
 *   sudah ditentukan sisi kirinya. Gunakan `&` / `|` bila ingin keduanya tetap jalan.
 * =============================================================================
 */

class OperatorDemo {
    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. Aritmetika: + - * / %
        // ---------------------------------------------------------------------
        // Operator aritmetika bekerja pada tipe numerik. `%` adalah sisa bagi
        // (modulo), bukan persen. `+` pada String berarti konkatenasi.
        System.out.println("=== 1. Aritmetika ===");
        int a = 17;
        int b = 5;
        System.out.println("17 + 5 = " + (a + b));
        System.out.println("17 - 5 = " + (a - b));
        System.out.println("17 * 5 = " + (a * b));
        System.out.println("17 / 5 = " + (a / b));
        System.out.println("17 % 5 = " + (a % b));
        System.out.println("\"x\" + 5 = " + ("x" + 5));

        // ---------------------------------------------------------------------
        // 2. Division integer vs floating
        // ---------------------------------------------------------------------
        // Bila kedua operand int, hasil pembagian dibulatkan ke bawah (truncated).
        // Salah satu operand double/float membuat hasilnya desimal.
        // Untuk negatif, Java memotong ke arah nol; tanda sisa mengikuti pembilang.
        System.out.println("\n=== 2. Integer vs floating division ===");
        int x = 7;
        int y = 2;
        System.out.println("7 / 2    = " + (x / y));
        System.out.println("7 / 2.0  = " + (x / 2.0));
        System.out.println("7 % 2    = " + (x % y));
        System.out.println("-7 / 2   = " + (-x / y));
        System.out.println("-7 % 2   = " + (-x % y));

        // ---------------------------------------------------------------------
        // 3. Operator perbandingan
        // ---------------------------------------------------------------------
        // Hasilnya selalu boolean. `==` membandingkan nilai untuk primitif,
        // tetapi membandingkan referensi untuk objek (lihat materi String).
        System.out.println("\n=== 3. Perbandingan ===");
        int p = 10;
        int q = 20;
        System.out.println("10 == 20 : " + (p == q));
        System.out.println("10 != 20 : " + (p != q));
        System.out.println("10 <  20 : " + (p < q));
        System.out.println("10 >  20 : " + (p > q));
        System.out.println("10 <= 10 : " + (p <= 10));
        System.out.println("20 >= 20 : " + (q >= 20));

        // ---------------------------------------------------------------------
        // 4. Logika && || ! dan short-circuit
        // ---------------------------------------------------------------------
        // && = AND, || = OR, ! = NOT. Keduanya short-circuit: evaluasi
        // dihentikan lebih awal bila hasil akhir sudah pasti. Method `cek`
        // di bawah mencetak jejak supaya kita bisa melihat mana yang dipanggil.
        System.out.println("\n=== 4. Logika & short-circuit ===");
        boolean hasil1 = false && cek("kanan-1", true);
        System.out.println("false && cek   = " + hasil1 + " (kanan-1 TIDAK dipanggil)");
        boolean hasil2 = true || cek("kanan-2", false);
        System.out.println("true  || cek   = " + hasil2 + " (kanan-2 TIDAK dipanggil)");
        boolean hasil3 = true && cek("kanan-3", true);
        System.out.println("true  && cek   = " + hasil3 + " (kanan-3 dipanggil)");
        System.out.println("!(10 > 20)     = " + !(p > q));
        // Bandingkan: `&` dan `|` tidak short-circuit, selalu mengevaluasi kedua sisi.
        boolean hasil4 = false & cek("kanan-4", true);
        System.out.println("false & cek    = " + hasil4 + " (kanan-4 tetap dipanggil)");

        // ---------------------------------------------------------------------
        // 5. Bitwise & | ^ ~ << >>
        // ---------------------------------------------------------------------
        // Operator ini bekerja per bit pada bilangan bulat.
        // & AND, | OR, ^ XOR, ~ invers, << geser kiri, >> geser kanan.
        System.out.println("\n=== 5. Bitwise ===");
        int m = 0b1100; // 12
        int n = 0b1010; // 10
        System.out.printf("m=%d (%s), n=%d (%s)%n",
                m, Integer.toBinaryString(m), n, Integer.toBinaryString(n));
        System.out.printf("m & n  = %d (%s)%n", m & n, Integer.toBinaryString(m & n));
        System.out.printf("m | n  = %d (%s)%n", m | n, Integer.toBinaryString(m | n));
        System.out.printf("m ^ n  = %d (%s)%n", m ^ n, Integer.toBinaryString(m ^ n));
        System.out.printf("~5     = %d%n", ~5);
        System.out.printf("1 << 3 = %d, 16 >> 2 = %d%n", 1 << 3, 16 >> 2);

        // ---------------------------------------------------------------------
        // 6. Operator ternary ? :
        // ---------------------------------------------------------------------
        // Bentuk ringkas dari if/else: `kondisi ? nilaiJikaBenar : nilaiJikaSalah`.
        // Hasilnya bisa langsung disimpan atau dicetak.
        System.out.println("\n=== 6. Ternary ===");
        int nilai = 75;
        String status = nilai >= 60 ? "Lulus" : "Gagal";
        System.out.println("nilai " + nilai + " -> " + status);
        System.out.println("genap? " + (nilai % 2 == 0 ? "ya" : "tidak"));

        // ---------------------------------------------------------------------
        // 7. Prioritas operator
        // ---------------------------------------------------------------------
        // Urutan (tinggi ke rendah): unary -> * / % -> + - -> perbandingan
        // -> == != -> & -> ^ -> | -> && -> || -> ternary -> assignment.
        // Kerangkai dengan `()` bila ragu, supaya niat kode jelas.
        System.out.println("\n=== 7. Prioritas ===");
        int h1 = 1 + 2 * 3;
        int h2 = (1 + 2) * 3;
        boolean h3 = 2 + 3 > 4 && 5 < 6; // (2+3 > 4) && (5 < 6)
        System.out.println("1 + 2 * 3        = " + h1);
        System.out.println("(1 + 2) * 3      = " + h2);
        System.out.println("2+3 > 4 && 5 < 6 = " + h3);
    }

    // Method pembantu untuk membuktikan short-circuit: setiap pemanggilan
    // meninggalkan jejak di output, lalu mengembalikan nilai boolean diberikan.
    private static boolean cek(String label, boolean hasil) {
        System.out.println("  -> cek(" + label + ") dipanggil");
        return hasil;
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Hitung dan cetak `17 % 5`, `17 / 5`, dan `17 / 5.0`.
// 2. [Mudah]    Cetak hasil dari `true || false`, `false && true`, dan `!false`.
// 3. [Sedang]   Tanpa menjalankan, tentukan nilai `1 + 2 * 3 - 4 / 2`, lalu
//               buktikan dengan menambahkan program kecil di main.
// 4. [Sedang]   Tulis ulang kondisi `usia >= 18 && punyaKartu` memakai ternary
//               yang menghasilkan teks "boleh masuk" / "tidak boleh".
// 5. [Tantangan] Buat method seperti `cek` di atas, lalu bandingkan jejak output
//               antara `false && cek(...)` dan `false & cek(...)`.
// =============================================================================
