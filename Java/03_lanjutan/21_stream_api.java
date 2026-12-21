/*
 * =============================================================================
 * MATERI 21 - STREAM API
 * =============================================================================
 *
 * PRASYARAT : materi 20 (lambda & method reference), materi 16 (koleksi)
 * ESTIMASI  : 50 menit
 * FILE      : 03_lanjutan/21_stream_api.java
 *
 * PETA BAGIAN:
 *   1. Pipeline: source -> intermediate -> terminal
 *   2. filter, map, distinct, sorted, limit
 *   3. reduce: banyak nilai jadi satu
 *   4. collect dan Collectors.toList()
 *   5. groupingBy & partitioningBy
 *   6. counting & joining
 *   7. Kenapa stream itu lazy
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 03_lanjutan/21_stream_api.java
 *   java -cp out StreamApiDemo
 *
 * CATATAN:
 *   Stream bukan tempat menyimpan data; stream adalah pipeline pemrosesan dari
 *   source. Operasi intermediate (filter/map/...) tidak mengubah koleksi asal
 *   dan baru jalan saat operasi terminal (collect/count/forEach) dipanggil.
 *   Demo ini sengaja memakai stream sekuensial agar hasil deterministik;
 *   `parallelStream()` boleh di-explorasi di latihan, bukan di demo utama.
 * =============================================================================
 */

import java.util.List;
import java.util.Map;
import java.util.TreeSet;
import java.util.concurrent.atomic.AtomicInteger;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.Stream;

class StreamApiDemo {
    public static void main(String[] args) {
        // Data tetap supaya seluruh output bisa dibandingkan setiap kali dijalankan.
        List<Barang> barang = List.of(
                new Barang("Pensil", "ATK", 5000),
                new Barang("Buku", "ATK", 20000),
                new Barang("Kopi", "Makanan", 15000),
                new Barang("Pensil", "ATK", 5000),
                new Barang("Teh", "Minuman", 8000));

        // ---------------------------------------------------------------------
        // 1. Pipeline
        // ---------------------------------------------------------------------
        // Struktur stream: source (koleksi) -> nol atau banyak operasi
        // intermediate -> tepat satu operasi terminal. Stream tidak bisa
        // dipakai ulang setelah terminal dijalankan.
        System.out.println("=== 1. Pipeline stream ===");
        System.out.println("  source          : List<Barang> (" + barang.size() + " item)");
        System.out.println("  intermediate    : map, filter, sorted, ...");
        System.out.println("  terminal        : collect, count, reduce, forEach");
        System.out.println("  jumlah item     : " + barang.stream().count());

        // ---------------------------------------------------------------------
        // 2. filter, map, distinct, sorted, limit
        // ---------------------------------------------------------------------
        // filter menyaring, map mengubah bentuk, distinct membuang duplikat,
        // sorted mengurutkan, limit memotong hasil. Urutan antar operasi penting.
        System.out.println("\n=== 2. filter / map / distinct / sorted / limit ===");
        List<String> hasil = barang.stream()
                .filter(b -> b.harga() >= 8000)
                .map(Barang::nama)
                .distinct()
                .sorted()
                .limit(3)
                .toList();
        System.out.println("  nama >= 8000 (uniq, urut, 3) : " + hasil);
        System.out.println("  koleksi asal tetap utuh      : " + barang.size() + " item");

        // ---------------------------------------------------------------------
        // 3. reduce
        // ---------------------------------------------------------------------
        // reduce(start, operasi) menggabungkan seluruh elemen jadi satu nilai.
        // Operasinya harus asosiatif, misalnya penjumlahan atau Math::max.
        System.out.println("\n=== 3. reduce ===");
        int totalHarga = barang.stream()
                .map(Barang::harga)
                .reduce(0, Integer::sum);
        int hargaTertinggi = barang.stream()
                .map(Barang::harga)
                .reduce(Integer.MIN_VALUE, Math::max);
        System.out.println("  total harga    : " + totalHarga);
        System.out.println("  harga tertinggi: " + hargaTertinggi);

        // ---------------------------------------------------------------------
        // 4. collect
        // ---------------------------------------------------------------------
        // collect mengumpulkan elemen ke struktur data. `Collectors.toList()`
        // adalah collector paling umum; `stream.toList()` juga tersedia di
        // Java 21 untuk kasus sederhana.
        System.out.println("\n=== 4. collect(Collectors.toList()) ===");
        List<String> semuaNama = barang.stream()
                .map(Barang::nama)
                .sorted()
                .collect(Collectors.toList());
        System.out.println("  semua nama terurut: " + semuaNama);

        // ---------------------------------------------------------------------
        // 5. groupingBy & partitioningBy
        // ---------------------------------------------------------------------
        // groupingBy mengelompokkan berdasarkan kunci apa pun; partitioningBy
        // adalah kasus khusus dengan kunci boolean (true/false).
        System.out.println("\n=== 5. groupingBy & partitioningBy ===");
        Map<String, List<String>> perKategori = barang.stream()
                .collect(Collectors.groupingBy(Barang::kategori,
                        Collectors.mapping(Barang::nama, Collectors.toList())));
        for (String kategori : new TreeSet<>(perKategori.keySet())) {
            List<String> isi = perKategori.get(kategori).stream().sorted().toList();
            System.out.println("  " + kategori + " -> " + isi);
        }

        Map<Boolean, List<String>> murah = barang.stream().collect(
                Collectors.partitioningBy(b -> b.harga() < 10000,
                        Collectors.mapping(Barang::nama, Collectors.toList())));
        for (boolean kunci : new boolean[]{true, false}) {
            List<String> isi = murah.get(kunci).stream().sorted().toList();
            System.out.println("  harga < 10000 = " + kunci + " -> " + isi);
        }

        // ---------------------------------------------------------------------
        // 6. counting & joining
        // ---------------------------------------------------------------------
        // Collectors.counting() menghitung anggota tiap grup, sedangkan
        // Collectors.joining() menggabungkan String dengan delimiter/awalan/
        // akhiran tertentu. Kunci grup diurutkan supaya output stabil.
        System.out.println("\n=== 6. counting & joining ===");
        Map<String, Long> jumlahPerKategori = barang.stream()
                .collect(Collectors.groupingBy(Barang::kategori, Collectors.counting()));
        for (String kategori : new TreeSet<>(jumlahPerKategori.keySet())) {
            System.out.println("  " + kategori + " : " + jumlahPerKategori.get(kategori));
        }
        String gabungan = barang.stream()
                .map(Barang::nama)
                .distinct()
                .sorted()
                .collect(Collectors.joining(", ", "[", "]"));
        System.out.println("  joining          : " + gabungan);

        // ---------------------------------------------------------------------
        // 7. Stream itu lazy
        // ---------------------------------------------------------------------
        // Membuat pipeline tidak memproses apa pun. `peek` dipakai di sini hanya
        // untuk menghitung berapa elemen yang benar-benar lewat. limit(2) juga
        // short-circuit: setelah dua hasil ketemu, elemen sisanya tidak dibaca.
        System.out.println("\n=== 7. Lazy evaluation ===");
        AtomicInteger saatDibuat = new AtomicInteger();
        Stream<Integer> pipeline = IntStream.rangeClosed(1, 10)
                .boxed()
                .peek(x -> saatDibuat.incrementAndGet());
        System.out.println("  peek setelah pipeline dibuat  : " + saatDibuat.get());
        pipeline.forEach(x -> {
        });
        System.out.println("  peek setelah terminal forEach : " + saatDibuat.get());

        AtomicInteger dilihat = new AtomicInteger();
        long ketemu = IntStream.rangeClosed(1, 100)
                .peek(x -> dilihat.incrementAndGet())
                .filter(x -> x % 10 == 0)
                .limit(2)
                .count();
        System.out.println("  count kelipatan 10 (limit 2)  : " + ketemu);
        System.out.println("  elemen yang dipeek            : " + dilihat.get());
        System.out.println("  -> sisanya tidak diproses (short-circuit)");
    }
}

record Barang(String nama, String kategori, int harga) {
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Dari `barang`, hitung jumlah barang dengan harga di atas 10000
//               memakai `filter(...).count()`.
// 2. [Mudah]    Cetak nama semua barang dalam huruf kapital memakai `map`
//               dan `String::toUpperCase`, lalu `sorted()`.
// 3. [Sedang]   Hitung total harga per kategori dengan `groupingBy` +
//               `summingInt(Barang::harga)`, lalu cetak kunci terurut.
// 4. [Sedang]   Gabungkan nama barang unik menjadi satu kalimat dengan
//               `Collectors.joining(" | ")` dan tanpa duplikat.
// 5. [Tantangan] Coba ganti satu pipeline menjadi `parallelStream()`, lalu
//               jelaskan mengapa hasil `peek` tidak lagi deterministik dan
//               bagaimana cara mengembalikan urutan dengan `ordered()`.
// =============================================================================
