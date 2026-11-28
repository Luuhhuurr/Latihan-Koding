// =============================================================================
// MATERI 60 - DEDUCING THIS (EXPLICIT OBJECT PARAMETER, C++23)  *** MATERI INTI ***
// =============================================================================
//
// MASALAH APA YANG DIPECAHKAN?
//
// Di C++ sebelum C++23, "this" di dalam member function SELALU bertipe
// penunjuk ke class-nya sendiri, dan const/ref-qualifier ditulis di
// BELAKANG fungsi:
//
//     struct Kotak {
//         int isi;
//         int&       ambil()       &  { return isi; }
//         const int& ambil() const &  { return isi; }
//         int&&      ambil()       && { return std::move(isi); }
//     };
//
// Tiga salinan kode untuk satu perilaku yang isinya sama. Belum lagi CRTP
// (materi 47) yang butuh static_cast<Derived*>(this) di mana-mana.
//
// C++23 memberi fitur "explicit object parameter" (nama populernya
// DEDUCING THIS): parameter pertama boleh berupa `this` eksplisit dengan
// tipe yang dideduksi, misalnya:
//
//     struct Kotak {
//         int isi;
//         decltype(auto) ambil(this auto&& self) {
//             return (std::forward<decltype(self)>(self).isi);
//         }
//     };
//
// Satu fungsi. Tipe `self` otomatis menyesuaikan apakah objeknya
// lvalue/rvalue/const. Itulah "deducing this".
//
// SINTAKS & ATURAN
//   - Tulis `this` sebagai parameter PERTAMA di dalam tanda ().
//   - Boleh `this Self&`, `this const Self&`, `this auto&&`, template.
//   - Fungsi TIDAK boleh punya const/ref qualifier lagi (constness lewat
//     tipe parameter this).
//   - Fungsi tidak boleh static, tidak boleh virtual.
//   - Pemanggilan TETAP `obj.f(args)`, BUKAN `f(obj, args)`.
//   - `this` tidak bisa diambil alamatnya seperti pointer biasa di dalam
//     fungsi; pakai parameter `self` itu.
//
// KAPAN BERGUNA?
//   1. Menghilangkan boilerplate CRTP (static polymorphism tanpa cast).
//   2. Satu fungsi untuk const & non-const (getter perfect-forwarding).
//   3. Lambda rekursif tanpa std::function (hemat alokasi).
//   4. Mixin yang tahu tipe turunannya tanpa template cast.
//   5. Fluent builder yang mempertahankan value category.
//
// STATUS: C++23. GCC 14+ mendukung. File ini butuh -std=c++23.
//
// PETA FILE:
//   BAGIAN 1 dari CRTP ke deducing this
//   BAGIAN 2 getter perfect forwarding
//   BAGIAN 3 static polymorphism tanpa CRTP
//   BAGIAN 4 overload berdasarkan value category
//   BAGIAN 5 lambda rekursif
//   BAGIAN 6 mixin & fluent builder
//   BAGIAN 7 tabel & jebakan
//   BAGIAN 8 demo: ekspresi matematika sederhana
// =============================================================================

#include <concepts>
#include <iomanip>
#include <iostream>
#include <memory>
#include <print>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// BAGIAN 1 - DARI CRTP KE DEDUCING THIS
// =============================================================================
//
// CRTP (Curiously Recurring Template Pattern) - materi 47:
//
//     template <class D>
//     struct CounterCrtp {
//         int nilai = 0;
//         D& tambah() {
//             ++static_cast<D*>(this)->nilai;  // cast manual, rawan salah
//             return *static_cast<D*>(this);
//         }
//     };
//     struct Hitungan : CounterCrtp<Hitungan> {};
//
// Dengan deducing this, cast-nya hilang dan tipe turunan dideduksi:

template <class D>
struct CounterMixin {
    int nilai = 0;

    // self bertipe D& (atau D&&), bukan CounterMixin&.
    // self bertipe D& (tipe turunan), jadi tidak perlu static_cast.
    D& tambah(this D& self, int n = 1) {
        self.nilai += n;
        return self;
    }

    int baca(this const D& self) {
        return self.nilai;
    }
};

struct Hitungan : CounterMixin<Hitungan> {};

void demoCrtp() {
    cout << "=== BAGIAN 1: pengganti CRTP ===\n";

    Hitungan h;
    h.tambah().tambah(5).tambah(10);
    cout << "  nilai akhir = " << h.baca() << "\n";

    // Perhatikan: tambah() mengembalikan Hitungan&, jadi bisa dirantai.
    // Tidak ada static_cast di kode mixin.
}

// =============================================================================
// BAGIAN 2 - GETTER PERFECT FORWARDING (SATU FUNGSI UNTUK SEMUA)
// =============================================================================
//
// Sebelum C++23, getter yang benar untuk lvalue, const lvalue, dan rvalue
// butuh 3-4 deklarasi. Sekarang cukup satu:
//
//     decltype(auto) ambil(this auto&& self) {
//         return (std::forward<decltype(self)>(self).data);
//     }
//
// Kenapa `decltype(auto)` dan kurung kurawal ganda?
//   - `decltype(auto)` mempertahankan referensi (tidak meluruh jadi nilai).
//   - `(expr)` dengan tanda kurung membuat decltype melihat "lvalue
//     expression" sehingga referensinya tidak hilang.
//
// std::forward<decltype(self)>(self) memakai aturan reference collapsing:
//   self bertipe Kotak&       -> tetap lvalue
//   self bertipe const Kotak& -> tetap const lvalue
//   self bertipe Kotak        -> jadi rvalue (karena parameter by value
//                                di sini sebenarnya `auto&&` = forwarding ref)

struct Kotak {
    string isi = "hadiah";

    // self otomatis menyesuaikan: lvalue, const lvalue, atau rvalue.
    decltype(auto) ambil(this auto&& self) {
        return (forward<decltype(self)>(self).isi);   // pertahankan referensi
    }

    // Versi aman untuk pemula: selalu mengembalikan salinan.
    string salin(this const Kotak& self) {
        return self.isi;
    }
};

void demoGetter() {
    cout << "\n=== BAGIAN 2: getter perfect forwarding ===\n";

    Kotak k;
    k.isi = "buku";

    // 1. Objek lvalue -> dapat string&
    auto& ref = k.ambil();
    ref = "buku baru";
    cout << "  setelah ubah lewat ref: " << k.isi << "\n";

    // 2. Objek const -> dapat const string&
    const Kotak& ck = k;
    static_assert(is_same_v<decltype(ck.ambil()), const string&>);
    cout << "  dari const: " << ck.ambil() << "\n";

    // 3. Objek rvalue -> dapat string&& ; pindahkan isinya.
    Kotak sementara;
    sementara.isi = "sementara";
    string pindah = move(sementara).ambil();
    cout << "  dipindah dari rvalue: " << pindah << "\n";

    // JANGAN simpan referensi hasil dari objek rvalue:
    //   auto&& bahaya = Kotak{}.ambil();   // dangling!
}

// =============================================================================
// BAGIAN 3 - STATIC POLYMORPHISM TANPA CRTP
// =============================================================================
//
// Kita ingin satu fungsi generik yang memanggil method milik tipe turunan,
// tanpa virtual dan tanpa static_cast.
//
// Syaratnya: method di base/mixin menerima `this D&`, sehingga tipe
// konkretnya dideduksi dari pemanggilan.

template <class D>
struct BentukMixin {
    double luas(this const D& self) {
        return self.luasImpl();
    }

    string nama(this const D& self) {
        return self.namaImpl();
    }

    void cetak(this const D& self) {
        println("  {:<10} luas = {:.2f}", self.nama(), self.luas());
    }
};

struct Lingkaran : BentukMixin<Lingkaran> {
    double r = 0.0;
    explicit Lingkaran(double rr) : r(rr) {}
    double luasImpl() const { return 3.141592653589793 * r * r; }
    string namaImpl() const { return "Lingkaran"; }
};

struct Persegi : BentukMixin<Persegi> {
    double s = 0.0;
    explicit Persegi(double ss) : s(ss) {}
    double luasImpl() const { return s * s; }
    string namaImpl() const { return "Persegi"; }
};

struct Segitiga : BentukMixin<Segitiga> {
    double alas = 0.0, tinggi = 0.0;
    Segitiga(double a, double t) : alas(a), tinggi(t) {}
    double luasImpl() const { return 0.5 * alas * tinggi; }
    string namaImpl() const { return "Segitiga"; }
};

// Fungsi generik yang hanya butuh `cetak()`.
template <class T>
concept PunyaCetak = requires(const T& t) { t.cetak(); };

void cetakSemua(PunyaCetak auto const&... bentuk) {
    (bentuk.cetak(), ...);   // fold expression (materi 48)
}

void demoStatis() {
    cout << "\n=== BAGIAN 3: static polymorphism ===\n";

    Lingkaran l{2.0};
    Persegi p{3.0};
    Segitiga s{4.0, 5.0};

    cetakSemua(l, p, s);

    // Tidak ada vtable. Semua resolusi saat compile.
    static_assert(sizeof(Lingkaran) == sizeof(double));
}

// =============================================================================
// BAGIAN 4 - OVERLOAD BERDASARKAN VALUE CATEGORY
// =============================================================================
//
// Dengan explicit object parameter, kita bisa menulis beberapa overload
// yang membedakan lvalue / const lvalue / rvalue TANPA ref-qualifier:
//
//     void proses(this Data& self);
//     void proses(this const Data& self);
//     void proses(this Data&& self);
//
// Overload resolution memilih yang paling cocok, sama seperti fungsi biasa
// dengan parameter referensi.
//
// PERHATIAN: tidak boleh mencampur member function cara lama dan explicit
// object untuk nama yang sama pada class yang sama (bisa ambigu).

struct Data {
    string isi = "data";

    // Overload dipilih otomatis berdasarkan kategori objek pemanggil.
    void proses(this Data& self) {
        cout << "  proses(lvalue)       : " << self.isi << "\n";
    }

    void proses(this const Data& self) {
        cout << "  proses(const lvalue) : " << self.isi << "\n";
    }

    void proses(this Data&& self) {
        cout << "  proses(rvalue)       : " << self.isi
                  << " (boleh dipindah)\n";
        string diambil = move(self.isi);
        cout << "    isi dipindah: " << diambil << "\n";
    }
};

void demoKategori() {
    cout << "\n=== BAGIAN 4: overload value category ===\n";

    Data d;
    d.proses();                 // lvalue

    const Data cd;
    cd.proses();                // const lvalue

    Data{}.proses();            // rvalue (temporary)
    move(d).proses();      // rvalue (xvalue)
}

// =============================================================================
// BAGIAN 5 - LAMBDA REKURSIF TANPA std::function
// =============================================================================
//
// Sebelum C++23, lambda rekursif butuh:
//   - std::function (alokasi / type erasure, lambat), atau
//   - trik Y-combinator dengan auto self di parameter (verbose).
//
// Dengan deducing this, lambda bisa menerima dirinya sendiri:
//
//     auto fib = [](this auto const& self, int n) -> long long {
//         return n < 2 ? n : self(n - 1) + self(n - 2);
//     };
//
// `this auto const& self` membuat lambda memiliki operator() dengan
// explicit object parameter. Hasilnya: rekursi tanpa alokasi dinamis.

void demoRekursif() {
    cout << "\n=== BAGIAN 5: lambda rekursif ===\n";

    // Fibonacci
    // `this auto const& self` = lambda menerima dirinya sendiri.
    auto fib = [](this auto const& self, int n) -> long long {
        return n < 2 ? n : self(n - 1) + self(n - 2);
    };
    cout << "  fib(10) = " << fib(10) << "\n";
    cout << "  fib(20) = " << fib(20) << "\n";

    // Faktorial
    auto faktorial = [](this auto const& self, int n) -> long long {
        return n <= 1 ? 1 : n * self(n - 1);
    };
    cout << "  faktorial(6) = " << faktorial(6) << "\n";

    // Rekursi pada struktur: jumlah elemen vector bersarang.
    using Bersarang = vector<vector<int>>;
    auto jumlahSemua = [](this auto const& self, const Bersarang& v) -> int {
        int total = 0;
        for (const auto& inner : v) {
            for (int x : inner) total += x;
            (void)self;   // contoh: self tersedia kalau butuh rekursi
        }
        return total;
    };
    Bersarang data{{1, 2}, {3}, {4, 5, 6}};
    cout << "  jumlah bersarang = " << jumlahSemua(data) << "\n";

    // CATATAN: `this auto const& self` TIDAK membuat lambda bisa dipanggil
    // sebagai fungsi bebas `self(...)` dari luar. Di dalam lambda, self
    // adalah objek lambda itu sendiri.
}

// =============================================================================
// BAGIAN 6 - MIXIN & FLUENT BUILDER
// =============================================================================
//
// Mixin "hitung jumlah pemanggilan" yang bekerja untuk tipe apa pun:
//
//     template<class D>
//     struct LogMixin {
//         static inline int jumlah = 0;
//         void log(this const D& self, std::string_view aksi) {
//             ++jumlah;
//             std::println("  [{}] {}", self.tag(), aksi);
//         }
//     };
//
// Fluent builder yang mengembalikan referensi sesuai value category:
//   auto&& dengan(this auto&& self, ...) {
//       ...
//       return std::forward<decltype(self)>(self);
//   }
//
// Kalau dipanggil pada rvalue, hasilnya rvalue -> bisa dirantai lalu
// dipindah. Kalau lvalue, hasilnya lvalue -> tidak menyalin.

template <class D>
struct LogMixin {
    static inline int jumlahPanggilan = 0;

    void log(this const D& self, string_view aksi) {
        ++jumlahPanggilan;
        println("  [{:<8}] {}", self.tag(), aksi);
    }
};

struct Pesanan : LogMixin<Pesanan> {
    string id;
    vector<string> item;

    string tag() const { return id; }

    // Fluent setter: satu fungsi untuk lvalue & rvalue.
    // auto&& + forward menjaga objek tidak disalin.
    auto&& denganId(this auto&& self, string v) {
        forward<decltype(self)>(self).id = move(v);
        return forward<decltype(self)>(self);
    }

    auto&& tambahItem(this auto&& self, string v) {
        forward<decltype(self)>(self).item.push_back(move(v));
        return forward<decltype(self)>(self);
    }

    // Method biasa yang memakai mixin.
    void konfirmasi() const {
        println("  pesanan {}: {} item", id, item.size());
    }
};

void demoMixin() {
    cout << "\n=== BAGIAN 6: mixin & fluent builder ===\n";

    Pesanan p;
    p.denganId("INV-001").tambahItem("buku").tambahItem("pulpen");
    p.log("dibuat");
    p.konfirmasi();

    // Rantai pada temporary (rvalue) juga aman.
    auto pesananBaru = Pesanan{}
        .denganId("INV-002")
        .tambahItem("tas")
        .tambahItem("sepatu");
    pesananBaru.log("dibuat");
    pesananBaru.konfirmasi();

    cout << "  total log = " << LogMixin<Pesanan>::jumlahPanggilan << "\n";

    // JANGAN kembalikan auto&& dari self lalu simpan melebihi umur objek:
    //   auto&& rusak = Pesanan{}.denganId("X");   // dangling
}

// =============================================================================
// BAGIAN 7 - TABEL & JEBAKAN
// =============================================================================
//
//   +---------------------+--------------------------+---------------------+
//   |                     | CRTP                     | deducing this       |
//   +---------------------+--------------------------+---------------------+
//   | Butuh template base | ya                       | ya (untuk mixin)    |
//   | static_cast manual  | YA                       | TIDAK               |
//   | Overload const/ref  | duplikasi fungsi         | satu fungsi         |
//   | Lambda rekursif     | tidak relevan            | ya, tanpa alokasi   |
//   | Virtual?            | tidak                    | TIDAK (tetap statis)|
//   | Ukuran objek        | kosong (EBO)             | kosong              |
//   | Compiler support    | C++98+                   | C++23 / GCC 14+     |
//   +---------------------+--------------------------+---------------------+
//
// JEBAKAN:
//  1. TIDAK BISA VIRTUAL. Deducing this adalah alat compile-time, bukan
//     pengganti polymorphism runtime. Untuk runtime tetap pakai virtual.
//  2. CONST/REF QUALIFIER DI BELAKANG FUNGSI DILARANG bila ada parameter
//     this eksplisit. Contoh SALAH:
//         void f(this auto&) const;       // error
//         void f(this auto&) &;           // error
//     Tulis const/& pada tipe self.
//  3. PEMANGGILAN TETAP obj.f(), bukan f(obj). Parameter self bukan
//     parameter biasa.
//  4. JANGAN SIMPAN auto&& HASIL DARI RValue. Referensi bisa dangling.
//  5. MIXIN HARUS TAHU TIPE TURUNAN. Kalau self bertipe base, method
//     turunan tidak terlihat. Pastikan mixin di-instantiate dengan D
//     yang benar (seperti CRTP).
//  6. OVERLOAD CAMPURAN. Jangan buat `void f()` biasa dan
//     `void f(this auto&)` dengan nama sama di class yang sama; aturannya
//     bisa membingungkan.
//  7. `this auto` vs `this auto&&`.
//     - `this auto`    -> self bertipe nilai (salinan) untuk lvalue?
//       Sebenarnya parameter ini mengikuti aturan by-value: menyalin objek.
//     - `this auto&&`  -> forwarding reference, paling umum untuk generic.
//     Gunakan `this auto&&` atau `this D&` secara sadar.
//  8. UMUR OBJEK. Karena bisa mengembalikan referensi, disiplin umur objek
//     tetap tanggung jawabmu. Compiler tidak selalu menangkap dangling.

// =============================================================================
// BAGIAN 8 - DEMO: EKSPRESI MATEMATIKA SEDERHANA
// =============================================================================
//
// Kita bangun "node" ekspresi tanpa virtual, memakai deducing this untuk
// evaluasi. Setiap node punya method eval() yang menerima this konkret.
//
// Ini menunjukkan static polymorphism pada struktur data heterogen
// (variant) tanpa vtable.

struct Angka {
    double nilai;
    double eval(this const Angka& self) { return self.nilai; }
    string teks(this const Angka& self) {
        return to_string(static_cast<int>(self.nilai));
    }
};

struct Tambah {
    double kiri;
    double kanan;
    double eval(this const Tambah& self) { return self.kiri + self.kanan; }
    string teks(this const Tambah& self) {
        return "(" + to_string(static_cast<int>(self.kiri)) + " + " +
               to_string(static_cast<int>(self.kanan)) + ")";
    }
};

struct Kali {
    double kiri;
    double kanan;
    double eval(this const Kali& self) { return self.kiri * self.kanan; }
    string teks(this const Kali& self) {
        return "(" + to_string(static_cast<int>(self.kiri)) + " * " +
               to_string(static_cast<int>(self.kanan)) + ")";
    }
};

// Fungsi generik: bekerja untuk semua node di atas.
template <class Node>
concept NodeEkspresi = requires(const Node& n) {
    { n.eval() } -> convertible_to<double>;
    { n.teks() } -> convertible_to<string>;
};

void demoEkspresi() {
    cout << "\n=== BAGIAN 8: demo ekspresi ===\n";

    Angka a{6.0};
    Angka b{7.0};
    Tambah t{a.eval() + 1.0, b.eval()};
    Kali k{t.eval(), 2.0};

    auto laporkan = [](const NodeEkspresi auto& n) {
        println("  {} = {}", n.teks(), n.eval());
    };

    laporkan(a);
    laporkan(t);
    laporkan(k);

    // Semua resolusi statis. Tidak ada virtual, tidak ada pointer.
    static_assert(NodeEkspresi<Angka>);
    static_assert(NodeEkspresi<Tambah>);
    static_assert(NodeEkspresi<Kali>);
}

// =============================================================================
// MAIN
// =============================================================================
int main() {
    cout << "=============================================\n";
    cout << " MATERI 60 - Deducing this (C++23)\n";
    cout << "=============================================\n\n";

    demoCrtp();
    demoGetter();
    demoStatis();
    demoKategori();
    demoRekursif();
    demoMixin();
    demoEkspresi();

    cout << "\n=============================================\n";
    cout << " SELESAI. Kerjakan blok LATIHAN di bawah.\n";
    cout << "=============================================\n";
    return 0;
}

// =============================================================================
// LATIHAN
// =============================================================================
//  1. Tulis struct `Penghitung` dengan satu method `tambah(this auto&& self)`
//     yang menambah 1 dan mengembalikan self, lalu rantai 5 kali. Cetak hasil.
//  2. Buat getter `nama()` dengan deducing this yang mengembalikan referensi
//     sesuai const/ref. Uji dengan static_assert untuk ketiga kategori.
//  3. Ganti salah satu class CRTP di materi 47 memakai deducing this.
//     Bandingkan jumlah baris dan static_cast yang hilang.
//  4. Buat lambda rekursif untuk menghitung gcd(a, b) memakai Euclid.
//  5. Buat mixin `SerializeMixin<D>` dengan method `toJson(this const D&)`
//     yang memakai `self.toJsonImpl()`. Terapkan pada struct Mahasiswa.
//  6. Implementasikan overload `cetak(this T&)`, `cetak(this const T&)`, dan
//     `cetak(this T&&)` untuk struct `Dokumen`, lalu panggil ketiganya.
//  7. Tantangan: buat fluent builder `QueryBuilder` dengan method
//     `select`, `from`, `where` yang semuanya memakai `this auto&&`. Hasil
//     akhirnya bisa dirantai dan dipindah tanpa salinan.
//  8. Diskusi: kapan CRTP masih lebih baik daripada deducing this?
//     (petunjuk: compiler lama, library yang harus C++17, dukungan tooling)
// =============================================================================
