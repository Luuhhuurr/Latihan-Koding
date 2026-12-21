/*
 * =============================================================================
 * MATERI 27 - KONKURENSI DENGAN EXECUTOR
 * =============================================================================
 *
 * PRASYARAT : materi 20 (lambda), materi 26 (thread dasar)
 * ESTIMASI  : 50 menit
 * FILE      : 03_lanjutan/27_konkurensi.java
 *
 * PETA BAGIAN:
 *   1. ExecutorService dan fixed thread pool
 *   2. Callable<String> dan Future
 *   3. invokeAll: banyak tugas sekaligus
 *   4. shutdown() dan awaitTermination()
 *   5. CountDownLatch
 *   6. ConcurrentLinkedQueue dan hasil terurut
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 03_lanjutan/27_konkurensi.java
 *   java -cp out Konkurensi
 *
 * CATATAN:
 *   Membuat thread satu per satu mahal. ExecutorService menyediakan pool
 *   thread yang dipakai ulang. Setiap pool WAJIB ditutup: shutdown() menolak
 *   tugas baru, awaitTermination() menunggu tugas lama selesai. Lupa menutup
 *   pool membuat program tidak pernah keluar karena thread pool bukan daemon.
 *   Semua hasil dikumpulkan lalu diurutkan supaya output deterministik.
 * =============================================================================
 */

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.concurrent.Callable;
import java.util.concurrent.ConcurrentLinkedQueue;
import java.util.concurrent.CountDownLatch;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.Future;
import java.util.concurrent.TimeUnit;

class Konkurensi {
    // Pola menutup pool: shutdown dulu, tunggu dengan batas waktu, lalu
    // paksa hentikan jika masih ada yang menggantung.
    private static void tutup(ExecutorService pool) {
        pool.shutdown();
        try {
            if (!pool.awaitTermination(5, TimeUnit.SECONDS)) {
                pool.shutdownNow();
            }
        } catch (InterruptedException e) {
            pool.shutdownNow();
            Thread.currentThread().interrupt();
        }
    }

    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. ExecutorService dan fixed thread pool
        // ---------------------------------------------------------------------
        // newFixedThreadPool(3) membuat paling banyak 3 thread yang dipakai
        // ulang untuk banyak tugas. submit() menerima Runnable maupun Callable.
        // Di sini tugas hanya menulis ke ConcurrentLinkedQueue (aman dipakai
        // banyak thread tanpa synchronized).
        System.out.println("=== 1. ExecutorService fixed pool ===");
        ExecutorService poolSatu = Executors.newFixedThreadPool(3);
        ConcurrentLinkedQueue<String> hasilSatu = new ConcurrentLinkedQueue<>();
        try {
            for (int i = 1; i <= 4; i++) {
                final int nomor = i;
                poolSatu.submit(() -> hasilSatu.add("tugas-" + nomor));
            }
        } finally {
            tutup(poolSatu);
        }
        List<String> urutanSatu = new ArrayList<>(hasilSatu);
        Collections.sort(urutanSatu);
        System.out.println("  4 tugas di 3 thread -> " + urutanSatu);
        System.out.println("  pool sudah ditutup: isShutdown=" + poolSatu.isShutdown());

        // ---------------------------------------------------------------------
        // 2. Callable<String> dan Future
        // ---------------------------------------------------------------------
        // Berbeda dengan Runnable, Callable<V> mengembalikan nilai dan boleh
        // melempar exception. submit() mengembalikan Future<V>: future.get()
        // memblokir sampai hasilnya tersedia.
        System.out.println("\n=== 2. Callable & Future ===");
        ExecutorService poolDua = Executors.newFixedThreadPool(2);
        try {
            List<Future<String>> futures = new ArrayList<>();
            for (int i = 1; i <= 3; i++) {
                final int nomor = i;
                Callable<String> kerja = () -> "nilai-" + (nomor * nomor);
                futures.add(poolDua.submit(kerja));
            }
            List<String> hasilDua = new ArrayList<>();
            for (Future<String> future : futures) {
                hasilDua.add(future.get());
            }
            Collections.sort(hasilDua);
            System.out.println("  hasil get() terurut: " + hasilDua);
        } catch (Exception e) {
            System.out.println("  tugas gagal: " + e.getClass().getSimpleName());
        } finally {
            tutup(poolDua);
        }

        // ---------------------------------------------------------------------
        // 3. invokeAll: banyak tugas sekaligus
        // ---------------------------------------------------------------------
        // invokeAll(List<Callable<T>>) mengirim semua tugas dan baru kembali
        // setelah semuanya selesai (atau timeout). Urutan Future sama dengan
        // urutan tugas yang dikirim, tetapi tetap kita sortir sebelum cetak.
        System.out.println("\n=== 3. invokeAll ===");
        ExecutorService poolTiga = Executors.newFixedThreadPool(3);
        try {
            List<Callable<String>> daftarTugas = new ArrayList<>();
            for (int i = 1; i <= 3; i++) {
                final int nomor = i;
                daftarTugas.add(() -> "invoke-" + nomor);
            }
            List<Future<String>> futures = poolTiga.invokeAll(daftarTugas);
            List<String> hasilTiga = new ArrayList<>();
            for (Future<String> future : futures) {
                hasilTiga.add(future.get());
            }
            Collections.sort(hasilTiga);
            System.out.println("  " + daftarTugas.size() + " tugas -> " + hasilTiga);
            System.out.println("  semua future selesai: "
                    + futures.stream().allMatch(Future::isDone));
        } catch (Exception e) {
            System.out.println("  invokeAll gagal: " + e.getClass().getSimpleName());
        } finally {
            tutup(poolTiga);
        }

        // ---------------------------------------------------------------------
        // 4. shutdown() dan awaitTermination()
        // ---------------------------------------------------------------------
        // shutdown() = "jangan terima tugas baru, selesaikan yang sudah ada".
        // awaitTermination(timeout, unit) = tunggu sampai pool benar-benar
        // TERMINATED, dengan batas waktu supaya tidak menunggu selamanya.
        // shutdownNow() = coba hentikan tugas yang sedang berjalan (drastis).
        System.out.println("\n=== 4. shutdown & awaitTermination ===");
        ExecutorService poolEmpat = Executors.newFixedThreadPool(2);
        poolEmpat.submit(() -> "tugas terakhir");
        System.out.println("  sebelum shutdown : isShutdown=" + poolEmpat.isShutdown());
        poolEmpat.shutdown();
        System.out.println("  sesudah shutdown : isShutdown=" + poolEmpat.isShutdown());
        try {
            boolean selesai = poolEmpat.awaitTermination(5, TimeUnit.SECONDS);
            System.out.println("  awaitTermination : " + selesai
                    + ", isTerminated=" + poolEmpat.isTerminated());
        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();
        }

        // ---------------------------------------------------------------------
        // 5. CountDownLatch
        // ---------------------------------------------------------------------
        // CountDownLatch adalah "gerbang": main menunggu di await() sampai
        // hitungan mencapai nol. Setiap worker memanggil countDown() setelah
        // selesai. Beda dengan join(): latch bisa menunggu banyak worker
        // sekaligus dengan satu panggilan.
        System.out.println("\n=== 5. CountDownLatch ===");
        final int jumlahWorker = 4;
        CountDownLatch latch = new CountDownLatch(jumlahWorker);
        ConcurrentLinkedQueue<String> hasilLima = new ConcurrentLinkedQueue<>();
        ExecutorService poolLima = Executors.newFixedThreadPool(jumlahWorker);
        try {
            System.out.println("  worker=" + jumlahWorker + ", hitungan awal="
                    + latch.getCount());
            for (int i = 1; i <= jumlahWorker; i++) {
                final int nomor = i;
                poolLima.submit(() -> {
                    try {
                        hasilLima.add("latch-" + nomor);
                    } finally {
                        latch.countDown();
                    }
                });
            }
            latch.await();
            System.out.println("  setelah await, hitungan=" + latch.getCount());
        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();
        } finally {
            tutup(poolLima);
        }
        List<String> urutanLima = new ArrayList<>(hasilLima);
        Collections.sort(urutanLima);
        System.out.println("  hasil worker terurut: " + urutanLima);

        // ---------------------------------------------------------------------
        // 6. ConcurrentLinkedQueue dan hasil terurut
        // ---------------------------------------------------------------------
        // Queue thread-safe seperti ConcurrentLinkedQueue tidak perlu
        // synchronized saat beberapa thread menambah (offer) data. Iterasi
        // dilakukan setelah semua thread selesai, lalu hasil diurutkan supaya
        // tidak bergantung pada urutan kedatangan.
        System.out.println("\n=== 6. ConcurrentLinkedQueue ===");
        ConcurrentLinkedQueue<String> antrian = new ConcurrentLinkedQueue<>();
        ExecutorService poolEnam = Executors.newFixedThreadPool(3);
        try {
            for (int i = 1; i <= 3; i++) {
                final int nomor = i;
                poolEnam.submit(() -> {
                    antrian.offer("produsen-" + nomor);
                    antrian.offer("produsen-" + nomor + "-dua");
                });
            }
        } finally {
            tutup(poolEnam);
        }
        List<String> urutanEnam = new ArrayList<>(antrian);
        Collections.sort(urutanEnam);
        System.out.println("  " + antrian.size() + " item, terurut: " + urutanEnam);
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat fixed pool dengan 2 thread, kirim 5 Runnable yang mencetak
//               nomor, lalu tutup pool dengan shutdown().
// 2. [Mudah]    Kirim 3 Callable<String> yang mengembalikan "kuadrat-<n>",
//               kumpulkan Future-nya, lalu cetak hasilnya setelah diurutkan.
// 3. [Sedang]   Pakai invokeAll untuk 6 tugas, lalu hitung berapa Future yang
//               bernilai isDone() == true tanpa memanggil get() satu per satu.
// 4. [Sedang]   Buat CountDownLatch dengan 5 worker; main baru mencetak
//               "semua selesai" setelah latch mencapai nol. Cetak getCount()
//               sebelum dan sesudah await().
// 5. [Tantangan] Buat pipeline dua tahap: produsen menaruh angka ke
//               ConcurrentLinkedQueue, konsumen mengambil lalu menulis hasil
//               kali dua ke queue kedua. Tutup kedua pool dan urutkan hasil.
// =============================================================================
