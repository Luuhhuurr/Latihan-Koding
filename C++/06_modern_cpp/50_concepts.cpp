// =============================================================================
// MATERI 50 - CONCEPTS & CONSTRAINTS (C++20)  *** MATERI INTI ***
// =============================================================================
//
// MATERI INI: memberi NAMA dan SYARAT yang bisa dibaca manusia untuk
// sekumpulan tipe yang boleh dipakai sebuah template.
//
// SEBELUM C++20 (materi 49: SFINAE), cara bertanya "tipe ini boleh atau
// tidak?" lewat enable_if / void_t / decltype. Hasilnya: kode sulit dibaca,
// pesan error PANJANG, dan constraint tidak bisa dipakai ulang.
//
// CONCEPT (C++20) = "NAMA untuk satu syarat yang diperiksa compiler":
//
//   template <typename T>
//   concept Integrable = std::integral<T>;
//
// Artinya: "Tipe T disebut Integrable kalau T adalah bilangan bulat".
//
// PERBEDAAN BESAR: SFINAE = syarat TERSEMBUNYI di dalam kurung siku.
// CONCEPT = syarat yang PUNYA NAMA, bisa dikombinasikan & dipakai ulang.
// ANALOGI: SFINAE = tanda "dilarang masuk" tanpa papan nama, sedangkan
// CONCEPT = PAPAN NAMA "Wajib punya kartu (member ID)".
//
// PENTING: concept TIDAK menghapus template, hanya MENAMAI syarat yang
// tadinya ditulis manual via SFINAE.
//
// =============================================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <list>
#include <concepts>
#include <iterator>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// BAGIAN 1 - MASALAH YANG DIECAHKAN OLEH CONCEPT
// =============================================================================
//
// CERITA KASUS: kita mau satu fungsi "cetakAngka" yang HANYA boleh dipakai
// untuk tipe bilangan. Versi SFINAE (C++11 s.d. C++17) menulis syaratnya lewat
// std::enable_if_t di dalam kurung siku parameter:
//
//   void cetakAngka(T x, std::enable_if_t<std::is_integral_v<T>>* = nullptr);
//
// Dipanggil dengan string, pesan errornya panjang dan membingungkan: "no
// matching function for call to 'cetakAngka(const char [5])'", lalu "candidate:
// ... enable_if_t<...>", lalu "substitution failed: 'T' = 'char [5]'".
//
// Bandingkan versi CONCEPT (C++20): template <std::integral T> di atas, dan
// pesan errornya LANGSUNG menyebut syaratnya:
//
//   note: the required constraint 'std::integral<const char[5]>' is not satisfied
//
// --- TABEL PERBANDINGAN ERA C++ ---------------------------------------------
//  +------------+-----------------+----------------------+------------------+
//  | Era        | Cara menyebut    | Bisa dipakai ulang?  | Pesan error      |
//  |            | syarat          | sebagai constraint?  |                  |
//  +------------+-----------------+----------------------+------------------+
//  | C++11/14   | enable_if_t /   | Tidak (harus ditulis | Panjang &        |
//  |            | void_t          |  ulang tiap fungsi)  | membingungkan    |
//  +------------+-----------------+----------------------+------------------+
//  | C++17      | if constexpr    | Sebagian (logika     | Cukup baik, tapi |
//  |            | + traits        |  cabang, bukan syarat)| bukan constraint |
//  +------------+-----------------+----------------------+------------------+
//  | C++20      | CONCEPT        | YA (punya nama, bisa | Jelas & singkat  |
//  |            | + requires      |  disusun/diturunkan) |                  |
//  +------------+-----------------+----------------------+------------------+
//
// PERINGATAN: std::enable_if masih BOLEH dipakai di C++20. Concept tidak
// salah; ia menambah pilihan yang lebih rapi.
//
// CATATAN: fungsi "maju" sengaja tidak dinamai "advance" supaya tidak
// bentrok dengan std::advance. Secara konsep keduanya sama.
//
// =============================================================================

// =============================================================================
// BAGIAN 2 - MENDEFINISIKAN CONCEPT
// =============================================================================
//
// SYNTAX DASAR:
//
//   template <typename T>
//   concept NamaConcept = <syarat>;
//
// SYARAT bisa berupa: expression boolean, requires-clause, requires-expression,
// atau kombinasi lain (A<T> || B<T>, A<T> && !B<T>).
//
// --- 2.1 CONCEPT SEDERHANA (expression boolean) ------------------------------
// std::integral<T> sendiri sudah berupa concept bawaan standar (BAGIAN 6).
template <typename T>
concept Integrable = integral<T>;

// --- 2.2 CONCEPT DARI VARIASI DARI CONCEPT LAIN -----------------------------
// "BilanganBulat" = integral TAPI bukan bool (bool integral secara teknis,
// tapi bukan bilangan yang bisa dihitung).
template <typename T>
concept BilanganBulat = Integrable<T> && !same_as<bool, T>;

// --- 2.3 CONCEPT GABUNGAN (Number = bulat ATAU pecahan) ---------------------
template <typename T>
concept Number = integral<T> || floating_point<T>;

// --- 2.4 REQUIRES-CLAUSE vs REQUIRES-EXPRESSION -----------------------------
//
// INI YANG SERING BINGUNG. Bedanya hanya SATU kata kunci.
//
// REQUIRES-CLAUSE     : syarat MENEMPEL pada template, ditulis SEBELUM nama
//                        fungsi/kelas.
//     template <typename T>
//     requires std::integral<T>          <-- requires-CLAUSE
//     void cetakBulat(T x) { ... }
//
// REQUIRES-EXPRESSION : syarat ditulis sebagai blok kode, dipakai di DALAM
//                        definisi concept (lihat BAGIAN 4).
//     concept bisaDijumlahkan = requires(T a, T b) { ... };
//
// RINGKASAN: Clause menempel ke template; Expression mendefinisikan isi
// syarat yang bisa dipakai ulang.
//
// --- 2.5 CONCEPT UNTUK CLASS TEMPLATE ---------------------------------------
// Requires-clause juga bisa menempel pada class template, misalnya
// "template <typename T> requires Number<T> class Akumulator { ... };".
// Meaning: class Akumulator hanya boleh dipakai dengan tipe bilangan.
//
// =============================================================================

// =============================================================================
// BAGIAN 3 - CONCEPT PADA FUNCTION TEMPLATE
// =============================================================================
//
// Ada EMPAT cara memasang concept pada sebuah fungsi template.
//
// --- 3.1 GAYA "UTUH" -> template <Concept T> void f(T x) --------------------
template <integral T>
void cetakBulatUtuh(T x) { cout << "   [cetakBulatUtuh] " << x << "\n"; }

// --- 3.2 GAYA "REQUIRES-CLAUSE" -> requires Concept<T> ----------------------
// Dipakai kalau butuh LEBIH DARI SATU syarat atau syaratnya melibatkan
// beberapa parameter template sekaligus.
template <typename T>
requires integral<T>
void cetakBulatClause(T x) { cout << "   [cetakBulatClause] " << x << "\n"; }

// --- 3.3 GAYA "CONSTRAINED AUTO" -> void f(Concept auto x) ------------------
// Versi ringkas: HANYA butuh satu parameter bertipe constrained, tanpa
// menyebut nama tipe template sama sekali.
void cetakOtomatis(integral auto x) { cout << "   [cetakOtomatis] " << x << "\n"; }

// --- 3.4 GABUNGAN SYARAT (&& dan ||) ----------------------------------------
// requires std::integral<T> && !std::same_as<T, bool>   -> DAN
// requires std::integral<T> || std::floating_point<T>   -> ATAU
template <typename T>
requires integral<T> || floating_point<T>
void cetakAngka(T x) { cout << "   [cetakAngka] " << x << "\n"; }

// Fungsi dengan DUA parameter template, syaratnya menggabungkan keduanya.
template <typename T, typename U>
requires integral<T> && integral<U>
long long kaliBilang(T a, U b) { return static_cast<long long>(a) * static_cast<long long>(b); }

// =============================================================================
// BAGIAN 4 - REQUIRES-EXPRESSION (ISI DARI SYARAT)
// =============================================================================
//
// Bentuk umum: requires(daftar-parameter) { requirement-1; requirement-2; }
//
// Dua jenis requirement:
//
//   1. SYARAT EKSPRESI SEDERHANA
//        a + b;                        -> "ekspresi ini harus valid".
//
//   2. SYARAT DENGAN PEMERIKSAAN TIPE HASIL
//        { a + b } -> std::convertible_to<T>;
//        -> "ekspresi valid DAN hasilnya bisa dikonversi ke T".
//
// PENTING: kalau ekspresinya tidak valid, hasilnya FALSE (concept gagal),
// BUKAN program error. Inilah kekuatan requires-expression.
//
// --- 4.1 CONCEPT DARI OPERASI ARITMETIKA & TIPE HASIL ------------------------
template <typename T>
concept bisaDijumlahkan = requires(T a, T b) { a + b; };

template <typename T>
concept jumlahKeTipeSendiri = requires(T a, T b) {
    { a + b } -> convertible_to<T>;
};

// --- 4.2 MEMERIKSA KEBERADAAN MEMBER ----------------------------------------
template <typename T>
concept Serializable = requires(const T& t) {
    { t.serialize() } -> convertible_to<string>;
};

// --- 4.3 REQUIREMENT YANG MENUMPANG CONCEPT LAIN ----------------------------
// Concept boleh disusun berlapis: satu syarat bisa bergantung concept lain.
template <typename T>
concept containerAngka = requires(T t) {
    t.size();
    { t.begin() } -> input_or_output_iterator;
} && Number<typename T::value_type>;

// Fungsi umum yang HANYA bisa dipakai untuk container angka.
template <containerAngka C>
double rataRata(const C& data) {
    double total = 0.0;
    for (const auto& nilai : data) {
        total += static_cast<double>(nilai);
    }
    return data.empty() ? 0.0 : total / static_cast<double>(data.size());
}

// --- 4.4 REQUIRES-CLAUSE PADA CONSTRUCTOR -----------------------------------
// Constructor juga boleh punya template + constraint sendiri. Gunanya:
// mengizinkan konversi dari tipe lain, tetapi hanya yang "aman".
class KotakAngka {
public:
    KotakAngka() = default;

    // Constructor generik: hanya menerima tipe bilangan bulat.
    template <integral U>
    explicit KotakAngka(U isi) : isi_(static_cast<double>(isi)) {
        cout << "   [KotakAngka] dibangun dari bilangan bulat: " << isi << "\n";
    }

    double isi() const { return isi_; }

private:
    double isi_{0.0};
};

// =============================================================================
// BAGIAN 5 - OVERLOAD DENGAN CONCEPT (SUBSUMPTION)
// =============================================================================
//
// MASALAH: kita mau 3 versi "maju()" dengan PERILAKU BEDAHA: iterator
// random-access -> lompat langsung (it += n, CEPAT); iterator bidirectional
// -> jalan 2 langkah per putaran; iterator input saja -> 1 langkah per putaran.
//
// Tanpa concept kita menulis enable_if bertingkat yang BERANTIKAN. Dengan
// concept kita TULIS SAJA 3 overload, lalu compiler memilih yang PALING
// SPESIFIK.
//
// --- 5.1 TIGA OVERLOAD "MAJU" (dari paling spesifik ke paling umum) ---------
//
//   subsumption: A subsumes B jika A lebih spesifik dari B.
//   std::random_access_iterator subsumes std::bidirectional_iterator
//   std::bidirectional_iterator subsumes std::input_iterator
template <random_access_iterator It>
void maju(It& it, iter_difference_t<It> n) {
    it += n;  // lompat langsung, O(1)
    cout << "     -> versi RANDOM-ACCESS (lompat langsung)\n";
}

template <bidirectional_iterator It>
void maju(It& it, iter_difference_t<It> n) {
    while (n > 0) { ++it; --n; if (n > 0) { ++it; --n; } }
    cout << "     -> versi BIDIRECTIONAL (2 langkah/putaran)\n";
}

template <input_iterator It>
void maju(It& it, iter_difference_t<It> n) {
    while (n > 0) { ++it; --n; }
    cout << "     -> versi INPUT (1 langkah/putaran)\n";
}

// =============================================================================
// BAGIAN 6 - CONCEPT BAWAAN STANDAR
// =============================================================================
//
// Standar C++20 menyediakan banyak concept siap pakai di header <concepts>.
//
//  +----------------------------+-------------------------------------------+
//  | Concept                    | Arti                                    |
//  +----------------------------+-------------------------------------------+
//  | std::integral<T>           | T = bool/char/short/int/long/...        |
//  | std::floating_point<T>     | T = float/double/long double            |
//  | std::signed_integral<T>    | bulat bertanda (+/-)                    |
//  | std::unsigned_integral<T>  | bulat tanpa tanda                       |
//  | std::same_as<T,U>          | T dan U tipe yang SAMA persis           |
//  | std::convertible_to<F,T>   | F bisa dikonversi implisit ke T         |
//  | std::default_initializable<T>| T bisa dibuat tanpa argumen (T obj{})  |
//  +----------------------------+-------------------------------------------+
//
// CATATAN PENTING soal std::same_as: std::same_as<int, const int> -> FALSE,
// sedangkan std::same_as<int, int> -> TRUE. const itu bagian dari tipe! Kalau
// mau mengabaikan cv dan reference, pakai remove_cvref_t di atas.
//
// =============================================================================

// =============================================================================
// BAGIAN 7 - CONCEPT + IF CONSTEXPR + STATIC_ASSERT
// =============================================================================
//
// Tiga alat saling melengkapi: CONCEPT menyatakan SYARAT (dipakai compiler
// untuk memilih versi), IF CONSTEXPR menulis BERBEDA PERILAKU untuk tipe
// berbeda, dan STATIC_ASSERT MEMASTIKAN syarat terpenuhi (dicek saat compile).
//
// --- 7.1 IF CONSTEXPR DENGAN CONCEPT ----------------------------------------
// Kalau kita menulis if biasa, kode untuk kedua cabang HARUS bisa dikompilasi
// untuk semua tipe. Dengan if constexpr, cabang yang tidak dipilih TIDAK
// DIINSTANSIASI -> aman untuk tipe yang beda.
template <typename T>
void tampilkanNilai(T x) {
    if constexpr (integral<T>) {
        cout << "     " << x << " -> bilangan bulat\n";
    } else if constexpr (floating_point<T>) {
        cout << "     " << fixed << setprecision(2) << x
                  << " -> bilangan pecahan\n";
    } else {
        cout << "     (tipe lain, tidak ada nilai numerik)\n";
    }
}

// Versi yang memakai concept kustom "Number" (dari BAGIAN 2).
template <Number T>
void tampilkanAngka(T x) {
    if constexpr (integral<T>) {
        cout << "     " << x << " (bulat, " << sizeof(T) << " byte)\n";
    } else {
        cout << "     " << fixed << setprecision(2) << x
                  << " (pecahan, " << sizeof(T) << " byte)\n";
    }
}

// --- 7.2 TIPE YANG MEMENUHI CONCEPT "Serializable" -------------------------
struct Laporan {
    string isi;
    string serialize() const { return "LAPORAN[" + isi + "]"; }
};

// std::string TIDAK punya serialize(), jadi TIDAK memenuhi concept ini.
template <bisaDijumlahkan T>
T jumlahkan(T a, T b) { return a + b; }

// --- 7.3 STATIC_ASSERT UNTUK MENJAGA SYARAT ---------------------------------
// static_assert memverifikasi syarat saat compile. Kalau syaratnya FALSE,
// program TIDAK BISA DIKOMPILASI. Ini "unit test" untuk tipe.
static_assert(integral<int>);
static_assert(integral<double> == false, "double bukan bilangan bulat");
static_assert(floating_point<double>);
static_assert(same_as<int, int>);
static_assert(same_as<int, const int> == false, "const = bagian dari tipe");
static_assert(convertible_to<int, double>);
static_assert(convertible_to<string, int> == false);
static_assert(default_initializable<vector<int>>);
static_assert(!BilanganBulat<bool>, "bool bukan bilangan yang dihitung");
static_assert(Number<int> && Number<double>);
static_assert(bisaDijumlahkan<int>);
static_assert(Serializable<Laporan>);
static_assert(!Serializable<string>);

// Fungsi yang HANYA bisa dipakai untuk tipe yang bisa diserialisasi.
template <Serializable T>
string jadiTeks(const T& data) { return data.serialize(); }

// if constexpr + concept: satu fungsi untuk dua kemungkinan.
template <typename T>
void cekSerializable(const T& data) {
    if constexpr (Serializable<T>) {
        cout << "     bisa diserialisasi -> " << jadiTeks(data) << "\n";
    } else {
        cout << "     TIDAK bisa diserialisasi.\n";
    }
}

// =============================================================================
// MAIN
// =============================================================================
int main() {
    // Helper kecil untuk mencetak hasil pemeriksaan sebuah concept.
    auto cek = [](const char* nama, bool nilai) {
        cout << "  " << left << setw(30) << nama << ": "
                  << (nilai ? "true" : "false") << "\n";
    };

    // --- 1. CONCEPT SEDERHANA SEBAGAI SYARAT --------------------------------
    cout << "=== LATIHAN 1: Mendefinisikan concept sendiri ===\n";
    cek("Integrable<int>", Integrable<int>);
    cek("Integrable<double>", Integrable<double>);
    cek("BilanganBulat<int>", BilanganBulat<int>);
    cek("BilanganBulat<bool>", BilanganBulat<bool>);
    cek("Number<int>", Number<int>);
    cek("Number<std::string>", Number<string>);

    // --- 2. CONCEPT PADA FUNCTION TEMPLATE (4 gaya) --------------------------
    cout << "\n=== LATIHAN 2: Concept pada function template ===\n";
    cetakBulatUtuh(42);
    cetakBulatClause(7L);
    cetakOtomatis(9);                 // int 9, boleh karena integral
    cetakAngka(2.5);
    cout << "   kaliBilang(6, 7) = " << kaliBilang(6, 7) << "\n";

    // PENTING: baris di bawah ini TIDAK BISA DIKOMPILASI.
    //   cetakOtomatis("halo");   // <-- error: constraint 'std::integral'
    //                                  tidak terpenuhi untuk const char*
    // Coba uncomment baris di atas untuk melihat pesan error versi concept.

    // --- 3. REQUIRES-EXPRESSION: OPERASI DAN TIPE HASIL ----------------------
    cout << "\n=== LATIHAN 3: Requires-expression ===\n";
    cek("bisaDijumlahkan<int>", bisaDijumlahkan<int>);
    cek("bisaDijumlahkan<string>", bisaDijumlahkan<string>);
    cek("jumlahKeTipeSendiri<int>", jumlahKeTipeSendiri<int>);
    cout << "  jumlahkan(20, 22) = " << jumlahkan(20, 22) << "\n";

    // --- 4. REQUIRES-CLAUSE PADA CONSTRUCTOR --------------------------------
    cout << "\n=== LATIHAN 4: Constraint pada constructor ===\n";
    KotakAngka k1;              // constructor default
    KotakAngka k2(25);          // constructor template, argumen bulat
    cout << "  isi k1 = " << k1.isi() << ", isi k2 = " << k2.isi() << "\n";

    // --- 5. OVERLOAD DENGAN CONCEPT (SUBSUMPTION) ---------------------------
    cout << "\n=== LATIHAN 5: Overload dengan concept (subsumption) ===\n";
    vector<int> vektor{10, 20, 30, 40, 50};
    auto itVektor = vektor.begin();
    cout << "  Maju iterator vector<int> (random-access) sebanyak 3:\n";
    maju(itVektor, 3);
    cout << "  sekarang menunjuk ke: " << *itVektor << "\n";

    list<int> linked{1, 2, 3, 4, 5, 6};
    auto itList = linked.begin();
    cout << "  Maju iterator list<int> (bidirectional) sebanyak 2:\n";
    maju(itList, 2);
    cout << "  sekarang menunjuk ke: " << *itList << "\n";

    // --- 6. CONCEPT BAWAAN STANDAR -------------------------------------------
    cout << "\n=== LATIHAN 6: Concept bawaan standar ===\n";
    cek("std::integral<int>", integral<int>);
    cek("std::integral<double>", integral<double>);
    cek("std::floating_point<float>", floating_point<float>);
    cek("std::same_as<int,int>", same_as<int, int>);
    cek("std::same_as<int,const int>", same_as<int, const int>);
    cek("std::convertible_to<int,double>", convertible_to<int, double>);
    cek("std::convertible_to<string,int>", convertible_to<string, int>);
    cek("std::default_initializable<vector>", default_initializable<vector<int>>);

    // --- 7. CONCEPT + IF CONSTEXPR -------------------------------------------
    cout << "\n=== LATIHAN 7: Concept + if constexpr ===\n";
    tampilkanNilai(15);
    tampilkanNilai(3.5);
    cout << "  --- dengan concept Number ---\n";
    tampilkanAngka(100);
    tampilkanAngka(2.75);

    // --- 8. CONCEPT SERIALIZABLE + STATIC_ASSERT ----------------------------
    cout << "\n=== LATIHAN 8: Concept Serializable + static_assert ===\n";
    Laporan laporan{"Uang keluar"};
    cekSerializable(laporan);
    cekSerializable(string("bukan laporan"));

    // static_assert di atas dijamin benar oleh compiler (dicek saat compile):
    //   static_assert(Serializable<Laporan>);
    //   static_assert(!Serializable<std::string>);

    // --- 9. GABUNGAN SEMUA: PIPELINE DATA DENGAN CONCEPT ---------------------
    cout << "\n=== LATIHAN 9: Pipeline data dengan concept ===\n";
    vector<int> data{1, 2, 3, 4, 5};
    cout << "  Rata-rata data (semua int) : " << rataRata(data) << "\n";
    vector<double> dataDesimal{1.5, 2.5, 3.0};
    cout << "  Rata-rata desimal          : " << rataRata(dataDesimal) << "\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Buat concept `Printable` yang mensyaratkan tipe punya operator<< ke
//      std::ostream, lalu buat fungsi `cetak(Printable auto x)`.
//   2. Ubah `cetakOtomatis(std::integral auto x)` jadi `cetakOtomatis(auto x)`
//      lalu panggil dengan string; bandingkan pesan error-nya.
//   3. Buat concept `TipeLimburs` yang mensyaratkan tipe punya member
//      `nilai()` bertipe double, lalu buat class template `Kantong<T>` yang
//      hanya bisa dibuat untuk tipe yang memenuhi concept tersebut.
//   4. Tambahkan overload `maju` untuk random-access iterator yang menerima
//      arah mundur (n negatif) memakai `it += n`, lalu uji dengan vektor.
//   5. Buat concept `Tersusun` dari syarat `a < b` yang menghasilkan bool,
//      lalu buat fungsi `urutkanDanCetak` yang hanya menerima tipe Tersusun.
//   6. Buat class template `Cache<K,V>` dengan requires-clause
//      `requires std::equality_comparable<K>` supaya key bisa dibandingkan.
//   7. Gunakan `if constexpr` untuk membuat fungsi `ringkas` yang untuk string
//      menampilkan 10 karakter pertama, untuk container menampilkan jumlah
//      elemen, dan untuk tipe lain menampilkan nama tipenya.
// =============================================================================
