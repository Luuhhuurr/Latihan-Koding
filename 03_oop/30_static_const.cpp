// =============================================================================
// MATERI 30 - STATIC MEMBER, CONST MEMBER, DAN MUTABLE
// =============================================================================
//
// 1. STATIC MEMBER VARIABLE
//    - Milik CLASS, bukan milik objek
//    - Hanya ada SATU salinan untuk semua objek
//    - Dib Sharing antar objek
//    - Harus didefinisikan DI LUAR class (tidak boleh inline di C++11 ke bawah,
//      boleh inline di C++17 dengan `inline static`)
//    - Dipakai untuk: counter, konfigurasi global, cache
//
// 2. STATIC MEMBER FUNCTION
//    - Milik CLASS, dipanggil via NamaClass::fungsi()
//    - TIDAK punya akses ke this -> tidak bisa memakai member non-static
//    - Bisa dipanggil dari objek juga: obj.fungsi()
//
// 3. CONST MEMBER FUNCTION
//    - Method yang tidak mengubah state objek
//    - Ditandai `const` setelah tanda kurung: `int getX() const`
//    - Hanya bisa memanggil method lain yang juga const
//    - WAJIB pada getter
//
// 4. CONST MEMBER VARIABLE
//    - Member yang nilainya tidak bisa diubah setelah inisialisasi
//    - Harus diinisialisasi di constructor (init list)
//
// 5. MUTABLE
//    - Satu-satunya cara mengubah member non-const di dalam method const
//    - Untuk cache/lazy initialization
//
// CATATAN PENTING:
//   - Method const bisa dipanggil pada objek non-const (tapi bukan sebaliknya)
//   - Semua member yang dipakai di method const sebaiknya di-declare const
//
// =============================================================================

#include <iostream>
#include <string>
#include <vector>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// 1. STATIC MEMBER VARIABLE & FUNCTION
// =============================================================================
class PenghitungProduk {
private:
    string nama;
    int stok;

    static int totalProduk;           // <-- STATIC: satu salinan untuk semua
    static int instances;

public:
    PenghitungProduk(const string& n, int s) : nama(n), stok(s) {
        totalProduk++;
        instances++;
        cout << "  [Ctor] Produk '" << nama << "' dibuat (total produk: "
                  << totalProduk << ")\n";
    }

    ~PenghitungProduk() {
        instances--;
        cout << "  [Dtor] Produk '" << nama << "' dihapus\n";
    }

    // Method static - tidak punya `this`
    static int getTotalProduk() {
        return totalProduk;
    }

    static int getInstances() {
        return instances;
    }

    // Method static yang memakai member static
    static void resetCounter() {
        totalProduk = 0;
    }

    // Method static bisa dipanggil dari method non-static
    void tampilkan() const {
        cout << "  '" << nama << "' stok=" << stok
                  << " | total produk = " << totalProduk << "\n";
    }
};

int PenghitungProduk::totalProduk = 0;    // definisi di luar class
int PenghitungProduk::instances = 0;

// =============================================================================
// 2. CONST MEMBER FUNCTION & CONST MEMBER VARIABLE
// =============================================================================
class Persegi {
private:
    const double sisi;             // const member: tidak bisa diubah
    mutable double luasCache;      // mutable: bisa diubah di method const

public:
    explicit Persegi(double s) : sisi(s), luasCache(0.0) {}

    // Method const - tidak mengubah state objek
    double getSisi() const {
        return sisi;
    }

    // Method const yang memakai member mutable (lazy cache)
    double hitungLuas() const {
        if (luasCache == 0.0) {
            luasCache = sisi * sisi;    // mutasi cache (wajib mutable)
            cout << "    (luas dihitung ulang)\n";
        }
        return luasCache;
    }

    // Method const yang memanggil method const lain
    bool lebihBesarDari(const Persegi& lain) const {
        return sisi > lain.sisi;
    }

    // Method NON-const (bisa mengubah objek)
    void setSisi(double baru) {
        // sisi = baru;              // ERROR: sisi itu const
        (void)baru;
        cout << "    (sisi bersifat const, tidak bisa diubah)\n";
    }
};

// =============================================================================
// 3. CLASS DENGAN METHOD STATIC UNTUK UTILITAS (TANPA OBJEK)
// =============================================================================
class Matematika {
public:
    static constexpr double PI = 3.14159265358979323846;

    static double lingkaran(double radius) {
        return PI * radius * radius;
    }

    static double segitiga(double alas, double tinggi) {
        return 0.5 * alas * tinggi;
    }

    static double pangkat(double basis, int eksponen) {
        double hasil = 1;
        for (int i = 0; i < eksponen; i++) hasil *= basis;
        return hasil;
    }

    static long faktorial(int n) {
        return (n <= 1) ? 1 : n * faktorial(n - 1);
    }

    static bool prima(int n) {
        if (n < 2) return false;
        for (int i = 2; i * i <= n; i++) {
            if (n % i == 0) return false;
        }
        return true;
    }
};

// =============================================================================
// 4. MUTABLE UNTUK CACHE
// =============================================================================
class Konfigurasi {
private:
    string namaAplikasi = "MyApp";
    mutable int hitunganAkses = 0;      // counter yang boleh berubah di const

public:
    void akses() const {                 // const method
        ++hitunganAkses;                // bisa, karena mutable
    }

    int getHitungan() const {
        return hitunganAkses;
    }

    const string& getNama() const {
        return namaAplikasi;
    }
};

// =============================================================================
// 5. STATIC LOCAL VARIABLE DI DALAM FUNGSI
// =============================================================================
int panggilCounterStatis() {
    static int counter = 0;              // bertahan antar pemanggilan
    return ++counter;
}

// =============================================================================
// 6. COUNTER ID OTOMATIS (POLA UMUM DI APLIKASI)
// =============================================================================
class Transaksi {
private:
    static int idOtomatis;
    int id;
    double nominal;

public:
    explicit Transaksi(double n) : id(++idOtomatis), nominal(n) {}

    void tampilkan() const {
        cout << "  Transaksi #" << id << " : Rp " << nominal << "\n";
    }

    static int getJumlahTransaksi() {
        return idOtomatis;
    }
};

int Transaksi::idOtomatis = 0;

int main() {
    // -------------------------------------------------------------------------
    // 1. STATIC MEMBER VARIABLE
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Static member variable ===\n";
    cout << "Total produk awal : " << PenghitungProduk::getTotalProduk() << "\n";

    {
        PenghitungProduk p1("Baju", 10);
        PenghitungProduk p2("Celana", 20);
        PenghitungProduk p3("Sepatu", 5);

        cout << "\nTotal produk (3 objek) : "
                  << PenghitungProduk::getTotalProduk() << "\n";
        cout << "Jumlah instance aktif  : "
                  << PenghitungProduk::getInstances() << "\n";
    }

    cout << "\nSetelah objek dihapus:\n";
    cout << "Total produk : " << PenghitungProduk::getTotalProduk() << "\n";
    cout << "Instance aktif : " << PenghitungProduk::getInstances() << "\n";

    // -------------------------------------------------------------------------
    // 2. STATIC MEMBER FUNCTION
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Static member function ===\n";
    cout << "  Panggil via class    : " << PenghitungProduk::getTotalProduk() << "\n";
    PenghitungProduk dummy("Dummy", 1);
    cout << "  Panggil via objek    : " << dummy.getTotalProduk() << "\n";

    // -------------------------------------------------------------------------
    // 3. CONST MEMBER FUNCTION
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Const member function ===\n";
    Persegi p(5.0);
    cout << "  Sisi          : " << p.getSisi() << "\n";
    cout << "  Luas          : " << p.hitungLuas() << "\n";
    cout << "  Luas (cache)  : " << p.hitungLuas() << "\n";

    Persegi q(3.0);
    cout << "  p lebih besar dari q : " << p.lebihBesarDari(q) << "\n";

    // Object const bisa memanggil semua method
    const Persegi r(2.0);
    cout << "  Object const, sisi : " << r.getSisi() << "\n";

    // -------------------------------------------------------------------------
    // 4. STATIC UTILITAS (TANPA OBJEK)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Static utility functions ===\n";
    cout << "  Luas lingkaran r=3  : " << Matematika::lingkaran(3.0) << "\n";
    cout << "  Luas segitiga 6x4    : " << Matematika::segitiga(6.0, 4.0) << "\n";
    cout << "  2 pangkat 10         : " << Matematika::pangkat(2, 10) << "\n";
    cout << "  5 faktorial          : " << Matematika::faktorial(5) << "\n";
    cout << "  17 prima?            : " << Matematika::prima(17) << "\n";
    cout << "  18 prima?            : " << Matematika::prima(18) << "\n";
    cout << "  PI                   : " << Matematika::PI << "\n";

    // -------------------------------------------------------------------------
    // 5. MUTABLE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Mutable counter ===\n";
    Konfigurasi config;
    config.akses();
    config.akses();
    config.akses();
    cout << "  Hitungan akses : " << config.getHitungan() << "\n";
    cout << "  Nama aplikasi : " << config.getNama() << "\n";

    // -------------------------------------------------------------------------
    // 6. STATIC LOCAL VARIABLE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Static local variable ===\n";
    for (int i = 1; i <= 5; i++) {
        cout << "  Panggilan " << i << " -> counter = "
                  << panggilCounterStatis() << "\n";
    }

    // -------------------------------------------------------------------------
    // 7. ID OTOMATIS
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: ID otomatis (static counter) ===\n";
    Transaksi t1(150000);
    Transaksi t2(275000);
    Transaksi t3(50000);
    t1.tampilkan();
    t2.tampilkan();
    t3.tampilkan();
    cout << "  Total transaksi : " << Transaksi::getJumlahTransaksi() << "\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Buat class "PenghitungRequest" dengan static counter total request.
//   2. Buat class "KonfigurasiApp" dengan const member untuk versi, dan
//      method static untuk load konfigurasi.
//   3. Tulis method const yang menghitung nilai rata-rata member (dengan
//      mutable cache).
//   4. Demonstrasikan error: method const yang mencoba mengubah member
//      non-mutable (compiler menolak).
//   5. Buat class "Matrix" dengan static member yang menghitung total matriks
//      yang pernah dibuat.
//   6. Gunakan `inline static` (C++17) untuk static member yang diinisialisasi
//      di dalam class.
// =============================================================================
