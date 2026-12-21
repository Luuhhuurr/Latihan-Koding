/*
 * =============================================================================
 * MATERI 06 - PERCABANGAN
 * =============================================================================
 *
 * PRASYARAT : materi 04 (operator & boolean)
 * ESTIMASI  : 50 menit
 * FILE      : 01_dasar/06_percabangan.java
 *
 * PETA BAGIAN:
 *   1. if / else if / else
 *   2. Nested if
 *   3. Switch expression dengan `->` (Java 14+)
 *   4. Multiple label & guard
 *   5. `yield` pada switch block
 *   6. Perbandingan if vs switch
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 01_dasar/06_percabangan.java
 *   java -cp out Percabangan
 *
 * CATATAN:
 *   Switch expression berbeda dengan switch statement: ia menghasilkan nilai,
 *   jadi harus mencakup semua kemungkinan (memakai `default`) dan setiap
 *   `case ->` langsung menghasilkan nilai tanpa `break`. `yield` dipakai bila
 *   cabang ditulis sebagai blok `{ ... }`.
 * =============================================================================
 */

class Percabangan {
    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. if / else if / else
        // ---------------------------------------------------------------------
        // Cabang dievaluasi dari atas; yang pertama benar akan dijalankan,
        // sisanya dilewati. Blok `{ }` boleh dihilangkan untuk satu statement,
        // tetapi tetap disarankan supaya tidak rawan bug.
        System.out.println("=== 1. if / else if / else ===");
        int nilai = 78;
        String predikat;
        if (nilai >= 90) {
            predikat = "A";
        } else if (nilai >= 75) {
            predikat = "B";
        } else if (nilai >= 60) {
            predikat = "C";
        } else {
            predikat = "D";
        }
        System.out.println("nilai " + nilai + " -> predikat " + predikat);

        // ---------------------------------------------------------------------
        // 2. Nested if
        // ---------------------------------------------------------------------
        // if di dalam if dipakai bila keputusan bertingkat: syarat luar harus
        // terpenuhi dulu sebelum syarat dalam diperiksa.
        System.out.println("\n=== 2. Nested if ===");
        boolean hujan = true;
        boolean adaPayung = false;
        String rencana;
        if (hujan) {
            if (adaPayung) {
                rencana = "jalan dengan payung";
            } else {
                rencana = "tunggu hujan reda";
            }
        } else {
            rencana = "jalan biasa";
        }
        System.out.println("hujan=" + hujan + ", payung=" + adaPayung
                + " -> " + rencana);

        // ---------------------------------------------------------------------
        // 3. Switch expression dengan `->` (Java 14+)
        // ---------------------------------------------------------------------
        // Switch expression menghasilkan satu nilai, jadi bisa langsung
        // disimpan. `->` menggantikan `:` + `break`; tidak ada fall-through.
        System.out.println("\n=== 3. Switch expression -> ===");
        int hari = 3;
        String namaHari = switch (hari) {
            case 1 -> "Senin";
            case 2 -> "Selasa";
            case 3 -> "Rabu";
            case 4 -> "Kamis";
            case 5 -> "Jumat";
            default -> "di luar hari kerja";
        };
        System.out.println("hari ke-" + hari + " = " + namaHari);

        // ---------------------------------------------------------------------
        // 4. Multiple label & guard
        // ---------------------------------------------------------------------
        // Beberapa label dipisah koma bila hasilnya sama: `case 6, 7 -> ...`.
        // Guard `when` (Java 21) menyaring pola: cabang hanya dipilih bila
        // kondisi tambahan bernilai benar.
        System.out.println("\n=== 4. Multiple label & guard ===");
        int skor = 85;
        String kategori = switch (skor / 10) {
            case 10, 9 -> "Sempurna";
            case 8, 7 -> "Baik";
            case 6 -> "Cukup";
            default -> "Perlu belajar";
        };
        System.out.println("skor " + skor + " -> " + kategori);

        Object data = -5;
        String tanda = switch (data) {
            case Integer i when i < 0 -> "negatif: " + i;
            case Integer i when i == 0 -> "nol";
            case Integer i -> "positif: " + i;
            default -> "bukan Integer";
        };
        System.out.println("data " + data + " -> " + tanda);

        // ---------------------------------------------------------------------
        // 5. `yield` pada switch block
        // ---------------------------------------------------------------------
        // Bila satu case butuh beberapa statement, tulis sebagai blok `{ }`.
        // `yield` mengembalikan nilai dari blok tersebut (bukan `return`).
        System.out.println("\n=== 5. yield ===");
        int bintang = 8;
        tampilInfo(bintang);
        String ulasan = switch (bintang) {
            case 9, 10 -> {
                String kata = "Istimewa";
                yield kata + "!";
            }
            case 8 -> {
                String kata = "Baik";
                yield kata + " sekali";
            }
            default -> "Cukup";
        };
        System.out.println(bintang + " bintang -> " + ulasan);

        // ---------------------------------------------------------------------
        // 6. Perbandingan if vs switch
        // ---------------------------------------------------------------------
        // if lebih fleksibel untuk rentang dan kondisi majemuk; switch lebih
        // rapi untuk memetakan nilai diskrit ke satu hasil.
        System.out.println("\n=== 6. if vs switch ===");
        String buah = "apel";
        int hargaIf;
        if ("apel".equals(buah)) {
            hargaIf = 5000;
        } else if ("pisang".equals(buah)) {
            hargaIf = 3000;
        } else {
            hargaIf = 0;
        }
        int hargaSwitch = switch (buah) {
            case "apel" -> 5000;
            case "pisang" -> 3000;
            default -> 0;
        };
        System.out.println("dengan if    : " + buah + " = " + hargaIf);
        System.out.println("dengan switch: " + buah + " = " + hargaSwitch);
    }

    // Method kecil untuk memperlihatkan bahwa blok case juga boleh memanggil
    // method biasa sebelum `yield` (bukan hanya menulis ekspresi tunggal).
    private static void tampilInfo(int bintang) {
        System.out.println("mengevaluasi " + bintang + " bintang...");
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat if/else if/else untuk mengubah angka 1-3 menjadi nama.
// 2. [Mudah]    Cetak "genap" atau "ganjil" dengan switch expression memakai `n % 2`.
// 3. [Sedang]   Ubah nested if pada bagian 2 menjadi satu kondisi `&&`,
//               lalu bandingkan hasilnya.
// 4. [Sedang]   Buat switch expression dengan tiga label yang menghasilkan
//               hasil sama, plus satu blok case memakai `yield`.
// 5. [Tantangan] Tulis ulang kategori nilai bagian 1 memakai switch expression
//               dengan guard, tanpa else if sama sekali.
// =============================================================================
