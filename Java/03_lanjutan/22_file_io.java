/*
 * =============================================================================
 * MATERI 22 - FILE I/O DENGAN NIO
 * =============================================================================
 *
 * PRASYARAT : materi 18 (exception & try-with-resources), materi 16 (List)
 * ESTIMASI  : 45 menit
 * FILE      : 03_lanjutan/22_file_io.java
 *
 * PETA BAGIAN:
 *   1. Path & Paths: alamat file
 *   2. Files: createDirectories, exists, writeString, readString
 *   3. BufferedReader & BufferedWriter
 *   4. Files.lines dengan try-with-resources
 *   5. Files.delete dan membersihkan folder sementara
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 03_lanjutan/22_file_io.java
 *   java -cp out FileIoDemo
 *
 * CATATAN:
 *   Selalu tutup resource dengan try-with-resources, termasuk stream dari
 *   `Files.lines`. Folder demo diambil dari `System.getProperty("java.io.tmpdir")`
 *   dan dihapus di blok `finally`, sehingga tidak ada berkas yang tertinggal
 *   di repo. `IOException` bersifat checked: harus ditangani atau diteruskan.
 * =============================================================================
 */

import java.io.BufferedReader;
import java.io.BufferedWriter;
import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.ArrayList;
import java.util.List;
import java.util.stream.Stream;

class FileIoDemo {
    public static void main(String[] args) {
        // Nama folder tetap agar output mudah dibandingkan; isinya dibersihkan
        // di akhir program (lihat blok finally di bawah).
        Path folder = Paths.get(System.getProperty("java.io.tmpdir"),
                "materi_java_file_io_demo");
        Path fileTeks = folder.resolve("catatan.txt");
        Path fileBaris = folder.resolve("baris.txt");
        Path fileGaris = folder.resolve("garis.txt");

        System.out.println("=== 1. Path & Paths ===");
        System.out.println("  nama folder sementara : " + folder.getFileName());
        System.out.println("  path relatif          : " + Paths.get("data", "catatan.txt"));
        System.out.println("  Path.of setara dengan : " + Path.of("data", "catatan.txt"));
        System.out.println("  file di dalam folder  : " + fileTeks.getFileName());

        try {
            // -----------------------------------------------------------------
            // 2. Files: folder & teks
            // -----------------------------------------------------------------
            // createDirectories mirip `mkdir -p`: aman bila folder sudah ada.
            // writeString/readString adalah cara paling pendek untuk file teks;
            // charset UTF-8 ditulis eksplisit agar tidak bergantung platform.
            Files.createDirectories(folder);
            System.out.println("\n=== 2. Files: folder & teks ===");
            System.out.println("  folder dibuat    : " + Files.exists(folder));
            System.out.println("  benar-benar dir  : " + Files.isDirectory(folder));

            Files.writeString(fileTeks, "baris pertama\nbaris kedua\n",
                    StandardCharsets.UTF_8);
            String isi = Files.readString(fileTeks, StandardCharsets.UTF_8);
            System.out.println("  write + read     : " + isi.replace("\n", "\\n"));
            System.out.println("  ukuran file      : " + Files.size(fileTeks) + " byte");

            // -----------------------------------------------------------------
            // 3. BufferedReader & BufferedWriter
            // -----------------------------------------------------------------
            // Untuk file besar, baca/tulis baris demi baris lebih hemat memori.
            // `newBufferedWriter` dan `newBufferedReader` sama-sama butuh ditutup.
            System.out.println("\n=== 3. BufferedReader / BufferedWriter ===");
            try (BufferedWriter penulis = Files.newBufferedWriter(
                    fileBaris, StandardCharsets.UTF_8)) {
                penulis.write("Ani");
                penulis.newLine();
                penulis.write("Budi");
                penulis.newLine();
            }
            List<String> baris = new ArrayList<>();
            try (BufferedReader pembaca = Files.newBufferedReader(
                    fileBaris, StandardCharsets.UTF_8)) {
                String barisSekarang;
                while ((barisSekarang = pembaca.readLine()) != null) {
                    baris.add(barisSekarang);
                }
            }
            System.out.println("  dibaca per baris : " + baris);
            System.out.println("  jumlah baris     : " + baris.size());

            // -----------------------------------------------------------------
            // 4. Files.lines
            // -----------------------------------------------------------------
            // Files.lines mengembalikan Stream<String> yang LAZY dan memegang
            // file handle. Karena itu wajib berada di try-with-resources.
            System.out.println("\n=== 4. Files.lines ===");
            Files.writeString(fileGaris, "Apel\nBuku\nApel\n", StandardCharsets.UTF_8);
            try (Stream<String> garis = Files.lines(fileGaris, StandardCharsets.UTF_8)) {
                System.out.println("  hitung baris     : " + garis.count());
            }
            try (Stream<String> garis = Files.lines(fileGaris, StandardCharsets.UTF_8)) {
                List<String> unik = garis.distinct().sorted().toList();
                System.out.println("  unik terurut     : " + unik);
            }

            // -----------------------------------------------------------------
            // 5. Files.delete
            // -----------------------------------------------------------------
            // delete() gagal bila file tidak ada; deleteIfExists() tidak.
            // Di sini dipakai delete() karena keberadaannya sudah dipastikan.
            System.out.println("\n=== 5. Files.delete & cleanup ===");
            System.out.println("  fileTeks ada     : " + Files.exists(fileTeks));
            Files.delete(fileTeks);
            System.out.println("  setelah delete   : " + Files.exists(fileTeks));
        } catch (IOException e) {
            System.out.println("IOException: " + e.getClass().getSimpleName()
                    + " - " + e.getMessage());
        } finally {
            // Blok finally berjalan baik sukses maupun gagal, jadi folder
            // sementara selalu dibersihkan sebelum program selesai.
            try {
                hapusRekursif(folder);
                System.out.println("  folder tersisa   : " + Files.exists(folder));
            } catch (IOException e) {
                System.out.println("  gagal membersihkan: " + e.getMessage());
            }
        }
    }

    private static void hapusRekursif(Path path) throws IOException {
        if (!Files.exists(path)) {
            return;
        }
        if (Files.isDirectory(path)) {
            try (Stream<Path> anak = Files.list(path)) {
                for (Path item : anak.toList()) {
                    hapusRekursif(item);
                }
            }
        }
        Files.deleteIfExists(path);
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tulis string "Java 21" ke file sementara, baca kembali, lalu
//               cetak hasilnya. Pastikan file dihapus di akhir.
// 2. [Mudah]    Buat file berisi tiga baris, lalu hitung jumlah baris dengan
//               `Files.lines` di dalam try-with-resources.
// 3. [Sedang]   Tulis daftar belanja memakai BufferedWriter, baca dengan
//               BufferedReader, lalu urutkan baris sebelum dicetak.
// 4. [Sedang]   Tangani kasus file tidak ada: coba `Files.readString` pada path
//               palsu di dalam try/catch dan cetak pesan error yang ramah.
// 5. [Tantangan] Buat method `salindFolder(Path sumber, Path tujuan)` yang
//               menyalin semua file teks ke folder baru, lalu bersihkan keduanya.
// =============================================================================
