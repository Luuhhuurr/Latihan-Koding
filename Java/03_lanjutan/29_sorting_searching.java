/*
 * =============================================================================
 * MATERI 29 - SORTING DAN SEARCHING
 * =============================================================================
 *
 * PRASYARAT : materi 20 (lambda & method reference), materi 16 (List)
 * ESTIMASI  : 45 menit
 * FILE      : 03_lanjutan/29_sorting_searching.java
 *
 * PETA BAGIAN:
 *   1. Comparable: urutan alami suatu class
 *   2. Comparator: urutan dari luar class
 *   3. Multi-kriteria dengan comparing().thenComparing()
 *   4. reverse() dan reversed()
 *   5. Collections.binarySearch (list wajib terurut)
 *   6. min() dan max()
 *   7. Catatan: sort yang stabil
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 03_lanjutan/29_sorting_searching.java
 *   java -cp out SortingSearching
 *
 * CATATAN:
 *   Comparable (compareTo) = satu urutan "alami" yang melekat pada class.
 *   Comparator (compare) = urutan alternatif yang dibuat di luar class,
 *   bebas banyak kriteria. Ingat: binarySearch HANYA benar pada list yang
 *   sudah diurutkan dengan kriteria yang SAMA; jika tidak, hasilnya tidak
 *   terdefinisi. List.sort() dan Collections.sort() bersifat stabil.
 * =============================================================================
 */

import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.List;

class SortingSearching {
    // record dengan urutan alami: tahun lalu judul. Comparable dipakai bila
    // suatu class punya satu cara pengurutan yang "paling masuk akal".
    private record Buku(String judul, int tahun) implements Comparable<Buku> {
        @Override
        public int compareTo(Buku lain) {
            int hasil = Integer.compare(this.tahun, lain.tahun);
            return hasil != 0 ? hasil : this.judul.compareTo(lain.judul);
        }
    }

    // Class ini sengaja TIDAK implements Comparable: urutannya ditentukan
    // pemakai lewat Comparator (bisa beda-beda di setiap kebutuhan).
    private record Pegawai(String nama, String divisi, int gaji) {
    }

    private record Item(String kunci, int urutan) {
    }

    private static List<String> ringkasBuku(List<Buku> daftar) {
        List<String> hasil = new ArrayList<>();
        for (Buku b : daftar) {
            hasil.add(b.tahun() + " " + b.judul());
        }
        return hasil;
    }

    private static List<String> ringkasPegawai(List<Pegawai> daftar) {
        List<String> hasil = new ArrayList<>();
        for (Pegawai p : daftar) {
            hasil.add(p.divisi() + ":" + p.nama() + ":" + p.gaji());
        }
        return hasil;
    }

    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. Comparable: urutan alami
        // ---------------------------------------------------------------------
        // Comparable<T> punya satu method compareTo(T). Collections.sort()
        // memakai urutan alami itu. Membandingkan angka pakai Integer.compare,
        // jangan `a - b` (bisa overflow).
        System.out.println("=== 1. Comparable ===");
        List<Buku> buku = new ArrayList<>(List.of(
                new Buku("Serat", 1900),
                new Buku("Laskar", 2005),
                new Buku("Bumi", 2005),
                new Buku("Hujan", 1998),
                new Buku("Api", 2010)));
        System.out.println("  sebelum: " + ringkasBuku(buku));
        Collections.sort(buku);
        System.out.println("  sesudah: " + ringkasBuku(buku));
        System.out.println("  urutan alami: tahun ascending, lalu judul A-Z");

        // ---------------------------------------------------------------------
        // 2. Comparator: urutan dari luar class
        // ---------------------------------------------------------------------
        // Comparator<T> berdiri sendiri, jadi bisa mengurutkan class yang tidak
        // bisa kita ubah (misalnya dari library). List.sort() menerima Comparator.
        System.out.println("\n=== 2. Comparator ===");
        List<Pegawai> pegawai = new ArrayList<>(List.of(
                new Pegawai("Budi", "IT", 900),
                new Pegawai("Andi", "HR", 700),
                new Pegawai("Sari", "IT", 1100),
                new Pegawai("Tono", "HR", 800),
                new Pegawai("Rani", "IT", 900)));
        Comparator<Pegawai> menurutDivisi = Comparator.comparing(Pegawai::divisi);
        pegawai.sort(menurutDivisi);
        System.out.println("  menurut divisi: " + ringkasPegawai(pegawai));

        // ---------------------------------------------------------------------
        // 3. Multi-kriteria dengan thenComparing()
        // ---------------------------------------------------------------------
        // thenComparing() dipanggil hanya saat kriteria pertama sama. Di sini:
        // divisi A-Z, lalu gaji dari yang TERBESAR (reversed()).
        System.out.println("\n=== 3. Multi-kriteria ===");
        Comparator<Pegawai> divisiLaluGaji = Comparator
                .comparing(Pegawai::divisi)
                .thenComparing(Comparator.comparingInt(Pegawai::gaji).reversed());
        List<Pegawai> pegawaiDua = new ArrayList<>(pegawai);
        pegawaiDua.sort(divisiLaluGaji);
        System.out.println("  divisi A-Z, gaji terbesar dulu: " + ringkasPegawai(pegawaiDua));

        // ---------------------------------------------------------------------
        // 4. reverse() dan reversed()
        // ---------------------------------------------------------------------
        // Collections.reverse() membalik list yang SUDAH terurut.
        // Comparator.reversed() membuat comparator baru dengan arah kebalikan.
        System.out.println("\n=== 4. reverse & reversed ===");
        List<Buku> bukuTerbalik = new ArrayList<>(buku);
        Collections.reverse(bukuTerbalik);
        System.out.println("  Collections.reverse: " + ringkasBuku(bukuTerbalik));
        List<Pegawai> pegawaiTerbalik = new ArrayList<>(pegawai);
        pegawaiTerbalik.sort(menurutDivisi.reversed());
        System.out.println("  comparator.reversed: " + ringkasPegawai(pegawaiTerbalik));

        // ---------------------------------------------------------------------
        // 5. Collections.binarySearch
        // ---------------------------------------------------------------------
        // binarySearch memakai algoritma bagi-dua: O(log n). Syarat mutlak:
        // list sudah terurut dengan kriteria yang sama seperti saat mencari.
        // Nilai negatif berarti tidak ketemu; -(nilai)-1 = posisi penyisipan.
        System.out.println("\n=== 5. binarySearch ===");
        int ketemu = Collections.binarySearch(buku, new Buku("Bumi", 2005));
        int tidakAda = Collections.binarySearch(buku, new Buku("Zzz", 2007));
        System.out.println("  cari Bumi(2005) -> indeks " + ketemu);
        System.out.println("  cari Zzz(2007)  -> " + tidakAda
                + " (negatif = tidak ada)");

        // Versi dengan Comparator: pegawaiDua sudah terurut memakai
        // divisiLaluGaji, jadi kunci juga harus dibandingkan dengan comparator itu.
        int cariPegawai = Collections.binarySearch(pegawaiDua,
                new Pegawai("X", "IT", 900), divisiLaluGaji);
        System.out.println("  cari IT dengan gaji 900 -> indeks " + cariPegawai);

        // ---------------------------------------------------------------------
        // 6. min() dan max()
        // ---------------------------------------------------------------------
        // Tanpa comparator, Collections.min/max memakai Comparable. Dengan
        // comparator, kriteria yang dipakai comparator itulah yang berlaku.
        System.out.println("\n=== 6. min & max ===");
        System.out.println("  buku terawal  : " + ringkasBuku(List.of(Collections.min(buku))));
        System.out.println("  buku terbaru  : " + ringkasBuku(List.of(Collections.max(buku))));
        Pegawai termahal = Collections.max(pegawai, Comparator.comparingInt(Pegawai::gaji));
        System.out.println("  pegawai gaji terbesar: "
                + termahal.divisi() + ":" + termahal.nama() + ":" + termahal.gaji());

        // ---------------------------------------------------------------------
        // 7. Catatan: sort yang stabil
        // ---------------------------------------------------------------------
        // Sort disebut stabil jika dua elemen dengan kunci SAMA tetap mempertahankan
        // urutan relatif dari data awal. List.sort() dan Collections.sort() stabil,
        // jadi aman untuk multi-kriteria bertahap. Arrays.sort() pada primitif
        // tidak relevan di sini (tidak ada objek pembanding).
        System.out.println("\n=== 7. Sort stabil ===");
        List<Item> item = new ArrayList<>(List.of(
                new Item("A", 1), new Item("B", 2), new Item("A", 3),
                new Item("B", 4), new Item("A", 5)));
        System.out.println("  awal    : " + item.stream().map(i -> i.kunci() + i.urutan()).toList());
        item.sort(Comparator.comparing(Item::kunci));
        System.out.println("  diurut  : " + item.stream().map(i -> i.kunci() + i.urutan()).toList());
        System.out.println("  A1, A3, A5 tetap berurutan -> sort bersifat stabil");
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat List<String> berisi 5 nama, urutkan dengan List.sort(),
//               lalu cetak hasilnya.
// 2. [Mudah]    Balik urutan list tersebut dengan Collections.reverse() dan
//               cetak lagi. Bandingkan dengan Comparator.reverseOrder().
// 3. [Sedang]   Buat record Barang(nama, harga, stok). Urutkan berdasarkan
//               harga ascending, lalu stok descending memakai thenComparing().
// 4. [Sedang]   Cari sebuah Barang dengan Collections.binarySearch pada list
//               yang sudah terurut. Cetak indeksnya, lalu cari barang yang
//               tidak ada dan jelaskan arti nilai negatifnya.
// 5. [Tantangan] Buat comparator yang mengurutkan string berdasarkan PANJANG,
//               lalu abjad. Uji dengan kata-kata yang sama panjang untuk
//               membuktikan urutan keduanya bekerja.
// =============================================================================
