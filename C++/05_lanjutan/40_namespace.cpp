// =============================================================================
// MATERI 40 - NAMESPACE & SCOPE RESOLUTION OPERATOR
// =============================================================================
//
// NAMESPACE = "wadah" untuk mengelompokkan nama (fungsi, class, variabel)
//             agar tidak bentrok dengan nama lain.
//
// DEKLARASI:
//   namespace Matematika {
//       double pi = 3.14;
//       double luas(double r) { ... }
//   }
//
// PENGGUNAAN:
//
//   Matematika::pi
//   Matematika::luas(5)
//   using namespace Matematika;   // shortcut (hindari di file header)
//
// ANONIM NAMESPACE:
//   namespace { ... }   // isi TIDAK bisa diakses dari luar file -> internal linkage
//
// NAMESPACE TER nesting:
//   namespace PT {
//       namespace Teknik { ... }
//   }
//   atau
//   namespace PT::Teknik { ... }   (C++17)
//
// ALIAS NAMESPACE:
//   namespace Mat = Matematika;
//
// OPERATOR SCOPE RESOLUTION (::)
//   - std::cout        -> std adalah namespace
//   - Class::method    -> method milik class
//   - Class::staticVar -> static member
//   - Base::method     -> memanggil method base class secara eksplisit
//
// ATURAN PENTING:
//   - Jangan pakai `using namespace std;` di FILE HEADER (.h/.hpp) ->
//     menyebabkan konflik nama di file lain. Pakai `using std::cout;` saja.
//   - Di file .cpp, `using namespace std;` aman untuk program kecil.
//
// =============================================================================

#include <iostream>
#include <string>
#include <vector>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// ============================================================================
// NAMESPACE DENGAN VARIABEL, FUNGSI, DAN CLASS
// ============================================================================
namespace Matematika {
    const double PI = 3.14159265358979323846;

    double luasLingkaran(double radius) {
        return PI * radius * radius;
    }

    double luasSegitiga(double alas, double tinggi) {
        return 0.5 * alas * tinggi;
    }

    // Class DI DALAM namespace
    class Kalkulator {
    public:
        static double pangkat(double basis, int eksponen) {
            double hasil = 1;
            for (int i = 0; i < eksponen; i++) hasil *= basis;
            return hasil;
        }
    };
}

// ============================================================================
// NAMESPACE LAIN DENGAN NAMA YANG BISA BENTROK
// ============================================================================
namespace Astronomi {
    const double PI = 3.14159265358979323846;   // sama, tapi konteks berbeda

    double jarakLuz(const string& dari, const string& ke) {
        (void)dari;
        (void)ke;
        return 299792458.0 / 3.0;   // placeholder
    }
}

// ============================================================================
// NAMESPACE TER-NESTING
// ============================================================================
namespace Perusahaan {
    namespace Keuangan {
        double hitungPajak(double gaji) {
            return gaji * 0.11;
        }
    }

    namespace SDM {
        int hitungKaryawan() {
            return 25;
        }
    }
}

// Alias namespace
namespace Mat = Matematika;

// ============================================================================
// NAMESPACE DENGAN NAMA YANG SAMA (TIDAK BENTROK)
// ============================================================================
namespace Pembayaran {
    string metode() { return "Transfer Bank"; }
}

namespace Pengiriman {
    string metode() { return "Kurir"; }
}

// ============================================================================
// ANONIM NAMESPACE (internal linkage - hanya untuk file ini)
// ============================================================================
namespace {
    int penghitungRahasia = 0;

    void tambahRahasia() {
        penghitungRahasia++;
    }
}

// ============================================================================
// KELAS DENGAN NAMA YANG SAMA DI BERBAGAI NAMESPACE
// ============================================================================
namespace VersiSatu {
    class aplikasi {
    public:
        void jalankan() {
            cout << "    Aplikasi Versi Satu berjalan\n";
        }
    };
}

namespace VersiDua {
    class aplikasi {
    public:
        void jalankan() {
            cout << "    Aplikasi Versi Dua berjalan (fitur baru)\n";
        }
    };
}

// ============================================================================
// CLASS DENGAN STATIC MEMBER DI NAMESPACE
// ============================================================================
namespace Penghitung {
    int total = 0;

    void tambah() {
        total++;
    }
}

int main() {
    // -------------------------------------------------------------------------
    // 1. MENGGUNAKAN NAMESPACE
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Menggunakan namespace ===\n";
    cout << "  Matematika::PI           = " << Matematika::PI << "\n";
    cout << "  Matematika::luasLingkaran(3) = "
              << Matematika::luasLingkaran(3.0) << "\n";
    cout << "  Matematika::luasSegitiga(4,6) = "
              << Matematika::luasSegitiga(4.0, 6.0) << "\n";
    cout << "  Matematika::Kalkulator::pangkat(2,10) = "
              << Matematika::Kalkulator::pangkat(2.0, 10) << "\n";

    // Alias namespace
    cout << "  Alias Mat::PI            = " << Mat::PI << "\n";

    // -------------------------------------------------------------------------
    // 2. using namespace (dalam fungsi/file .cpp)
    // -------------------------------------------------------------------------
    {
        using namespace Matematika;      // scoped usage, aman
        cout << "\n=== LATIHAN 2: using namespace (dalam blok) ===\n";
        cout << "  PI        = " << PI << "\n";
        cout << "  luasLingkaran(5) = " << luasLingkaran(5.0) << "\n";
    }
    // Setelah keluar blok, PI kembali harus ditulis Matematika::PI

    // using specific (lebih aman)
    using Matematika::luasSegitiga;
    cout << "  luasSegitiga(3,4) = " << luasSegitiga(3.0, 4.0) << "\n";

    // -------------------------------------------------------------------------
    // 3. NAMESPACE YANG BENTROK NAMA
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Namespace bentrok nama ===\n";
    cout << "  Matematika::PI  = " << Matematika::PI << "\n";
    cout << "  Astronomi::PI   = " << Astronomi::PI << "\n";
    cout << "  -> keduanya tetap terpisah, harus fully qualified\n";

    // -------------------------------------------------------------------------
    // 4. NAMESPACE TER-NESTING
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Namespace ter-nesting ===\n";
    cout << "  Keuangan::hitungPajak(10000000) = "
              << Perusahaan::Keuangan::hitungPajak(10000000.0) << "\n";
    cout << "  SDM::hitungKaryawan() = "
              << Perusahaan::SDM::hitungKaryawan() << "\n";

    // -------------------------------------------------------------------------
    // 5. ANONIM NAMESPACE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Anonim namespace ===\n";
    tambahRahasia();
    tambahRahasia();
    tambahRahasia();
    cout << "  Penghitung (internal): " << penghitungRahasia << "\n";
    cout << "  (tidak bisa diakses dari file lain)\n";

    // -------------------------------------------------------------------------
    // 6. SCOPE RESOLUTION OPERATOR (::)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Scope resolution operator ===\n";
    VersiSatu::aplikasi app1;
    VersiDua::aplikasi app2;
    app1.jalankan();
    app2.jalankan();

    // -------------------------------------------------------------------------
    // 7. STATIC MEMBER DI DALAM NAMESPACE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Static member di namespace ===\n";
    Penghitung::tambah();
    Penghitung::tambah();
    Penghitung::tambah();
    cout << "  Total : " << Penghitung::total << "\n";

    // -------------------------------------------------------------------------
    // 8. NAMESPACE DENGAN NAMA YANG SAMA (TIDAK BENTROK)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: Namespace dengan nama sama ===\n";
    cout << "  Pembayaran::metode()  = " << Pembayaran::metode() << "\n";
    cout << "  Pengiriman::metode()  = " << Pengiriman::metode() << "\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Buat namespace "Game" berisi class "Pemain", "Musuh", "Item".
//   2. Buat namespace "Mahasiswa" dan namespace "Dosen" yang sama-sama punya
//      class " orang" - tunjukkan bahwa keduanya tidak bentrok.
//   3. Pisahkan kode ke beberapa file: mynamespace.h, mynamespace.cpp, main.cpp
//      dan demonstrasikan deklarasi namespace di header.
//   4. Gunakan anonymous namespace untuk fungsi helper yang hanya dipakai di
//      satu file.
//   5. Demonstrasikan konflik nama ketika memakai `using namespace std;`
//      bersamaan dengan class buatan sendiri yang punya member `cout`.
// =============================================================================
