// =============================================================================
// MATERI 54 - COROUTINES (C++20)  *** MATERI INTI ***
// =============================================================================
//
// COROUTINE = fungsi yang bisa DIHENTIKAN (suspend) lalu LANJUTKAN (resume)
//             di tengah-tengah eksekusi, tanpa kehilangan state lokalnya.
//
// Analogi: orang yang sedang baca buku.
//   - Buku biasa : kalau kita tmpel buku, konteks baca kita hilang (stack
//                  frame dibuang, variabel lokal ikut hilang).
//   - Coroutine  : orang yang MENANDAI halaman dengan bookmark, lalu meletakkan
//                  buku, melakukan hal lain, dan suatu saat kembali membuka
//                  lagi tepat di halaman yang sama. Semua yang ada di
//                  kepalanya (variabel lokal) tetap utuh.
//
// COROUTINE vs THREAD:
//   THREAD                     COROUTINE
//   punya stack sendiri        TIDAK punya stack sendiri
//   jalan bersamaan            SATU thread saja, tidak paralel
//   pindah konteks itu mahal   pindah konteks itu MURAH
//   perlu locking              tidak perlu, alur tetap berurutan
//   dijadwalkan oleh OS        dijadwalkan oleh PROGRAM KITA SENDIRI
//
//   Coroutine = async/await-nya C++, TAPI TANPA THREAD.
//
// TIGA KATA KUNCI BARU (semua dipakai di dalam body fungsi):
//   co_await  -> "tunggu, saya suspend dulu, lanjutkan nanti"
//   co_yield  -> "saya menghasilkan satu nilai, suspend, lanjutkan nanti"
//   co_return -> "saya selesai, ini nilai balik saya"
//
// CATATAN PENTING:
//   - Butuh #include <coroutine> dan flag -std=c++20
//   - std::generator itu C++23 dan BELUM ADA di GCC 13.2, jadi di materi ini
//     kita menulis Generator<T> sendiri. Itu justru lebih biar paham.
//   - Fungsi yang memakai co_await/co_yield/co_return OTOMATIS menjadi
//     coroutine, dan compiler mengubahnya menjadi STATE MACHINE.
//
// =============================================================================

#include <coroutine>
#include <iostream>
#include <deque>
#include <optional>
#include <string>
#include <cmath>
#include <iterator>
#include <utility>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// BAGIAN 1 - APA ITU COROUTINE
// =============================================================================
//
// Secara teknis: fungsi yang ketika dipanggil mengembalikan "handle" (pegangan)
// ke keadaan eksekusinya, sehingga pemanggil bisa melanjutkan dari titik di
// mana fungsi itu ditangguhkan.
//
// Tiga komponen yang selalu ada:
//   1. BODY (isi fungsi) -> tempat co_await/co_yield/co_return tinggal
//   2. COROUTINE FRAME  -> tumpukan data di HEAP milik coroutine itu sendiri
//                           (variabel lokal + state state machine)
//   3. HANDLE           -> pointer ke frame (std::coroutine_handle)
//
// Handle itulah "remote control"-nya: kita menekan resume() untuk melanjutkan,
// destroy() untuk membuang.
//
// ---------------------------------------------------------------------------
// DIAGRAM 1: CALL STACK FUNGSI BIASA VS COROUTINE
// ---------------------------------------------------------------------------
//
//   FUNGSI BIASA (call stack)        COROUTINE (state di heap)
//   +------------------+             +------------------+
//   | main()  frame A  |             | main()  frame A  |
//   +------------------+             +------------------+
//          | call f()                         | call f() -> f() koroutine
//          v                                  v
//   +------------------+             +------------------+
//   | f()     frame B  |             | f()   FRAME B    | <- di heap,
//   +------------------+             | (state "S1"      |    tidak ikut
//          | call g()                  |  tersimpan penuh) |    hilang
//          v                           +------------------+
//   +------------------+                         | co_await
//   | g()     frame C  |                         v
//   +------------------+               "kembalilah kendali ke main()"
//          |  return g()               frame B MASIH ADA di heap
//          v                            Caller pegang handle; nanti dia
//   +------------------+                panggil handle.resume() dan frame B
//   | f()     frame B  |                HIDUP LAGI tepat di titik co_await
//   +------------------+
//          |  return f() -> SEMUA frame dibuang saat return
//
// ---------------------------------------------------------------------------
// DIAGRAM 2: COROUTINE SEBAGAI STATE MACHINE
// ---------------------------------------------------------------------------
//
//        +----------------+
//        |  STATE AWAL    |  (fungsi baru dipanggil)
//        +--------+-------+
//                 | initial_suspend() -> biasanya suspend_always
//                 v
//        +----------------+  co_await / co_yield
//        |    STATE 1     |--------------------+
//        +--------+-------+                    |
//                 | resume()                   | resume() / selesai
//                 v                            |
//        +----------------+                    |
//        |    STATE 2     |--------------------+
//        +--------+-------+
//                 | co_return / selesai
//                 v
//        +----------------+
//        |  STATE AKHIR  |  final_suspend() -> "pensiun"; frame masih ada
//        +----------------+  di heap sampai handle.destroy() dipanggil.
//
// CATATAN PENTING:
//   Karena state disimpan di HEAP, coroutine aman melewati batas stack (tidak
//   ada stack overflow), dan sama sekali tidak ada thread yang dilibatkan.

// =============================================================================
// BAGIAN 2 - TIGA KATA KUNCI DAN STATE MACHINE YANG DIHASILKAN COMPILER
// =============================================================================
//
//   co_await ekspresi
//     -> evaluasi ekspresi, lalu JIKA hasilnya awaitable, suspend. Fungsi
//        mengembalikan handle ke caller; caller boleh melanjutkan kapan saja
//        dengan handle.resume().
//
//   co_yield ekspresi
//     -> evaluasi ekspresi, simpan sebagai "nilai yang dihasilkan", lalu
//        suspend. Berguna untuk membuat GENERATOR / ITERATOR LAZY.
//
//   co_return [ekspresi]
//     -> akhiri coroutine, pindah ke STATE AKHIR. Nilai balik (kalau ada)
//        dikirim lewat promise_type::return_value().
//
// DIAGRAM 3: STATE MACHINE YANG DIHASILKAN COMPILER (ilustrasi pseudo-C++)
//     switch (state) {
//       case 0: goto S1;              // titik awal body
//       case 1: goto S2;              // titik setelah co_await pertama
//       case 3: goto FINAL;           // titik setelah co_return
//     }
//     S1: ... co_await X ...  -> state = 1; return to_caller;
//     S3: ... co_return Z ... -> state = 3; goto FINAL;
//
//   State disimpan DI DALAM frame coroutine, bukan di stack. Itulah sebabnya
//   resume() bisa menghidupkan kembali eksekusi dari tengah program.
//
// ---------------------------------------------------------------------------
// CONTOH KONKRET: coroutine demo yang melacak posisinya
// ---------------------------------------------------------------------------
// promise_type adalah "kontrak" antara coroutine dan compiler (lihat BAGIAN 3).
// Di sini kita buat tipe demo paling sederhana supaya semua perannya terlihat.

struct DemoSederhana {
    struct promise_type {
        DemoSederhana get_return_object() {
            return DemoSederhana{
                coroutine_handle<promise_type>::from_promise(*this)};
        }
        // Titik masuk: suspend SEGERA -> body belum jalan saat dipanggil.
        suspend_always initial_suspend() noexcept { return {}; }
        // Titik keluar: suspend PERMANEN setelah coroutine selesai.
        suspend_always final_suspend() noexcept { return {}; }
        void unhandled_exception() { cerr << "  [demo] exception!\n"; }
        void return_void() {}   // dipakai oleh `co_return;`
    };

    coroutine_handle<promise_type> h;

    explicit DemoSederhana(coroutine_handle<promise_type> hh) : h(hh) {}
    // Destructor WAJIB merusak frame, kalau tidak memory leak.
    ~DemoSederhana() { if (h) h.destroy(); }
    DemoSederhana(const DemoSederhana&) = delete;
    DemoSederhana& operator=(const DemoSederhana&) = delete;
    DemoSederhana(DemoSederhana&& o) noexcept : h(exchange(o.h, nullptr)) {}

    void resume() { if (h && !h.done()) h.resume(); }
};

// Fungsi koroutine: begitu ada kata kunci co_*, compiler mengubahnya.
DemoSederhana demoPjax(int langkah) {
    cout << "    [body] masuk coroutine, mulai jalan\n";
    for (int i = 1; i <= langkah; ++i) {
        cout << "    [body] langkah " << i << " SEBELUM co_await\n";
        co_await suspend_always{};   // suspend, kendali balik ke pemanggil
        cout << "    [body] langkah " << i << " SETELAH co_await\n";
    }
    cout << "    [body] selesai, akan co_return\n";
    co_return;   // mencapai titik co_return -> STATE AKHIR
}

// =============================================================================
// BAGIAN 3 - promise_type: KONTRAK ANTARA COROUTINE DAN COMPILER
// =============================================================================
//
// Setiap coroutine harus punya tipe bernama "promise_type" di dalam scope-nya.
// Compiler memakainya untuk: membuat frame (alokasi heap), tahu apa yang
// dikembalikan (get_return_object), tahu kapan suspend di awal & akhir
// (initial_suspend / final_suspend), terima nilai co_yield (yield_value),
// terima nilai co_return (return_value / return_void), dan menangani
// exception escaping (unhandled_exception).
//
// TABEL PERBANDINGAN ANGGOT promise_type
//   ANGGOT              WAJIB?  ARTINYA
//   get_return_object   ya-ish  Objek yang dikembalikan ke pemanggil.
//                                 Boleh throw (mis. alokasi gagal).
//   initial_suspend     tidak   Default = suspend_always.
//   final_suspend       tidak   Default = suspend_always.
//   yield_value         tidak   HANYA kalau memakai co_yield.
//   return_value        tidak   HANYA kalau co_return <nilai>.
//   return_void         tidak   HANYA kalau co_return; (tanpa nilai).
//   unhandled_exception tidak   Wajib kalau ada exception escaping.
//
//   Kalau salah, program TIDAK AKAN KOMPILASI dengan pesan error yang jelas.
//   Jadi lebih baik provide semuanya: melebihi lebih baik daripada kurang.
//
// ---------------------------------------------------------------------------
// std::suspend_always VS std::suspend_never
// ---------------------------------------------------------------------------
//
//   std::suspend_always:
//     await_ready()   -> false
//     await_suspend() -> void, artinya: SUSPEND, jangan lanjutkan.
//
//   std::suspend_never:
//     await_ready()   -> false
//     await_suspend() -> bool false, artinya: LANJUTKAN SEKARANG, jangan
//                       suspend.
//
//   Di mana dipakai:
//     - initial_suspend() -> suspend_always : coroutine TIDAK langsung jalan,
//                           caller pegang handle. Inilah yang kita pakai.
//     - final_suspend()   -> suspend_always : setelah selesai, coroutine
//                           "parkir" selamanya sampai destroy() dipanggil.
//                           PERINGATAN: kalau final_suspend() = suspend_never,
//                           frame dihapus OTOMATIS begitu selesai - jangan
//                           panggil destroy() lagi (double free!).
//
// ---------------------------------------------------------------------------
// CONTOH promise_type LENGKAP: "Tugas" (Task)
// ---------------------------------------------------------------------------
// Mendukung co_return DENGAN nilai, dan hasilnya bisa dibaca setelah selesai.

struct Tugas {
    struct promise_type {
        optional<int> hasil;   // diisi oleh return_value()

        Tugas get_return_object() {
            return Tugas{
                coroutine_handle<promise_type>::from_promise(*this)};
        }
        suspend_always initial_suspend() noexcept { return {}; }
        suspend_always final_suspend() noexcept { return {}; }
        void unhandled_exception() {
            cerr << "  [Tugas] exception tertangkap!\n";
        }
        void return_value(int nilai) { hasil = nilai; }   // co_return <nilai>
    };

    coroutine_handle<promise_type> h;

    explicit Tugas(coroutine_handle<promise_type> hh) : h(hh) {}
    // WAJIB: bebaskan frame tepat SEKALI.
    ~Tugas() { if (h) { h.destroy(); h = nullptr; } }
    Tugas(const Tugas&) = delete;
    Tugas& operator=(const Tugas&) = delete;
    Tugas(Tugas&& o) noexcept : h(exchange(o.h, nullptr)) {}

    bool selesai() const { return h && h.done(); }
    optional<int> hasil() const {
        return h ? h.promise().hasil : nullopt;
    }
    void mulai() { if (h && !h.done()) h.resume(); }   // resume pertama
};

// =============================================================================
// BAGIAN 4 - MENULIS Generator<T> SENDIRI
// =============================================================================
//
// Kenapa tidak pakai std::generator? Karena itu fitur C++23 dan GCC 13.2 belum
// punya. Jadi kita tulis sendiri - dengan begitu kita benar-benar paham.
//
// GENERATOR = fungsi yang menghasilkan nilai SATU PER SATU secara LAZY. Nilai
// berikutnya hanya dihitung ketika dibutuhkan.
//
// Analogi: TRACTOR vs PANEN SEKALIGUS.
//   Traktor : hitung 1.000.000 nilai sekaligus, baru mulai.
//   Panen   : hitung 1 nilai, pakai, minta 1 lagi, dan seterusnya.
//
// Tiga kontrak penting:
//   1. initial_suspend() = suspend_always -> saat dipanggil coroutine TIDAK
//      langsung jalan; kita pegang handle-nya dulu.
//   2. yield_value() mengembalikan awaitable yang suspend -> SETIAP kali nilai
//      baru dihasilkan, coroutine berhenti dan menunggu di-resume.
//   3. final_suspend() = suspend_always -> coroutine yang selesai tetap
//      "hidup" (frame belum dibuang) supaya handle-nya masih valid.
//
// KEAMANAN MEMORI (yang sering salah):
//   - destructor HARUS memanggil destroy() -> frame dibebaskan SEKALI saja.
//   - handle TIDAK boleh disalin (copy constructor dihapus).
//   - destroy() handle yang belum selesai = use-after-free.
//   - destroy() dua kali = double free -> crash.
//
// STRUKTUR GENERATOR<T> (ringkas):
//   struct promise_type { T nilai_sekarang; Generator get_return_object();
//       std::suspend_always initial_suspend() noexcept;
//       std::suspend_always final_suspend() noexcept;
//       void unhandled_exception();
//       std::suspend_always yield_value(T&& nilai);   // co_yield
//       void return_void(); };                        // co_return;
//   std::coroutine_handle<promise_type> handle;
//   ~Generator() { if (handle) handle.destroy(); }
//
// Memakai range-for:
//   begin()  -> resume() sekali supaya nilai pertama terbentuk
//   ++it     -> resume() lagi supaya nilai berikutnya terbentuk
//   ==end()  -> cek handle.done()

template <typename T>
struct Generator {
    struct promise_type {
        T nilai_sekarang{};             // harus default-constructible

        Generator get_return_object() {
            return Generator{
                coroutine_handle<promise_type>::from_promise(*this)};
        }
        suspend_always initial_suspend() noexcept { return {}; }
        suspend_always final_suspend() noexcept { return {}; }
        void unhandled_exception() { cerr << "  [gen] exception!\n"; }

        // co_yield nilai -> simpan nilainya, lalu suspend.
        template <typename U>
        suspend_always yield_value(U&& nilai) {
            nilai_sekarang = T(forward<U>(nilai));
            return {};
        }
        void return_void() {}   // akhir generator: boleh `co_return;`
    };

    using handle_t = coroutine_handle<promise_type>;
    handle_t handle;

    explicit Generator(handle_t h) : handle(h) {}
    ~Generator() { if (handle) { handle.destroy(); handle = nullptr; } }
    Generator(const Generator&) = delete;
    Generator& operator=(const Generator&) = delete;
    Generator(Generator&& o) noexcept
        : handle(exchange(o.handle, nullptr)) {}

    struct iterator {
        handle_t h;
        bool operator==(default_sentinel_t) const { return !h || h.done(); }
        bool operator!=(default_sentinel_t s) const { return !(*this == s); }
        // Majukan generator: resume coroutine supaya nilai berikutnya jadi.
        iterator& operator++() {
            if (h && !h.done()) h.resume();
            return *this;
        }
        // Nilai yang di-yield terakhir; valid sampai resume berikutnya.
        const T& operator*() const { return h.promise().nilai_sekarang; }
    };

    iterator begin() {
        if (handle && !handle.done()) handle.resume();   // hasilkan nilai pertama
        return iterator{handle};
    }
    default_sentinel_t end() const { return {}; }
};

// =============================================================================
// BAGIAN 5 - DEMO GENERATOR: FIBONACCI, BILANGAN PRIMA, TRIPEL PITAGORAS
// =============================================================================
//
// Semua fungsi di bawah INI ADALAH COROUTINE (jadi begitu ada `co_yield`).
// Satu file, satu thread, tapi hasilnya mengalir SATU PER SATU.

// (1) FIBONACCI - lazy, kita berhenti kapan saja.
Generator<long long> fibonacci(int batas) {
    long long a = 0, b = 1;
    for (int i = 0; i < batas; ++i) {
        co_yield a;                   // hasilkan a, lalu suspend
        long long berikut = a + b;
        a = b;
        b = berikut;
    }
}

// (2) BILANGAN PRIMA - lazy, hanya dihitung saat diminta.
Generator<int> bilanganPrima(int batas) {
    for (int n = 2; n <= batas; ++n) {
        bool prima = true;
        for (int d = 2; d * d <= n; ++d) {
            if (n % d == 0) { prima = false; break; }
        }
        if (prima) co_yield n;
    }
}

// (3) TRIPEL PITAGORAS - hasilkan satu per satu.
struct Tripel { int a, b, c; };

Generator<Tripel> tripelPythagoras(int batas) {
    for (int a = 1; a <= batas; ++a) {
        for (int b = a; b <= batas; ++b) {
            int c2 = a * a + b * b;
            int c = static_cast<int>(sqrt(static_cast<double>(c2)));
            if (c * c == c2) co_yield Tripel{a, b, c};
        }
    }
}

// Generator yang berhenti duluan memakai break (bukan co_return).
Generator<int> berhentiDulu(int batas) {
    for (int i = 1; i <= 10; ++i) {
        if (i > batas) break;      // keluar dari LOOP saja, generator tetap hidup
        co_yield i;
    }
}

// Generator yang MENYIMPAN salinan (by value) -> aman dari dangling.
Generator<string> judulSalinan(string teks) {
    co_yield teks;        // teks disalin ke dalam frame coroutine
}

// Generator yang MENYIMPAN reference (by reference) -> bahaya dangling.
Generator<string> judulReference(const string& teks) {
    co_yield teks;        // frame menyimpan REFERENCE ke argumen pemanggil
}

// =============================================================================
// BAGIAN 6 - EVENT LOOP SEDERHANA: MENIRU co_await TANPA THREAD
// =============================================================================
//
// Coroutine async sungguhan (socket, timer, I/O) butuh runtime seperti
// Boost.Asio. Tapi INTI polanya bisa kita tiru sendiri:
//
//   - Ada ANTRIAN (queue) berisi handle coroutine yang "menunggu jadwal".
//   - Awaiter custom mengembalikan handle kita ke antrian itu.
//   - Event loop mengambil handle dari antrian lalu me-resume-nya.
//
// Tidak ada thread sama sekali, tidak ada sleep blocking - murni cooperate.
//
// DIAGRAM 4: ALUR EVENT LOOP
//   +-------------+   co_await Tunda{}    +--------------+
//   |  COROUTINE  | --------------------> |  await_suspend|
//   |             | <-------------------- |  (daftarkan   |
//   +-------------+   (resume dari loop)  |   di antrian) |
//                                            +--------------+
//   +---------------+  ambil dari antrian  +--------------+
//   |  EVENT LOOP  | ---------------------> |  COROUTINE   |
//   | (sampai      | <--------------------- | (lanjut dari  |
//   |  antrian     |  co_await lagi ->     |  co_await)    |
//   |  kosong)     |  didaftarkan lagi     +--------------+
//   +---------------+

class Loop;
Loop* loop_aktif = nullptr;   // loop yang sedang berjalan

class Loop {
public:
    // Antrean handle yang menunggu giliran jalan lagi.
    deque<coroutine_handle<>> antrean;

    void jadwalkan(coroutine_handle<> h) { antrean.push_back(h); }

    // Jalankan sampai antrian kosong (dengan batas agar program tidak hang).
    void jalankan(int maks_langkah = 500) {
        int langkah = 0;
        while (!antrean.empty() && langkah < maks_langkah) {
            coroutine_handle<> h = antrean.front();
            antrean.pop_front();
            if (h && !h.done()) h.resume();
            ++langkah;
        }
    }
};

// Awaiter: "menunda" coroutine sampai gilirannya dipanggil.
struct Tunda {
    bool await_ready() const noexcept { return false; }
    void await_suspend(coroutine_handle<> h) const noexcept {
        if (loop_aktif) loop_aktif->jadwalkan(h);
    }
    void await_resume() const noexcept {}
};

// Coroutine yang bekerja "asynchronously" - mengalah di setiap tick.
Tugas pekerja(int id, int jumlah_tick) {
    for (int i = 1; i <= jumlah_tick; ++i) {
        cout << "      [pekerja " << id << "] tick " << i << " (menunda)\n";
        co_await Tunda{};                 // suspend, masuk antrian
    }
    cout << "      [pekerja " << id << "] selesai\n";
    co_return id * 100;                  // co_return DENGAN NILAI
}

// Coroutine untuk demo: co_await dengan suspend_never.
Tugas tanpaTunda(int nilai) {
    cout << "      [langsung] sebelum co_await\n";
    co_await suspend_never{};      // TIDAK suspend -> langsung lanjut
    cout << "      [langsung] sesudah co_await\n";
    co_return nilai;
}

// =============================================================================
// BAGIAN 7 - JEBAKAN (PITFALLS)
// =============================================================================
//
// 1) DANGLING REFERENCE
//    Coroutine frame hidup lebih lama daripada pemanggil. Kalau coroutine
//    menyimpan REFERENCE ke variabel milik pemanggil, dan pemanggil sudah
//    keluar dari scope, reference itu MENGGANTUNG (dangling) -> undefined
//    behavior. SOLUSI: simpan BY VALUE di dalam frame. Kalau memang butuh
//    reference, pastikan referensinya benar-benar hidup selama coroutine aktif.
//
// 2) co_await DENGAN std::suspend_never
//    co_await std::suspend_never{} TIDAK suspend sama sekali: body coroutine
//    berjalan LURUS sampai selesai dalam satu panggilan. Kalau kamu kira
//    "await = nunggu sesuatu", kamu sebenarnya tidak menunda apa pun.
//
// 3) co_return DI DALAM LOOP
//    co_return di dalam loop berarti KELUAR dari seluruh coroutine - bukan
//    keluar dari loop saja. Kalau di dalam generator, semua nilai yang
//    seharusnya menyusul setelahnya HILANG. Gunakan `break` untuk keluar dari
//    loop, `co_return` untuk mengakhiri coroutine.
//
// 4) HANDLE YANG BOCOR / DI-DESTROY DUA KALI
//    - Lupa destroy()  -> memory leak.
//    - destroy() 2x    -> double free -> crash.
//    - destroy() handle yang belum selesai -> UB.
//    Selalu pakai pola: `if (h) { h.destroy(); h = nullptr; }`
//
// 5) MENYIMPAN coroutine_handle<> DI DALAM COROUTINE SENDIRI
//    Kalau coroutine menyimpan handle-nya sendiri lalu handle itu destroy
//    dirinya -> use-after-free.
//
// 6) COROUTINE DI DALAM FUNGSI YANG LANGSUNG KEMBALI
//    `f();` tanpa menyimpan objeknya -> frame di-destroy saat objek temporer
//    hancur, padahal coroutine masih suspended. Selalu simpan handle-nya di
//    tempat yang hidup cukup lama.
//
// 7) PITFALL KHUSUS GCC 13: COROUTINE LAMBDA INLINE + CAPTURE BY VALUE
//    [judul]() -> Generator<std::string> { co_yield judul; }(); benar secara
//    teori, TAPI di GCC 13 closure object di-copy SHALLOW ke coroutine frame:
//    pointer ke buffer heap std::string ikut tergeser, buffer-nya sendiri
//    TIDAK di-copy. Begitu closure temporary dihancurkan, buffer itu freed dan
//    string yang keluar bisa berupa SAMPAH KARAKTER acak.
//      Gejala: (capture by value) -> "@%[`>P[`>ang-lewat-15-huruf"  <- RUSAK
//    Kenapa string pendek aman? std::string punya Small String Optimization:
//    maksimal 15 karakter disimpan langsung di objeknya (tanpa alokasi heap),
//    jadi tidak ada buffer heap yang bisa menggantung.
//    SOLUSI: pakai FUNGSI BERNAMA dengan parameter by-value (parameter fungsi
//    di-copy dengan benar ke frame), atau buat salinan eksplisit di body:
//      auto lam = [s = std::string(judul)]() -> Generator<std::string> {
//          co_yield s;
//      };
//    Di materi ini kita memakai fungsi bernama - itu selalu aman.

int main() {
    // -------------------------------------------------------------------------
    // 1. COROUTINE DASAR - MELIHAT TITIK SUSPEND
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Melihat titik suspend sebuah coroutine ===\n";
    {
        DemoSederhana d = demoPjax(3);
        cout << "  [main] demoPjax() dipanggil, tapi body BELUM jalan\n";
        // 3x co_await butuh 4 resume: yang terakhir menyelesaikan co_return.
        for (int i = 1; i <= 4; ++i) {
            cout << "  [main] -- resume ke-" << i << " --\n";
            d.resume();
        }
    }

    // -------------------------------------------------------------------------
    // 2. GENERATOR FIBONACCI (LAZY)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Generator Fibonacci lazy ===\n";
    {
        Generator<long long> fib = fibonacci(15);
        cout << "  10 pertama: ";
        int diambil = 0;
        for (long long v : fib) {
            cout << v << " ";
            if (++diambil == 10) break;   // berhenti: sisa nilai TIDAK dihitung
        }
        cout << "\n  (hanya 10 yang ditampilkan; sisanya lazy)\n";
    }

    // -------------------------------------------------------------------------
    // 3. GENERATOR BILANGAN PRIMA
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Generator bilangan prima ===\n";
    {
        Generator<int> prima = bilanganPrima(50);
        cout << "  Prima <= 50: ";
        for (int p : prima) cout << p << " ";
        cout << "\n";
    }

    // -------------------------------------------------------------------------
    // 4. GENERATOR TRIPEL PITAGORAS
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Generator tripel Pythagoras ===\n";
    {
        Generator<Tripel> tripel = tripelPythagoras(30);
        cout << "  a^2 + b^2 = c^2 : ";
        int n = 0;
        for (const Tripel& t : tripel) {
            cout << "(" << t.a << "," << t.b << "," << t.c << ") ";
            if (++n >= 8) break;
        }
        cout << "\n";
    }

    // -------------------------------------------------------------------------
    // 5. EVENT LOOP SEDERHANA (co_await tanpa thread)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Event loop sederhana (tanpa thread) ===\n";
    {
        Loop loop;
        loop_aktif = &loop;

        Tugas a = pekerja(1, 3);
        Tugas b = pekerja(2, 3);

        cout << "  Memulai dua coroutine...\n";
        a.mulai();   // resume pertama: jalan sampai co_await pertama
        b.mulai();

        cout << "  [main] antrean awal = " << loop.antrean.size()
                  << " handle menunggu\n";
        loop.jalankan();

        cout << "  [main] antrean akhir = " << loop.antrean.size()
                  << " handle tersisa\n";
        cout << "  [main] hasil a = "
                  << (a.hasil() ? to_string(*a.hasil()) : "-")
                  << ", hasil b = "
                  << (b.hasil() ? to_string(*b.hasil()) : "-") << "\n";

        loop_aktif = nullptr;
    }

    // -------------------------------------------------------------------------
    // 6. PITFALL: co_await std::suspend_never TIDAK MENUNDA
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: co_await std::suspend_never ===\n";
    {
        cout << "  [main] memanggil tugas tanpa tunda...\n";
        Tugas t = tanpaTunda(42);
        cout << "  [main] fungsi sudah kembali (body BELUM jalan)\n";
        t.mulai();   // resume: body jalan penuh tanpa suspend
        cout << "  [main] hasil = "
                  << (t.hasil() ? to_string(*t.hasil()) : "-") << "\n";
    }

    // -------------------------------------------------------------------------
    // 7. PITFALL: DANGLING REFERENCE vs BY VALUE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Jebakan dangling reference ===\n";
    {
        // BAHAYA (secara teori): parameter by-reference ke argumen pemanggil
        // bisa menggantung kalau argumen itu dihancurkan lebih dulu. Di sini
        // variabelnya MASIH hidup, jadi aman - tapi perhatikan polanya.
        string judul = "Judul yang masih hidup";
        Generator<string> g = judulReference(judul);
        for (const string& s : g) {
            cout << "  (by reference) -> \"" << s << "\"\n";
        }

        // SOLUSI: parameter by-value -> coroutine frame yang menahannya.
        string judul2 = "Judul yang disalin";
        Generator<string> g2 = judulSalinan(judul2);
        for (const string& s : g2) {
            cout << "  (by value)    -> \"" << s << "\"\n";
        }
    }

    // -------------------------------------------------------------------------
    // 8. PITFALL: co_return DI DALAM LOOP vs break
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: co_return di dalam loop ===\n";
    {
        Generator<int> berhenti = berhentiDulu(5);
        cout << "  pakai break : ";
        for (int v : berhenti) cout << v << " ";
        cout << "\n";
    }

    // -------------------------------------------------------------------------
    // 9. RINGKASAN PERILAKU
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 9: Ringkasan co_await / co_yield / co_return ===\n";
    cout << "  co_await  : suspend lalu lanjutkan dari titik yang sama\n";
    cout << "  co_yield  : hasilkan 1 nilai, suspend, lanjutkan saat diminta\n";
    cout << "  co_return : akhiri coroutine, kirim nilai keluar (return_value)\n";
    cout << "  semua    : TIDAK membuat thread baru, satu thread saja\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ubah initial_suspend() pada DemoSederhana menjadi std::suspend_never,
//      lalu jalankan. Amati: body coroutine langsung lengkap jalan di dalam
//      pemanggilan fungsi (tidak ada yang perlu di-resume).
//   2. Tulis generator sendiri untuk "kelipatan 7" dan "angka palindrome",
//      lalu pakai range-for. Pastikan destructor Generator tetap destroy()
//      handle dengan benar (cek dengan sengaja menghilangkan destroy() lalu
//      amati program jadi boros memori).
//   3. Buat pipeline: satu coroutine menghasilkan bilangan prima, coroutine
//      kedua meng-kuadratkan hasilnya, coroutine ketiga menjumlahkan -
//      semuanya dengan Generator<T> buatanmu sendiri.
//   4. Ubah Loop::jalankan() supaya menerima "callback" yang dijadwalkan pada
//      tick tertentu (timer sederhana), lalu buat coroutine yang
//      co_await "tunggu 3 tick".
//   5. Tulis promise_type sendiri untuk tipe "Sinkron" yang memakai
//      std::suspend_never di initial_suspend, sehingga pemanggil tidak perlu
//      menyimpan handle sama sekali. Bandingkan dengan tipe "Tugas".
//   6. Demonstrasikan jebakan double-destroy secara aman: buat generator
//      yang di-destroy dua kali di dalam scope terpisah, amati program
//      crash, lalu perbaiki (kembalikan handle ke nullptr setelah destroy).
//   7. Tulis coroutine yang memakai co_await std::suspend_never di dalam loop
//      dan hitung berapa kali body berjalan - bandingkan dengan
//      std::suspend_always yang dipakai pada foreach.
// =============================================================================
