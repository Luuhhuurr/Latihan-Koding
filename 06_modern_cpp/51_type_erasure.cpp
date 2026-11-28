// =============================================================================
// MATERI 51 - TYPE ERASURE (POLIMORFISME RUNTIME TANPA INHERITANCE)
// =============================================================================
//
// TYPE ERASURE = "penghapusan tipe" (erase = hapus, type = tipe).
//
//   Program yang bisa bekerja dengan BERBAGAI tipe konkret, TANPA perlu
//   menyatukan semuanya di bawah satu "base class". Tipe konkret itu
//   disembunyikan (di-erasure) di balik satu pembungkus non-polimorfik.
//
// MASALAH YANG DISELESAIKAN:
//   Kita mau satu fungsi generik yang menerima Lingkaran, Persegi, atau
//   Segitiga lalu memanggil .luas() pada masing-masing.
//
//   CARA KLASIK (inheritance):
//     class Bentuk { public: virtual double luas() const = 0; };  // HARUS
//     class Lingkaran : public Bentuk { ... };                    // turunan
//     -> Kode yang sudah ada (library pihak ketiga) TIDAK bisa dipaksa
//        jadi turunan Bentuk kita.
//
//   CARA TYPE ERASURE:
//     struct Bentuk { void* data; /* ... */ };   // tanpa virtual sama sekali
//     Bentuk::buat(Lingkaran{3.0});
//     -> Base class DISEMBUNYIKAN, jadi tipe apa pun bisa "dimasukkan".
//
// CATATAN PENTING:
//   Type erasure TIDAK menghapus overhead runtime sepenuhnya. Yang hilang
//   adalah KEBUTUHAN inheritance, bukan biaya dynamic dispatch-nya. Tetap
//   ada satu takson -> ptr ke fungsi, persis seperti vtable.
//
// DIMANA DIGUNAKAN?
//   - std::function  (callback, handler event, thread task)
//   - std::any       (menyimpan nilai bertipe apa pun, misal di config)
//   - std::variant   (nilai "satu dari beberapa", misal AST / command)
//   - pImpl idiom, erase_if, any-object pada library besar
//
// =============================================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <map>
#include <functional>
#include <any>
#include <variant>
#include <utility>
#include <type_traits>
#include <exception>
#include <cctype>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// BAGIAN 1 - MASALAH & IDE: KENAPA INHERITANCE SERING MENGGUBAH?
// =============================================================================
//
// Kalau hanya 3 bentuk, inheritance SANGAT enak. Tapi ada "harga" yang
// sering dilupakan:
//
//   1. HIERARCHY TERBATAS. Satu class hanya boleh punya 1 base class di C++.
//      Kalau Lingkaran butuh "Drawable" dan "Serializable", harus pakai
//      mixin/composition - jadi base class abstract yang lain lagi.
//
//   2. DIAMOND PROBLEM. Base -> Hewan -> Kucing dan Base -> Tumbuhan ->
//      Kucing. Virtual inheritance menolong, tapi menambah kompleksitas.
//
//   3. KODE TIDAK DI BAWA KITA. Library grafik punya kelasnya sendiri. Kita
//      tidak bisa bilang "turunkan kelasmu dari base class saya". Type
//      erasure menyelesaikan ini: tipe asli cukup punya NAMA METHOD YANG SAMA.
//
//   4. BASE CLASS "LUMPUH". Base class = titik pertemuan semua kebutuhan.
//      Lama-lama dia jadi kelas besar berisi virtual method yang cuma
//      sebagian dipakai.
//
// IDEA TYPE ERASURE: satu pembungkus yang berisi
//   a) void* atau unique_ptr<T> -> menunjuk objek konkret yang ASLI
//   b) pointer ke fungsi        -> "vtable manual" untuk operasi generik
//
//   Pembungkus ini tidak tahu apa pun tentang isi objeknya. Yang dia tahu
//   cuma: "ada fungsi hitungLuas(void*)" dan "ada cara destroy(void*)".
//
// DIAGRAM:
//
//   SEBELUM (inheritance)              SESUDAH (type erasure)
//   Bentuk (abstract)                 Bentuk (struct biasa)
//     |  ^  ^  ^                        |  ^  ^  ^
//   Lk  Pg  Sg   (HARUS turunan)    Lingkaran Persegi Segitiga
//                                      (tidak perlu turunan apa pun)
//   semua objek lewat 1 vtable       tiap tipe punya tabel fn sendiri
//
// =============================================================================

// =============================================================================
// BAGIAN 2 - TYPE ERASURE BUATAN SENDIRI (VIRTUAL TABLE MANUAL)
// =============================================================================
//
// Satu class kecil yang menyimpan:
//
//   data_ : void*  -> objek konkret (di-new)
//   ops_  : Ops*   -> tabel pointer-ke-fungsi (vtable manual)
//
// Tiap tipe konkret TIDAK perlu turunan apa pun. Cukup punya nama method
// yang sama, lalu tabel Ops-nya dibuat lewat template.
//
// CATATAN SOAL NAMA METHOD:
//   Type erasure sengaja longgar: tipe yang beda TIDAK menghasilkan error
//   compile. Karena itu, disarankan memakai "kontrak" nama yang sama
//   (misal .area() / .label()) untuk semua tipe konkret.
//
// CATATAN SOAL COPY/MOVE (INI PENTING!):
//   Karena objek konkret disimpan sebagai void*, kita HARUS menyiapkan
//   operasi clone (copy) dan relocate (move) sendiri. Kalau tidak, menyalin
//   handle menghasilkan dua pointer ke objek yang sama -> DOUBLE FREE.
//
//   Lima operasi di tabel Ops:
//     clone    -> salin objek konkret ke memori baru
//     relocate -> pindahkan objek konkret (nilai lama jadi dipakai)
//     destroy  -> hapus objek konkret
//     area     -> panggil method .area() pada objek konkret
//     label    -> panggil method .label() pada objek konkret
//
// PERINGATAN:
//   - `static const Ops ops = {...}` di dalam template dipakai supaya tabel
//     fungsi hanya dibuat SEKALI per tipe, bukan tiap kali handle dibuat.
//   - Semua pointer fungsi HARUS punya signature yang sama persis.
//   - Kalau objek konkret butuh destructor khusus, taruh logikanya di
//     lambda destroy (misal menutup file).
//
// =============================================================================

// --- Tipe konkret: TIDAK turunan apa pun, cuma nama method yang sama ------
struct Lingkaran {
    double radius;
    double area() const { return 3.14159265358979323846 * radius * radius; }
    string label() const { return "Lingkaran"; }
};
struct Persegi {
    double sisi;
    double area() const { return sisi * sisi; }
    string label() const { return "Persegi"; }
};
struct Segitiga {
    double alas, tinggi;
    double area() const { return 0.5 * alas * tinggi; }
    string label() const { return "Segitiga"; }
};

// --- Handle type-erased: satu class, tanpa virtual, tanpa inheritance -----
class Bentuk {
public:
    // "vtable manual": kumpulan pointer ke fungsi dengan signature seragam.
    struct Ops {
        void*       (*clone)(const void* src);  // copy objek konkret
        void*       (*relocate)(void* src);     // move objek konkret
        void        (*destroy)(void* p);        // hapus objek konkret
        double      (*area)(const void* p);     // panggil .area()
        string (*label)(const void* p);    // panggil .label()
    };
    Bentuk() = default;

    // Fabrika: handle dari tipe konkret apa pun; T ditebak dari argumen,
    // jadi tidak perlu menyebut nama tipenya sama sekali.
    template <typename T>
    static Bentuk buat(T&& nilai) {
        using U = decay_t<T>;   // buang const & reference
        static const Ops ops = {
            [](const void* s) -> void* { return new U(*static_cast<const U*>(s)); },
            [](void* s) -> void* { return new U(move(*static_cast<U*>(s))); },
            [](void* p) { delete static_cast<const U*>(p); },
            [](const void* p) { return static_cast<const U*>(p)->area(); },
            [](const void* p) { return static_cast<const U*>(p)->label(); }
        };
        Bentuk b;
        b.data_ = new U(forward<T>(nilai));
        b.ops_  = &ops;
        return b;
    }

    // --- Copy: HARUS clone, bukan menyalin pointer mentah ---
    Bentuk(const Bentuk& o) : ops_(o.ops_) {
        if (ops_ && o.data_) data_ = ops_->clone(o.data_);
    }
    // --- Move: pindahkan objek, sumber jadi kosong ---
    Bentuk(Bentuk&& o) noexcept : ops_(o.ops_) {
        if (ops_ && o.data_) {
            data_ = ops_->relocate(o.data_);
            ops_->destroy(o.data_);   // sumber dibuang setelah dipindah
        }
        o.data_ = nullptr;
        o.ops_  = nullptr;
    }
    // Operator= (by-value: copy & move ditangani otomatis oleh ctor di atas)
    Bentuk& operator=(Bentuk o) { tukar(o); return *this; }
    void tukar(Bentuk& o) noexcept {
        swap(data_, o.data_);
        swap(ops_, o.ops_);
    }
    ~Bentuk() { if (data_ && ops_) ops_->destroy(data_); }

    // --- Operasi generik: di sinilah "tipe" benar-benar hilang ---
    double area() const { return (ops_ && data_) ? ops_->area(data_) : 0.0; }
    string label() const {
        return (ops_ && data_) ? ops_->label(data_) : string("(kosong)");
    }
    bool kosong() const { return data_ == nullptr; }

private:
    void*      data_ = nullptr;   // objek konkret
    const Ops* ops_  = nullptr;   // tabel fungsi
};

// =============================================================================
// BAGIAN 3 - std::function (TYPE ERASURE YANG SIAP PAKAI)
// =============================================================================
//
// std::function<R(Args...)> = pembungkus type-erased untuk FUNGSI.
//
//   using Fungsi = std::function<int(int, int)>;
//   Fungsi f = [](int a, int b) { return a + b; };
//   std::cout << f(2, 3);
//
// APA YANG DISIMPAN DI DALAMNYA? Bukan pointer fungsi mentah, tapi objek
// apa pun yang bisa dipanggil dengan signature itu: lambda, std::bind,
// function pointer, functor, bahkan std::function yang lain.
//
// KAPAN DIGUNAKAN?
//   - Callback: fungsi yang disimpan lalu dipanggil nanti.
//   - Handler event: tombol -> lambda berbeda per widget.
//   - Thread/task: std::thread menerima std::function sebagai entry point.
//   - Any-object API: parameter yang mau menerima "apa saja yang callable".
//
// BENTUK PENGGUNAAN:
//
//   1. LAMBDA LANGSUNG (paling umum)
//      auto f = [](int x) { return x * 2; };
//      std::function<int(int)> g = f;
//
//   2. DENGAN CAPTURE (menyimpan state)
//      int potong = 10;
//      auto f = [potong](int harga) { return harga - potong; };
//
//   3. std::bind (menggabungkan beberapa argumen)
//      std::bind(std::plus<int>(), 10, std::placeholders::_1)
//      -> artinya: panggil plus(10, x).
//
//   4. MENYIMPAN DI KONTENER
//      std::vector<std::function<void()>> daftarTugas;
//
// BATASAN PENTING:
//   - SATU SIGNATURE SAJA. std::function<void()> tidak bisa dipanggil dengan
//     argumen. Kalau butuh "bisa dipanggil dengan signature berbeda-beda",
//     itu tugasnya std::variant + std::visit (BAGIAN 5).
//   - OVERHEAD: std::function biasanya disimpan di heap (small buffer
//     optimization hanya memuat beberapa byte), jadi ada alokasi + call
//     indirek. Untuk hot path yang BENAR-BENAR kritis, pakai pointer fungsi
//     biasa atau templating.
//   - std::function itu sendiri adalah TYPE ERASURE: dia menyembunyikan tipe
//     asli dari lambda Anda di balik satu interface seragam.
//
// =============================================================================

// =============================================================================
// BAGIAN 4 - std::any + std::any_cast (SIMPAN TIPE APA PUN)
// =============================================================================
//
// std::any = kotak berisi nilai bertipe APA SAJA (sejak C++17).
//
//   std::any a = 42;
//   std::any b = std::string("halo");
//
//   std::any::has_value()  -> masih ada isinya?
//   std::any::type()       -> info tipe (std::type_index)
//
// MENGAMBIL ISINYA: std::any_cast
//
//   int n = std::any_cast<int>(a);        // melempar std::bad_any_cast
//                                         // kalau tipenya beda
//   double d = std::any_cast<double>(a);  // <- melempar exception!
//
//   std::any_cast<T>(any& a)       -> reference, T harus cocok
//   std::any_cast<T>(const any& a) -> const reference
//   std::any_cast<T>(any&& a)      ->&& untuk memindahkan keluar
//
// PENTING: any_cast<T> yang bermasalah bisa dicek dulu pakai type() atau
// any_cast<T>(&a) (versi pointer, mengembalikan nullptr kalau gagal):
//
//     if (auto* p = std::any_cast<int>(&a)) { ... }  // aman, tanpa exception
//
// KAPAN DIPAKAI:
//   - Konfigurasi / setting yang nilainya bisa beda tipe.
//   - Menyimpan hasil "sehari" tanpa perlu tahu tipenya (misal event bus).
//   - Plugin system yang menerima payload bebas.
//
// PERINGATAN:
//   - any_cast yang gagal melempar std::bad_any_cast. Selalu siapkan
//     try/catch atau pakai versi pointer.
//   - std::any TIDAK bisa menyimpan reference (hanya nilai). Untuk
//     reference, simpan pointer-nya.
//
// =============================================================================

// =============================================================================
// BAGIAN 5 - std::variant + std::visit (SATU DARI BEBERAPA TIPE)
// =============================================================================
//
// std::variant<T1, T2, ...> = nilai yang PASTI salah satu dari tipe-tipe
// yang DAFTAR (bebas, tapi tertutup - daftar tipenya diketahui compile time).
//
//   using Nilai = std::variant<int, double, std::string>;
//   Nilai n = 42;                    // sekarang berisi int
//   std::cout << std::get<int>(n);   // 42
//   std::cout << n.index();          // 0 -> indeks tipe aktif
//
// KENAPA LEBIH AMAN DARI std::any?
//   - Daftar tipenya TERTUTUP: std::any bisa jadi apa saja (bisa salah),
//     variant cuma bisa jadi salah satu dari daftar -> tidak mungkin salah.
//   - std::get dengan T yang salah melempar std::bad_variant_access.
//   - Ada std::get_if (versi pointer) untuk pengecekan aman.
//
// MENGUNJUKKAN ISI: std::visit
//
//   std::visit([](auto&& v) { std::cout << v << "\n"; }, n);
//
//   std::visit memanggil lambda dengan SESUAI tipe yang sedang aktif.
//   Kalau butuh penanganan berbeda per tipe, pakai helper "overloaded":
//
//     template <typename... Ts>
//     struct overloaded : Ts... { using Ts::operator()...; };
//     template <typename... Ts>
//     overloaded(Ts...) -> overloaded<Ts...>;
//
//   std::visit(overloaded(
//       [](int x)         { return "integer"; },
//       [](double x)      { return "pecahan"; },
//       [](std::string s) { return "teks"; }
//   ), n);
//
// KASUS KOSONG: std::monostate
//   Kalau variant perlu punya state "belum ada nilai", pakai
//   std::monostate sebagai alternative PERTAMA (default-nya):
//
//     using MaybeNilai = std::variant<std::monostate, int, double>;
//     MaybeNilai m;              // berisi monostate (kosong)
//     if (std::holds_alternative<int>(m)) { ... }
//
// CATATAN PENTING SOAL std::visit:
//   - Semua cabang lambda HARUS bisa menerima semua tipe alternative.
//     Pakai generic lambda (auto&&) untuk aman.
//   - std::visit melempar exception kalau ada cabang yang tidak cocok dengan
//     SEMUA alternative.
//
// PERBEDAAN RINGKAS std::any vs std::variant:
//
//   std::any     : daftar tipe BUKAN tertutup, cast gagal -> exception
//   std::variant : daftar tipe TERTUTUP, visit -> polymorphism tanpa virtual
//
// =============================================================================

// Helper "overloaded" untuk std::visit (idiom standar C++17).
template <typename... Ts>
struct overloaded : Ts... {
    using Ts::operator()...;
};
template <typename... Ts>
overloaded(Ts...) -> overloaded<Ts...>;

// =============================================================================
// BAGIAN 6 - TABEL PERBANDINGAN: KAPAN PAKAI YANG MANA?
// =============================================================================
//
//   +--------------+------------------+------------------+------------------+
//   | KRITERIA     | virtual function | type erasure      | std::function    |
//   |              | + inheritance    | buatan sendiri    |                  |
//   +--------------+------------------+------------------+------------------+
//   | Butuh base   | YA               | TIDAK             | TIDAK            |
//   | class        |                  |                  |                  |
//   +--------------+------------------+------------------+------------------+
//   | Biaya        | vptr per objek   | 1 ptr + 1 ptr fn | alokasi heap     |
//   | tambahan     | + vtable         | per objek        | + call indirek   |
//   +--------------+------------------+------------------+------------------+
//   | Bisa terima  | TIDAK (harus     | YA               | YA               |
//   | tipe apa saja| turunan)         | (tipe apa pun)   | (hanya 1 sign.)  |
//   +--------------+------------------+------------------+------------------+
//   | Error saat   | dynamic_cast    | saat runtime     | std::bad_*       |
//   | runtime      |                  | (callback sendiri)|                  |
//   +--------------+------------------+------------------+------------------+
//
//   +--------------+------------------+------------------+------------------+
//   | KRITERIA     | std::any         | std::variant     | CATATAN          |
//   +--------------+------------------+------------------+------------------+
//   | Tipe disimpan| APA SAJA (bebas) | DAFTAR TERTUTUP  | any = liar,      |
//   |              |                  |                  | variant = jujur  |
//   +--------------+------------------+------------------+------------------+
//   | Cara akses   | any_cast<T>()    | get<T>() /       |                  |
//   |              | (bisa gagal)     | visit()          |                  |
//   +--------------+------------------+------------------+------------------+
//   | Polymorphism | TIDAK (harus     | YA, via visit    |                  |
//   | runtime      | tulis sendiri)   | (tanpa virtual)  |                  |
//   +--------------+------------------+------------------+------------------+
//
// PILIHAN CEPAT:
//
//   - Butuh banyak turunan dengan perilaku dasar yang sama? -> INHERITANCE.
//   - Ingin menerima tipe yang TIDAK bisa Anda ubah? -> TYPE ERASURE.
//   - Hanya butuh "fungsi yang bisa dipanggil" (callback)? -> std::function.
//   - Nilai yang salah satu dari beberapa tipe & perlu visitor? -> std::variant.
//   - Nilai yang benar-benar tanpa batasan? -> std::any.
//
// CATATAN SOAL PERFORMA: Kadang "type erasure" yang paling MURAH justru
// std::function, karena implementasinya sudah dioptimasi (small buffer
// optimization). Type erasure buatan sendiri berguna kalau Anda butuh
// kontrol penuh.
//
// =============================================================================

// =============================================================================
// BAGIAN 7 - KASUS NYATA
// =============================================================================
//
// KASUS A: SISTEM PLUGIN / EVENT HANDLER DENGAN std::function
// --------------------------------------------------------------------------
//
// Ide: daftar "plugin" yang masing-masing punya nama dan cara memproses
// pesan. Tiap plugin didaftarkan sebagai lambda (atau fungsi) yang
// disembunyikan di balik std::function. Plugin bisa ditambah dari mana saja
// tanpa mengubah kelas inti.
//
//   struct Plugin {
//       std::string nama;
//       std::function<std::string(const std::string&)> proses;
//   };
//
// Perhatikan: "proses" bisa berupa lambda yang capturing state, std::bind,
// atau function pointer - semua seragam.
//
// KASUS B: COMMAND PATTERN DENGAN std::variant
// --------------------------------------------------------------------------
//
// Ide: sekumpulan perintah (Tambah, Hapus, Ubah) yang disimpan dalam satu
// wadah. Karena daftar perintahnya TERDAFTAR (tertutup), std::variant adalah
// pilihan paling tepat - TIDAK perlu virtual, TIDAK perlu any.
//
//   using Perintah = std::variant<PerintahTambah, PerintahHapus, ...>;
//   std::visit(overloaded( ... ), perintah);   // visitor memilih per perintah
//
// ALASAN DIPAKAI:
//   - Tidak ada alokasi memory per perintah (bukan pointer).
//   - Ukuran data jelas (variant = ukuran tipe terbesar + penanda).
//   - Tambah perintah baru = tambah satu alternative + satu cabang visit.
//
// =============================================================================

// --- KASUS A: registry plugin berbasis std::function ---
struct Plugin {
    string nama;
    function<string(const string&)> proses;
};

class PluginRegistry {
public:
    void daftar(Plugin p) { peta_[p.nama] = move(p); }
    bool jalankan(const string& n, const string& pesan) const {
        auto it = peta_.find(n);
        if (it == peta_.end()) return false;
        cout << "   [plugin " << it->first << "] "
                  << it->second.proses(pesan) << "\n";
        return true;
    }
    size_t jumlah() const { return peta_.size(); }
private:
    map<string, Plugin> peta_;
};

// --- KASUS B: command pattern berbasis std::variant ---
struct PerintahTambah { string nama; int harga; };
struct PerintahHapus { string nama; };
struct PerintahUbah  { string nama; int hargaBaru; };

using Perintah = variant<PerintahTambah, PerintahHapus, PerintahUbah>;

string jalankanPerintah(const Perintah& p) {
    return visit(overloaded(
        [](const PerintahTambah& c) {
            return "Tambah '" + c.nama + "' Rp " + to_string(c.harga);
        },
        [](const PerintahHapus& c) { return "Hapus '" + c.nama + "'"; },
        [](const PerintahUbah& c) {
            return "Ubah '" + c.nama + "' -> Rp " + to_string(c.hargaBaru);
        }
    ), p);
}

// --- Cara klasik, untuk perbandingan di LATIHAN 1 ---
struct BentukVirtual {
    virtual ~BentukVirtual() = default;
    virtual double luas() const = 0;
    virtual string label() const = 0;
};
struct LingkaranV : BentukVirtual {
    double r;
    explicit LingkaranV(double radius) : r(radius) {}
    double luas() const override { return 3.14159265358979323846 * r * r; }
    string label() const override { return "Lingkaran"; }
};
struct PersegiV : BentukVirtual {
    double s;
    explicit PersegiV(double sisi) : s(sisi) {}
    double luas() const override { return s * s; }
    string label() const override { return "Persegi"; }
};

// =============================================================================
// MAIN
// =============================================================================
int main() {
    // -------------------------------------------------------------------------
    // 1. MASALAH: HARUS SATU BASE CLASS YANG SAMA
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Keterbatasan inheritance ===\n";
    vector<BentukVirtual*> warisan = {new LingkaranV{3.0}, new PersegiV{4.0}};
    cout << "   Cara klasik, semua turunan base yang sama:\n";
    for (auto* b : warisan) {
        cout << "     " << b->label() << " luas = " << b->luas() << "\n";
    }
    for (auto* b : warisan) delete b;   // base virtual -> delete aman
    cout << "   Type erasure: base class itu DISEMBUNYIKAN.\n\n";

    // -------------------------------------------------------------------------
    // 2. TYPE ERASURE BUATAN SENDIRI
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 2: Type erasure buatan sendiri ===\n";
    Bentuk lk = Bentuk::buat(Lingkaran{3.0});
    Bentuk pg = Bentuk::buat(Persegi{4.0});
    Bentuk sg = Bentuk::buat(Segitiga{6.0, 4.0});
    vector<Bentuk> daftar = {lk, pg, sg};

    double total = 0.0;
    for (const auto& b : daftar) {
        cout << "   " << left << setw(12) << b.label()
                  << " luas = " << fixed << setprecision(2)
                  << setw(8) << b.area() << "\n";
        total += b.area();
    }
    cout << "   TOTAL LUAS : " << total << "\n\n";

    // Copy & move diuji: jangan sampai double free.
    Bentuk salinan = lk;
    cout << "   Salinan (copy) : " << salinan.label()
              << " luas = " << salinan.area() << "\n";
    Bentuk pinda(move(daftar[0]));   // move constructor
    cout << "   Pinda (move)   : " << pinda.label()
              << " luas = " << pinda.area() << "\n";
    cout << "   Asal setelah move: " << daftar[0].label()
              << " (kosong? " << (daftar[0].kosong() ? "ya" : "tidak") << ")\n\n";

    // -------------------------------------------------------------------------
    // 3. std::function
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 3: std::function ===\n";
    function<int(int, int)> operasi = [](int a, int b) { return a + b; };
    cout << "   5 + 3 = " << operasi(5, 3) << "\n";

    int potong = 1000;
    function<int(int)> hargaAkhir = [potong](int harga) {
        return harga - potong;
    };
    cout << "   Harga 50000 - diskon " << potong << " = "
              << hargaAkhir(50000) << "\n";

    function<int(int)> plusSepuluh =
        bind(plus<int>(), 10, placeholders::_1);
    cout << "   std::bind: x + 10, untuk x=5 -> " << plusSepuluh(5) << "\n\n";

    // -------------------------------------------------------------------------
    // 4. std::any + std::any_cast
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 4: std::any + any_cast ===\n";
    any a = 42;
    any b = string("halo");
    any kosong;
    cout << "   a (int)    = " << any_cast<int>(a) << "\n";
    cout << "   b (string) = " << any_cast<string>(b) << "\n";
    cout << "   kosong punya nilai? "
              << (kosong.has_value() ? "ya" : "tidak") << "\n";

    try {
        any_cast<double>(a);
        cout << "   (tidak akan sampai sini)\n";
    } catch (const bad_any_cast& e) {
        cout << "   any_cast<double>(a) gagal: " << e.what() << "\n";
    }
    if (auto* p = any_cast<int>(&a)) {
        cout << "   any_cast<int>(&a) aman -> " << *p << "\n";
    }
    cout << "\n";

    // -------------------------------------------------------------------------
    // 5. std::variant + std::visit + overloaded
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 5: std::variant + std::visit ===\n";
    using Nilai = variant<int, double, string>;
    vector<Nilai> nilai = {1, 2.5, string("tiga"), 4, 5.5};

    for (const auto& n : nilai) {
        string jenis = visit(overloaded(
            [](int)                { return "int"; },
            [](double)             { return "double"; },
            [](const string&) { return "string"; }
        ), n);
        cout << "   index " << n.index() << " -> " << jenis << "\n";
    }
    cout << "   Nilai yang tersimpan:\n";
    for (const auto& n : nilai) {
        visit([](auto&& v) { cout << "     - " << v << "\n"; }, n);
    }

    using Maybe = variant<monostate, int, double>;
    Maybe m;   // default = monostate (kosong)
    cout << "   Maybe kosong? "
              << (holds_alternative<monostate>(m) ? "ya" : "tidak")
              << "\n";
    m = 7;    // sekarang berisi int
    cout << "   Setelah diisi, index = " << m.index() << "\n\n";

    // -------------------------------------------------------------------------
    // 6. RINGKASAN PERBANDINGAN
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 6: Ringkasan perbandingan ===\n";
    cout << "   inheritance+virtual : butuh base class, biaya vptr\n";
    cout << "   type erasure buatan  : tanpa base class, 1 ptr fn\n";
    cout << "   std::function        : 1 signature, untuk callback\n";
    cout << "   std::variant         : daftar tipe tertutup + visit\n";
    cout << "   std::any             : tipe apa pun, cast bisa gagal\n\n";

    // -------------------------------------------------------------------------
    // 7. KASUS NYATA A: SISTEM PLUGIN DENGAN std::function
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 7: Sistem plugin (std::function) ===\n";
    PluginRegistry registry;
    int penghitung = 0;

    registry.daftar(Plugin{"uppercase", [](const string& s) {
        string out = s;
        for (auto& ch : out) {
            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        }
        return "hasil: " + out;
    }});
    registry.daftar(Plugin{"hitung", [&penghitung](const string& s) {
        ++penghitung;
        return "dipanggil ke-" + to_string(penghitung) +
               " dengan input \"" + s + "\"";
    }});
    registry.daftar(Plugin{"gabung", bind(
        [](const string& a, const string& b) { return a + "|" + b; },
        placeholders::_1, string("akhir"))});

    cout << "   Plugin terdaftar: " << registry.jumlah() << "\n";
    registry.jalankan("uppercase", "halo");
    registry.jalankan("hitung", "data");
    registry.jalankan("hitung", "data lagi");
    registry.jalankan("gabung", "awal");
    cout << "   Plugin 'tidakada' -> "
              << (registry.jalankan("tidakada", "x") ? "dijalankan"
                                                     : "tidak ditemukan")
              << "\n\n";

    // -------------------------------------------------------------------------
    // 8. KASUS NYATA B: COMMAND PATTERN DENGAN std::variant
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 8: Command pattern (std::variant) ===\n";
    vector<Perintah> antrean = {
        PerintahTambah{"Buku", 55000},
        PerintahHapus{"Pensil"},
        PerintahUbah{"Buku", 49000},
        PerintahTambah{"Penghapus", 12000}
    };
    for (const auto& p : antrean) {
        cout << "   " << jalankanPerintah(p) << "\n";
    }
    cout << "   Total perintah: " << antrean.size() << "\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Tambahkan tipe konkret BARU (misal "Elips") ke type erasure buatan
//      sendiri TANPA menyentuh class Bentuk sama sekali, lalu buktikan
//      vector<Bentuk> tetap bisa memuatnya.
//   2. Buat "penghitungEvent" berbasis std::function yang menerima callback
//      opsional: kalau callback diberikan, hasilnya dikirim ke sana; kalau
//      tidak, hasilnya cukup dicetak. Buktikan bedanya dengan dua pemanggilan.
//   3. Gunakan std::any untuk membuat "konfigurasi program" yang isinya
//      campuran int, double, string, dan bool, lalu buat fungsi
//      tampilkanKonfigurasi() yang aman (try/catch) saat casting.
//   4. Buat std::variant<Angka, Teks> untuk merepresentasikan "nilai sel"
//      spreadsheet (angka atau teks), lalu pakai std::visit untuk menjumlahkan
//      hanya sel angka dan menghitung panjang sel teks.
//   5. Tambahkan perintah baru "PerintahCetak" ke command pattern, dan
//      buktikan bahwa menambah perintah cukup SATU alternative variant +
//      SATU cabang overloaded, tanpa perlu virtual function sama sekali.
//   6. Bandingkan sizeof dan waktu eksekusi antara vector<Bentuk> (type
//      erasure), vector<std::function<void()>>, dan vector<std::variant<...>>,
//      lalu tulis kesimpulan mana yang paling hemat untuk kasus Anda.
//   7. Implementasikan std::visit untuk std::variant<PerintahTambah,
//      PerintahHapus, PerintahUbah, std::monostate> di mana monostate berarti
//      "perintah kosong yang diabaikan", lalu buktikan perintah kosong itu
//      diabaikan tanpa error.
// =============================================================================
