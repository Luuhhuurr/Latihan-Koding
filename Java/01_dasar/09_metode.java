/*
 * =============================================================================
 * MATERI 09 - METODE
 * =============================================================================
 *
 * PRASYARAT : materi 03-07 (variabel, operator, percabangan, perulangan)
 * ESTIMASI  : 55 menit
 * FILE      : 01_dasar/09_metode.java
 *
 * PETA BAGIAN:
 *   1. Deklarasi method & pemanggilan
 *   2. Parameter vs argumen
 *   3. `return` dan `void`
 *   4. Overload
 *   5. Varargs
 *   6. Rekursi: factorial
 *   7. Stack & early return
 *   8. Method static vs instance
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 01_dasar/09_metode.java
 *   java -cp out MetodeDemo
 *
 * CATATAN:
 *   Method static dipanggil lewat nama class tanpa objek; method instance
 *   memerlukan objek. Setiap pemanggilan rekursif mendapat stack frame baru,
 *   jadi harus ada kasus dasar (base case) supaya berhenti. `return` pada
 *   `void` boleh dipakai tanpa nilai untuk keluar lebih awal.
 * =============================================================================
 */

class MetodeDemo {
    // Field instance: milik objek, dipakai pada bagian 8.
    private int nilaiInstance = 7;

    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. Deklarasi method & pemanggilan
        // ---------------------------------------------------------------------
        // Bentuk: [modifier] TipeKembali nama(Parameter) { badan }
        // Method didefinisikan di level class (bukan di dalam method lain),
        // lalu dipanggil dari main dengan nama dan tanda kurung.
        System.out.println("=== 1. Deklarasi & pemanggilan ===");
        int hasil = tambah(3, 4);
        System.out.println("tambah(3, 4) = " + hasil);

        // ---------------------------------------------------------------------
        // 2. Parameter vs argumen
        // ---------------------------------------------------------------------
        // Parameter = variabel di deklarasi method (a, b).
        // Argumen   = nilai nyata yang dikirim saat pemanggilan (3, 4).
        // Untuk primitif, Java mengirim SALINAN nilai: mengubah parameter
        // di dalam method tidak mengubah variabel di pemanggil.
        System.out.println("\n=== 2. Parameter vs argumen ===");
        int x = 3;
        int y = 4;
        ubahNilai(x, y);
        System.out.println("setelah ubahNilai: x=" + x + ", y=" + y);
        System.out.println("nilai kembali     : " + tambah(x, y));

        // ---------------------------------------------------------------------
        // 3. `return` dan `void`
        // ---------------------------------------------------------------------
        // Method bertipe selain void WAJIB mengembalikan nilai dengan return.
        // Method void hanya melakukan aksi; ia boleh `return;` tanpa nilai
        // untuk keluar lebih awal.
        System.out.println("\n=== 3. return & void ===");
        System.out.println("maks(8, 12) = " + maks(8, 12));
        sapaan("Budi");
        sapaan(""); // akan keluar lebih awal, tanpa menyapa

        // ---------------------------------------------------------------------
        // 4. Overload
        // ---------------------------------------------------------------------
        // Beberapa method boleh bernama sama asal daftar parameternya beda
        // (jumlah atau tipe). Compiler memilih yang paling cocok.
        System.out.println("\n=== 4. Overload ===");
        System.out.println("tambah(int, int)       = " + tambah(3, 4));
        System.out.printf("tambah(double, double) = %.1f%n", tambah(3.5, 4.5));
        System.out.println("tambah(String, String) = " + tambah("Ja", "va"));

        // ---------------------------------------------------------------------
        // 5. Varargs
        // ---------------------------------------------------------------------
        // `Tipe... nama` menerima nol atau banyak argumen; di dalam method
        // diperlakukan sebagai array. Varargs harus jadi parameter terakhir.
        System.out.println("\n=== 5. Varargs ===");
        System.out.println("jumlah(1,2,3,4) = " + jumlah(1, 2, 3, 4));
        System.out.println("jumlah()        = " + jumlah());
        System.out.println("jumlah(5)       = " + jumlah(5));

        // ---------------------------------------------------------------------
        // 6. Rekursi: factorial
        // ---------------------------------------------------------------------
        // Rekursi = method memanggil dirinya sendiri. Kasus dasar: n <= 1
        // menghasilkan 1. Langkah rekursif: n * faktorial(n - 1).
        System.out.println("\n=== 6. Rekursi factorial ===");
        for (int n = 0; n <= 6; n++) {
            System.out.printf("  %d! = %d%n", n, faktorial(n));
        }

        // ---------------------------------------------------------------------
        // 7. Stack & early return
        // ---------------------------------------------------------------------
        // Setiap pemanggilan menambahkan frame baru ke call stack. `jejakRekursi`
        // mencetak indentasi supaya kedalaman frame terlihat. `cekBilangan`
        // memakai early return: keluar segera begitu jawaban sudah jelas.
        System.out.println("\n=== 7. Stack & early return ===");
        jejakRekursi(3);
        System.out.println("cekBilangan(-2) = " + cekBilangan(-2));
        System.out.println("cekBilangan(0)  = " + cekBilangan(0));
        System.out.println("cekBilangan(5)  = " + cekBilangan(5));

        // ---------------------------------------------------------------------
        // 8. Method static vs instance
        // ---------------------------------------------------------------------
        // Method static dipanggil lewat class: MetodeDemo.tambah(...).
        // Method instance butuh objek: objek.getNilaiInstance().
        // Method static TIDAK bisa mengakses field instance tanpa objek.
        System.out.println("\n=== 8. static vs instance ===");
        MetodeDemo objek = new MetodeDemo();
        System.out.println("via objek : " + objek.getNilaiInstance());
        System.out.println("via class : " + MetodeDemo.faktorial(4));
        System.out.println("main tetap static, jadi dipanggil JVM tanpa objek");
    }

    // --- Definisi method Pembantu -------------------------------------------

    static int tambah(int a, int b) {
        return a + b;
    }

    static double tambah(double a, double b) {
        return a + b;
    }

    static String tambah(String a, String b) {
        return a + b;
    }

    // Parameter a, b adalah SALINAN nilai; perubahan tidak menyentuh x, y di main.
    static void ubahNilai(int a, int b) {
        a = 99;
        b = 99;
    }

    static int maks(int a, int b) {
        return a >= b ? a : b;
    }

    static void sapaan(String nama) {
        if (nama.isEmpty()) {
            return; // keluar lebih awal dari method void
        }
        System.out.println("  Halo, " + nama + "!");
    }

    static int jumlah(int... angka) {
        int total = 0;
        for (int n : angka) {
            total += n;
        }
        return total;
    }

    static long faktorial(int n) {
        if (n <= 1) {
            return 1; // kasus dasar
        }
        return n * faktorial(n - 1); // langkah rekursif
    }

    static void jejakRekursi(int n) {
        String indent = "  ".repeat(3 - n);
        System.out.println(indent + "masuk n=" + n);
        if (n <= 1) {
            System.out.println(indent + "batang (kasus dasar)");
            return;
        }
        jejakRekursi(n - 1);
        System.out.println(indent + "keluar n=" + n);
    }

    static String cekBilangan(int n) {
        if (n < 0) {
            return "negatif";
        }
        if (n == 0) {
            return "nol";
        }
        return "positif";
    }

    // Method instance: harus dipanggil lewat objek.
    int getNilaiInstance() {
        return nilaiInstance;
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat method `static int kuadrat(int n)` lalu cetak kuadrat 1..5.
// 2. [Mudah]    Buat method void `tampilJudul(String s)` dan panggil dua kali.
// 3. [Sedang]   Tambahkan overload `kuadrat(double n)` lalu bandingkan hasilnya.
// 4. [Sedang]   Tulis ulang penjumlahan 1..N memakai varargs dan rekursi.
// 5. [Tantangan] Buat method instance dengan field sendiri, lalu tunjukkan
//               beda pemanggilan static vs instance dari dalam `main`.
// =============================================================================
