/*
 * =============================================================================
 * MATERI 08 - ARRAY
 * =============================================================================
 *
 * PRASYARAT : materi 03 & 07 (tipe data, perulangan)
 * ESTIMASI  : 50 menit
 * FILE      : 01_dasar/08_array.java
 *
 * PETA BAGIAN:
 *   1. Array 1D: deklarasi & inisialisasi
 *   2. Panjang, indexing & bounds
 *   3. Arrays.toString, sort, binarySearch
 *   4. Arrays.fill & copyOf
 *   5. Array 2D
 *   6. Array of String & traversal tanpa stream
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 01_dasar/08_array.java
 *   java -cp out ArrayDemo
 *
 * CATATAN:
 *   Array berukuran tetap: panjangnya ditentukan saat dibuat dan tidak bisa
 *   diubah. Index mulai dari 0 sampai `length - 1`; mengakses di luar itu
 *   melempar ArrayIndexOutOfBoundsException. `Arrays.sort` mengubah array
 *   aslinya, jadi salin dulu dengan `copyOf` bila masih ingin data awal.
 * =============================================================================
 */

import java.util.Arrays;

class ArrayDemo {
    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. Array 1D: deklarasi & inisialisasi
        // ---------------------------------------------------------------------
        // Dua cara umum:
        //   new int[3]      -> semua elemen awalnya 0 (default untuk int)
        //   {10, 20, 30}    -> langsung diisi, panjangnya 3
        System.out.println("=== 1. Array 1D ===");
        int[] kosong = new int[3];
        int[] angka = {10, 20, 30};
        System.out.println("kosong = " + Arrays.toString(kosong));
        System.out.println("angka  = " + Arrays.toString(angka));
        kosong[0] = 7;
        kosong[2] = 9;
        System.out.println("setelah diisi = " + Arrays.toString(kosong));

        // ---------------------------------------------------------------------
        // 2. Panjang, indexing & bounds
        // ---------------------------------------------------------------------
        // `length` adalah field (bukan method). Index valid: 0..length-1.
        // Di luar rentang itu Java melempar exception; kita tangkap supaya
        // program tetap deterministik dan selesai.
        System.out.println("\n=== 2. Panjang & bounds ===");
        System.out.println("angka.length  = " + angka.length);
        System.out.println("angka[0]      = " + angka[0]);
        System.out.println("angka[2]      = " + angka[2]);
        try {
            System.out.println(angka[10]);
        } catch (ArrayIndexOutOfBoundsException e) {
            System.out.println("ArrayIndexOutOfBoundsException tertangkap: "
                    + "index 10 di luar panjang " + angka.length);
        }

        // ---------------------------------------------------------------------
        // 3. Arrays.toString, sort, binarySearch
        // ---------------------------------------------------------------------
        // `toString` untuk mencetak isi, `sort` mengurutkan secara inplace,
        // `binarySearch` hanya valid pada array yang sudah terurut.
        // Hasil negatif berarti tidak ketemu (nilai absolutnya = posisi sisipan).
        System.out.println("\n=== 3. Arrays.toString / sort / binarySearch ===");
        int[] acak = {7, 4, 2, 9};
        System.out.println("sebelum sort : " + Arrays.toString(acak));
        Arrays.sort(acak);
        System.out.println("sesudah sort : " + Arrays.toString(acak));
        System.out.println("cari 4       : index " + Arrays.binarySearch(acak, 4));
        int cari5 = Arrays.binarySearch(acak, 5);
        System.out.println("cari 5       : " + (cari5 < 0 ? "tidak ketemu" : "index " + cari5));

        // ---------------------------------------------------------------------
        // 4. Arrays.fill & copyOf
        // ---------------------------------------------------------------------
        // `fill` mengisi semua elemen dengan satu nilai. `copyOf` membuat
        // array baru; argumen kedua adalah panjang baru (boleh lebih panjang).
        System.out.println("\n=== 4. Arrays.fill & copyOf ===");
        int[] penuh = new int[4];
        Arrays.fill(penuh, 3);
        System.out.println("fill(3)      : " + Arrays.toString(penuh));
        int[] salinan = Arrays.copyOf(acak, 6);
        System.out.println("copyOf(acak,6): " + Arrays.toString(salinan));
        int[] potongan = Arrays.copyOf(acak, 2);
        System.out.println("copyOf(acak,2): " + Arrays.toString(potongan));

        // ---------------------------------------------------------------------
        // 5. Array 2D
        // ---------------------------------------------------------------------
        // Array 2D = array of array. `matriks.length` = jumlah baris,
        // `matriks[0].length` = jumlah kolom di baris pertama.
        System.out.println("\n=== 5. Array 2D ===");
        int[][] matriks = {{1, 2, 3}, {4, 5, 6}};
        System.out.println("deepToString : " + Arrays.deepToString(matriks));
        System.out.println("baris        : " + matriks.length);
        System.out.println("kolom baris 0: " + matriks[0].length);
        System.out.println("matriks[1][2]: " + matriks[1][2]);
        for (int baris = 0; baris < matriks.length; baris++) {
            System.out.print("  baris " + baris + ":");
            for (int kolom = 0; kolom < matriks[baris].length; kolom++) {
                System.out.print(" " + matriks[baris][kolom]);
            }
            System.out.println();
        }

        // ---------------------------------------------------------------------
        // 6. Array of String & traversal tanpa stream
        // ---------------------------------------------------------------------
        // Cara klasik: loop ber-index bila butuh posisi, for-each bila cukup
        // isi. Tidak memakai Stream API dulu supaya mekanismenya terlihat.
        System.out.println("\n=== 6. Array of String ===");
        String[] nama = {"Budi", "Ani", "Rani"};
        for (int idx = 0; idx < nama.length; idx++) {
            System.out.printf("  [%d] = %s%n", idx, nama[idx]);
        }
        System.out.print("for-each: ");
        for (String s : nama) {
            System.out.print(s + " ");
        }
        System.out.println();
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat array int berisi 5 nilai, cetak semua elemennya.
// 2. [Mudah]    Cetak panjang array tersebut dan elemen pertama serta terakhir.
// 3. [Sedang]   Urutkan array, lalu cari satu elemen dengan Arrays.binarySearch.
// 4. [Sedang]   Salin array memakai Arrays.copyOf menjadi panjang 7, isi
//               dua elemen baru dengan Arrays.fill, lalu cetak hasilnya.
// 5. [Tantangan] Buat array 2D 3x3 berisi angka 1..9 manual, lalu cetak jumlah
//               diagonal utama tanpa memakai stream.
// =============================================================================
