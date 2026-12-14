// =============================================================================
// CONTOH MODULE NYATA - INTERFACE UNIT
// File: 06_modern_cpp/mods/matematika.cppm
// =============================================================================
//
// FILE INI TIDAK DI-COMPILE oleh materi 56 (56_modules.cpp adalah simulasi
// yang bisa jalan di GCC 13.2). File ini contoh NYATA untuk compiler yang
// sudah mendukung C++20 modules (MSVC 17.8+, Clang 16+, GCC 14+).
//
// Struktur file module:
//   1. GLOBAL MODULE FRAGMENT  -> `module;` lalu #include pustaka
//   2. MODULE DECLARATION      -> `export module matematika;`
//   3. EXPORTED DECLARATIONS   -> yang terlihat oleh `import matematika;`
//   4. DEFINITIONS             -> boleh tidak diberi `export`
//
// ATURAN PENTING:
//   - `#include` HARUS di global module fragment (sebelum export module).
//     Kalau ditaruh setelahnya, isi header ikut menjadi bagian module dan
//     bisa bentrok dengan import di file lain.
//   - Simbol yang TIDAK diberi `export` tetap bisa dipakai di dalam module,
//     tetapi TIDAK terlihat oleh pemakai module.
//   - Satu file interface unit hanya boleh punya SATU `export module ...;`.
// =============================================================================

module;   // awal global module fragment

#include <cmath>
#include <string>

export module matematika;   // nama module = matematika

// Re-export partisi :statistik. Pemakai `import matematika;` otomatis
// mendapat matematika::statistik::rata / varian.
export import :statistik;

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// BAGIAN INTERFACE - simbol yang di-export
// =============================================================================
export namespace matematika {

inline constexpr double PI = 3.14159265358979323846;

// Deklarasi (definisinya di bawah, tetap dalam module yang sama).
double luasLingkaran(double r);
double luasPersegi(double s);
double luasSegitiga(double alas, double tinggi);

struct Bentuk {
    string nama;
    double ukuran = 0.0;
};

double luas(const Bentuk& b);

// CATATAN: namespace `internal` TIDAK di-export. Pemakai module tidak boleh
// memanggilnya; ini setara fungsi private di dalam module.
namespace internal {
string deskripsiInternal();
}

}  // namespace matematika

// =============================================================================
// DEFINISI - tidak perlu `export` karena deklarasinya sudah di-export
// =============================================================================
namespace matematika {

double luasLingkaran(double r) {
    return PI * r * r;
}

double luasPersegi(double s) {
    return s * s;
}

double luasSegitiga(double alas, double tinggi) {
    return 0.5 * alas * tinggi;
}

double luas(const Bentuk& b) {
    if (b.nama == "lingkaran") return luasLingkaran(b.ukuran);
    if (b.nama == "persegi") return luasPersegi(b.ukuran);
    if (b.nama == "segitiga") return luasSegitiga(b.ukuran, 4.0);
    return 0.0;
}

namespace internal {

string deskripsiInternal() {
    return "detail implementasi module (tidak diexport)";
}

}  // namespace internal

}  // namespace matematika
