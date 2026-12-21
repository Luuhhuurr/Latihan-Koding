/*
 * =============================================================================
 * MATERI 05 - INPUT & OUTPUT
 * =============================================================================
 *
 * PRASYARAT : materi 01-03 (main, variabel, tipe data)
 * ESTIMASI  : 45 menit
 * FILE      : 01_dasar/05_input_output.java
 *
 * PETA BAGIAN:
 *   1. System.out.print, println, printf
 *   2. String.format
 *   3. Format specifier, width & precision
 *   4. Parsing String ke angka
 *   5. Argumen command line (CLI)
 *   6. Catatan tentang Scanner
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 01_dasar/05_input_output.java
 *   java -cp out InputOutput
 *   java -cp out InputOutput apel 7
 *
 * CATATAN:
 *   `%n` lebih portabel daripada `\n` karena mengikuti newline sistem operasi.
 *   `printf`/`format` memakai Locale default; gunakan `Locale.ROOT` bila ingin
 *   titik sebagai pemisah desimal di semua mesin. Demo ini sengaja tidak
 *   menunggu input: `Scanner` hanya ditunjukkan sebagai komentar.
 * =============================================================================
 */

import java.util.Locale;

class InputOutput {
    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. System.out.print, println, printf
        // ---------------------------------------------------------------------
        // print    : menulis tanpa pindah baris.
        // println  : menulis lalu pindah baris (println() saja = baris kosong).
        // printf   : menulis memakai template format (mirip `printf` di C).
        System.out.println("=== 1. print / println / printf ===");
        System.out.print("print  : ");
        System.out.println("baris yang sama");
        System.out.println("println: otomatis pindah baris");
        System.out.println(); // baris kosong
        System.out.printf(Locale.ROOT, "printf : %s punya %d apel%n", "Budi", 3);

        // ---------------------------------------------------------------------
        // 2. String.format
        // ---------------------------------------------------------------------
        // `String.format` mengembalikan String; `printf` langsung mencetaknya.
        // Pola formatnya identik. Berguna bila hasil mau disimpan/dikirim.
        System.out.println("\n=== 2. String.format ===");
        String kalimat = String.format(Locale.ROOT, "%s belajar %s selama %d hari",
                "Ani", "Java", 5);
        System.out.println(kalimat);
        System.out.println("panjang kalimat = " + kalimat.length());

        // ---------------------------------------------------------------------
        // 3. Format specifier, width & precision
        // ---------------------------------------------------------------------
        // %s String | %d integer | %f float | %c char | %b boolean | %% tanda %
        // %10s = lebar minimal 10 (kanan), %-10s = rata kiri.
        // %05d = diisi nol di depan, %.2f = 2 angka di belakang koma.
        System.out.println("\n=== 3. Specifier, width, precision ===");
        System.out.printf(Locale.ROOT, "[%10s]%n", "Java");
        System.out.printf(Locale.ROOT, "[%-10s]%n", "Java");
        System.out.printf(Locale.ROOT, "[%05d]%n", 42);
        System.out.printf(Locale.ROOT, "[%.3f]%n", 3.14159);
        System.out.printf(Locale.ROOT, "[%8.2f]%n", 3.14159);
        System.out.printf(Locale.ROOT, "%% = seratus persen, bool = %b, char = %c%n", true, 'J');
        System.out.println(String.format(Locale.ROOT, "%d + %d = %d", 2, 3, 5));

        // ---------------------------------------------------------------------
        // 4. Parsing String ke angka
        // ---------------------------------------------------------------------
        // `Integer.parseInt`, `Long.parseLong`, `Double.parseDouble`, dan
        // `Boolean.parseBoolean` mengubah teks menjadi nilai. Teks yang tidak
        // valid melempar NumberFormatException, jadi dibungkus try/catch.
        System.out.println("\n=== 4. Parsing String ke angka ===");
        int bulat = Integer.parseInt("42");
        long panjang = Long.parseLong("9000000000");
        double desimal = Double.parseDouble("3.14");
        boolean flag = Boolean.parseBoolean("true");
        System.out.println("parseInt(\"42\")       = " + bulat);
        System.out.println("parseLong(...)       = " + panjang);
        System.out.printf(Locale.ROOT, "parseDouble(\"3.14\") = %.2f%n", desimal);
        System.out.println("parseBoolean        = " + flag);
        try {
            int gagal = Integer.parseInt("bukan-angka");
            System.out.println("hasil: " + gagal);
        } catch (NumberFormatException e) {
            System.out.println("NumberFormatException tertangkap: teks bukan angka");
        }

        // ---------------------------------------------------------------------
        // 5. Argumen command line (CLI)
        // ---------------------------------------------------------------------
        // Semua argumen masuk ke `String[] args`. Demo tetap deterministik:
        // bila tidak ada argumen, pakai data contoh yang sudah disiapkan.
        System.out.println("\n=== 5. Argumen command line ===");
        System.out.println("jumlah argumen diterima = " + args.length);
        String[] data = args.length >= 2 ? args : new String[] {"apel", "7"};
        System.out.println("data dipakai            = " + data[0] + ", " + data[1]);
        try {
            int jumlah = Integer.parseInt(data[1]);
            System.out.printf(Locale.ROOT, "%s x %d = %d%n",
                    data[0], jumlah, jumlah * 2);
        } catch (NumberFormatException e) {
            System.out.println("argumen kedua bukan angka, lewati perhitungan");
        }
        System.out.println("Coba: java -cp out InputOutput apel 7");

        // ---------------------------------------------------------------------
        // 6. Catatan tentang Scanner
        // ---------------------------------------------------------------------
        // Scanner berguna untuk input interaktif, tetapi memblokir program
        // sampai pengguna menekan Enter. Itu sebabnya demo utama tidak
        // memakainya. Contoh bila memang ingin interaktif:
        //
        //   import java.util.Scanner;
        //   Scanner scanner = new Scanner(System.in);
        //   System.out.print("Nama: ");
        //   String nama = scanner.nextLine();
        //   int usia = scanner.nextInt();
        //   scanner.close(); // tutup saat selesai
        //
        // Ingat: nextInt() meninggalkan newline; panggil nextLine() sekali
        // untuk membuangnya sebelum membaca teks berikutnya.
        System.out.println("\n=== 6. Scanner (hanya catatan) ===");
        System.out.println("Demo ini sengaja tidak menunggu input keyboard.");
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Cetak "Halo" dengan print, lalu "Dunia" dengan println.
// 2. [Mudah]    Pakai printf untuk mencetak `%s = %d` dengan `%n` di akhir.
// 3. [Sedang]   Format angka 12345.6789 menjadi `[  12345.68]` memakai width
//               dan precision, lalu simpan hasilnya dengan String.format.
// 4. [Sedang]   Parsing empat string berbeda ke int, long, double, boolean,
//               lalu cetak hasilnya dengan label.
// 5. [Tantangan] Jalankan program dengan dua argumen, lalu ubah kode supaya
//               argumen pertama dijadikan nama dan kedua dijadikan usia.
// =============================================================================
