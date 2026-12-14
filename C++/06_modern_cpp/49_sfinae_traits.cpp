// =============================================================================
// MATERI 49 - SFINAE, IF CONSTEXPR & TYPE TRAITS
// =============================================================================
//
// MATERI INI: "INTROSPEKSI TIPE" = bertanya ke compiler tentang tipe SEBELUM
// program dijalankan.
//
// TIGA BESAR ALAT YANG AKAN DIPELAJARI HARI INI:
//
//   1. SFINAE  (Substitution Failure Is Not An Error)
//      -> Kalau substitusi tipe GAGAL, overload itu DILEWATI, bukan error.
//
//   2. TYPE TRAITS (std::is_same, std::is_integral, ...)
//      -> "Tipe ini apa?" dijawab compiler pada waktu compile.
//
//   3. IF CONSTEXPR (C++17)
//      -> Percabangan yang keputusannya diambil compiler saat compile.
//
// APA MANFAATNYA?
//   - Satu fungsi generik bisa BERBEDA PERILAKU untuk tipe berbeda.
//   - Kode yang tidak valid untuk tipe tertentu bisa DIHINDARI sebelum error.
//   - Library bisa mendeteksi "tipe ini punya begin()/end() atau tidak?".
//
// ANALOGI SEDERHANA (mesin fotokopi pintar):
//   Kamu mau bikin 1 mesin fotokopi yang bisa fotokop KERTAS (A4) atau FOTO.
//   Tidak mau bikin 2 mesin terpisah. Jadi kamu bikin 1 mesin dengan "slot"
//   yang menerima KERTAS atau FOTO.
//     - TYPE TRAITS  = "deteksi jenis kertasnya apa?"
//     - IF CONSTEXPR = "kalau kertasnya A4 -> pakaiCetakA4(); kalau FOTO ->
//                       pakaiCetakFoto()"
//     - SFINAE       = "kalau kertasnya GAK ADA jenisnya, jangan dipaksakan,
//                       tolak saja (compilernya cari overload lain)"
//
// PERINGATAN UMUM:
//   - Semua ini bekerja di waktu COMPILE. Hasilnya bukan angka, bukan bool
//     runtime, tapi keputusan KODE yang sudah difix compiler.
//   - Kalau salah pakai, gejalanya: "compiler bilang error di tempat yang
//     aneh" atau "overload ambiguous".
//
// =============================================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>
#include <array>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// BAGIAN 1 - APA ITU SFINAE?
// =============================================================================
//
// DEFINISI:
//   SFINAE = "Substitution Failure Is Not An Error".
//
//   Saat compiler memanggil sebuah function template, dia melakukan
//   SUBSTITUSI: mengganti parameter template (T, U, ...) dengan tipe yang
//   ditebak dari argumen pemanggilan. Hasilnya harus berupa tipe yang VALID.
//
//   Kalau hasil substitusi itu TIDAK valid (misal: "T = apa?" yang tidak
//   ada, atau trait yang bernilai false), maka:
//
//       BUKAN error   -> overload tersebut DILEWATI (discard)
//       Lanjut ke overload berikutnya
//
//   Itulah arti "Failure Is NOT an Error".
//
// ---------------------------------------------------------------------------
// 1.1 KAPAN SFINAE TERJADI? (3 sumber kegagalan yang "bersahabat")
// ---------------------------------------------------------------------------
//
//   a) Tipe yang disubstitusi tidak ada / tidak cocok
//        void foo(T t);  dipanggil dengan "harga" yang bukan tipe
//
//   b) Trait/constraint bernilai FALSE
//        std::enable_if_t<std::is_integral_v<T>, void>  ->  void (tak ada)
//
//   c) Ekspresi di SFINAE context tidak valid untuk tipe hasil substitusi
//        std::void_t<decltype(t.begin())>  ->  tidak ada -> dibuang
//
// ---------------------------------------------------------------------------
// 1.2 ALUR RESOLUSI OVERLOAD (diagram)
// ---------------------------------------------------------------------------
//
//   pemanggilan:  foo(3.14)
//
//        |
//        v
//   [1] KUMPULAN KANDIDAT
//       Semua overload yang namanya "foo" (termasuk template)
//        |
//        v
//   [2] DEDUKSI + SUBSTITUSI TIPE
//       Compiler menebak T dari argumen:  T = double
//        |
//        v
//   [3] SUBSTITUSI KE DALAM SIGNATURE
//       Tipe-tipe placeholder diganti hasilnya.
//       Contoh:  enable_if_t<is_convertible_v<double,int>, int>
//                ->  is_convertible_v<double,int> = true
//                ->  enable_if_t<true, int> = int      (VALID, lanjut)
//        |
//        v
//   [4] UJI SFINAE
//        - GAGAL  -> overload DICARD (dilewati, tenang, bukan error)
//        - LOLOS  -> kandidat tetap hidup
//        |
//        v
//   [5] OVERLOAD RESOLUTION BIASA
//       Pilih kandidat paling cocok (mosi exact match, dll.)
//        |
//        v
//   [6] INSTANTIATE BODY TEMPLATE
//       Di sinilah error "keras" (HARD ERROR) muncul kalau
//       isi body-nya salah untuk tipe yang dipilih.
//
// PERHATIKAN BEDAKAN [4] dan [6]:
//   - Kegagalan di [4] = SFINAE     -> aman, dilewati
//   - Kegagalan di [6] = HARD ERROR -> program TIDAK bisa dikompilasi
//
// ---------------------------------------------------------------------------
// 1.3 SFINAE vs HARD ERROR
// ---------------------------------------------------------------------------
//
//   HARD ERROR (program TIDAK bisa dikompilasi):
//
//       template <typename T>
//       void proses(T x) {
//           std::cout << x.nilai;      // <-- "x has no member 'nilai'" ERROR
//       }
//
//       Kenapa error? Karena "x.nilai" (yang bukan punya member 'nilai')
//       adalah bagian dari BODY template, bukan bagian dari signature.
//       Compiler tidak bisa "mencoba-coba" -> langsung memblok.
//
//   SFINAE (dilewati dengan aman):
//
//       template <typename T>
//       std::enable_if_t<std::is_class_v<T>, void> proses(T x) { ... }
//
//       Kalau T bukan class -> enable_if menghasilkan void (tipe tidak ada)
//       -> overload ini dibuang -> compiler cari overload lain.
//
//   RUMUS SEDERHANA:
//     "Tipe yang salah TEMPATNYA di signature/return type  = SFINAE (aman)."
//     "Tipe yang salah TEMPATNYA di dalam body            = HARD ERROR."
//
// =============================================================================

// =============================================================================
// BAGIAN 2 - TYPE TRAITS BAWAAN STD
// =============================================================================
//
// TYPE TRAIT = struct/constexpr variable yang menjawab pertanyaan tentang
// tipe. Semuanya ada di header <type_traits>.
//
// INTINYA SEPERTI INI (yang klasik, tanpa suffix "_v"):
//
//     std::is_same<int, int>::value        -> true
//
// DAN ADA VERSI RINGKAS (C++17, pakai suffix "_v"):
//
//     std::is_same_v<int, int>             -> true
//
// Kenapa ada "_v"? Karena aslinya trait itu punya member "value" dan
// "type". Suffix "_v" langsung memberi nilai boolean-nya. Jauh lebih ringkas.
//
// ---------------------------------------------------------------------------
// 2.1 DAFTAR TRAIT YANG SERING DIPAKAI
// ---------------------------------------------------------------------------
//
//   std::is_same<T, U>          : T dan U tipe yang sama persis?
//   std::is_same_v<T, U>
//
//   std::is_integral<T>        : T tipe bilangan bulat? (int, short, char,
//                                 bool, unsigned..., long long)
//   std::is_integral_v<T>
//
//   std::is_floating_point<T>  : T tipe bilangan pecahan? (float, double,
//                                 long double)
//
//   std::is_arithmetic<T>       : bulat ATAU pecahan
//
//   std::is_pointer<T>         : T itu pointer? (termasuk pointer ke fungsi
//                                 dan pointer ke member)
//   std::is_pointer_v<T>
//
//   std::is_base_of<Base, Derived> : Derived mewarisi Base?
//   std::is_base_of_v<Base, Derived>
//
//   std::is_class<T>           : T itu tipe kelas (bukan built-in)?
//   std::is_class_v<T>
//
//   std::is_void<T>            : T = void?
//   std::is_array<T>           : T itu array? (perlu std::remove_cv_t)
//   std::is_enum<T>            : T itu enum?
//   std::is_constructible<T, Args...> : bisa dibuat dari Args...?
//   std::is_default_constructible<T>  : bisa dibuat TANPA argumen?
//   std::is_move_constructible<T>    : bisa dipindah (POD)?
//   std::is_convertible<From,To>     : From bisa dikonversi ke To?
//
//   Helpers berguna:
//   std::decay_t<T>   : "Tipe bersih" -> buang const/volatile/reference
//   std::remove_cv_t<T>: buang const & volatile
//   std::type_identity_t<T> (C++20) : T apa adanya (dipakai di tag dispatch)
//
// ---------------------------------------------------------------------------
// 2.2 CATATAN PENTING SOAL is_base_of
// ---------------------------------------------------------------------------
//
//   is_base_of<Base, Derived> -> true kalau Derived mewarisi Base.
//
//   Perhatikan URUTANNYA! Base di depan, Derived di belakang.
//   -> is_base_of_v<Bentuk, Lingkaran>  = true
//   -> is_base_of_v<Lingkaran, Bentuk>  = false
//
//   Dan: is_base_of_v<Bentuk, Bentuk> = true (tipe sama dengan dirinya
//   sendiri dianggap "berasal" dari dirinya sendiri).
//
// =============================================================================

// =============================================================================
// BAGIAN 3 - STD::ENABLE_IF & ENABLE_IF_T
// =============================================================================
//
// enable_if adalah "switch" di waktu compile.
//
// Bentuk klasik:
//
//     template <bool Cond, typename T = void>
//     struct enable_if {};
//
//     template <typename T>
//     struct enable_if<true, T> { using type = T; };
//
// artinya: kalau Cond = true, ada "::type". Kalau false, TIDAK ADA "::type".
// Tidak adanya "::type" = SFINAE -> overload dibuang.
//
// Bentuk RINGKAS (C++17) yang dipakai sehari-hari:
//
//     std::enable_if_t<Cond, T>      // sama dengan enable_if<Cond,T>::type
//     std::enable_if_t<Cond>         -> void
//
// ---------------------------------------------------------------------------
// 3.1 MENONAKTIKAN OVERLOAD BERDASARKAN TIPE
// ---------------------------------------------------------------------------
//
// Di bawah ini ada 3 versi fungsi "jelaskan" yang bergantian menjadi aktif
// tergantung tipe argumen. Tepat SATU yang cocok untuk setiap tipe.

// Hanya aktif kalau T bilangan bulat
template <typename T>
enable_if_t<is_integral_v<T>, string> jelaskan(const T& x) {
    return "Bilangan bulat: " + to_string(x);
}

// Hanya aktif kalau T bilangan pecahan
template <typename T>
enable_if_t<is_floating_point_v<T>, string> jelaskan(const T& x) {
    return "Bilangan pecahan: " + to_string(x);
}

// Hanya aktif kalau T BUKAN angka sama sekali
template <typename T>
enable_if_t<!is_integral_v<T> && !is_floating_point_v<T>,
                  string>
jelaskan(const T& x) {
    (void)x;
    return "Tipe lain (bukan angka)";
}

// ---------------------------------------------------------------------------
// 3.2 MENONAKTIKAN MEMBER FUNCTION DI DALAM KELAS
// ---------------------------------------------------------------------------
//
// Trik yang sama bisa dipakai untuk MENONAKTIKAN member function supaya
// tidak bisa dipanggil dengan tipe yang salah. Kalau salah dipanggil,
// compiler tidak akan bilang "no member named ..." yang membingungkan,
// tapi "no matching function for call to ..." yang jauh lebih jelas.

class Penghitung {
public:
    // Hanya ada (bisa dipanggil) untuk tipe bilangan bulat
    template <typename T>
    enable_if_t<is_integral_v<T>> setNilai(const T& nilai) {
        nilaiSekarang = static_cast<double>(nilai);
        cout << "    setNilai<int>  -> tersimpan " << nilaiSekarang << "\n";
    }

    // Hanya ada untuk tipe bilangan pecahan
    template <typename T>
    enable_if_t<is_floating_point_v<T>> setNilai(const T& nilai) {
        nilaiSekarang = static_cast<double>(nilai);
        cout << "    setNilai<float> -> tersimpan " << nilaiSekarang << "\n";
    }

    // Versi generik untuk tipe lain (misal string) -> nilai 0
    template <typename T>
    enable_if_t<!is_integral_v<T> && !is_floating_point_v<T>>
    setNilai(const T&) {
        nilaiSekarang = 0.0;
        cout << "    setNilai<lain>  -> tidak bisa, nilai direset 0\n";
    }

    double getNilai() const { return nilaiSekarang; }

private:
    double nilaiSekarang = 0.0;
};

// ---------------------------------------------------------------------------
// 3.3 MENONAKTIKAN SELURUH KELAS (enable_if di template class)
// ---------------------------------------------------------------------------
//
// Kalau constraint-nya tidak memenuhi, seluruh kelas-nya di-disable.
// Contoh: class "PenghitungBilangan" yang hanya boleh dipakai untuk tipe
// integral. Dipakai lewat std::enable_if_t di parameter default.

class PenghitungBilangan {
public:
    explicit PenghitungBilangan(int awal) : total(awal) {}

    void tambah(int nilai) { total += nilai; }
    int getTotal() const { return total; }

private:
    int total;
};

// Helper: memilih versi yang BUKAN PenghitungBilangan untuk tipe non-bulat.
//
// PENTING: enable_if HARUS ditaruh di RETURN TYPE, bukan di template parameter
// default seperti ini:
//
//     template <typename T, typename = enable_if_t<is_integral_v<T>>>  // SALAH
//     int hitungTotal(int awal);
//
// Kenapa salah? Karena default template argument TIDAK ikut menjadi bagian
// dari signature. Setelah compiler instantiate parameter default-nya, dua
// fungsi di bawah ini PUNYA SIGNATURE YANG SAMA PERSIS -> error "redefinition".
//
// SOLUSI: taruh enable_if di return type. Return type MEMANG bagian dari
// signature fungsi, sehingga:
//
//     hitungTotal<int>    -> return type = int   (versi 1 aktif)
//     hitungTotal<double> -> return type = void  (versi 2 aktif, dibuang)
//
// Versi yang tidak cocok akan DIBUANG saat parsing (SFINAE), bukan error.
template <typename T>
enable_if_t<is_integral_v<T>, int> hitungTotal(int awal) {
    PenghitungBilangan p(awal);
    p.tambah(10);
    return p.getTotal();
}

template <typename T>
enable_if_t<!is_integral_v<T>, int> hitungTotal(int awal) {
    // Versi cadangan: tipe non-bulat tidak boleh instantiate PenghitungBilangan
    return awal + 10;
}

// =============================================================================
// BAGIAN 4 - IF CONSTEXPR (C++17)
// =============================================================================
//
// "if constexpr" = percabangan yang CONDITION-nya harus berupa constexpr
// (nilai yang sudah diketahui compiler). Compiler memilih SATU cabang,
// cabang yang lain BENAR-BENAR DIBUANG (tidak di-instantiate).
//
// ---------------------------------------------------------------------------
// 4.1 IF BIASA vs IF CONSTEXPR
// ---------------------------------------------------------------------------
//
//   if (kondisi) { ... } else { ... }
//     -> kondisi dievaluasi saat PROGRAM BERJALAN (runtime)
//     -> KEDUA cabang SELALU dikompilasi
//     ->-branch yang tidak diambil tetap harus valid
//
//   if constexpr (kondisi) { ... } else { ... }
//     -> kondisi dievaluasi saat COMPILE
//     -> hanya cabang yang DIPILIH yang di-instantiate
//     -> cabang lain boleh "tidak masuk akal" untuk tipe tertentu
//
// INILAH KEKUATAN BESARNYA: dalam template, kita boleh menulis kode yang
// HANYA valid untuk sebagian tipe, dan compiler otomatis membuang yang
// tidak perlu.
//
// Contoh di bawah: nilaiDefault() mengembalikan TIPE YANG BEDA-BEDA
// tergantung T. Ini mustahil ditulis dengan "if" biasa di dalam template
// (tipe balik harus sama untuk semua instansiasi).
//
// CATATAN PENTING:
//   - if constexpr di dalam fungsi BIASA (bukan template) tetap mensyaratkan
//     kedua cabang harus bisa dikompilasi. Yang "dibuang" hanya berarti
//     tidak dieksekusi, bukan tidak diperiksa.
//   - else-ifconstexpr harus ditulis "else if constexpr" (dipisah).
//
// ---------------------------------------------------------------------------
// 4.2 JEBEKAN "CABANG YANG DIBUANG" (DUA PHASE LOOKUP)
// ---------------------------------------------------------------------------
//
// PENTING!oretic: kalau compiler encounters a name that doesn't depend on
// template parameters, it must resolve it at the point of DEFINITION, not
// at instantiation. So:
//   - Kode NON-DEPENDENT yang salah di cabang yang dibuang = HARD ERROR.
//
// Contoh Jebakan:
//
//      template <typename T>
//      void jebakan(T x) {
//          if constexpr (std::is_integral_v<T>) {
//              std::cout << "angka\n";
//          } else {
//              std::cout << x.size();   // <-- HARD ERROR untuk T = int!
//          }
//      }
//
// Kenapa? Karena "x.size()" untuk T = int memang tidak ada. SFINAE hanya
// berlaku pada tahap SUBSTITUSI TIPE, bukan pada isi body yang sudah
// dib instantiate.
//
// Aturan praktis: yang boleh "berbeda" antar cabang haruslah DEPENDENT
// (bergantung pada T). Kalau bukan dependent, yang dibuang tetap harus
// valid.
//
// SOLUSI AMAN: cek dulu Existence-nya (dengan trait / requires) baru pakai.
// Lihat BAGIAN 5 untuk idiom deteksi yang aman.
//
// ---------------------------------------------------------------------------
// 4.3 POLA AMAN: CEK DULU, BARU PAKAI
// ---------------------------------------------------------------------------
//
// Pola "satu fungsi generik yang adaptsif" seperti di bawah ini sering
// dipakai di kode produksi:
//
//     if constexpr (tipe punya .size())   -> pakai .size()
//     else                                -> pakai .empty() atau fallback
//
// Karena bila cabang "else" memanggil .size() pada tipe yang tidak punya,
// compiler akan protes. Jadi urutannya: DETECT dulu, baru AKSES.

template <typename T>
auto nilaiDefault() {
    if constexpr (is_pointer_v<T>) {
        return static_cast<T>(nullptr);   // pointer -> nullptr
    } else if constexpr (is_arithmetic_v<T>) {
        return T{0};                      // angka -> nol
    } else {
        return T{};                       // kelas -> default construct
    }
}

// Versi aman dari jebakan .size(): cek dulu baru pakai
template <typename T>
size_t hitungJumlah(const T& x) {
    if constexpr (is_array_v<T>) {
        return sizeof(x) / sizeof(x[0]);      // array punya jumlah via sizeof
    } else {
        return x.size();                      // container punya .size()
    }
}

// =============================================================================
// BAGIAN 5 - DETECTION IDIOM
// =============================================================================
//
// DETECTION IDIOM = cara MENDETEKSI apakah suatu tipe punya anggota tertentu
// (member function / member type) TANPA harus menulis trait-nya satu per satu.
//
// Asas kerjanya: "coba panggil, kalau gagalkompilasi -> berarti tidak ada".
//
// ---------------------------------------------------------------------------
// 5.1 STD::VOID_T - TULISAN "SANDERA" ANTI ERROR
// ---------------------------------------------------------------------------
//
// void_t<Ts...> menghasilkan `void` kalau semua Ts valid.
// Kalau salah satu Ts TIDAK valid -> void_t itu sendiri tidak ada ->
// terjadi SFINAE -> trait-nya jadi "false".
//
// Bentuk manual (sebelum C++17) supaya paham isinya:
//
//     template <typename...>
//     struct make_void { using type = void; };
//     template <typename...>
//     using void_t = typename make_void<Ts...>::type;
//
// C++17 menyediakan std::void_t langsung, jadi kita pakai itu.
//
// ---------------------------------------------------------------------------
// 5.2 TRAIT IS_DETECTED YANG SERBAGUNA
// ---------------------------------------------------------------------------
//
// Dibawah ini: "Op" adalah ALIAS TEMPLATE (contoh: expr_size).
// Kita menanyakan "apakah Op<Args...> ini menghasilkan tipe yang valid?"
//
// ---------------------------------------------------------------------------
// CARA KERJA DETECTOR
// ---------------------------------------------------------------------------
//
// Slot template pertama bernama AlwaysVoid. Di call site kita SELALU mengoper
// `void` ke slot itu. TuJuannya: supaya "Op<Args...>" hanya muncul DI DALAM
// partial specialization, bukan di call site.
//
// Kalau "Op<Args...>" TIDAK valid (misal int tidak punya .size()):
//   -> std::void_t<Op<Args...>> jadi tidak bisa-formed
//   -> partial specialization GAGAL cocok (SFINAE, bukan hard error!)
//   -> primary template yang dipakai -> false_type
//
// Kalau "Op<Args...>" valid:
//   -> std::void_t<Op<Args...>> = void
//   -> cocok dengan AlwaysVoid = void
//   -> partial specialization dipakai -> true_type
//
// PENTING: "Op" dan "Args..." ditulis EKSPLISIT di partial specialization
// (bukan hanya di dalam void_t<>). Inilah yang membuat compiler bisa
// MENDEDUKSI Op dan Args dari argumen yang kita oper.
//
// PERINGATAN: kalau partial specialization ditulis sebagai
//     struct detector<Op, std::void_t<Op<Args...>>> { ... };
// maka Args... TIDAK bisa dideduksi dari call site, dan pemanggilannya jadi
// error. Bentuk di bawah sudah mengatasinya.

// Kasus negatif: Op<Args...> tidak valid -> primary template ini yang aktif
template <typename AlwaysVoid, template <typename...> class Op, typename... Args>
struct detector : false_type {};

// Kasus positif: Op<Args...> valid -> specialization ini yang aktif
template <template <typename...> class Op, typename... Args>
struct detector<void_t<Op<Args...>>, Op, Args...> : true_type {};

// Alias singkat untuk nilai boolean-nya.
// Perhatikan call site-nya: kita mengoper `void` ke slot AlwaysVoid,
// sehingga tidak akan pernah ada hard error di sini.
template <template <typename...> class Op, typename... Args>
constexpr bool is_detected_v = detector<void, Op, Args...>::value;

// ---------------------------------------------------------------------------
// 5.3 MENDETEKSI KEBERADAAN MEMBER FUNCTION
// ---------------------------------------------------------------------------
//
// Alias-alias berikut mendeskripsikan "bentuk ekspresi" yang ingin diuji.

template <typename T>
using expr_begin = decltype(declval<T&>().begin());     // T punya begin()?

template <typename T>
using expr_end = decltype(declval<T&>().end());         // T punya end()?

template <typename T>
using expr_size = decltype(declval<const T&>().size());  // T punya size()?

template <typename T>
using expr_nilai = decltype(declval<const T&>().nilai);  // T punya .nilai?

// Trait turunan yang lebih enak dibaca
template <typename T>
constexpr bool iterable_v = is_detected_v<expr_begin, T> &&
                             is_detected_v<expr_end, T>;

template <typename T>
constexpr bool sized_v = is_detected_v<expr_size, T>;

// Contoh kelas uji
struct Mesh {
    int jumlahTitik = 8;
};

struct MeshKecil {
    int jumlahTitik = 3;
    string nama() const { return "kecil"; }
};

// =============================================================================
// BAGIAN 6 - TAG DISPATCH
// =============================================================================
//
// TAG DISPATCH = memilih implementasi berdasarkan TIPE tanpa virtual function
// dan tanpa if constexpr sama sekali.
//
// CARA KERJA:
//   1. Buat "tanda" (tag) kosong untuk tiap varian: TagBulat, TagDesimal.
//   2. Buat beberapa overload fungsi yang SATU-SATUNNYA dibedakan oleh
//      parameter tag: (T x, TagBulat) dan (T x, TagDesimal).
//   3. Dispatcher memanggil overload yang tepat dengan memilih tag-nya
//      saat compile time.
//
// MANA UNTUK C++20?
//   std::conditional_t<kondisi, TagBulat, TagDesimal> memilih tipe tag
//   secara compile time. (std::type_identity_t juga berguna untuk mencegah
//   masalah "decay" pada tipe alias.)
//
// KAPAN PAKAI TAG DISPATCH?
//   - Butuh banyak varian implementasi (lebih dari 2) -> tag dispatch lebih
//     rapi daripada if constexpr bertingkat.
//   - Ingin kode tetap bisa di-override/di-overload pengguna (extensibility).
//   - ingin disembunyikan detail pemilihan dari API publik.
//
// CATATAN: tag dispatch = "compile-time polymorphism" TANPA overhead
// virtual (tidak ada vtable, tidak ada pointer chase).

struct TagBulat {};
struct TagDesimal {};
struct TagTeks {};

// Overload-overload implementasi (bedanya cuma di parameter tag)
template <typename T>
string formatNilai(T nilai, TagBulat) {
    return to_string(nilai) + " (bulat)";
}

template <typename T>
string formatNilai(T nilai, TagDesimal) {
    return to_string(static_cast<double>(nilai)) + " (desimal)";
}

template <typename T>
string formatNilai(T nilai, TagTeks) {
    return "\"" + string(nilai) + "\" (teks)";
}

// Dispatcher: memilih tag berdasarkan tipe T
template <typename T>
string formatNilaiOtomatis(T nilai) {
    using Tag = conditional_t<is_integral_v<T>, TagBulat,
                   conditional_t<is_floating_point_v<T>, TagDesimal,
                                      TagTeks>>;
    return formatNilai(nilai, Tag{});
}

// =============================================================================
// BAGIAN 7 - PERBANDINGAN & PENUTUP
// =============================================================================
//
// TABEL PERBANDINGAN UTAMA
//
// +--------------+----------------------+----------------------+--------------+
// |              | SFINAE               | if constexpr         | Concepts     |
// |              | (enable_if/void_t)   | (C++17)              | (C++20)      |
// +--------------+----------------------+----------------------+--------------+
// | Usul         | C++11               | C++17                | C++20        |
// +--------------+----------------------+----------------------+--------------+
// | Cara kerja   | Ganti overload      | Buang branch         | Constraint   |
// |              | saat substitusi     | saat compile         | dievaluasi   |
// |              |                     |                      | saat compile |
// +--------------+----------------------+----------------------+--------------+
// | Bentuk kode  | Panjang & tricky    | Pendek & mudah       | Pendek &     |
// |              |                     |                      | terbaca      |
// +--------------+----------------------+----------------------+--------------+
// | Error msg    | "no matching        | Sangat jelas         | Sangat jelas |
// |              |  function"          |                      |              |
// +--------------+----------------------+----------------------+--------------+
// | Pilih        | Bisa (via          | Bisa (cabang yang   | Bisa (overload|
// | SATU         | enable_if)         | dibuang)            | terblokir)    |
// | implementasi |                    |                     |               |
// +--------------+----------------------+----------------------+--------------+
// | Performa     | Sama (nol overhead   | Sama (nol overhead   | Sama (nol    |
// | runtime      | runtime)             | runtime)             | overhead)    |
// +--------------+----------------------+----------------------+--------------+
// | directed     | berat                | ringan               | ringan       |
// +--------------+----------------------+----------------------+--------------+
//
// CATATAN PENTING UNTUK C++20:
//   Concepts (MATERI 50) MENGGANTIKAN sebagian besar penggunaan SFINAE.
//   Contoh perbandingan langsung:
//
//       // versi SFINAE (C++11)
//       template <typename T>
//       std::enable_if_t<std::is_integral_v<T>, std::string> cetak(T x);
//
//       // versi Concepts (C++20) - jauh lebih jelas
//       template <std::integral T>
//       std::string cetak(T x);
//
//   Tapi bukan berarti SFINAE mati: SFINAE masih dipakai di dalam
//   implementasi standard library (mis. std::is_detected) dan masih
//   berguna untuk kode yang harus bisa dikompilasi dengan C++11/14.
//
// REKOMENDASI BELAJAR:
//   1. Pahami dulu type traits (BAGIAN 2) - ini fondasinya.
//   2. Pahami if constexpr (BAGIAN 4) - paling sering dipakai sehari-hari.
//   3. Pahami enable_if (BAGIAN 3) - masih banyak di kode lama/legacy.
//   4. Pelajari detection idiom (BAGIAN 5) - kunci menulis library generik.
//   5. Concepts (MATERI 50) -Cleanup modern.
//   6. Tag dispatch (BAGIAN 6) - bonus elegan untuk banyak varian.
//
// =============================================================================

// =============================================================================
// MAIN
// =============================================================================
int main() {
    cout << boolalpha;

    // -------------------------------------------------------------------------
    // 1. TYPE TRAITS DASAR - "tanya compiler tentang tipe"
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Type traits dasar ===\n";

    cout << "is_same_v<int, int>            : " << is_same_v<int, int>
              << "\n";
    cout << "is_same_v<int, long>           : " << is_same_v<int, long>
              << "\n";
    cout << "is_same_v<int, const int>      : " << is_same_v<int, const int>
              << "\n";
    cout << "is_integral_v<int>             : " << is_integral_v<int>
              << "\n";
    cout << "is_integral_v<double>          : " << is_integral_v<double>
              << "\n";
    cout << "is_floating_point_v<float>     : " << is_floating_point_v<float>
              << "\n";
    cout << "is_floating_point_v<int>       : " << is_floating_point_v<int>
              << "\n";
    cout << "is_pointer_v<int*>             : " << is_pointer_v<int*>
              << "\n";
    cout << "is_pointer_v<int>              : " << is_pointer_v<int>
              << "\n";
    cout << "is_class_v<std::string>        : " << is_class_v<string>
              << "\n";
    cout << "is_class_v<int>                : " << is_class_v<int>
              << "\n";

    // static_assert = "pastikan ini benar saat compile, kalau tidak GAGAL build"
    static_assert(is_same_v<int, int>, "int harus sama dengan int");
    static_assert(is_integral_v<char>, "char itu bilangan bulat");
    static_assert(!is_integral_v<double>, "double bukan bilangan bulat");

    // -------------------------------------------------------------------------
    // 2. IS_BASE_OF - mengecek hubungan pewarisan
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: is_base_of (pewarisan) ===\n";

    struct Shape {
        virtual ~Shape() = default;
        virtual double luas() const { return 0.0; }
    };
    struct Circle : Shape {
        double luas() const override { return 3.14; }
    };
    struct Square : Shape {
        double luas() const override { return 4.0; }
    };

    cout << "is_base_of_v<Shape, Circle>    : " << is_base_of_v<Shape, Circle>
              << "\n";
    cout << "is_base_of_v<Shape, Square>    : " << is_base_of_v<Shape, Square>
              << "\n";
    cout << "is_base_of_v<Circle, Shape>    : " << is_base_of_v<Circle, Shape>
              << "\n";
    cout << "is_base_of_v<Shape, int>       : " << is_base_of_v<Shape, int>
              << "\n";

    static_assert(is_base_of_v<Shape, Circle>, "Circle harus turunan Shape");

    // -------------------------------------------------------------------------
    // 3. ENABLE_IF - overload yang hidup/mati sesuai tipe
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: enable_if & enable_if_t ===\n";

    cout << "jelaskan(42)        : " << jelaskan(42) << "\n";
    cout << "jelaskan(3.5)       : " << jelaskan(3.5) << "\n";
    cout << "jelaskan(string)    : " << jelaskan(string("halo")) << "\n";
    cout << "jelaskan('A')       : " << jelaskan('A') << "\n";

    cout << "\nMember function yang dinonaktifkan per tipe:\n";
    Penghitung p;
    p.setNilai(7);                  // -> versi integral
    p.setNilai(2.5);                // -> versi floating point
    p.setNilai(string("x"));   // -> versi lainnya
    cout << "  nilai akhir : " << p.getNilai() << "\n";

    cout << "\nClass template yang di-enable_if:\n";
    cout << "  hitungTotal<int>(5)     : " << hitungTotal<int>(5) << "\n";
    cout << "  hitungTotal<double>(5)  : " << hitungTotal<double>(5) << "\n";

    // -------------------------------------------------------------------------
    // 4. IF CONSTEXPR - cabang yang ditentukan compiler
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: if constexpr ===\n";

    auto ptrNull  = nilaiDefault<int*>();
    auto angkaNol = nilaiDefault<double>();
    auto teksKosong = nilaiDefault<string>();

    cout << "nilaiDefault<int*>()     : ";
    if (ptrNull == nullptr) cout << "nullptr\n";

    cout << "nilaiDefault<double>()   : " << angkaNol << "\n";
    cout << "nilaiDefault<string>()   : \"" << teksKosong << "\"\n";

    cout << "\nContoh if constexpr di dalam loop (hanya 1 branch yang di-build):\n";
    vector<int> vecInt{1, 2, 3};
    vector<string> vecStr{"a", "b"};

    auto jumlahMasing2 = [&vecInt, &vecStr](const auto& v) {
        if constexpr (is_integral_v<typename decay_t<decltype(v)>::value_type>) {
            int total = 0;
            for (const auto& x : v) total += x;
            return total;
        } else {
            size_t total = 0;
            for (const auto& x : v) { total += x.size(); }
            return total;
        }
    };

    cout << "  total isi vector<int>        : " << jumlahMasing2(vecInt) << "\n";
    cout << "  total panjang vector<string> : " << jumlahMasing2(vecStr) << "\n";

    // hitungJumlah: array vs container
    int arrayAngka[5] = {1, 2, 3, 4, 5};
    cout << "  hitungJumlah(array 5 elem)  : " << hitungJumlah(arrayAngka) << "\n";
    cout << "  hitungJumlah(vector 3 elem)  : " << hitungJumlah(vecInt) << "\n";

    // -------------------------------------------------------------------------
    // 5. DETECTION IDIOM - mendeteksi anggota tanpa menulis trait manual
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Detection idiom (void_t & is_detected) ===\n";

    cout << "is_detected_v<expr_size, vector<int>> : "
              << is_detected_v<expr_size, vector<int>> << "\n";
    cout << "is_detected_v<expr_size, int>         : "
              << is_detected_v<expr_size, int> << "\n";
    cout << "is_detected_v<expr_begin, string>      : "
              << is_detected_v<expr_begin, string> << "\n";
    cout << "is_detected_v<expr_begin, int>          : "
              << is_detected_v<expr_begin, int> << "\n";
    cout << "iterable_v<vector<int>>                : "
              << iterable_v<vector<int>> << "\n";
    cout << "iterable_v<int>                        : "
              << iterable_v<int> << "\n";
    cout << "sized_v<vector<int>>                    : "
              << sized_v<vector<int>> << "\n";
    cout << "is_detected_v<expr_nilai, Mesh>        : "
              << is_detected_v<expr_nilai, Mesh> << "\n";
    cout << "is_detected_v<expr_nilai, MeshKecil>    : "
              << is_detected_v<expr_nilai, MeshKecil> << "\n";

    static_assert(is_detected_v<expr_size, vector<int>>,
                  "vector<int> pasti punya size()");
    static_assert(!is_detected_v<expr_size, int>,
                  "int tidak punya size()");

    // Fungsi generik yang menyesuaikan diri
    auto deskripsiWadah = [](const auto& w) {
        if constexpr (is_detected_v<expr_size, decltype(w)>) {
            return "wadah berisi " + to_string(w.size()) + " elemen";
        } else {
            return "bukan wadah";
        }
    };

    cout << "  " << deskripsiWadah(vecInt) << "\n";
    cout << "  " << deskripsiWadah(42) << "\n";

    // -------------------------------------------------------------------------
    // 6. TAG DISPATCH - pilih implementasi tanpa virtual
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Tag dispatch ===\n";

    cout << "formatNilaiOtomatis(100)      : " << formatNilaiOtomatis(100) << "\n";
    cout << "formatNilaiOtomatis(99.5)     : " << formatNilaiOtomatis(99.5) << "\n";
    cout << "formatNilaiOtomatis(\"halo\") : "
              << formatNilaiOtomatis(string("halo")) << "\n";

    // Tag dispatch juga bisa dipakai tanpa if constexpr sama sekali:
    // tag dipilih manual oleh pemanggil.
    cout << "formatNilai(7, TagBulat{})    : " << formatNilai(7, TagBulat{}) << "\n";
    cout << "formatNilai(7.5, TagDesimal{}): " << formatNilai(7.5, TagDesimal{}) << "\n";

    // -------------------------------------------------------------------------
    // 7. RANGKUMAN: SATU FUNGSI GENERIK, BEBERAPA PERILAKU
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Fungsi generik adaptif ===\n";

    // Fungsi yang sama bisa menangani string dan vector
    auto ringkas = [](const auto& data) {
        if constexpr (is_convertible_v<decltype(data), string>) {
            return string("teks: \"") + data + "\"";
        } else if constexpr (is_detected_v<expr_size, decltype(data)>) {
            return string("wadah: ") + to_string(data.size()) + " elemen";
        } else {
            return string("lain: ") + to_string(data);
        }
    };

    cout << "  ringkas(\"abc\")        : " << ringkas(string("abc")) << "\n";
    cout << "  ringkas(vecInt)       : " << ringkas(vecInt) << "\n";
    cout << "  ringkas(3.5)          : " << ringkas(3.5) << "\n";

    // -------------------------------------------------------------------------
    // 8. IF BIASA vs IF CONSTEXPR - perbandingan langsung
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: if biasa vs if constexpr ===\n";

    // if biasa: kondisi dicek saat program berjalan
    int nilairuntime = 5;
    cout << "  if biasa (nilairuntime > 0): ";
    if (nilairuntime > 0) {
        cout << "cabang 'if' yang diambil\n";
    } else {
        cout << "cabang 'else'\n";
    }

    // if constexpr: kondisi dicek saat compile
    cout << "  if constexpr (is_integral_v<int>): ";
    if constexpr (is_integral_v<int>) {
        cout << "cabang 'if' yang/build\n";
    } else {
        cout << "cabang 'else' (tidak pernah di-build)\n";
    }

    cout << "\n  *) Pada if constexpr, cabang yang dibuang TIDAK ikut di-build,";
    cout << "\n     sehingga tipe yang \"aneh\" di cabang itu tidak jadi error.";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Tulislah trait sendiri `is_iterable<T>` memakai `std::void_t` +
//      `decltype(std::declval<T&>().begin())`, lalu pakai `static_assert`
//      untuk membuktikan vector/string bisa diiterasi tapi int tidak.
//   2. Buat sistem "Formatter" TANPA virtual function memakai tag dispatch:
//      formatUang(int/double), formatTanggal(struct Tanggal), formatTeks(string).
//      Dispatcher memilih tag berdasarkan tipe argumen.
//   3. Buat fungsi `sqrtJikaPositif` dengan `std::enable_if_t` sehingga HANYA
//      bisa dipanggil untuk tipe floating point (tipe lain gagal resolve).
//   4. Tulislah trait `has_push_back`, `has_value` (untuk std::optional), dan
//      `has_member_nilai` memakai detection idiom, lalu buat fungsi
//      `cetakDefault` yang memakai `if constexpr` + trait tersebut.
//   5. Tulis fungsi `semuaTipeSama` dengan `std::is_same_v` pada variadic pack
//      + fold expression, lalu buktikan lewat static_assert untuk
//      (int,int,int) dan (int,double,int).
//   6. Bandingkan langsung: tulis fungsi `hitungAkar` DUA KALI - satu dengan
//      `std::enable_if_t`, satu dengan `requires` (Concepts) - lalu hitung
//      berapa baris masing-masing dan BASICAN.
//   7. Buat "compile-time validator" untuk sebuah class: gunakan
//      `std::is_base_of_v`, `std::is_default_constructible_v`, dan
//      `std::is_copy_constructible_v` dalam `static_assert` supaya program
//      gagal build kalau syarat kelas tidak terpenuhi.
//   8. Ubah fungsi `nilaiDefault()` agar mengembalikan tipe BERBEDA antar
//      cabang (misal `nullptr` untuk pointer, `T{}` untuk angka) dan buktikan
//      dengan `decltype(...)` bahwa tipe balik tiap cabang memang berbeda.
// =============================================================================
