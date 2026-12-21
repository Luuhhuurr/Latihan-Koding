/*
 * =============================================================================
 * MATERI 36 - PROYEK 4: WORKER POOL
 * =============================================================================
 *
 * PRASYARAT : materi 26 (thread), 27 (ExecutorService, Callable, Future),
 *             28 (harness assert), 29 (sorting), 22 (file I/O)
 * ESTIMASI  : 90 menit
 * FILE      : 04_proyek/36_proyek_worker_pool.java
 *
 * PETA BAGIAN:
 *   1. Model Hasil & fungsi hitung jumlah pembagi
 *   2. Antrean ConcurrentLinkedQueue + ExecutorService + Future
 *   3. Gabungkan Future, assert jumlah job, urutkan berdasarkan nilai
 *   4. Mode CLI: --workers N --jobs N (default 4 / 12)
 *   5. Mode demo: nilai acak ber-seed, ringkasan file sementara, cleanup
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 04_proyek/36_proyek_worker_pool.java
 *   java -cp out ProyekWorkerPool                        (mode demo)
 *   java -cp out ProyekWorkerPool --workers 2 --jobs 8
 *   java -cp out ProyekWorkerPool --jobs 6 --workers 3
 *
 * CATATAN:
 *   Worker mengambil id job dari `ConcurrentLinkedQueue<Integer>`; nilai yang
 *   dianalisis diambil dari daftar yang di-shuffle dengan `new Random(42)`.
 *   `Future.get()` dipakai untuk menggabungkan (join) semua hasil sebelum
 *   diurutkan berdasarkan `nilai`, jadi output deterministik walaupun thread
 *   selesai tidak berurutan. Mode demo menulis ringkasan ke folder sementara
 *   lalu membersihkannya di `finally`; tidak ada berkas yang tertinggal.
 * =============================================================================
 */

import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.List;
import java.util.Random;
import java.util.Set;
import java.util.TreeSet;
import java.util.concurrent.Callable;
import java.util.concurrent.ConcurrentLinkedQueue;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.Future;
import java.util.concurrent.TimeUnit;
import java.util.stream.Stream;

class ProyekWorkerPool {
    // -------------------------------------------------------------------------
    // 1. Model Hasil & fungsi hitung jumlah pembagi
    // -------------------------------------------------------------------------
    // record menyimpan tiga hal yang diminta tiap job: id, nilai, hasil.
    static record Hasil(int id, int nilai, int pembagi) {
    }

    static record Konfigurasi(int workers, int jobs) {
    }

    static int hitungPembagi(int n) {
        int jumlah = 0;
        for (int d = 1; d <= n; d++) {
            if (n % d == 0) {
                jumlah++;
            }
        }
        return jumlah;
    }

    // -------------------------------------------------------------------------
    // 2. Antrean ConcurrentLinkedQueue + ExecutorService + Future
    // -------------------------------------------------------------------------
    static List<Hasil> jalankan(int workers, int jobs) throws Exception {
        // Seed tetap membuat urutan nilai bisa diuji ulang.
        List<Integer> nilaiJobs = new ArrayList<>();
        for (int i = 2; i <= jobs + 1; i++) {
            nilaiJobs.add(i);
        }
        Collections.shuffle(nilaiJobs, new Random(42));

        // Antrean berisi id job; tiap worker mengambil tepat satu id.
        ConcurrentLinkedQueue<Integer> antrean = new ConcurrentLinkedQueue<>();
        for (int id = 1; id <= jobs; id++) {
            antrean.add(id);
        }

        Callable<Hasil> tugas = () -> {
            Integer id = antrean.poll();
            if (id == null) {
                return null; // antrean sudah habis
            }
            int nilai = nilaiJobs.get(id - 1);
            return new Hasil(id, nilai, hitungPembagi(nilai));
        };

        ExecutorService pool = Executors.newFixedThreadPool(workers);
        List<Future<Hasil>> futures = new ArrayList<>();
        try {
            for (int i = 0; i < jobs; i++) {
                futures.add(pool.submit(tugas));
            }

            // -----------------------------------------------------------------
            // 3. Gabungkan Future, assert jumlah job, urutkan berdasarkan nilai
            // -----------------------------------------------------------------
            List<Hasil> hasil = new ArrayList<>();
            for (Future<Hasil> f : futures) {
                Hasil h = f.get(); // menunggu hasil (join) satu per satu
                if (h != null) {
                    hasil.add(h);
                }
            }

            if (hasil.size() != jobs) {
                throw new AssertionError("jumlah hasil " + hasil.size()
                        + " tidak sama dengan jumlah job " + jobs);
            }
            Set<Integer> idUnik = new TreeSet<>();
            for (Hasil h : hasil) {
                idUnik.add(h.id());
            }
            if (idUnik.size() != jobs) {
                throw new AssertionError("id job tidak unik");
            }

            hasil.sort(Comparator.comparingInt(Hasil::nilai));
            return hasil;
        } finally {
            pool.shutdown();
            if (!pool.awaitTermination(10, TimeUnit.SECONDS)) {
                pool.shutdownNow();
            }
        }
    }

    static void cetak(List<Hasil> hasil) {
        System.out.printf("  %4s | %6s | %8s%n", "id", "nilai", "pembagi");
        System.out.println("  ------+--------+----------");
        for (Hasil h : hasil) {
            System.out.printf("  %4d | %6d | %8d%n", h.id(), h.nilai(), h.pembagi());
        }
    }

    // -------------------------------------------------------------------------
    // 4. Mode CLI: --workers N --jobs N
    // -------------------------------------------------------------------------
    static Konfigurasi parseArgs(String[] args) {
        int workers = 4;
        int jobs = 12;
        for (int i = 0; i < args.length; i++) {
            switch (args[i]) {
                case "--workers" -> {
                    if (++i >= args.length) {
                        throw new IllegalArgumentException("--workers butuh angka");
                    }
                    workers = Integer.parseInt(args[i]);
                }
                case "--jobs" -> {
                    if (++i >= args.length) {
                        throw new IllegalArgumentException("--jobs butuh angka");
                    }
                    jobs = Integer.parseInt(args[i]);
                }
                default -> throw new IllegalArgumentException("argumen tidak dikenal: " + args[i]);
            }
        }
        if (workers <= 0 || jobs <= 0) {
            throw new IllegalArgumentException("workers dan jobs harus lebih dari 0");
        }
        return new Konfigurasi(workers, jobs);
    }

    // -------------------------------------------------------------------------
    // 5. Mode demo: ringkasan file sementara + pembersihan
    // -------------------------------------------------------------------------
    static void demo() throws Exception {
        Path dir = Path.of(System.getProperty("java.io.tmpdir"),
                "java_proyek36_" + ProcessHandle.current().pid());
        try {
            hapusRekursif(dir);
            Files.createDirectories(dir);

            System.out.println("=== MODE DEMO (default: 4 worker, 12 job) ===");
            List<Hasil> hasil = jalankan(4, 12);
            System.out.println("\n-- hasil diurutkan berdasarkan nilai --");
            cetak(hasil);
            if (hasil.size() != 12) {
                throw new AssertionError("jumlah job tidak sama dengan 12");
            }

            System.out.println("\n-- ringkasan ditulis ke folder sementara --");
            List<String> baris = new ArrayList<>();
            baris.add("workers=4 jobs=12 jumlah=" + hasil.size());
            for (Hasil h : hasil) {
                baris.add(h.id() + ";" + h.nilai() + ";" + h.pembagi());
            }
            Path out = dir.resolve("hasil.txt");
            Files.write(out, baris, StandardCharsets.UTF_8);
            System.out.println("  ditulis: hasil.txt (di folder sementara)");
            System.out.println("  dibaca ulang: "
                    + Files.readAllLines(out, StandardCharsets.UTF_8).size() + " baris");
        } finally {
            hapusRekursif(dir);
            System.out.println("\n  folder sementara dibersihkan: " + !Files.exists(dir));
        }
    }

    static void hapusRekursif(Path root) throws IOException {
        if (!Files.exists(root)) {
            return;
        }
        try (Stream<Path> walk = Files.walk(root)) {
            List<Path> paths = walk.sorted(Comparator.reverseOrder()).toList();
            for (Path p : paths) {
                Files.deleteIfExists(p);
            }
        }
    }

    public static void main(String[] args) {
        try {
            if (args.length == 0) {
                demo();
            } else {
                Konfigurasi cfg = parseArgs(args);
                System.out.println("=== MODE CLI: workers=" + cfg.workers()
                        + ", jobs=" + cfg.jobs() + " ===");
                List<Hasil> hasil = jalankan(cfg.workers(), cfg.jobs());
                System.out.println("\n-- hasil diurutkan berdasarkan nilai --");
                cetak(hasil);
                if (hasil.size() != cfg.jobs()) {
                    throw new AssertionError("jumlah hasil tidak sama dengan jumlah job");
                }
                System.out.println("\nselesai: " + hasil.size() + " job diproses oleh "
                        + cfg.workers() + " worker.");
            }
        } catch (Exception e) {
            System.err.println("Error: " + e.getMessage());
            System.exit(1);
        }
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Jalankan program dengan `--workers 1 --jobs 5`, lalu bandingkan
//               hasilnya dengan `--workers 5 --jobs 5`.
// 2. [Mudah]    Tambahkan argument `--seed N` supaya urutan nilai bisa diubah
//               tanpa mengubah isi program.
// 3. [Sedang]   Ganti `hitungPembagi` menjadi versi O(sqrt(n)) yang menghitung
//               pasangan pembagi, lalu bandingkan hasilnya.
// 4. [Sedang]   Kumpulkan juga durasi tiap job (`System.nanoTime()`) dan cetak
//               tiga job tercepat, tetap urut berdasarkan nilai.
// 5. [Tantangan] Buat worker mengambil beberapa id sekaligus (`drainTo`) dalam
//               satu Callable, laluPastikan jumlah hasil tetap sama dan id unik.
// =============================================================================
