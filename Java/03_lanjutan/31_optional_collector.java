/*
 * =============================================================================
 * MATERI 31 - OPTIONAL DAN COLLECTOR LANJUTAN
 * =============================================================================
 *
 * PRASYARAT : materi 19 (generics), materi 21 (Stream API)
 * ESTIMASI  : 50 menit
 * FILE      : 03_lanjutan/31_optional_collector.java
 *
 * PETA BAGIAN:
 *   1. Optional.of, ofNullable, empty
 *   2. map vs flatMap
 *   3. orElse, orElseGet, orElseThrow
 *   4. ifPresent dan filter
 *   5. Optional vs null
 *   6. Collector joining dan mapping
 *   7. groupingBy + counting dan summingInt
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 03_lanjutan/31_optional_collector.java
 *   java -cp out OptionalCollector
 *
 * CATATAN:
 *   Optional adalah wadah yang menyatakan "mungkin ada, mungkin tidak ada".
 *   Gunakan ofNullable() untuk nilai yang memang bisa null; of() akan melempar
 *   NPE bila diberi null. orElse() mengevaluasi argumennya SELALU, orElseGet()
 *   hanya kalau Optional kosong. Semua map/group hasil groupingBy memakai
 *   TreeMap agar cetaknya terurut dan deterministik.
 * =============================================================================
 */

import java.util.List;
import java.util.Map;
import java.util.NoSuchElementException;
import java.util.Optional;
import java.util.TreeMap;
import java.util.stream.Collectors;

class OptionalCollector {
    private record Pegawai(String nama, String divisi, int gaji) {
    }

    // Fungsi yang sudah mengembalikan Optional: pas untuk flatMap, bukan map.
    private static Optional<Integer> parse(String teks) {
        try {
            return Optional.of(Integer.parseInt(teks));
        } catch (NumberFormatException e) {
            return Optional.empty();
        }
    }

    // Pembantu untuk membuktikan kapan nilai cadangan dibuat (dihitung).
    private static String buat(String nilai, int[] panggil) {
        panggil[0]++;
        return nilai;
    }

    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. Optional.of / ofNullable / empty
        // ---------------------------------------------------------------------
        // of(x)  -> wajib x != null, kalau null langsung NPE.
        // ofNullable(x) -> x boleh null; null menjadi Optional.empty().
        // empty() -> wadah kosong eksplisit.
        System.out.println("=== 1. Membuat Optional ===");
        Optional<String> pasti = Optional.of("Budi");
        Optional<String> bisaKosong = Optional.ofNullable(null);
        Optional<String> kosong = Optional.empty();
        System.out.println("  of('Budi')       : " + pasti);
        System.out.println("  ofNullable(null) : " + bisaKosong);
        System.out.println("  empty()          : " + kosong);
        System.out.println("  isPresent        : " + pasti.isPresent()
                + ", " + bisaKosong.isPresent());
        System.out.println("  isEmpty          : " + bisaKosong.isEmpty());

        // ---------------------------------------------------------------------
        // 2. map vs flatMap
        // ---------------------------------------------------------------------
        // map(f) membungkus hasil f jadi Optional lagi. Bila f sudah mengembalikan
        // Optional, map menghasilkan Optional<Optional<T>> — flatMap meratakannya.
        System.out.println("\n=== 2. map vs flatMap ===");
        Optional<String> angkaTeks = Optional.of("42");
        System.out.println("  map(parseInt).map(x2) : "
                + angkaTeks.map(Integer::parseInt).map(n -> n * 2).orElse(-1));
        System.out.println("  map pada empty        : "
                + Optional.<String>empty().map(Integer::parseInt).orElse(-1));
        System.out.println("  flatMap(parse) '42'   : "
                + angkaTeks.flatMap(OptionalCollector::parse).orElse(-1));
        System.out.println("  flatMap(parse) 'xyz'  : "
                + Optional.of("xyz").flatMap(OptionalCollector::parse).orElse(-1));

        // ---------------------------------------------------------------------
        // 3. orElse / orElseGet / orElseThrow
        // ---------------------------------------------------------------------
        // orElse(nilai) argumentnya DIEVALUASI duluan walaupun Optional ada isinya.
        // orElseGet(Supplier) baru dipanggil kalau kosong -> lebih murah.
        // orElseThrow(Supplier<exception>) memaksa adanya nilai atau error.
        System.out.println("\n=== 3. Nilai cadangan ===");
        int[] dipanggil = {0};
        String dariElse = Optional.of("utama").orElse(buat("cadangan", dipanggil));
        System.out.println("  orElse  -> " + dariElse
                + ", pembuat dipanggil " + dipanggil[0] + "x");
        dipanggil[0] = 0;
        String dariElseGet = Optional.of("utama").orElseGet(() -> buat("cadangan", dipanggil));
        System.out.println("  orElseGet -> " + dariElseGet
                + ", pembuat dipanggil " + dipanggil[0] + "x");
        System.out.println("  orElse pada empty -> "
                + Optional.<String>empty().orElse("pengganti"));
        try {
            Optional.<String>empty().orElseThrow(
                    () -> new NoSuchElementException("data tidak ada"));
        } catch (NoSuchElementException e) {
            System.out.println("  orElseThrow melempar: " + e.getMessage());
        }

        // ---------------------------------------------------------------------
        // 4. ifPresent dan filter
        // ---------------------------------------------------------------------
        // ifPresent menjalankan aksi hanya kalau ada nilai. filter menyaring
        // nilai dengan predicate; hasilnya empty bila predicate salah.
        System.out.println("\n=== 4. ifPresent & filter ===");
        Optional.of("  halo  ")
                .filter(s -> !s.isBlank())
                .map(String::trim)
                .ifPresent(s -> System.out.println("  ifPresent -> '" + s + "'"));
        Optional.of(5).filter(n -> n % 2 == 0)
                .ifPresent(n -> System.out.println("  baris ini TIDAK akan muncul"));
        System.out.println("  filter genap pada 5 -> "
                + Optional.of(5).filter(n -> n % 2 == 0).orElse(0));

        // ---------------------------------------------------------------------
        // 5. Optional vs null
        // ---------------------------------------------------------------------
        // Optional bukan pengganti semua null, tapi bagus untuk nilai kembalian
        // yang memang "bisa tidak ada". Cek isPresent()/isEmpty(), jangan `== null`
        // pada Optional itu sendiri.
        System.out.println("\n=== 5. Optional vs null ===");
        String mungkin = null;
        System.out.println("  ofNullable(null) aman -> " + Optional.ofNullable(null));
        try {
            Optional.of(null);
        } catch (NullPointerException e) {
            System.out.println("  of(null) melempar NullPointerException");
        }
        System.out.println("  panjang aman -> "
                + Optional.ofNullable(mungkin).map(String::length).orElse(0));
        System.out.println("  empty() bukan null: gunakan isPresent(), bukan ==");

        // ---------------------------------------------------------------------
        // Data tetap untuk demo collector
        // ---------------------------------------------------------------------
        List<Pegawai> pegawai = List.of(
                new Pegawai("Budi", "IT", 900),
                new Pegawai("Andi", "HR", 700),
                new Pegawai("Sari", "IT", 1100),
                new Pegawai("Tono", "HR", 800));

        // ---------------------------------------------------------------------
        // 6. Collector joining dan mapping
        // ---------------------------------------------------------------------
        // joining(pemisah) menggabungkan Stream<String>. mapping(f, collector)
        // mengubah elemen lebih dulu sebelum dikumpulkan. TreeMap::new membuat
        // kumpulan kunci terurut.
        System.out.println("\n=== 6. joining & mapping ===");
        String semuaNama = pegawai.stream()
                .map(Pegawai::nama)
                .collect(Collectors.joining(", "));
        System.out.println("  joining: " + semuaNama);
        Map<String, String> namaPerDivisi = pegawai.stream().collect(Collectors.groupingBy(
                Pegawai::divisi, TreeMap::new,
                Collectors.mapping(Pegawai::nama, Collectors.joining(", "))));
        namaPerDivisi.forEach((divisi, nama) ->
                System.out.println("  " + divisi + " -> " + nama));

        // ---------------------------------------------------------------------
        // 7. groupingBy + counting dan summingInt
        // ---------------------------------------------------------------------
        // counting() menghitung jumlah per grup; summingInt(f) menjumlahkan
        // field int per grup. Keduanya adalah downstream collector groupingBy.
        System.out.println("\n=== 7. counting & summingInt ===");
        Map<String, Long> jumlah = pegawai.stream().collect(Collectors.groupingBy(
                Pegawai::divisi, TreeMap::new, Collectors.counting()));
        Map<String, Integer> totalGaji = pegawai.stream().collect(Collectors.groupingBy(
                Pegawai::divisi, TreeMap::new, Collectors.summingInt(Pegawai::gaji)));
        jumlah.forEach((divisi, n) -> System.out.println("  " + divisi
                + ": " + n + " orang, total gaji " + totalGaji.get(divisi)));
        System.out.println("  kunci diurutkan karena memakai TreeMap");
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat Optional.of("Java"), lalu cetak isPresent() dan isEmpty().
// 2. [Mudah]    Ubah orElseGet pada bagian 3 menjadi orElse dan amati berapa
//               kali fungsi buat() dipanggil.
// 3. [Sedang]   Buat fungsi cari(String[]) yang mengembalikan Optional<String>
//               untuk elemen pertama, lalu pakai flatMap untuk mengubahnya.
// 4. [Sedang]   Tambahkan collector averagingInt(Pegawai::gaji) ke data pegawai
//               dan cetak rata-rata per divisi secara terurut.
// 5. [Tantangan] Gabungkan groupingBy dua level: divisi lalu gaji >= 900 atau
//               < 900, dengan counting(). Cetak semua kunci dalam urutan urut.
// =============================================================================
