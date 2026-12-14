// =============================================================================
// MATERI 55 - CONCURRENCY (THREAD, MUTEX, ATOMIC)  *** MATERI INTI ***
// =============================================================================
//
// CONCURRENCY = "menjalankan beberapa pekerjaan secara bersamaan" dalam satu
// program. Bukan berarti selalu paralel, tapi bekerja "bersamaan".
//
// 3 KONSEP BESAR:
//
//   1. PROCESS  = program yang sedang jalan, punya memori sendiri. Menghapus
//                 satu process TIDAK mengganggu process lain.
//
//   2. THREAD   = "alur eksekusi" di dalam satu process. Semua thread BERBAGI
//                 memori yang sama. Murah & cepat share data, tapi BERBAHAYA:
//                 dua thread menulis variabel yang sama pada saat sama =
//                 DATA RACE = program tidak bisa dipercaya.
//
//   3. CONCURRENCY vs PARALLELISM
//      - Concurrency = menyusun pekerjaan agar bisa disela-sela (bisa 1 core)
//      - Parallelism  = benar-benar dikerjakan BERSAMAAN di banyak core
//
// ASCII DIAGRAM PROSES vs THREAD:
//
//   PROSES A                PROSES B
//   +--------------+        +--------------+
//   | kode | data  |        | kode | data  |
//   +--------------+        +--------------+
//   (memori TERPISAH - aman, tapi komunikasi antar proses itu mahal)
//
//   PROSES A (1 process, 3 thread)
//   +--------------------------------------+
//   |  Thread 1  Thread 2  Thread 3        |
//   |     \         |         /            |
//   |      \        |        /             |
//   |       +-------+-------+              |
//   |            MEMORI BERSAMA            |
//   +--------------------------------------+
//   (murah & cepat, tapi harus DIKUNCI saat data dipakai bersama)
//
// KENAPA BUTUH THREAD?
//   - I/O BOUND: program menunggu (kirim file, query database, baca socket).
//     Sambil menunggu, thread lain bisa kerja -> program lebih responsif.
//   - CPU BOUND: program dihajar operasi matematika berat. Kalau mesin punya
//     banyak core, pecah kerjanya ke beberapa thread -> lebih cepat.
//   CONTOH REAL: server web. 1 thread = request #2 menunggu sampai request #1
//   selesai (lambat). 10 thread = 10 request dilayani bersamaan (cepat).
//
// PERINGATAN BESAR: Concurrency itu SULIT. Sumber bug #1 di aplikasi
// produksi = "data race" (hasil program berubah-ubah tiap dijalankan). Jadi
// sebelum pakai thread, pastikan: (a) data bersama DIKUNCI atau atomic,
// (b) urutan keluar-masuk kunci jelas, (c) program SELALU punya jalur keluar.
//
// =============================================================================

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <future>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// BAGIAN 1 - ALAT-ALAT CONCURRENCY YANG DISEDIAKAN C++
// =============================================================================
//
//   std::thread             -> unit kerja paralel, kita kontrol manual
//   std::jthread            -> versi RAII (C++20), auto-join + stop_token
//   std::mutex              -> kunci eksklusif (hanya satu boleh masuk)
//   std::lock_guard         -> RAII: buka kunci + tutup otomatis
//   std::scoped_lock        -> RAII untuk BANYAK mutex (anti deadlock)
//   std::unique_lock        -> kunci yang bisa dibuka/tutup manual (defer_lock)
//   std::atomic<T>          -> variabel yang operasi baca/tulisnya atomik
//   std::condition_variable -> "bel" untuk membangunkkan thread yang tidur
//   std::async/future       -> jalanin pekerjaan lalu ambil hasilnya nanti
//   std::promise            -> sisi pengirim hasil untuk std::future
//   std::stop_token         -> (C++20) token pembatalan untuk jthread
//
// PERBANDINGAN: std::thread vs std::async
//   std::thread : kamu pegang kendali. WAJIB join() atau detach(). Kalau lupa
//                 -> std::terminate() -> program langsung MATI.
//   std::async  : dia pegang kendali. Cocok buat "panggil fungsi, ambil
//                 hasilnya nanti". Kalau future dibuang tanpa .get(), async
//                 bisa nunggu sampai selesai.
//
// =============================================================================

// =============================================================================
// BAGIAN 2 - STD::THREAD: MEMBUAT, JOIN vs DETACH, RAII DENGAN JTHREAD
// =============================================================================
//
// CARA MEMBUAT THREAD:
//   std::thread t(namaFungsi, argumen1, argumen2, ...);
//   Thread LANGSUNG mulai jalan begitu objek t dibuat, tapi belum tentu
//   jalan - scheduler yang menentukan.
//
// JOIN vs DETACH (WAJIB DIPAHAMI):
//   t.join();    -> TUNGGU sampai thread selesai. Setelah itu aman dihapus.
//                   Ini yang hampir selalu kamu pakai.
//   t.detach();  -> LEPAS thread, dia jalan sendiri-sendiri, kamu TIDAK bisa
//                   menunggu lagi. Kalau program utama selesai duluan ->
//                   std::terminate() (crash), atau data yang di-share dihapus
//                   sebelum thread selesai memakainya (use-after-free).
//   Kalau TIDAK di-join DAN tidak di-detach -> destructor std::thread memanggil
//   std::terminate(). Program langsung mati. Itulah gunanya jthread.
//
// RAII DENGAN STD::JTHREAD (C++20):
//   jthread = thread + destructor otomatis memanggil join(). Jadi walau
//   program exit duluan, jthread tetap "nunggu" sampai selesai. Dan jthread
//   punya stop_token -> bisa minta thread berhenti dengan rapi.
//
// STD::THIS_THREAD::YIELD():
//   -> "kalau CPU lagi sibuk, gantian dulu ke thread lain". Dipakai di
//      spin-lock / polling supaya thread tidak monopol CPU.
//
// STD::HARDWARE_CONCURRENCY():
//   -> jumlah thread paralel yang masuk akal di mesin ini (umumnya jumlah
//      core). 0 artinya "tidak tahu" -> pakai fallback (misal 1 atau 4).
//
// =============================================================================

// Fungsi kerja sederhana (CPU-bound ringan) untuk dijalankan di thread.
int hitung_pangkat(int dasar, int pangkat) {
    int hasil = 1;
    for (int i = 0; i < pangkat; ++i) {
        hasil *= dasar;
    }
    return hasil;
}

// =============================================================================
// BAGIAN 3 - DATA RACE DAN MUTEX
// =============================================================================
//
// DATA RACE = dua thread (atau lebih) accessing variabel yang sama, minimal
// salah satu MENULIS, tanpa sinkronisasi. Akibatnya: hasil program bisa
// BERBEDA-BEDA tiap kali dijalankan. Ini UNDEFINED BEHAVIOR - artinya apa pun
// boleh terjadi: crash, angka ngawur, atau program "kebetulan" benar. Yang
// paling menyebalkan: program yang "kebetulan" benar saat dites, tapi SALAH
// di server produksi.
//
// PENANGANANNYA ADA DUA CARA UTAMA:
//   1. std::mutex  -> kunci eksklusif. Yang masuk duluan pegang kunci, yang
//                     lain MENUNGGU (blocked) sampai kunci dilepas. Cocok
//                     untuk data yang diubah utuh.
//   2. std::atomic -> operasi tertentu (load/store/fetch_add) dijamin selesai
//                     tanpa "sela". Cocok untuk counter, flag, pointer.
//
// BENTUK KUNCI (RAII) - SEMUA WAJIB PAKAI RAII, JANGAN lock()/unlock() manual:
//   std::lock_guard<std::mutex> g(m);   // buka di sini, tutup otomatis
//   ...                                 // bagikan data
//   // kunci ditutup otomatis saat scope '{' selesai
//   std::scoped_lock g(m1, m2);         // BANYAK mutex sekaligus, aman
//   std::unique_lock g(m);              // bisa delay / unlock manual
//   std::unique_lock g(m, std::defer_lock); // belum dikunci, g.lock() nanti
//
// DEADLOCK = dua thread saling menunggu kunci yang dipegang masing-masing.
//   Thread A pegang K1, mau K2
//   Thread B pegang K2, mau K1   -> keduanya menunggu selamanya = MACET
//
//   PENANGANAN: JANGAN pegang >1 mutex. Kalau memang perlu, pakai
//   std::scoped_lock (library mengurutkan acquire-nya sehingga deadlock
//   mustahil). Pakai try_lock()/try_lock_for() dengan jalur keluar kalau
//   gagal. Selalu pakai timeout kalau ada risiko.
//
// =============================================================================

// =============================================================================
// BAGIAN 4 - STD::ATOMIC DAN MEMORY ORDER
// =============================================================================
//
// std::atomic<T> = variabel yang operasi baca/tulisnya ATOMIC (tidak akan
// "terbelah" di tengah jalan).
//
//   counter.fetch_add(1);   -> tambah 1 dan BALIKAN nilai lama
//   counter.load();         -> baca
//   counter.store(42);      -> tulis
//   counter.compare_exchange_weak(ekspektasi, nilaiBaru);  -> CAS
//
// COMPARE_EXCHANGE (CAS) - Compare And Swap:
//   "Kalau nilai sekarang SAMA dengan yang saya kira (expected), ganti dengan
//    nilai baru. Kalau tidak sama, saya gagal dan saya dapat tahu nilai
//    sebenarnya sekarang." Syarat: nilai itu HARUS SAMA untuk semua thread.
//
// MEMORY ORDER - ATURAN VISIBILITAS NILAI.
// Bayangkan 2 thread berbagi variabel `data` dan `flag`.
//
//   std::memory_order_relaxed
//     -> HANYA menjamin operasi itu sendiri tidak terpecah (atomic). TIDAK
//        ada jaminan urutan/visibilitas ke thread lain. Cocok untuk: counter,
//        statistik, flag yang berdiri sendiri.
//
//   std::memory_order_acquire / std::memory_order_release
//     -> "PEMBELIAN" & "PENGEPASAN" (biasanya berpasangan):
//          release = "selesai menulis semua data dulu, baru tandai selesai"
//          acquire = "tunggu sampai tanda selesai itu terlihat, baru baca data"
//     -> Pola klasik: producer release, consumer acquire. Ini yang mencegah
//        consumer membaca data yang belum selesai ditulis.
//
//   std::memory_order_seq_cst
//     -> "seperti satu antrean global" (nilai default). Paling aman, lambat.
//
//   +------------+-----------------------------------------------+
//   | ORDER      | KAPAN DIPAKAI                                |
//   +------------+-----------------------------------------------+
//   | relaxed    | counter statistik, tidak ada hubungan data   |
//   | acquire    | sisi PEMBACA, setelah ada release             |
//   | release    | sisi PENULIS, sebelum penanda selesai         |
//   | seq_cst    | default, kalau belum yakin                   |
//   +------------+-----------------------------------------------+
//
// CATATAN: di materi ini kita pakai seq_cst (default) supaya aman, dan
// relaxed hanya di counter sederhana.
//
// =============================================================================

// =============================================================================
// BAGIAN 5 - STD::CONDITION_VARIABLE (PRODUCER - CONSUMER)
// =============================================================================
//
// condition_variable = "WAKE-UP BELL" untuk thread yang sedang TIDUR.
//
// POLA PRODUCER-CONSUMER (BUFFER ANTRIAN):
//   Producer: bikin barang -> taruh di antrean -> bilang "ada barang!"
//   Consumer: tunggu barang  -> ambil barang -> bilang "saya sudah ambil!"
//
// API PENTING:
//   cv.wait(kunci);              // tidur sambil memegang kunci. (kunci
//                               //  DILEPAS saat tidur, DIBUAT LAGI saat
//                               //  bangun - itu sebabnya pakai unique_lock)
//   cv.wait_for(kunci, durasi);  // tidur maksimal durasi -> WAJIB cek predicate
//   cv.notify_one();             // bangunkan SATU thread yang menunggu
//   cv.notify_all();             // bangunkan SEMUA yang menunggu
//
// SPURIOUS WAKEUP - PERINGATAN BESAR!
//   Thread bisa bangun dari wait() TANPA ada notify() (alasan internal OS).
//   Jadi WAJIB pake POLA PREDICATE (while, bukan if!):
//     cv.wait(kunci);            // SALAH -> bisa bangun sia-sia
//     while (buffer.empty())    // BENAR -> cek ulang, baru lanjut
//         cv.wait(kunci);
//   Pola ini juga aman kalau ada notify_one tapi ada 2 consumer: consumer yang
//   "kalah" akan cek predicate, menemukan buffer kosong, lalu tidur lagi.
//
// =============================================================================

// Struktur buffer antrean sederhana dengan mutex + condition_variable.
class AntreanBuffer {
private:
    queue<int> m_data;
    mutex m_mutex;
    condition_variable m_cv;
    bool m_selesai = false;

public:
    void taruh(int nilai) {
        {
            lock_guard<mutex> kunci(m_mutex);
            m_data.push(nilai);
        }  // kunci sudah lepas SEBELUM notify (WAJIB!)
        m_cv.notify_one();
    }

    // Ambil satu nilai. Mengembalikan false kalau producer sudah selesai dan
    // buffer kosong - ini jalur keluar yang menjamin program tidak macet.
    bool ambil(int& keluar) {
        unique_lock<mutex> kunci(m_mutex);
        m_cv.wait(kunci, [this] { return !m_data.empty() || m_selesai; });
        if (m_data.empty()) {
            return false;
        }
        keluar = m_data.front();
        m_data.pop();
        return true;
    }

    void tandaiSelesai() {
        {
            lock_guard<mutex> kunci(m_mutex);
            m_selesai = true;
        }
        m_cv.notify_all();  // bangunkan semua consumer supaya mereka tahu
    }
};

// =============================================================================
// BAGIAN 6 - STD::ASYNC, STD::FUTURE, STD::PROMISE, PACKAGED_TASK
// =============================================================================
//
// std::async - cara paling MUDAH menjalankan pekerjaan di background:
//   auto hasil = std::async(std::launch::async, fungsi, argumen...);
//   int nilai = hasil.get();    // TUNGGU & ambil hasilnya (blokir)
//
//   std::launch::async   -> PASTI jalan di thread baru.
//   std::launch::deferred -> MALAH TIDAK jalan, baru jalan saat .get()
//                           dipanggil (menunda kerja sampai dibutuhkan).
//
// std::future = "tangan" yang pegang hasil someday.
//   hasil.wait();                  // tunggu selesai, TIDAK ambil nilainya
//   hasil.get();                   // tunggu + ambil (sekali aja!)
//   hasil.wait_for(100ms);         // tunggu maks 100ms -> true/false
//   hasil.wait_until(waktu);       // tunggu sampai waktu tertentu
//   hasil.valid();                 // masih ada isinya?
//   PENTING: .get() HANYA BOLEH dipanggil SEKALI. Panggil kedua kali ->
//   std::future_error exception.
//
// TIMEOUT YANG AMAN (tidak mau hang):
//   if (hasil.wait_for(50ms) == std::future_status::timeout) {
//       // belum selesai -> jangan blok, lewati saja
//   }
//
// std::promise = sisi "pengirim" hasil.
//   std::promise<int> janji;
//   auto hasil = janji.get_future();
//   std::thread t([&]{ janji.set_value(42); });   // isi di thread lain
//   int v = hasil.get();
//
// std::packaged_task = memisahkan "fungsi" dari "hasil", supaya satu fungsi
// bisa dijalankan berkali-kali dan hasilnya dikumpulkan ke banyak future.
//
// =============================================================================

// =============================================================================
// BAGIAN 7 - STD::STOP_TOKEN & STD::STOP_SOURCE (C++20)
// =============================================================================
//
// MASALAH: program yang jalan terus-menerus (server, worker loop, game loop)
// KAPAN harus berhenti? MATI mendadak? TIDAK ADA cara baik membatalkan thread
// yang sedang di tengah operasi blocking.
//
// SOLUSI C++20: stop_request / stop_token.
//   std::stop_source sumber;                       // pihak yang MENGAJAK
//   std::jthread t(kerja, sumber.get_token());     // pihak yang MELAKUKAN
//
// Di dalam thread, periksa secara berkala:
//   while (!token.stop_requested()) { ... kerjaan ... }
//   Saat sumber.request_stop() dipanggil, token.stop_requested() jadi true,
//   lalu thread keluar dari loop dengan rapi (cleanup jalan normal).
//
// CATATAN PENTING:
//   - Token hanya menyalin flag. stop_source harus HIDUP selama thread jalan.
//   - Jangan dipakai untuk forceful kill - ini "minta berhenti dengan rapi".
//   - Selalu sediakan jalur keluar lain (misal batas iterasi) supaya program
//     TIDAK PERNAH macet kalau permintaan stop datang terlambat.
//
// =============================================================================

// =============================================================================
// MAIN
// =============================================================================
int main() {
    // -------------------------------------------------------------------------
    // 1. THREAD DASAR - MEMBUAT DAN JOIN
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: std::thread + join() ===\n";
    {
        atomic<int> hasilA{0};
        atomic<int> hasilB{0};
        thread tA([&hasilA] { hasilA.store(hitung_pangkat(2, 10)); });
        thread tB([&hasilB] { hasilB.store(hitung_pangkat(3, 8)); });
        tA.join();  // tunggu tA selesai
        tB.join();  // tunggu tB selesai
        cout << "2^10 = " << hasilA.load() << "\n";
        cout << "3^8  = " << hasilB.load() << "\n";
        cout << "Hardware concurrency : "
                  << thread::hardware_concurrency() << " thread paralel\n";
    }

    // -------------------------------------------------------------------------
    // 2. YIELD() DAN HARDWARE_CONCURRENCY
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: yield() dan hardware_concurrency() ===\n";
    {
        // Simulasi deterministik: dua thread sama-sama menghitung, di tengah
        // jalan mereka yield() supaya CPU bisa diberikan ke thread lain.
        atomic<long> total{0};
        atomic<int> jumlahThread{0};
        auto pekerja = [&total, &jumlahThread] {
            for (int i = 0; i < 1000; ++i) {
                total.fetch_add(1);
                if (i % 100 == 0) {
                    this_thread::yield();  // "gantian dulu, CPU sibuk"
                }
            }
            jumlahThread.fetch_add(1);
        };
        thread w1(pekerja);
        thread w2(pekerja);
        w1.join();
        w2.join();
        cout << "Thread yang selesai : " << jumlahThread.load() << "\n";
        cout << "Total hitungan      : " << total.load()
                  << " (ideal 2000, tidak ada yang hilang)\n";
    }

    // -------------------------------------------------------------------------
    // 3. DATA RACE - CONTOH YANG SALAH DAN PERBAIKANNYA
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: data race dan perbaikannya ===\n";
    {
        // VERSI SALAH: dua thread sama-sama menambah counter yang sama tanpa
        // kunci -> "lost update". Counter naik 1 saja padahal 2 thread sudah
        // menambah. (Variabelnya atomic supaya program TIDAK undefined
        // behavior, tapi polanya tetap salah: load lalu store terpisah.
        //  Kita pakai "rendezvous" supaya hasilnya DETERMINISTIK.)
        atomic<int> totalRusak{0};
        atomic<int> sudahBaca{0};
        auto perusak = [&totalRusak, &sudahBaca] {
            int sementara = totalRusak.load();  // baca nilai sekarang
            sudahBaca.fetch_add(1);              // tandai "sudah baca"
            // Rendezvous: tunggu sampai KEDUA thread sudah dibaca. Karena
            // belum ada yang menulis, keduanya pasti baca angka yang sama ->
            // hasil akhir PASTI 1 (bukan 2). Inilah lost update.
            while (sudahBaca.load() < 2) {
                this_thread::yield();
            }
            totalRusak.store(sementara + 1);  // tulis -> menimpa nilai lain
        };
        thread p1(perusak);
        thread p2(perusak);
        p1.join();
        p2.join();
        cout << "Counter SALAH (2x +1 idealnya 2) : " << totalRusak.load()
                  << "  <- ada lost update!\n";

        // PERBAIKAN 1: pakai std::atomic::fetch_add (satu operasi utuh).
        atomic<int> totalAtomik{0};
        thread a1([&totalAtomik] { totalAtomik.fetch_add(1); });
        thread a2([&totalAtomik] { totalAtomik.fetch_add(1); });
        a1.join();
        a2.join();
        cout << "Counter dengan fetch_add (ideal 2) : "
                  << totalAtomik.load() << "\n";
    }

    // -------------------------------------------------------------------------
    // 4. MUTEX + LOCK_GUARD MENGAHLKAN DATA RACE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: std::mutex + lock_guard ===\n";
    {
        mutex kunci;
        vector<int> hasil;
        constexpr int JUMLAH_THREAD = 4;
        constexpr int PER_THREAD = 1000;
        auto pekerja = [&kunci, &hasil] {
            vector<int> lokal;
            for (int i = 0; i < PER_THREAD; ++i) {
                lokal.push_back(i);
            }
            // Bagian kritis: semua yang mengakses `hasil` harus di bawah kunci.
            lock_guard<mutex> g(kunci);
            for (int v : lokal) {
                hasil.push_back(v);
            }
        };
        vector<thread> threads;
        for (int i = 0; i < JUMLAH_THREAD; ++i) {
            threads.emplace_back(pekerja);
        }
        for (auto& t : threads) {
            t.join();  // WAJIB join semua
        }
        cout << "Total elemen aman (4 x 1000) : " << hasil.size() << "\n";
    }

    // -------------------------------------------------------------------------
    // 5. SCOPED_LOCK (BANYAK MUTEX) DAN UNIQUE_LOCK (MANUAL + TIMEOUT)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: scoped_lock dan unique_lock ===\n";
    {
        // Transfer "uang" antar dua rekening: butuh DUA mutex sekaligus.
        // Kalau di-lock manual bisa DEADLOCK. scoped_lock aman.
        mutex mRekA;
        mutex mRekB;
        int saldoA = 1000;
        int saldoB = 500;
        auto transfer = [&mRekA, &mRekB, &saldoA, &saldoB](int jumlah) {
            scoped_lock g(mRekA, mRekB);  // aman dari deadlock
            saldoA -= jumlah;
            saldoB += jumlah;
        };
        thread t1(transfer, 100);
        thread t2(transfer, 200);
        t1.join();
        t2.join();
        cout << "Saldo rekening A : " << saldoA << "\n";
        cout << "Saldo rekening B : " << saldoB << "\n";
        cout << "Total saldo      : " << (saldoA + saldoB)
                  << " (tetap 1500, tidak ada yang hilang)\n";

        // unique_lock: kunci yang bisa dibuka-tutup manual, dan bisa dipakai
        // dengan timeout supaya tidak macet kalau kunci sedang dipegang orang.
        // CATATAN: try_lock_for() hanya ada di std::timed_mutex (bukan mutex).
        timed_mutex mData;
        bool dataSiap = false;
        unique_lock<timed_mutex> g(mData, defer_lock);
        if (g.try_lock_for(chrono::milliseconds(50))) {
            dataSiap = true;
            g.unlock();  // buka manual - boleh, karena unique_lock
        }
        cout << "try_lock_for() berhasil mengambil kunci : "
                  << (dataSiap ? "ya" : "tidak") << "\n";
    }

    // -------------------------------------------------------------------------
    // 6. ATOMIC: FETCH_ADD DAN COMPARE_EXCHANGE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: atomic fetch_add dan compare_exchange ===\n";
    {
        atomic<int> hitungan{0};
        constexpr int N = 8;
        constexpr int PER_THREAD = 500;
        vector<thread> threads;
        for (int i = 0; i < N; ++i) {
            threads.emplace_back([&hitungan] {
                for (int k = 0; k < PER_THREAD; ++k) {
                    hitungan.fetch_add(1, memory_order_relaxed);
                }
            });
        }
        for (auto& t : threads) {
            t.join();
        }
        cout << "Nilai ideal : " << (N * PER_THREAD)
                  << ", nilai asli : " << hitungan.load() << "\n";

        // CAS: ganti nilai kalau masih sama dengan yang kita kira.
        atomic<int> kas{100};
        int ekspektasi = 100;  // nilai yang kita kira sekarang
        bool berhasil = kas.compare_exchange_strong(ekspektasi, 200);
        cout << "CAS (100 -> 200) berhasil : " << (berhasil ? "ya" : "tidak")
                  << ", isi kas sekarang : " << kas.load() << "\n";
        // Coba lagi, sekarang ekspektasi harus disesuaikan ke 200.
        ekspektasi = kas.load();
        bool berhasil2 = kas.compare_exchange_strong(ekspektasi, 300);
        cout << "CAS kedua (200 -> 300)      : "
                  << (berhasil2 ? "ya" : "tidak")
                  << ", isi kas sekarang : " << kas.load() << "\n";
    }

    // -------------------------------------------------------------------------
    // 7. CONDITION VARIABLE - POLA PRODUCER / CONSUMER
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: producer-consumer dengan condition_variable ===\n";
    {
        AntreanBuffer antrean;
        constexpr int TOTAL_BARANG = 20;
        mutex mHitung;
        vector<int> diterima;
        thread producer([&antrean] {
            for (int i = 1; i <= TOTAL_BARANG; ++i) {
                antrean.taruh(i);
                this_thread::yield();  // bergegas sedikit, jangan monopol CPU
            }
            antrean.tandaiSelesai();  // kabari consumer: tidak ada lagi barang
        });
        thread consumer([&antrean, &mHitung, &diterima] {
            int nilai = 0;
            while (antrean.ambil(nilai)) {
                lock_guard<mutex> g(mHitung);
                diterima.push_back(nilai);
            }
            // keluar dari loop karena tandaiSelesai() + buffer kosong
        });
        producer.join();
        consumer.join();
        int total = 0;
        for (int v : diterima) {
            total += v;
        }
        cout << "Barang diterima : " << diterima.size() << " dari "
                  << TOTAL_BARANG << "\n";
        cout << "Jumlah semua barang : " << total << " (ideal 210)\n";
    }

    // -------------------------------------------------------------------------
    // 8. ASYNC + FUTURE + TIMEOUT, DAN PROMISE / PACKAGED_TASK
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: async, future, timeout, dan promise ===\n";
    {
        // async: pekerjaan berjalan di background, hasil diambil nanti.
        auto hasilAsync = async(launch::async, hitung_pangkat, 5, 6);
        cout << "future sudah dibuat, program lanjut...\n";
        cout << "5^6 = " << hasilAsync.get() << "\n";

        // wait_for: jangan blok selamanya, cek status dengan timeout.
        auto hasilLama = async(launch::async, [] {
            this_thread::sleep_for(chrono::milliseconds(80));
            return 42;
        });
        if (hasilLama.wait_for(chrono::milliseconds(20)) ==
            future_status::timeout) {
            cout << "wait_for(20ms) -> timeout, pekerjaan belum selesai "
                         "(tidak hang, lanjut saja)\n";
        }
        cout << "Hasil setelah ditunggu penuh : " << hasilLama.get() << "\n";

        // promise: sisi pengirim hasil.
        promise<int> janji;
        auto hasilJanji = janji.get_future();
        thread pengirim([&janji] {
            this_thread::sleep_for(chrono::milliseconds(10));
            janji.set_value(123);  // kirim hasil ke promise
        });
        pengirim.join();
        cout << "Dari promise : " << hasilJanji.get() << "\n";

        // packaged_task: satu fungsi, banyak future.
        packaged_task<int(int, int)> tugas(hitung_pangkat);
        auto hasilTugas = tugas.get_future();
        thread pekerjaTugas(move(tugas), 2, 5);
        pekerjaTugas.join();
        cout << "Dari packaged_task : " << hasilTugas.get() << "\n";
    }

    // -------------------------------------------------------------------------
    // 9. STOP_TOKEN - MEMBATALKAN JOB DENGAN RAPI
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 9: stop_token untuk pembatalan job ===\n";
    {
        // Deterministik: worker menyelesaikan 3 iterasi lalu BERHENTI dan
        // menunggu izin. Thread utama lalu meminta stop (request_stop) dan
        // melepas worker -> worker keluar dari loop dengan rapi. Hasilnya
        // SELALU sama, tidak bergantung scheduling.
        stop_source sumber;
        atomic<int> iterasi{0};
        mutex mIzin;
        condition_variable cvIzin;
        bool bolehLanjut = false;
        // jthread: otomatis join saat keluar scope, plus mendukung stop_token.
        jthread pekerja(
            [&](stop_token token) {
                while (!token.stop_requested()) {
                    iterasi.fetch_add(1);
                    if (iterasi.load() == 3) {
                        // Berhenti sebentar dan tunggu izin dari thread utama.
                        unique_lock<mutex> kunci(mIzin);
                        cvIzin.wait(kunci, [&] { return bolehLanjut; });
                    }
                    this_thread::yield();
                }
                // keluar dari loop = berhenti dengan rapi, cleanup normal
            },
            sumber.get_token());
        // Tunggu worker selesai 3 iterasi.
        while (iterasi.load() < 3) {
            this_thread::yield();
        }
        sumber.request_stop();  // minta worker berhenti
        // Lepas worker dari tunggunan -> dia cek token, keluar dari loop.
        {
            lock_guard<mutex> kunci(mIzin);
            bolehLanjut = true;
        }
        cvIzin.notify_all();
        pekerja.join();  // jthread juga auto-join, tapi eksplisit lebih jelas
        cout << "Jumlah iterasi sebelum di-stop : " << iterasi.load() << "\n";
        cout << "Worker keluar dengan rapi : ya\n";
        cout << "Status stop_requested    : "
                  << (sumber.stop_requested() ? "ya" : "tidak") << "\n";
    }

    cout << "\n--- Semua latihan selesai tanpa hang. ---\n";
    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ubah `totalRusak.load()` + `store()` di Latihan 3 menjadi satu baris
//      `totalRusak.fetch_add(1)` lalu bandingkan hasilnya (1 vs 2).
//   2. Ubah mutex mRekA/mRekB di Latihan 5 menjadi std::lock(mRekA, mRekB)
//      manual dan panggil dari 2 thread -> perhatikan urutan lock.
//   3. Buat counter dengan std::atomic<int> memakai memory_order_relaxed lalu
//      bandingkan dengan seq_cst (nilainya sama, bedanya di jaminan &
//      kecepatan).
//   4. Ubah consumer di Latihan 7 menjadi 2 consumer sekaligus dan pakai
//      notify_one (bukan notify_all) - perhatikan perlunya pola predicate loop.
//   5. Ganti std::async(std::launch::async, ...) dengan
//      std::async(std::launch::deferred, ...) lalu amati bahwa .get() baru
//      menjalankan pekerjaannya.
//   6. Tambahkan std::promise<void> sebagai "pemberitahuan selesai" untuk
//      menyinkronkan beberapa thread yang menunggu hasil yang sama.
//   7. Pada Latihan 9, tambahkan stop_callback di dalam jthread supaya thread
//      melakukan logging saat menerima permintaan stop.
//   8. Buat kelas ThreadPool sederhana: satu queue pekerjaan + N worker
//      jthread yang memakai condition_variable, dan method submit().
// =============================================================================
