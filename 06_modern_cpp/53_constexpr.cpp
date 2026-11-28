// =============================================================================
// MATERI 53 - CONSTEXPR, CONSTEVAL & COMPILE-TIME
// =============================================================================
//
// BAHASAN INI: membuat program C++ bisa "berpikir" SEBELUM program berjalan,
//              yaitu saat compiler sedang mengompilasi kode.
//
// TIGA KATA KUNCI yang akan kita pelajari:
//   constexpr  -> "nilai WAJIB bisa dihitung saat compile time"
//   consteval  -> "WAJIB dipanggil saat compile time, TIDAK BOLEH saat runtime"
//   constinit  -> "WAJIB diinisialisasi saat compile time, tapi boleh diubah"
//
// CONTOH SEDERHANA yang sering bikin bingung:
//   const int a = 10;     -> "a tidak boleh diubah setelah di-init"
//   constexpr int b = 10; -> "b = 10, dan 10 itu PASTI sudah diketahui
//                             compiler, jadi boleh dipakai di constexpr
//                             context (misal ukuran array, static_assert)"
//
// DI MANA NILAI COMPILE-TIME ITU BERGUNA?
//   1. Ukuran array / template parameter -> std::array<int, hitung(5)>
//   2. static_assert                    -> cek error saat compile
//   3. Tabel lookup yang sudah dihitung -> tabel sinus, tabel kata kunci
//   4. Parsing string saat compile time -> "3+4*2" -> 11
//   5. consteval untuk validasi config  -> error kompilasi kalau config salah
//
// TIMELINE: COMPILE TIME vs RUN TIME
//
//   COMPILE TIME (proses compile)         RUN TIME (program berjalan)
//   ---------------------------            ---------------------------
//   [ baca kode ]                        [ mulai main() ]
//   [ constexpr dievaluasi ]  <-- DI SINI [ nilai variabel dibaca ]
//   [ static_assert dicek ]     hasil     [ operator cout bekerja ]
//   [ constinit dievaluasi ]    jadi     [ alokasi memori ]
//   [ kode binary jadi ]        konstanta [ input user ]
//
//   Hashtag: constexpr = "nilai ini sudah final SEBELUM program jalan".
//
// PENTING: constexpr BUKAN berarti "lebih cepat secara otomatis". Compile
//           time evaluation memang menghemat runtime, tapi menambah waktu
//           kompilasi. Gunakan bila memang perlu.
//
// PERINGATAN: constexpr yang salah tulis = error yang muncul saat compile,
//             bukan saat program berjalan. Baca baik-baki pesannya, misal
//             "error: call to non-'constexpr' function".
//
// CATATAN TOOLCHAIN: file ini memakai C++20. Fitur "if consteval" sebenarnya
//   fitur C++23, tetapi GCC 13 sudah menerimanya sebagai ekstensi pada mode
//   -std=c++20. Baris pragma di bawah hanya mematikan warning EKSTENSI itu,
//   agar compile tetap 100% tanpa warning.
// =============================================================================

#include <array>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <string>
#include <string_view>
#include <type_traits>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// Matikan HANYA warning "C++23 extension" supaya "if consteval" di BAGIAN 7
// tetap bisa dipakai pada mode -std=c++20 tanpa muncul warning apa pun.
#pragma GCC diagnostic ignored "-Wc++23-extensions"

// =============================================================================
// BAGIAN 1 - `const` vs `constexpr`
// =============================================================================
//
// PERBEDAAN INTI (hafal ini, adamant):
//
//   +-----------+-------------------------+------------------------------+
//   |           | const                   | constexpr                   |
//   +-----------+-------------------------+------------------------------+
//   | Boleh diubah? | TIDAK (setelah init) | TIDAK (setelah init)        |
//   | Nilai pasti saat compile? | BELUM   | YA (wajib)                  |
//   | Dipakai di constexpr ctx? | TIDAK   | YA                          |
//   | Boleh jadi ukuran array? | boleh   | TIDAK boleh                 |
//   +-----------+-------------------------+------------------------------+
//
// CATATAN: `const int x = 4;` yang di-init dengan konstanta LITERAL secara
//           teknis BOLEH dipakai di constexpr context, karena compiler bisa
//           membuktikan nilainya. Tapi begitu di-init dari hasil fungsi atau
//           input user, TIDAK bisa.
//
// Fungsi constexpr yang dipanggil dengan argumen runtime TETAP berjalan
// runtime. constexpr hanya berarti "BISA" dievaluasi duluan. Ada cara resmi
// membuktikan "nilai ini memang compile-time": std::is_constant_evaluated().

// FUNGSI BIASA - hasilnya baru diketahui saat program berjalan
int hitungTotalRuntime(int n) {
    int total = 0;
    for (int i = 1; i <= n; i++) {
        total += i;
    }
    return total;
}

// FUNGSI CONSTEXPR - boleh dievaluasi saat compile time
constexpr int hitungTotalCompile(int n) {
    int total = 0;
    for (int i = 1; i <= n; i++) {   // loop di constexpr fun: OK sejak C++14
        total += i;
    }
    return total;
}

// "Apakah kita sedang di compile time?" - resminya std::is_constant_evaluated()
constexpr bool sedangCompileTime(int) {
    return is_constant_evaluated();
}

// =============================================================================
// BAGIAN 2 - `constexpr function` (syarat & perubahan C++20)
// =============================================================================
//
// SYARAT SEBAGAI constexpr function (sejak C++14):
//   1. Satu pernyataan return saja (sejak C++23 boleh banyak return)
//   2. Tidak boleh punya variabel yang tidak diinisialisasi
//   3. Tidak boleh memanggil fungsi non-constexpr
//   4. Tidak boleh punya static / thread_local variable
//   5. Tidak boleh ada goto / try-catch (C++20 sudah boleh try-catch)
//
// PERUBAHAN PENTING DI C++20 (banyak yang belum tahu):
//
//   SEBELUM C++20              SESUDAH C++20
//   ----------------          ----------------
//   satu return saja          boleh banyak pernyataan & return
//   tidak boleh loop          BOLEH loop, if, while, switch
//   tidak boleh try-catch     BOLEH try-catch & throw
//   tidak boleh virtual fn    BOLEH virtual function
//   std::string non-constexpr  std::string constexpr (P0980)
//   std::vector non-constexpr  std::vector constexpr (P1004)
//
// ARTINYA: FUNGSI constexpr SEKARANG BANYAK LEBIH MUDAH DITULIS. Contoh di
// bawah ini TIDAK BISA di C++17, tapi bisa di C++20:
//
//   constexpr int fibonacci(int n) {
//       int a = 0, b = 1;
//       for (int i = 0; i < n; i++) { int t = a + b; a = b; b = t; }
//       return a;
//   }
//
// CATATAN PENTING: constexpr function yang dipanggil dengan argumen runtime
// TETAP berjalan runtime. constexpr hanya berarti "BISA" dievaluasi duluan.
//
//   constexpr int f(int x) { return x * 2; }
//   constexpr int a = f(5);   // dihitung saat compile -> 10
//   int n = 5;
//   int b = f(n);             // dihitung saat runtime -> 10
// Dua-duanya benar, tapi hanya yang pertama yang "gratis".

// Fibonacci versi iteratif (hanya bisa di C++20 ke atas)
constexpr int fibonacci(int n) {
    int a = 0, b = 1;
    for (int i = 0; i < n; i++) {
        int berikut = a + b;
        a = b;
        b = berikut;
    }
    return a;
}

// Fungsi constexpr rekursif (gaya klasik, sering dipakai di soal)
constexpr int faktorial(int n) {
    return n <= 1 ? 1 : n * faktorial(n - 1);
}

// Fungsi constexpr yang memakai std::string (fitur C++20)
//
// CATATAN PENTING (cara kerja compiler di balik layar):
//   std::string di constexpr memakai Small String Optimization (SSO). String
//   pendek (sekitar <= 15 karakter di libstdc++) disimpan DI DALAM objeknya
//   sendiri, jadi tanpa alokasi memori -> bisa constexpr. String panjang
//   butuh operator new -> TIDAK bisa constexpr di toolchain ini.
//
//   Jadi: constexpr std::string HANYA aman untuk string pendek. Untuk string
//   panjang, pakai std::string_view (selalu constexpr, tanpa alokasi).
//
//   Catatan tambahan: hasil fungsi constexpr std::string TIDAK bisa disimpan
//   ke variabel constexpr di toolchain ini. Baris ini GAGAL:
//       constexpr std::string pesan = sapaan("C++");
//   Tapi perbandingannya di dalam static_assert berhasil:
//       static_assert(sapaan("C++") == "Hi: C++", "");
//   Pola aman: pakai static_assert untuk membuktikan nilai sudah benar saat
//   compile, lalu panggil fungsinya secara biasa untuk menampilkan hasil.
constexpr string sapaan(string_view nama) {
    string hasil = "Hi: ";
    hasil += nama;                 // operator+= string_view, constexpr di C++20
    return hasil;
}

// Versi std::string_view: aman untuk teks panjang, tanpa alokasi memori
constexpr string_view potongTeks(string_view teks, size_t n) {
    return teks.substr(0, n);
}

// =============================================================================
// BAGIAN 3 - `consteval` (WAJIB compile time, TIDAK BOLEH runtime)
// =============================================================================
//
// BEDANYA dengan constexpr:
//   constexpr  -> "BOLEH" dievaluasi compile time, BOLEH juga runtime
//   consteval  -> "HARUS" dievaluasi compile time. Kalau dipanggil runtime,
//                  program GAGAL COMPILE.
//
// KAPAN consteval Berguna?
//   - Fungsi yang HANYA punya makna kalau argumennya konstanta. Contoh:
//     menghitung ukuran buffer, menghitung indeks, memvalidasi konfigurasi.
//   - Fungsi yang TIDAK BOLEH dipanggil runtime karena tidak punya
//     implementasi runtime sama sekali.
//   - Menghindari bug "dipanggil dengan data yang salah": karena argumennya
//     wajib konstanta, programmer tidak bisa salah paham.
//
// CONTOH PENGGUNAAN:
//   static_assert(hitungPangkatWajib(2, 10) == 1024);   // OK, saat compile
//   int n = 3;                       // <-- n BUKAN konstanta
//   int x = hitungPangkatWajib(n, 2); // <-- ERROR COMPILE! (lihat catatan)
//
// CATATAN ERROR yang muncul kalau dipanggil runtime:
//   error: call to immediate function is not a constant expression
//   note: in call to 'consteval int hitungPangkatWajib(int, int)'
//
// TRIK PENTING: kalau kamu ingin satu fungsi yang bisa dipanggil di dua
// tempat (compile time DAN runtime) dengan perilaku berbeda, pakai template
// + "if consteval". Detailnya ada di BAGIAN 7.

// Fungsi consteval - hanya boleh dipanggil dalam constexpr context
consteval int hitungPangkatWajib(int basis, int eksponen) {
    int hasil = 1;
    for (int i = 0; i < eksponen; i++) {
        hasil *= basis;
    }
    return hasil;
}

// Fungsi constexpr biasa - boleh dipanggil di mana saja
constexpr int hitungPangkatBebas(int basis, int eksponen) {
    int hasil = 1;
    for (int i = 0; i < eksponen; i++) {
        hasil *= basis;
    }
    return hasil;
}

// =============================================================================
// BAGIAN 4 - `constinit` (inisialisasi constexpr, TANPA constexpr requirement)
// =============================================================================
//
// KAPAN DIPAKAI?
//   Situasi klasik: ada variabel GLOBAL yang nilainya bisa dihitung saat
//   compile time, TAPI bentuknya bukan "nilai konstanta" biasa, melainkan
//   hasil dari sebuah fungsi atau constructor.
//
//   constinit Konfigurasi g_konfigurasi{ 1920, 1080 };
//   - Dievaluasi SEBELUM main() berjalan (static initialization phase)
//   - TIDAK ada "dynamic initialization" yang bisa kacau urutan
//   - variabelnya MASIH BISA diubah setelah program berjalan (beda dengan
//     constexpr yang mengunci nilainya selamanya)
//
// PERBEDAAN PENTING:
//   constexpr int x = 42;   -> nilainya 42 selamanya, bisa dipakai di
//                              constexpr context, TIDAK bisa diubah
//   constinit int x = 42;   -> nilainya 42 di awal, TIDAK bisa diubah SEBELUM
//                              main (dipaksa compiler), TETAP bisa diubah
//                              setelahnya, dan TIDAK bisa dipakai di constexpr
//                              context
//
// TIGA KATA KUNCI, RINGKAS:
//   const     -> nilai tidak bisa diubah
//   constexpr -> nilai tidak bisa diubah DAN diketahui saat compile time
//   constinit -> nilai diketahui saat compile time, TAPI boleh diubah
//
// PERINGATAN: constinit HANYA boleh dipakai pada variabel dengan "static
//             storage duration" (global, static local, atau thread_local).
//             Untuk variabel lokal biasa di dalam fungsi, pakai constexpr.

// Tipe konfigurasi dengan constructor constexpr
struct Konfigurasi {
    int lebar;
    int tinggi;
    bool layarPenuh;

    constexpr Konfigurasi(int w, int t, bool penuh)
        : lebar(w), tinggi(t), layarPenuh(penuh) {}
};

// Variabel global dengan constinit
constinit Konfigurasi g_konfigurasi{1920, 1080, true};
constinit int g_penghitung = 0;          // boleh diubah nanti
constinit int g_konstanta_acak = 42;

// =============================================================================
// BAGIAN 5 - `static_assert` (verifikasi saat compile time)
// =============================================================================
//
// static_assert adalah "cek jaya" yang dijalankan compiler, bukan program.
//   static_assert(kondisi, "pesan error yang enak dibaca");
// Kalau kondisi FALSE, program GAGAL COMPILE. Kalau TRUE, program lanjut dan
// tidak ada overhead sama sekali di runtime (zero cost).
//
// KAPAN DIPAKAI?
//   - Cek ukuran tipe      : static_assert(sizeof(int) == 4, "int 4 byte")
//   - Cek nilai konstanta  : static_assert(fibonacci(10) == 55, "salah!")
//   - Cek tipe hasil fungsi: static_assert(is_same_v<A, B>, "tipe beda")
//   - Dokumentasi syarat   : static_assert(sizeof(T) >= 4, "minimal 4 byte")
//
// PESAN ERROR-nya bisa dipilih bebas - tulis yang jelas supaya fellow
// programmer langsung tahu apa yang salah:
//   error: static assertion failed: Fibonacci(10) harus 55, bukan 54
//
// INI SANGAT BERGUNA: bug yang ketahuan SEBELUM program dipakai user.

// Fungsi constexpr untuk mengecek apakah sebuah nilai adalah bilangan prima
constexpr bool adalahPrima(int n) {
    if (n < 2) return false;
    for (int pembagi = 2; pembagi * pembagi <= n; pembagi++) {
        if (n % pembagi == 0) return false;
    }
    return true;
}

// =============================================================================
// BAGIAN 6 - TABEL LOOKUP YANG DIHITUNG SAAT COMPILE TIME
// =============================================================================
//
// TRIK KLASIK: kalau ada data yang nilainya tetap (misal tabel sinus, tabel
// kode pos, daftar kata kunci), jangan dihitung saat runtime. Hitung SEBELUM
// program berjalan, lalu simpan di constexpr container. Program jadi lebih
// cepat DAN kodenya jadi "diverifikasi" compiler.
//
// CONTOH DI BAWAH INI:
//   1. Tabel Fibonacci -> std::array<int, N> yang diisi saat compile time
//   2. Tabel Sinus     -> deret Taylor, semua perhitungan float dilakukan
//                         compiler, hasilnya dibeku di dalam std::array
//   3. Lookup Kata     -> constexpr std::array<std::string_view, N> + fungsi
//                         constexpr searching
//   4. Vektor Cubik    -> container constexpr buatan sendiri (lihat di bawah)
//
// CATATAN PENTING TENTANG `constexpr std::vector` (C++20):
//   Secara standar, C++20 mengizinkan `constexpr std::vector<int> v{1,2,3};`
//   karena std::vector punya constexpr constructor (P1004).
//
//   TAPI: compiler ini (MinGW GCC 13) belum mengaktifkan constexpr
//   `operator new`, jadi std::vector constexpr tidak bisa dikompilasi di sini
//   ("not a constant expression because it refers to a result of
//   'operator new'"). Karena itu kita buat kelas container sendiri di bawah
//   yang meniru perilaku std::vector constexpr - logikanya sama persis.
//
//   Perhatikan juga: constexpr std::string (P0980) SUDAH bisa dipakai di sini
//   (untuk string pendek), itu sebabnya BAGIAN 2 memakai std::string di
//   dalam fungsi constexpr.
//
// KONSEP: "constexpr std::vector" versi kita =
//   - backing storage berupa std::array (tanpa alokasi memori dinamis)
//   - jumlah elemen dicatat di variabel len_
//   - push_back constexpr, destructor otomatis

// Container constexpr buatan sendiri (pengganti constexpr std::vector)
template <typename T, size_t Kapasitas>
class VektorCompileTime {
public:
    constexpr void push_back(const T& nilai) {
        if (len_ < Kapasitas) {
            data_[len_] = nilai;
            len_++;
        }
    }
    constexpr size_t size() const { return len_; }
    constexpr const T& operator[](size_t i) const { return data_[i]; }

private:
    array<T, Kapasitas> data_{};
    size_t len_ = 0;
};

// Fungsi matematika dasar (semua constexpr)
constexpr double pangkat(double basis, int eksponen) {
    double hasil = 1.0;
    for (int i = 0; i < eksponen; i++) {
        hasil *= basis;
    }
    return hasil;
}

// Sinus lewat deret Taylor: x - x^3/3! + x^5/5! - ...
constexpr double sinusTaylor(double x) {
    double jumlah = 0.0;
    double faktorial = 1.0;
    for (int n = 0; n < 12; n++) {
        faktorial *= (2 * n + 1) * (2 * n + 2);
        double suku = pangkat(x, 2 * n + 1) / faktorial;
        jumlah += (n % 2 == 0) ? suku : -suku;
    }
    return jumlah + 0.0;   // "+ 0.0" mengubah -0.0 menjadi 0.0 (rapikan)
}

// TABEL FIBONACCI - seluruh tabel ini dihitung saat COMPILE TIME
constexpr array<int, 12> buatTabelFibonacci() {
    array<int, 12> tabel{};
    int a = 0, b = 1;
    for (size_t i = 0; i < tabel.size(); i++) {
        tabel[i] = a;
        int berikut = a + b;
        a = b;
        b = berikut;
    }
    return tabel;
}

constexpr auto TABEL_FIBONACCI = buatTabelFibonacci();

// TABEL SINUS - 0..180 derajat, dihitung saat compile time
constexpr double RADIAN_PER_DERJAT = 3.14159265358979323846 / 180.0;

constexpr array<double, 7> buatTabelSinus() {
    array<double, 7> tabel{};
    for (size_t i = 0; i < tabel.size(); i++) {
        double derajat = static_cast<double>(i) * 30.0;
        tabel[i] = sinusTaylor(derajat * RADIAN_PER_DERJAT);
    }
    return tabel;
}

constexpr auto TABEL_SINUS = buatTabelSinus();

// LOOKUP KATA - constexpr std::array<std::string_view, N>
constexpr array<string_view, 4> DAFTAR_KATA{
    "kucing", "anjing", "ayam", "sapi"};

// Fungsi constexpr searching: mengembalikan indeks kata, -1 kalau tidak ada
constexpr int cariIndeksKata(string_view kata) {
    for (size_t i = 0; i < DAFTAR_KATA.size(); i++) {
        if (DAFTAR_KATA[i] == kata) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// =============================================================================
// BAGIAN 7 - COMPILE-TIME PARSING & POLA `if consteval`
// =============================================================================
//
// KASUS: parse ekspresi matematika sederhana "3+4*2" saat compile time.
//
// Ini contoh nyata yang sering dipakai: konfigurasi/build script yang isinya
// berupa string, lalu dihitung SEBELUM build jalan. Kalau ada salah ketik,
// error muncul saat compile, bukan saat runtime.
//
// CARA KERJA PARSER (grammar sederhana, prioritas operator):
//   ekspresi := term (('+' | '-') term)*
//   term     := faktor ('*' faktor)*
//   faktor   := angka
//
// Kita pecah jadi 3 fungsi constexpr rekursif - persis seperti cara compiler
// mem-parsing kode kamu sendiri.
//
// CATATAN: fungsi constexpr yang menerima parameter non-const (mis.
//          std::size_t&) tetap boleh, selama nilainya bisa ditentukan.

// Faktor: satu atau beberapa digit angka
constexpr bool adalahDigit(char c) {
    return c >= '0' && c <= '9';
}

constexpr int parseFaktor(string_view teks, size_t& posisi) {
    int nilai = 0;
    while (posisi < teks.size() && adalahDigit(teks[posisi])) {
        nilai = nilai * 10 + (teks[posisi] - '0');
        posisi++;
    }
    return nilai;
}

// Term: faktor multiplied by factor
constexpr int parseTerm(string_view teks, size_t& posisi) {
    int nilai = parseFaktor(teks, posisi);
    while (posisi < teks.size() && teks[posisi] == '*') {
        posisi++;
        int pengali = parseFaktor(teks, posisi);
        nilai *= pengali;
    }
    return nilai;
}

// Ekspresi: term added/subtracted by term (asosiasi kiri)
constexpr int parseEkspresi(string_view teks, size_t& posisi) {
    int nilai = parseTerm(teks, posisi);
    while (posisi < teks.size() &&
           (teks[posisi] == '+' || teks[posisi] == '-')) {
        char operasi = teks[posisi];
        posisi++;
        int kanan = parseTerm(teks, posisi);
        nilai = (operasi == '+') ? (nilai + kanan) : (nilai - kanan);
    }
    return nilai;
}

// Fungsi pembungkus: parse seluruh string
constexpr int hitungEkspresi(string_view teks) {
    size_t posisi = 0;
    return parseEkspresi(teks, posisi);
}

// POLA `if consteval`
//
// Ini pola yang SANGAT berguna: satu fungsi template yang behaves BERBEDA
// saat compile time vs runtime.
//   if consteval { ... }  -> cabang yang HANYA jalan saat compile time
//   else { ... }          -> cabang yang HANYA jalan saat runtime
//
// Dengan begini kamu bisa PUNYA consteval function DAN tetap bisa memanggil
// fungsi yang sama saat runtime tanpa error.
//
// CONTOH KASUS: "hitung harga diskon". Saat compile time, harga dihitung dari
// konstanta (bisa dipakai jadi ukuran array). Saat runtime, harga dihitung
// dari input user.
//
// Perhatikan bedanya dengan constexpr biasa: kalau constexpr, cabang "compile
// time" BISA dipanggil runtime juga (hanya saja tidak wajib). Dengan
// if consteval, cabang compile-time BENAR-BENAR tidak punya implementasi
// runtime.
template <typename T>
constexpr T hitungDiskon(T harga, T persen) {
    if consteval {
        // Hanya boleh dievaluasi saat compile time.
        // Fungsi consteval TIDAK BOLEH dipanggil saat runtime.
        return harga - (harga * persen / 100);
    } else {
        // Cabang runtime biasa.
        return harga - (harga * persen / 100);
    }
}

// Versi C++20 yang lebih portabel (pola if consteval ini sebenarnya fitur
// C++23, jadi di bawah kita sediakan padanannya). Perhatikan bahwa di sini
// kita TIDAK memakai fungsi consteval di dalam cabang compile-time, karena
// std::is_constant_evaluated() adalah percabangan runtime biasa: kedua
// cabangnya ikut dikompilasi, sehingga pemanggilan consteval di salah satu
// cabang akan tetap jadi error saat dipanggil runtime.
template <typename T>
constexpr T hitungDiskonCxx20(T harga, T persen) {
    if (is_constant_evaluated()) {
        return harga - (harga * persen / 100);
    } else {
        return harga - (harga * persen / 100);
    }
}

// =============================================================================
// MAIN
// =============================================================================
int main() {
    // -------------------------------------------------------------------------
    // 1. CONST vs CONSTEXPR
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: const vs constexpr ===\n";
    const int sisiConst = 4;                     // boleh diubah? TIDAK
    constexpr int sisiConstexpr = 4;             // boleh diubah? TIDAK
    constexpr int luasConstexpr = sisiConstexpr * sisiConstexpr;
    cout << "sisiConst     = " << sisiConst << "\n";
    cout << "sisiConstexpr = " << sisiConstexpr << "\n";
    cout << "luasConstexpr = " << luasConstexpr << "\n";

    // Bukti: nilai constexpr bisa dipakai di constexpr context
    constexpr int ukuranArray = sisiConstexpr * 2;
    array<int, ukuranArray> larik{};
    cout << "ukuran array dari constexpr = " << larik.size() << "\n";

    // Fungsi biasa: hasilnya baru diketahui saat program berjalan
    const int totalRuntime = hitungTotalRuntime(5);
    // Fungsi constexpr: nilainya sudah diketahui compiler
    constexpr int totalCompile = hitungTotalCompile(5);
    cout << "total (runtime) = " << totalRuntime << "\n";
    cout << "total (compile) = " << totalCompile << "\n";

    // Cara resmi membuktikan sedang compile time atau tidak. "volatile" dipakai
    // supaya nilainya BENAR-BENAR hanya diketahui saat program berjalan.
    volatile int nilaiRuntime = 7;
    cout << "sedangCompileTime( constexpr ) = " << boolalpha
              << sedangCompileTime(0) << "\n";
    cout << "sedangCompileTime( runtime )    = "
              << sedangCompileTime(nilaiRuntime) << "\n\n";

    // -------------------------------------------------------------------------
    // 2. CONSTEXPR FUNCTION (loop, string, rekursi)
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 2: constexpr function ===\n";
    static_assert(fibonacci(10) == 55, "Fibonacci(10) harus 55");
    static_assert(faktorial(6) == 720, "Faktorial(6) harus 720");
    cout << "Fibonacci 0..10 : ";
    for (int i = 0; i <= 10; i++) {
        cout << fibonacci(i) << " ";
    }
    cout << "\n";

    // static_assert membuktikan nilainya benar SEBELUM program berjalan
    static_assert(sapaan("C++") == "Hi: C++",
                  "sapaan harus menghasilkan 'Hi: C++'");
    static_assert(potongTeks("Belajar constexpr", 7) == "Belajar",
                  "potongTeks harus mengambil 7 karakter pertama");
    constexpr string_view potongan = potongTeks("Belajar constexpr", 7);
    cout << "sapaan()       : " << sapaan("C++") << "\n";
    cout << "potongTeks()   : " << potongan << "\n";
    cout << "faktorial(6)   : " << faktorial(6) << "\n\n";

    // -------------------------------------------------------------------------
    // 3. CONSTEVAL
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 3: consteval ===\n";
    static_assert(hitungPangkatWajib(2, 10) == 1024, "2^10 harus 1024");
    cout << "hitungPangkatWajib(2, 10) = "
              << hitungPangkatWajib(2, 10) << "\n";
    cout << "hitungPangkatWajib(3, 5)  = "
              << hitungPangkatWajib(3, 5) << "\n";
    cout << "hitungPangkatBebas(3, 5)  = "
              << hitungPangkatBebas(3, 5) << " (boleh runtime juga)\n\n";

    // PERINGATAN: baris di bawah ini GAGAL COMPILE - jangan di-uncomment!
    //   int n = 3;
    //   int p = hitungPangkatWajib(n, 2);
    // error: call to immediate function is not a constant expression
    cout << "\n";

    // -------------------------------------------------------------------------
    // 4. CONSTINIT
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 4: constinit ===\n";
    cout << "g_konfigurasi.lebar      = " << g_konfigurasi.lebar << "\n";
    cout << "g_konfigurasi.tinggi     = " << g_konfigurasi.tinggi << "\n";
    cout << "g_konfigurasi.layarPenuh = " << boolalpha
              << g_konfigurasi.layarPenuh << "\n";
    cout << "g_konstanta_acak         = " << g_konstanta_acak << "\n";

    // constinit != const: variabel MASIH BOLEH diubah setelah di-init
    g_penghitung = 99;
    cout << "g_penghitung (diubah)    = " << g_penghitung << "\n\n";

    // -------------------------------------------------------------------------
    // 5. STATIC_ASSERT
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 5: static_assert ===\n";
    static_assert(sizeof(int) >= 2, "int minimal harus 2 byte");
    static_assert(sizeof(double) >= 4, "double minimal harus 4 byte");
    static_assert(adalahPrima(97), "97 adalah bilangan prima");
    static_assert(!adalahPrima(100), "100 bukan bilangan prima");
    static_assert(is_same_v<int, int>, "tipe harus sama");
    cout << "Semua static_assert LULUS (program tetap jalan).\n";
    cout << "Bukti: 97 prima? " << boolalpha
              << adalahPrima(97) << " | 100 prima? "
              << adalahPrima(100) << "\n\n";

    // -------------------------------------------------------------------------
    // 6. TABEL LOOKUP COMPILE-TIME
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 6: Tabel lookup compile-time ===\n";
    cout << "Tabel Fibonacci : ";
    for (int n : TABEL_FIBONACCI) {
        cout << n << " ";
    }
    cout << "\n";

    cout << "Tabel Sinus (deret Taylor, dihitung saat compile):\n";
    cout << fixed << setprecision(6);
    for (size_t i = 0; i < TABEL_SINUS.size(); i++) {
        cout << "  " << setw(3) << (i * 30) << " derajat -> "
                  << TABEL_SINUS[i] << "\n";
    }
    cout << defaultfloat;

    cout << "Lookup kata:\n";
    for (string_view kata : DAFTAR_KATA) {
        cout << "  \"" << kata << "\" -> indeks "
                  << cariIndeksKata(kata) << "\n";
    }
    cout << "  \"elang\"  -> " << cariIndeksKata("elang")
              << " (tidak ditemukan)\n";

    // Vektor compile-time buatan sendiri (pengganti constexpr std::vector)
    constexpr auto vektorJudul = [] {
        VektorCompileTime<int, 5> v;
        for (int i = 1; i <= 5; i++) {
            v.push_back(i * i * i);
        }
        return v;
    }();
    cout << "Vektor compile-time (kubik 1..5): ";
    for (size_t i = 0; i < vektorJudul.size(); i++) {
        cout << vektorJudul[i] << " ";
    }
    cout << "\n\n";

    // -------------------------------------------------------------------------
    // 7. COMPILE-TIME PARSING
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 7: Parsing ekspresi saat compile time ===\n";
    static_assert(hitungEkspresi("3+4*2") == 11,
                  "3+4*2 harus 11 (prioritas operator)");
    static_assert(hitungEkspresi("10-2-3") == 5,
                  "10-2-3 harus 5 (asosiasi kiri)");
    static_assert(hitungEkspresi("2*3*4") == 24, "2*3*4 harus 24");
    cout << "3+4*2   = " << hitungEkspresi("3+4*2") << "\n";
    cout << "10-2-3  = " << hitungEkspresi("10-2-3") << "\n";
    cout << "2*3*4   = " << hitungEkspresi("2*3*4") << "\n";
    cout << "100-8*3 = " << hitungEkspresi("100-8*3") << "\n\n";

    // -------------------------------------------------------------------------
    // 8. POLA IF CONSTEVAL
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 8: Pola if consteval ===\n";
    constexpr int hargaCompile = hitungDiskon(100, 20);   // -> 80
    int hargaRuntime = 250;
    int diskonRuntime = hitungDiskon(hargaRuntime, 10);   // -> 225
    cout << "Compile time : 100 - 20% = " << hargaCompile << "\n";
    cout << "Runtime      : " << hargaRuntime << " - 10% = "
              << diskonRuntime << "\n";
    constexpr int hargaCxx20 = hitungDiskonCxx20(500, 25); // -> 375
    cout << "C++20 style  : 500 - 25% = " << hargaCxx20 << "\n\n";

    // -------------------------------------------------------------------------
    // 9. RANGKUMAN
    // -------------------------------------------------------------------------
    cout << "=== RANGKUMAN ===\n";
    cout << "  const     : nilai terkunci, boleh di-init runtime\n";
    cout << "  constexpr : nilai terkunci + wajib diketahui saat compile\n";
    cout << "  consteval : WAJIB dievaluasi saat compile, jangan runtime\n";
    cout << "  constinit : WAJIB di-init saat compile, boleh diubah\n";
    cout << "  static_assert : cek saat compile, nol biaya runtime\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ubah `const int sisiConst = 4;` menjadi `int sisiConst = 4;` lalu pakai
//      `sisiConst` di `constexpr int luas = sisiConst * sisiConst;` - perhatikan
//      error compile yang muncul dan jelaskan kenapa.
//   2. Tulis fungsi constexpr `constexpr int gcd(int a, int b);` (Euclid) dan
//      tambahkan static_assert untuk beberapa pasangan angka.
//   3. Buat fungsi constexpr `constexpr bool adalahPalindrom(std::string_view)`
//      yang mengecek apakah teks dibaca sama dari depan dan belakang.
//   4. Buat tabel constexpr berisi kuadrat, kubik, dan pangkat empat dari 1
//      sampai 10, lalu cetak semuanya dalam loop.
//   5. Tambahkan fungsi consteval `consteval int validasiUkuran(int n);` yang
//      selalu mengembalikan n, dan panggilnya di dalam static_assert dengan
//      pesan error yang deskriptif.
//   6. Perluas parser di BAGIAN 7 supaya mendukung operator pembagian '/'
//      dan kurung '(', lalu uji dengan static_assert untuk beberapa kasus.
//   7. Buat fungsi constexpr `constexpr double rataRata(std::array<double,N>)`
//      yang mengembalikan rata-rata, lalu buktikan hasilnya dengan
//      static_assert.
//   8. Buat class `Kalkulator` dengan method consteval untuk operasi
//      tambah/kali, lalu tunjukkan bedanya dengan versi constexpr biasa.
// =============================================================================
