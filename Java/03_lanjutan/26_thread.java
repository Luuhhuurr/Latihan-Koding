/*
 * =============================================================================
 * MATERI 26 - THREAD DASAR
 * =============================================================================
 *
 * PRASYARAT : materi 09 (metode), materi 11 (class & objek)
 * ESTIMASI  : 55 menit
 * FILE      : 03_lanjutan/26_thread.java
 *
 * PETA BAGIAN:
 *   1. Thread vs Runnable
 *   2. start() vs run()
 *   3. join() dan siklus hidup thread
 *   4. Race condition (kehilangan update)
 *   5. synchronized
 *   6. volatile
 *   7. AtomicInteger dan hasil yang diurutkan
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 03_lanjutan/26_thread.java
 *   java -cp out ThreadDemo
 *
 * CATATAN:
 *   Memanggil `run()` langsung TIDAK membuat thread baru — kode jalan di thread
 *   yang memanggil. Yang benar adalah `start()`, lalu `join()` untuk menunggu.
 *   `volatile` menjamin visibilitas, bukan atomicitas; `synchronized` dan
 *   `AtomicInteger` yang menjamin update majemuk seperti `counter++`.
 *   Karena nama file diawali angka, class memakai `class ThreadDemo` (package-
 *   private), bukan `public class`.
 * =============================================================================
 */

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.concurrent.atomic.AtomicInteger;
import java.util.concurrent.CyclicBarrier;

class ThreadDemo {
    // Menunggu thread selesai tanpa mengubah tanda interrupt main.
    private static void join(Thread thread) {
        try {
            thread.join();
        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();
        }
    }

    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. Thread vs Runnable
        // ---------------------------------------------------------------------
        // Ada dua cara membuat thread:
        // - extend Thread  : subclass mengambil tempat "isi" thread, tapi Java
        //                    tidak punya multiple inheritance untuk class.
        // - implement Runnable : lebih fleksibel, bisa dipakai ulang dan bisa
        //                    diserahkan ke ExecutorService (materi 27).
        // Di sini kita pakai Runnable + Thread, pola yang paling sering dipakai.
        System.out.println("=== 1. Thread vs Runnable ===");
        Runnable tugas = () -> System.out.println("  tugas jalan di: "
                + Thread.currentThread().getName());
        Thread worker = new Thread(tugas, "worker-1");
        System.out.println("  Runnable = unit kerja, Thread = pembungkus yang dijalankan");
        System.out.println("  nama thread dibuat: " + worker.getName());

        // ---------------------------------------------------------------------
        // 2. start() vs run()
        // ---------------------------------------------------------------------
        // `run()` hanyalah method biasa: memanggilnya tidak memulai thread baru.
        // `start()` yang meminta JVM membuat thread baru, lalu memanggil run()
        // di thread itu. Memanggil start() dua kali akan melempar IllegalThread-
        // StateException. Kita beri nama eksplisit supaya output tidak berubah.
        System.out.println("\n=== 2. start() vs run() ===");
        System.out.println("  -- panggil worker.run() langsung --");
        worker.run();
        System.out.println("  -- panggil worker.start() --");
        worker.start();
        join(worker);
        System.out.println("  run()  -> jalan di thread pemanggil (main)");
        System.out.println("  start()-> jalan di thread baru bernama worker-1");

        // ---------------------------------------------------------------------
        // 3. join() dan siklus hidup thread
        // ---------------------------------------------------------------------
        // Siklus hidup: NEW -> RUNNABLE -> (BLOCKED/WAITING/TIMED_WAITING)
        // -> TERMINATED. `join()` menyuruh thread pemanggil menunggu sampai
        // thread yang di-join mencapai TERMINATED. Tanpa join, main bisa selesai
        // lebih dulu dan hasil belum tentu tercetak.
        // Hasil dari beberapa thread dikumpul dulu, baru diurutkan supaya
        // urutan cetak tidak bergantung pada penjadwalan OS.
        System.out.println("\n=== 3. join() & siklus hidup ===");
        List<String> hasil = Collections.synchronizedList(new ArrayList<>());
        List<Thread> pekerja = new ArrayList<>();
        for (int i = 1; i <= 3; i++) {
            final int nomor = i;
            Thread t = new Thread(() -> hasil.add("hasil-" + nomor), "pekerja-" + nomor);
            System.out.println("  sebelum start : " + t.getName() + " = " + t.getState());
            pekerja.add(t);
            t.start();
        }
        for (Thread t : pekerja) {
            join(t);
            System.out.println("  setelah join  : " + t.getName() + " = " + t.getState());
        }
        Collections.sort(hasil);
        System.out.println("  hasil terurut : " + hasil);

        // ---------------------------------------------------------------------
        // 4. Race condition (kehilangan update)
        // ---------------------------------------------------------------------
        // `counter++` sebenarnya tiga langkah: baca, tambah, tulis. Kalau dua
        // thread membaca nilai lama yang sama, salah satu tulisan bisa hilang.
        // CyclicBarrier dipakai HANYA supaya demo ini deterministik: kedua thread
        // diwajibkan selesai membaca sebelum ada yang menulis. Di program nyata
        // interleaving-nya tidak bisa diprediksi seperti ini.
        System.out.println("\n=== 4. Race condition ===");
        int[] counter = {0};
        CyclicBarrier barrier = new CyclicBarrier(2);
        Runnable tambahBerbahaya = () -> {
            try {
                int baca = counter[0];   // dua thread sama-sama membaca 0
                barrier.await();         // tunggu sampai keduanya selesai membaca
                counter[0] = baca + 1;   // dua-duanya menulis 1 -> 1, bukan 2
            } catch (Exception e) {
                Thread.currentThread().interrupt();
            }
        };
        Thread racerA = new Thread(tambahBerbahaya, "race-A");
        Thread racerB = new Thread(tambahBerbahaya, "race-B");
        racerA.start();
        racerB.start();
        join(racerA);
        join(racerB);
        System.out.println("  dua thread menambah 1: diharapkan 2, tertulis " + counter[0]);
        System.out.println("  penyebab: baca-tambah-tulis bukan operasi atomik");

        // ---------------------------------------------------------------------
        // 5. synchronized
        // ---------------------------------------------------------------------
        // `synchronized` pada method mengunci objek `this`, sehingga hanya satu
        // thread yang boleh menjalankan method itu pada satu waktu. Kunci ini
        // juga membuat perubahan nilai terlihat oleh thread berikutnya.
        System.out.println("\n=== 5. synchronized ===");
        CounterSinkron aman = new CounterSinkron();
        List<Thread> penambah = new ArrayList<>();
        for (int i = 0; i < 4; i++) {
            Thread t = new Thread(() -> {
                for (int j = 0; j < 1000; j++) {
                    aman.tambah();
                }
            }, "sinkron-" + i);
            penambah.add(t);
            t.start();
        }
        for (Thread t : penambah) {
            join(t);
        }
        System.out.println("  4 thread x 1000 tambah -> " + aman.nilai()
                + " (harus 4000)");
        System.out.println("  method synchronized mengunci objek, jadi tidak ada update hilang");

        // ---------------------------------------------------------------------
        // 6. volatile
        // ---------------------------------------------------------------------
        // `volatile` menjamin setiap thread melihat nilai terbaru (visibilitas),
        // cocok untuk flag seperti "siap" atau "berhenti". Tapi volatile TIDAK
        // membuat `counter++` atomik — itu tetap butuh synchronized/atomic.
        System.out.println("\n=== 6. volatile ===");
        Flag flag = new Flag();
        Thread penanda = new Thread(() -> flag.siap = true, "penanda");
        penanda.start();
        join(penanda);
        System.out.println("  flag volatile setelah join = " + flag.siap);
        System.out.println("  volatile = visibilitas, bukan atomicitas");

        // ---------------------------------------------------------------------
        // 7. AtomicInteger dan hasil yang diurutkan
        // ---------------------------------------------------------------------
        // AtomicInteger menyediakan operasi atomik seperti incrementAndGet()
        // tanpa menulis blok synchronized. Hasil dari tiap thread ditaruh di
        // collection thread-safe, lalu diurutkan supaya cetaknya stabil.
        System.out.println("\n=== 7. AtomicInteger ===");
        AtomicInteger atomik = new AtomicInteger(0);
        List<String> catatan = Collections.synchronizedList(new ArrayList<>());
        List<Thread> atomThread = new ArrayList<>();
        for (int i = 1; i <= 3; i++) {
            final int nomor = i;
            Thread t = new Thread(() -> {
                for (int j = 0; j < 100; j++) {
                    atomik.incrementAndGet();
                }
                catatan.add("atomik-" + nomor + ":selesai");
            }, "atomik-" + nomor);
            atomThread.add(t);
            t.start();
        }
        for (Thread t : atomThread) {
            join(t);
        }
        Collections.sort(catatan);
        System.out.println("  3 thread x 100 incrementAndGet -> " + atomik.get()
                + " (harus 300)");
        System.out.println("  catatan terurut: " + catatan);
    }

    // Class pembantu: increment method-nya dilindungi kunci objek.
    private static class CounterSinkron {
        private int nilai = 0;

        synchronized void tambah() {
            nilai++;
        }

        int nilai() {
            return nilai;
        }
    }

    // Class pembantu untuk flag visibilitas.
    private static class Flag {
        volatile boolean siap = false;
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat Thread bernama "sapa" yang mencetak nama thread-nya,
//               lalu jalankan dengan start() dan join() di main.
// 2. [Mudah]    Coba ganti worker.start() dengan worker.run() pada bagian 2.
//               Jelaskan kenapa nama thread yang muncul berubah menjadi main.
// 3. [Sedang]   Buat counter synchronized untuk 8 thread x 500 penambahan,
//               lalu cek hasilnya selalu 4000.
// 4. [Sedang]   Ulangi bagian 4 tanpa CyclicBarrier beberapa kali. Amati apakah
//               hasilnya selalu 1, lalu jelaskan kenapa hasil bisa berubah.
// 5. [Tantangan] Buat dua thread yang bergantian mencetak "ganjil" dan "genap"
//               sebanyak 5 kali memakai wait()/notifyAll(). Pastikan output
//               selalu berpasangan dan program tidak hang.
// =============================================================================
