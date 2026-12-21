/*
 * =============================================================================
 * MATERI 07 - PERULANGAN
 * =============================================================================
 *
 * PRASYARAT : materi 04-06 (operator, output, percabangan)
 * ESTIMASI  : 50 menit
 * FILE      : 01_dasar/07_perulangan.java
 *
 * PETA BAGIAN:
 *   1. Perulangan for
 *   2. Perulangan while
 *   3. Perulangan do-while
 *   4. Perulangan for-each
 *   5. break & continue
 *   6. Labeled break & nested loop
 *   7. Jaga-jaga infinite loop
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 01_dasar/07_perulangan.java
 *   java -cp out Perulangan
 *
 * CATATAN:
 *   `for` cocok bila jumlah iterasi sudah diketahui, `while` bila bergantung
 *   kondisi, `do-while` bila badan wajib jalan minimal sekali. `for-each`
 *   tidak bisa mengubah isi array lewat variabel loop, dan tidak punya index.
 *   Setiap loop harus punya jalan keluar, kalau tidak akan berjalan selamanya.
 * =============================================================================
 */

class Perulangan {
    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. Perulangan for
        // ---------------------------------------------------------------------
        // Bentuk: for (init; kondisi; update). Koordinator `i` hanya hidup
        // di dalam loop. Di sini kita menjumlahkan 1 sampai 10.
        System.out.println("=== 1. for ===");
        int total = 0;
        for (int i = 1; i <= 10; i++) {
            total += i;
        }
        System.out.println("jumlah 1..10 = " + total);
        for (int i = 1; i <= 3; i++) {
            System.out.println("  iterasi ke-" + i);
        }

        // ---------------------------------------------------------------------
        // 2. Perulangan while
        // ---------------------------------------------------------------------
        // Kondisi diperiksa SEBELUM badan. Bila awalnya false, badan tidak
        // pernah jalan. Update kondisi harus dilakukan di dalam badan.
        System.out.println("\n=== 2. while ===");
        int mundur = 3;
        while (mundur > 0) {
            System.out.println("  hitung mundur: " + mundur);
            mundur--;
        }
        System.out.println("  selesai");

        // ---------------------------------------------------------------------
        // 3. Perulangan do-while
        // ---------------------------------------------------------------------
        // Kondisi diperiksa SESUDAH badan, jadi badan selalu jalan minimal
        // sekali meski kondisi awalnya false. Cocok untuk menu/validasi.
        System.out.println("\n=== 3. do-while ===");
        int percobaan = 0;
        do {
            System.out.println("  badan jalan walaupun kondisi awalnya false");
            percobaan++;
        } while (percobaan < 0);
        System.out.println("  percobaan = " + percobaan);

        // ---------------------------------------------------------------------
        // 4. Perulangan for-each
        // ---------------------------------------------------------------------
        // Bentuk: for (Tipe variabel : koleksi). Lebih ringkas bila yang
        // dibutuhkan hanya isinya, bukan index-nya.
        System.out.println("\n=== 4. for-each ===");
        int[] nilai = {4, 6, 8};
        for (int n : nilai) {
            System.out.println("  nilai = " + n);
        }
        String[] daftar = {"Budi", "Ani"};
        for (String orang : daftar) {
            System.out.println("  orang = " + orang);
        }

        // ---------------------------------------------------------------------
        // 5. break & continue
        // ---------------------------------------------------------------------
        // `break` keluar dari loop; `continue` melewati sisa badan dan lanjut
        // ke iterasi berikutnya. Di sini bilangan genap dilewati, lalu loop
        // dihentikan saat mencapai 8.
        System.out.println("\n=== 5. break & continue ===");
        for (int i = 1; i <= 10; i++) {
            if (i % 2 == 0) {
                continue;
            }
            if (i == 9) {
                break;
            }
            System.out.println("  giliran ganjil: " + i);
        }
        System.out.println("  loop selesai");

        // ---------------------------------------------------------------------
        // 6. Labeled break & nested loop
        // ---------------------------------------------------------------------
        // `break` biasa hanya keluar dari loop terdekat. Dengan label
        // (`nama:`), kita bisa keluar dari loop luar sekaligus.
        System.out.println("\n=== 6. Labeled break & nested loop ===");
        cari:
        for (int i = 1; i <= 3; i++) {
            for (int j = 1; j <= 3; j++) {
                System.out.printf("  pasangan (%d,%d)%n", i, j);
                if (i + j == 4) {
                    System.out.println("  ketemu! keluar dari kedua loop");
                    break cari;
                }
            }
        }

        // ---------------------------------------------------------------------
        // 7. Jaga-jaga infinite loop
        // ---------------------------------------------------------------------
        // `while (true)` / `for (;;)` tidak punya kondisi berhenti otomatis.
        // Bila dipakai, harus ada `break` yang dijamin tercapai. Contoh di
        // bawah aman karena pengaman selalu naik dan berhenti di 3.
        System.out.println("\n=== 7. Menjaga infinite loop ===");
        int pengaman = 0;
        for (;;) {
            System.out.println("  putaran ke-" + pengaman);
            pengaman++;
            if (pengaman == 3) {
                break;
            }
        }
        // while (true) { System.out.println("tidak ada break!"); } // jangan!
        System.out.println("  program tetap selesai dengan selamat");
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Cetak angka 1 sampai 5 memakai `for`, lalu ulangi dengan `while`.
// 2. [Mudah]    Cetak "mulai" sekali memakai `do-while` dengan kondisi false.
// 3. [Sedang]   Jumlahkan bilangan ganjil 1..20 dengan `for` + `continue`.
// 4. [Sedang]   Buat tabel perkalian 2x2 memakai nested loop, lalu hentikan
//               lebih awal dengan labeled break saat hasil melebihi 5.
// 5. [Tantangan] Cetak pola segitiga bintang 5 baris tanpa array, hanya nested
//               loop dan `continue` (tidak boleh memakai `String.repeat`).
// =============================================================================
