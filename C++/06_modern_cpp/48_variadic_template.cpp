// =============================================================================
// MATERI 48 - VARIADIC TEMPLATES & PARAMETER PACKS
// =============================================================================
//
// VARIADIC TEMPLATE = template yang menerima JUMLAH ARGUMEN yang tidak tetap
//                      (nol, satu, dua, atau banyak sekali).
//
// Template C++ biasa punya kekuatan: compiler membuat versi fungsi yang
// berbeda untuk setiap kombinasi tipe argumen.
//
//   std::cout << a << b << c;   // operator<< tersedia untuk semua tipe
//   std::max(a, b)             // selalu tepat 2 argumen
//   printf("%d %s\n", a, b)     // format harus dicek manual
//
// Dengan variadic template, SATU fungsi bisa menangani SEMUA kasus:
//
//   template <typename... Args>
//   void cetak(Args&&... args);
//
// Istilah kunci yang harus dihafal:
//
//   PARAMETER PACK  -> "kantong" berisi kumpulan tipe sekaligus
//   PACK EXPANSION  -> "mencairkan" kantong jadi argumen terpisah
//   FOLD EXPRESSION -> meremukkan isi切磋ong jadi satu nilai
//   PERFECT FORWARD -> meneruskan argumen tanpa mengubah nilai category-nya
//
// VERSI: variadic template sejak C++11, fold expression dan std::apply sejak
// C++17, file ini memakai C++20.
// =============================================================================

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include <tuple>
#include <utility>
#include <algorithm>
#include <initializer_list>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// BAGIAN 1 - PENGANTAR: KENAPA BUTUH JUMLAH ARGUMEN YANG TIDAK TETAP
// =============================================================================
//
// MASALAH: fungsi biasa punya jumlah parameter yang terkunci di definisinya.
//
//   void tulis3(int a, int b, int c);   // harus tepat 3
//
// Kalau mau menerima 0..N argumen, biasanya orang:
//   1. buat banyak overload (f1(), f2(int), f3(int,int), ...)
//      -> meledak saat N besar, kodenya berantakan
//   2. pakai array + parameter ukuran -> TIPE datanya jadi satu (common type)
//   3. pakai std::initializer_list     -> TIPE datanya juga jadi satu
//
// SOLUSI C++: variadic template. Compiler sendiri membuat banyak versi
// otomatis dari satu template.
//
// SINTAKS DASAR:
//
//   template <typename... Args>      // Args = sekumpulan tipe
//   void fungsi(Args... args) {     // args = sekumpulan nilai
//       // sizeof...(Args) = JUMLAH ARGUMEN (bukan ukuran dalam byte!)
//   }
//
//   fungsi();             // Args kosong, sizeof...(Args) == 0
//   fungsi(1);            // Args = {int},              sizeof == 1
//   fungsi(1, 2.5, "x");  // Args = {int,double,char*}, sizeof == 3
//
// PENTING: nama pack boleh apa saja, tapi "...Args" (untuk tipe) dan "args"
// (untuk nilai) adalah konvensi paling umum di kode C++.
//
// CATATAN: `sizeof...(Args)` hanya boleh dipakai di DALAM definisi template.
// -----------------------------------------------------------------------------

template <typename... Args>
int hitungJumlahArgumen(Args&&... args) {
    static_cast<void>(sizeof...(args));        // abaikan nilainya
    return static_cast<int>(sizeof...(Args));  // JUMLAH, bukan ukuran byte
}

template <typename... Args>
string tipeSemua(Args&&... args) {
    static_cast<void>(sizeof...(args));
    return "jumlah argumen = " + to_string(sizeof...(Args));
}

// =============================================================================
// BAGIAN 2 - PACK EXPANSION: MENCAIRKAN KANTONG
// =============================================================================
//
// PARAMETER PACK = kumpulan. PACK EXPANSION = mengubahnya jadi daftar argumen
// terpisah yang disisipkan di tempat pack itu berada.
//
// POLA WAJIB: `pack...`  (tiga titik menempel pada nama pack, TANPA spasi!)
//
// Kalau argumen bertipe campuran, std::initializer_list akan memaksa SEMUA
// jadi satu tipe (dikonversi ke common type, misalnya jadi double semua).
//
// BENTUK EKSPANSI YANG SERING DIPAKAI:
//
//   f(args...)           -> meneruskan pack ke fungsi lain
//   {args...}            -> memecah pack jadi elemen-elemen sebuah aggregate
//   std::tuple(args...)  -> membuat tuple dari isi pack
//   {f(args)...}         -> satu elemen per isi pack (setiap elemen = hasil f)
//
// KESALAHAN UMUM:
//
//   1) args[]...  <-- SALAH! Tanda "[]" bukan bagian dari pola ekspansi.
//      Untuk argumen berupa array, cukup tulis f(args...); tidak perlu "[]".
//
//   2) Menulis `...args` (tiga titik di DEPAN) -> tidak valid untuk pack.
//
//   3) Lupa tanda "..." saat memanggil:
//      void f(Args... args);
//      f(1, 2, 3);            -> OK
//      void g() { f(args); }   // SALAH: harus f(args...)
//
//   4) Ekspansi di dalam KURUNG SANGKUT harus dibungkus {} atau () supaya
//      operator "," tidak mengurai ekspansi jadi beberapa statement terpisah.
//
// SEBUAH PACK BISA DI-EKSPANSI LEBIH DARI SEKALI, dan tiap ekspansi mengulang
// seluruh isi pack dari awal.
// -----------------------------------------------------------------------------

template <typename... Args>
vector<int> keVektor(Args... args) {
    // {args...} memecah pack: args1, args2, args3, ...
    return vector<int>{ static_cast<int>(args)... };
}

template <typename... Args>
int jumlahKarakterGabung(Args... args) {
    size_t total = 0;
    for (const auto& a : { args... }) {      // {args...} = daftar elemen
        total += to_string(a).size();
    }
    return static_cast<int>(total);
}

// =============================================================================
// BAGIAN 3 - FOLD EXPRESSIONS (C++17): MENJADIKAN SATU DARI SELURUH PACK
// =============================================================================
//
// SEBELUM C++17, menjumlahkan pack harus ditulis manual dengan rekursi.
// C++17 memberi operator "...", satu cara untuk meremukkan seluruh pack jadi
// satu nilai.
//
// 4 BENTUK FOLD: 2 unary (tanpa nilai awal) dan 2 binary (dengan nilai awal):
//
//   UNARY KIRI    (... op pack)          -> ((E1 op E2) op E3)
//   UNARY KANAN   (pack op ...)          -> (E1 op (E2 op E3))
//   BINARY KIRI   (init op ... op pack)  -> ((init op E1) op E2) op E3
//   BINARY KANAN  (pack op ... op init)  -> E1 op (E2 op (E3 op init))
//
// CONTOH PENTING - HASILNYA BISA BERBEDA:
//
//   args = {1, 2, 3, 4}
//   (... - args)  = ((1-2)-3)-4 = -8
//   (args - ...)  = 1-(2-(3-4))  = 2
//
// Aturan umum: pakai fold KIRI untuk +, *, dan, min, max (asosiatif).
//              pakai fold KANAN untuk -, / (tidak asosiatif).
//
// Fold dengan nilai awal (init) WAJIB dipakai kalau pack boleh kosong,
// karena pack kosong tanpa init = error compile:
//
//   (... + args)      -> error kalau args kosong (tidak ada elemen awal)
//   (0 + ... + args)  -> aman, hasilnya 0 kalau pack kosong
//
// FOLD DENGAN KOMMA `,` -> dipakai untuk efek samping (printing):
//   (... , std::cout << args << " ")  -> mencetak semua isi pack berurutan
//
// Fold juga bisa memakai operator apa pun yang valid: && || < > == != + - * /
// % ^ & | << >> dan semua operator assignment.
// -----------------------------------------------------------------------------

template <typename... Args>
auto jumlah(Args... args) -> decltype((0 + ... + args)) {
    return (0 + ... + args);
}

template <typename... Args>
auto jumlahTanpaInit(Args... args) -> decltype((... + args)) {
    return (... + args);
}

template <typename... Args>
auto selisih(Args... args) -> decltype((args - ... - 0)) {
    return (args - ... - 0);
}

template <typename... Args>
double rataRata(Args... args) {
    if (sizeof...(Args) == 0) return 0.0;
    return static_cast<double>(jumlah(args...)) / static_cast<double>(sizeof...(Args));
}

// Fold komma: mencetak semua isi pack ke ostream, dipisah " | ".
template <typename... Args>
void cetakSemua(const string& label, Args&&... args) {
    ostringstream os;
    // (((os << args) << " | "), ...) : unary KANAN fold dengan operator koma
    (((os << args) << " | "), ...);
    cout << "  " << left << setw(10) << label << ": " << os.str() << "\n";
}

// Fold komma ke ostream langsung (efek samping, tanpa buffer).
template <typename... Args>
void cetakLangsung(Args&&... args) {
    cout << "  ";
    (... , (cout << args << " "));
    cout << "\n";
}

// Fold untuk mencari nilai terbesar (butuh seed, jadi pakai operator koma).
template <typename T, typename... Args>
T nilaiTerbesar(T pertama, Args... sisa) {
    T terbaik = pertama;
    ((terbaik = max(terbaik, sisa)), ...);
    return terbaik;
}

// =============================================================================
// BAGIAN 4 - PERFECT FORWARDING: MENERUSKAN ARGUMEN TANPA MENGUBAH VALUE CATEGORY
// =============================================================================
//
// MASALAH KLASIK: kita mau menulis fungsi yang meneruskan argumen ke fungsi
// lain apa adanya. Dua sisi masalah:
//
//   (a) kalau kita terima sebagai NILAI (by value), data di-COPY.
//   (b) kalau kita terima sebagai KONSTAN REFERENSI, kita kehilangan hak
//       memindahkan objek (move) ke lapisan berikutnya.
//
// SOLUSI: FORWARDING REFERENCE (dulu disebut universal reference).
//
//   template <typename T>
//   void terima(T&& x)      // x = "nama templat untuk reference"
//
// ATURAN REFERENSI (PENTING, sering ditanya):
//
//   - T tipe MUTLAK (mis. int, std::string, Widget)
//       -> T&& menjadi RVALUE reference  (std::string&&)
//   - T hasil DEDUKSI dari LVALUE
//       -> T jadi "Widget&", T&& = "Widget& &" -> collapsed -> Widget& (LVALUE)
//   - T hasil DEDUKSI dari RVALUE
//       -> T jadi "Widget", T&& = Widget&& (RVALUE)
//
// Karena value category-nya bisa berubah, kita BUTUH std::forward untuk
// memulihkannya saat meneruskan:
//
//   void terimaDanTeruskan(T&& x) {
//       pakai(std::forward<T>(x));   // jadi lvalue ATAU rvalue, sesuai aslinya
//   }
//
// KENAPA std::move TIDAK BISA MENGGANTIKAN std::forward?
//
//   std::move(x) SELALU menghasilkan RVALUE. Itu benar untuk kasus "saya memang
//   mau memindahkan ini", tapi SALAH untuk forwarding umum: kalau pemanggil
//   mengirim lvalue, std::move memaksa objek di-MOVE dari pemanggil
//   (destroying) padahal pemanggil mungkin masih butuh objeknya.
//
//   std::move   = "menjadikan rvalue"    (destroying move)
//   std::forward = "mempertahankan aslinya" (propagating move)
//
// PENTING: std::forward HANYA dipakai pada parameter forwarding reference, dan
// hanya SATU KALI per parameter. Memakainya dua kali = objek dipindah dua
// kali = bug.
// -----------------------------------------------------------------------------

// Sumber data yang "berteriak" saat di-copy atau di-move.
class Sumber {
public:
    string isi;

    Sumber() : isi("data-asli") {}
    Sumber(const Sumber& lain) : isi(lain.isi + " [COPY]") {}
    Sumber(Sumber&& lain) : isi(move(lain.isi) + " [MOVE]") {}

    void tampil() const { cout << "    isi = " << isi << "\n"; }
};

// Menerima objek by value -> SELALU ada copy/move di dalam fungsi ini.
void terimaNilai(Sumber s) {
    cout << "    terimaNilai dipanggil, ";
    s.tampil();
}

// Menerima forwarding reference -> meneruskan apa adanya ke bawah.
template <typename T>
void terimaTerusan(T&& s) {
    cout << "    terimaTerusan (std::forward) -> ";
    terimaNilai(forward<T>(s));
}

// =============================================================================
// BAGIAN 5 - VARIADIC + TUPLE
// =============================================================================
//
// TUPLE = paket berisi beberapa nilai dengan tipe berbeda, bisa diakses lewat
// std::get<index>(tuple) atau STRUCTURED BINDINGS (C++17):
//
//   auto [a, b, c] = tuple;   // a, b, c langsung punya tipe & nilainya
//
// APLIKASI VARIADIC: pack dan tuple sering dipakai bersama.
//
//   std::make_tuple(args...)  -> membuat tuple dari isi pack
//   std::tuple_cat(t1, t2...) -> menggabungkan tuple (fungsi variadic!)
//   std::apply(f, tuple)      -> memanggil f dengan semua elemen tuple
//   std::tie(a, b) = tuple    -> "menyalin" isi tuple ke beberapa variabel
//
// std::apply dipakai kalau kita punya sekumpulan nilai (dari tuple atau pack)
// dan ingin meneruskannya ke fungsi yang butuh argumen terpisah.
//
// std::tie membuat tuple dari REFERENSI ke variabel yang sudah ada, sehingga
// bisa dipakai untuk menyalin isi tuple ke beberapa variabel sekaligus.
// -----------------------------------------------------------------------------

template <typename F, typename Tuple>
auto panggilSemua(F&& fungsi, Tuple&& tup) {
    return apply(forward<F>(fungsi), forward<Tuple>(tup));
}

// =============================================================================
// BAGIAN 6 - VARIADIC REKURSIF: FORMATTER SEDERHANA BERBASIS PLACEHOLDER
// =============================================================================
//
// Kita membuat fungsi "fmt" mini: pola string berisi "{}" diganti satu per
// satu oleh nilai argumen, lalu hasilnya dikembalikan sebagai string.
//
//   fmt("Halo {}, nama saya {} tahun.", std::string("Budi"), 20)
//     -> "Halo Budi, nama saya 20 tahun."
//
// IMPLEMENTASI DENGAN REKURSI VARIADIC:
//
//   fmt(pola, args...)
//     -> buat stream, isikan pola
//     -> panggil isiPlaceholder(stream, args...)
//        -> ambil satu nilai, ganti "{}" pertama yang ditemukan
//        -> panggil isiPlaceholder(stream, sisa...)
//              -> ... sampai pack habis
//              -> fungsi tanpa argumen = kondisi berhenti (base case)
//
// INI POLA "REKURSI VARIADIC" KLASIK: satu nama fungsi dengan dua bentuk
// (satu nilai + sisanya, dan nol nilai). Pola yang sama dipakai std::tuple
// di pustaka standar.
//
// CATATAN: ini BUKAN pengganti std::format (C++20), hanya versi sederhana
// untuk memahami mekanisme variadic.
// -----------------------------------------------------------------------------

template <typename T>
string formatNilai(const T& nilai) {
    ostringstream tmp;
    tmp << boolalpha << nilai;
    return tmp.str();
}

// Base case: tidak ada argumen lagi -> selesai.
inline void isiPlaceholder(ostringstream&) {}

// Recursive case: ganti satu "{}" pertama, lalu lanjut ke sisa argumen.
template <typename T, typename... Args>
void isiPlaceholder(ostringstream& os, const T& nilai, const Args&... sisa) {
    string teks = os.str();
    const size_t pos = teks.find("{}");
    if (pos != string::npos) {
        teks.replace(pos, 2, formatNilai(nilai));
        os.str(teks);
        os.clear();   // reset state stream (bukan isi) supaya bisa dipakai lagi
    }
    isiPlaceholder(os, sisa...);
}

template <typename... Args>
string fmt(const string& pola, Args&&... args) {
    ostringstream os;
    os << pola;
    isiPlaceholder(os, forward<Args>(args)...);
    return os.str();
}

// Mengubah SELURUH pack menjadi daftar teks (dipakai di BAGIAN 7).
template <typename... Args>
vector<string> keTeksSemua(Args... args) {
    vector<string> hasil;
    ((hasil.push_back(formatNilai(args))), ...);
    return hasil;
}

// =============================================================================
// BAGIAN 7 - TABEL PERBANDINGAN: PILIH APA?
// =============================================================================
//
// +---------------------------+--------------+--------------+---------------+
// | KEBUTUHAN                | initializer_ | array +      | variadic      |
// |                           | list         | parameter n  | template      |
// +---------------------------+--------------+--------------+---------------+
// | Jumlah argumen boleh beda | TETAP        | TETAP        | BEBAS         |
// | tiap panggilan?          |              |              |               |
// +---------------------------+--------------+--------------+---------------+
// | Tipe argumen boleh beda? | TIDAK        | TIDAK        | YA            |
// |                           | (satu tipe)  | (satu tipe)  | (tiap beda)   |
// +---------------------------+--------------+--------------+---------------+
// | Perlu alokasi heap?      | YA           | TIDAK        | TIDAK         |
// +---------------------------+--------------+--------------+---------------+
// | Zero overhead?            | TIDAK        | YA           | YA            |
// +---------------------------+--------------+--------------+---------------+
// | Perlu cek jumlah manual?  | TIDAK        | YA (manual)  | YA (sizeof...)|
// +---------------------------+--------------+--------------+---------------+
//
// CATATAN PILIHAN:
//
//   - initializer_list : paling mudah, tapi SEMUA elemen harus satu tipe.
//     Cocok untuk: kumpulan angka yang homogen.
//
//   - array + ukuran   : paling cepat (tanpa alokasi), tapi jumlah elemen
//     harus disimpan terpisah. Cocok untuk: data mentah / buffer.
//
//   - variadic template : paling fleksibel & paling cepat (tanpa alokasi),
//     tapi hanya bisa dipakai di compile-time. Cocok untuk: API generic,
//     formatter, logging, math library.
//
// CONTOH PENGGUNAAN MASING-MASING:
//
//   std::initializer_list<int> a = {1, 2, 3};      // homogen
//   int b[] = {1, 2, 3}; int n = 3;                // homogen + n manual
//   cetakSemua("data", 1, 2, 3);                   // heterogen, bebas jumlah
//
// CATATAN PENTING: variadic template DIJALANKAN OLEW COMPILER, bukan runtime.
// Semua tipe harus diketahui saat compile-time. Kalau butuh "jumlah argumen
// tidak tetap" BERSAMA "nilai runtime", kombinasikan keduanya.
// =============================================================================

// =============================================================================
// MAIN
// =============================================================================
int main() {
    // --- 1. DASAR: JUMLAH ARGUMEN YANG TIDAK TETAP ---
    cout << "=== LATIHAN 1: Variadic template dasar ===\n";
    cout << "  hitungJumlahArgumen()      = " << hitungJumlahArgumen() << "\n";
    cout << "  hitungJumlahArgumen(1)     = " << hitungJumlahArgumen(1) << "\n";
    cout << "  hitungJumlahArgumen(1,2,3) = " << hitungJumlahArgumen(1, 2, 3) << "\n";
    cout << "  " << tipeSemua(1, 2.5, "halo", 'x') << "\n";

    // --- 2. PACK EXPANSION ---
    cout << "\n=== LATIHAN 2: Pack expansion ===\n";
    vector<int> v = keVektor(1, 2, 3, 4, 5);
    cout << "  keVektor(1,2,3,4,5) ->";
    for (int x : v) cout << " " << x;
    cout << "\n";
    cout << "  jumlahKarakterGabung(10, 200, 3000) = "
              << jumlahKarakterGabung(10, 200, 3000) << "\n";
    cout << "  pack dikembalikan apa adanya:\n";
    cetakSemua("campuran", 1, 2.5, "teks", 7);

    // --- 3. FOLD EXPRESSIONS ---
    cout << "\n=== LATIHAN 3: Fold expressions ===\n";
    cout << "  jumlah(1,2,3,4)           = " << jumlah(1, 2, 3, 4) << "\n";
    cout << "  jumlahTanpaInit(1,2,3,4)   = " << jumlahTanpaInit(1, 2, 3, 4) << "\n";
    cout << "  jumlah()  (pack kosong)    = " << jumlah() << "\n";
    cout << "  selisih(1,2,3,4)           = " << selisih(1, 2, 3, 4) << "\n";
    cout << "  rataRata(80,90,100)        = " << rataRata(80, 90, 100) << "\n";
    cout << "  nilaiTerbesar(3,17,8,42)   = " << nilaiTerbesar(3, 17, 8, 42) << "\n";
    cout << "  cetak langsung semua argumen:\n";
    cetakLangsung("alpha", 200, 3.5);

    // --- 4. PERFECT FORWARDING ---
    cout << "\n=== LATIHAN 4: Perfect forwarding ===\n";
    cout << "  kasus LVALUE (objek ada, harus di-copy):\n";
    Sumber asli;
    terimaTerusan(asli);
    cout << "  kasus RVALUE (objek sementara, boleh di-move):\n";
    terimaTerusan(Sumber{});
    cout << "  perbandingan move vs forward:\n";
    Sumber p1;
    cout << "    std::move    -> ";
    terimaNilai(move(p1));
    Sumber p2;
    cout << "    std::forward -> ";
    terimaTerusan(p2);

    // --- 5. VARIADIC + TUPLE ---
    cout << "\n=== LATIHAN 5: Variadic + tuple ===\n";
    auto tup = make_tuple(1, 2.5, string("Budi"), 'Z');
    cout << "  tuple dari make_tuple, isi: ";
    apply([](auto&&... v) {
        int n = 0;
        ((cout << v << (++n < 4 ? " | " : "\n")), ...);
    }, tup);
    auto [angka, desimal, teks, huruf] = tup;
    cout << "  structured bindings -> " << angka << " / " << desimal << " / "
              << teks << " / " << huruf << "\n";
    int x = 0;
    double y = 0.0;
    tie(x, y) = make_tuple(42, 3.5);
    cout << "  std::tie assignment -> x=" << x << " y=" << y << "\n";
    auto gabung = tuple_cat(tup, make_tuple(true));
    cout << "  tuple_cat -> jumlah elemen = " << tuple_size_v<decltype(gabung)>
              << ", elemen terakhir = " << boolalpha << get<4>(gabung) << "\n";
    auto hasil = panggilSemua(
        [](int a, double b, const string& c, char d) {
            return a + b + static_cast<double>(c.size()) + static_cast<double>(d);
        }, tup);
    cout << "  std::apply -> hasil = " << hasil << "\n";

    // --- 6. FORMATTER VARIADIC REKURSIF ---
    cout << "\n=== LATIHAN 6: Formatter variadic rekursif ===\n";
    cout << "  " << fmt("Halo {}, nama saya {} tahun.", string("Budi"), 20) << "\n";
    cout << "  " << fmt("Total {} + {} + {} = {}", 10, 20, 30, 60) << "\n";
    cout << "  " << fmt("Flag aktif: {}", true) << "\n";
    cout << "  " << fmt("Polos tanpa placeholder") << "\n";
    cout << "  " << fmt("Placeholder lebih: {} dari {}", 1) << "\n";

    // --- 7. VARIADIC UNTUK AGREGASI DATA BERBEDA TIPE ---
    cout << "\n=== LATIHAN 7: Agregasi data berbeda tipe ===\n";
    vector<string> daftar = keTeksSemua(10, 2.5, string("Budi"), 'Z', true);
    cout << "  " << daftar.size() << " elemen, masing-masing tipe berbeda:\n";
    for (size_t i = 0; i < daftar.size(); i++) {
        cout << "    [" << i << "] " << daftar[i] << "\n";
    }

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Panggil jumlahTanpaInit() tanpa argumen dan amati error compilasi.
//      Jelaskan kenapa fold tanpa "init" tidak boleh dipakai untuk pack yang
//      mungkin kosong, dan bagaimana cara memperbaikinya.
//   2. Buat fungsi cariMinimum yang memakai fold expression dengan operator
//      koma (tiru nilaiTerbesar), lalu uji dengan 1 elemen, 5 elemen, dan
//      pack berisi nilai negatif.
//   3. Tambahkan overload formatNilai khusus untuk std::string sehingga
//      hasilnya dibungkus tanda kutip, lalu panggil fmt("Nama: {}", "Sari").
//   4. Buat variadic function cetakBalok yang menerima lebar dan tinggi
//      bertipe berbeda (mis. 10 dan 3.5) lalu menghitung luasnya via fold.
//   5. Tulis ulang formatter pada BAGIAN 6 memakai fold expression + tuple
//      (bukan rekursi), lalu bandingkan jumlah baris kodenya.
//   6. Demonstrasikan perfect forwarding dengan std::string: buat fungsi yang
//      menerima string lalu mencetak panjangnya, panggil dengan lvalue
//      (harus ter-"copy") dan dengan std::move (harus ter-"move").
//   7. Buat fungsi variadic pilihTipe yang mengembalikan std::tuple berisi
//      sizeof...(Args) dan total nilai numeriknya, lalu cetak hasilnya
//      dengan structured bindings.
// =============================================================================
