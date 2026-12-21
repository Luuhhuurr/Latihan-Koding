/*
 * =============================================================================
 * MATERI 18 - EXCEPTION
 * =============================================================================
 *
 * PRASYARAT : materi 11-17 (class, method, koleksi)
 * ESTIMASI  : 50 menit
 * FILE      : 02_oop/18_exception.java
 *
 * PETA BAGIAN:
 *   1. Checked vs unchecked
 *   2. try / catch / finally
 *   3. Multi-catch
 *   4. throw dan custom exception
 *   5. Try-with-resources
 *   6. Pesan error & jangan menelan exception
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 02_oop/18_exception.java
 *   java -cp out ExceptionDemo
 *
 * CATATAN:
 *   Exception yang tidak ditangkap menghentikan program. Blok `finally`
 *   selalu jalan, bahkan saat exception terjadi. `try-with-resources` lebih
 *   aman daripada menutup resource di finally karena otomatis memanggil
 *   `close()`. Jangan pernah membiarkan blok `catch` kosong: itu menyembunyikan
 *   bug dan membuat program gagal tanpa jejak.
 * =============================================================================
 */

import java.io.BufferedReader;
import java.io.BufferedWriter;
import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;

class ExceptionDemo {
    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. Checked vs unchecked
        // ---------------------------------------------------------------------
        // Checked: kompiler memaksa penanganan (contoh: IOException).
        // Unchecked: tidak wajib ditangkap (contoh: IllegalArgumentException,
        //            NullPointerException, ArithmeticException).
        System.out.println("=== 1. Checked vs unchecked ===");
        try {
            bacaTeks(Path.of(System.getProperty("java.io.tmpdir"),
                    "file_yang_pasti_tidak_ada_18.txt"));
        } catch (IOException e) {
            System.out.println("  checked  -> " + e.getClass().getSimpleName()
                    + " wajib ditangkap");
        }
        try {
            validasiPositif(-1);
        } catch (IllegalArgumentException e) {
            System.out.println("  unchecked -> " + e.getClass().getSimpleName()
                    + ": " + e.getMessage());
        }

        // ---------------------------------------------------------------------
        // 2. try / catch / finally
        // ---------------------------------------------------------------------
        // `finally` dipakai untuk pekerjaan yang harus terjadi apa pun hasilnya,
        // misalnya menutup resource atau membersihkan file sementara.
        System.out.println("\n=== 2. try / catch / finally ===");
        try {
            System.out.println("  bagi(10, 2) = " + bagi(10, 2));
            System.out.println("  bagi(10, 0) = " + bagi(10, 0));
        } catch (ArithmeticException e) {
            System.out.println("  catch    : " + e.getMessage());
        } finally {
            System.out.println("  finally  : selalu dijalankan");
        }

        // ---------------------------------------------------------------------
        // 3. Multi-catch
        // ---------------------------------------------------------------------
        // Satu blok catch bisa menangani beberapa tipe sekaligus dengan `|`.
        System.out.println("\n=== 3. Multi-catch ===");
        try {
            String[] kosong = null;
            System.out.println("  panjang = " + kosong.length);
        } catch (ArithmeticException | NullPointerException e) {
            System.out.println("  tertangkap: " + e.getClass().getSimpleName());
        }
        try {
            bagi(4, 0);
        } catch (ArithmeticException | NullPointerException e) {
            System.out.println("  tertangkap: " + e.getClass().getSimpleName());
        }

        // ---------------------------------------------------------------------
        // 4. throw dan custom exception
        // ---------------------------------------------------------------------
        // `throw` melempar exception. Exception buatan sendiri boleh dibuat
        // dengan `extends Exception` (checked) atau `extends RuntimeException`.
        System.out.println("\n=== 4. throw & custom exception ===");
        try {
            validasiUsia(-3);
        } catch (UsiaInvalidException e) {
            System.out.println("  custom checked tertangkap: " + e.getMessage());
        }
        try {
            validasiUsia(17);
            System.out.println("  usia 17 diterima");
        } catch (UsiaInvalidException e) {
            System.out.println("  error: " + e.getMessage());
        }

        // ---------------------------------------------------------------------
        // 5. Try-with-resources
        // ---------------------------------------------------------------------
        // Resource yang ditulis di dalam `try (...)` ditutup otomatis,
        // walaupun terjadi error. File sementara tetap dibersihkan di akhir.
        System.out.println("\n=== 5. Try-with-resources ===");
        Path tmp = Path.of(System.getProperty("java.io.tmpdir"), "materi18_demo.txt");
        try {
            try (BufferedWriter w = Files.newBufferedWriter(tmp)) {
                w.write("baris pertama");
                w.newLine();
                w.write("baris kedua");
            }
            try (BufferedReader r = Files.newBufferedReader(tmp)) {
                System.out.println("  dibaca: " + r.readLine() + " | " + r.readLine());
            }
        } catch (IOException e) {
            System.out.println("  I/O error: " + e.getMessage());
        } finally {
            try {
                Files.deleteIfExists(tmp);
                System.out.println("  file sementara dibersihkan");
            } catch (IOException e) {
                System.out.println("  gagal membersihkan: " + e.getMessage());
            }
        }

        // ---------------------------------------------------------------------
        // 6. Pesan error & jangan menelan exception
        // ---------------------------------------------------------------------
        // getMessage() memberi penjelasan, bukan sekadar tipe. Nilai cadangan
        // boleh dipakai, tetapi jangan diamkan error tanpa penjelasan.
        System.out.println("\n=== 6. Pesan error & jangan menelan ===");
        try {
            bagi(7, 0);
        } catch (ArithmeticException e) {
            System.out.println("  getMessage() : " + e.getMessage());
            System.out.println("  tipe         : " + e.getClass().getSimpleName());
        }
        int hasilAman = 0;
        try {
            hasilAman = bagi(7, 0);
        } catch (ArithmeticException e) {
            hasilAman = -1;
        }
        System.out.println("  nilai cadangan saat error = " + hasilAman);
        System.out.print("  catch kosong: ");
        try {
            bagi(7, 0);
        } catch (ArithmeticException e) {
            // KESALAHAN: exception ditelan, jejaknya hilang.
        }
        System.out.println("program tetap jalan, tapi bug tersembunyi.");
    }

    static int bagi(int a, int b) {
        if (b == 0) {
            throw new ArithmeticException("pembagi tidak boleh nol");
        }
        return a / b;
    }

    static void validasiPositif(int n) {
        if (n < 0) {
            throw new IllegalArgumentException("angka harus lebih dari atau sama dengan 0");
        }
    }

    static void validasiUsia(int usia) throws UsiaInvalidException {
        if (usia < 18) {
            throw new UsiaInvalidException("usia minimal 18, diterima: " + usia);
        }
    }

    static String bacaTeks(Path path) throws IOException {
        return Files.readString(path);
    }
}

class UsiaInvalidException extends Exception {
    private static final long serialVersionUID = 1L;

    UsiaInvalidException(String pesan) {
        super(pesan);
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tulis method `bagi(int, int)` yang melempar
//               `IllegalArgumentException` bila pembagi nol, lalu tangkap di main.
// 2. [Mudah]    Cetak `getMessage()` dan `getClass().getSimpleName()` dari
//               sebuah exception yang Anda lempar sendiri.
// 3. [Sedang]   Buat custom checked exception `StokKurangException` dengan
//               constructor pesan, lalu pakai dalam method `ambil(int)`.
// 4. [Sedang]   Tulis blok try/catch/finally yang membaca file sementara
//               memakai try-with-resources, lalu hapus filenya di akhir.
// 5. [Tantangan] Buat method `parseUmur(String)` yang melempar custom exception
//               untuk teks bukan angka atau angka di luar 0-120, lalu panggil
//               dengan tiga data contoh dan tangkap masing-masing pesannya.
// =============================================================================
