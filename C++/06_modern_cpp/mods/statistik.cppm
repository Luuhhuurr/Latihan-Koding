// =============================================================================
// CONTOH MODULE NYATA - INTERFACE PARTITION
// File: 06_modern_cpp/mods/statistik.cppm
// =============================================================================
//
// Partisi = "potongan" dari module besar. Nama lengkapnya:
//     matematika:statistik
//
// Di file partisi HANYA BOLEH ada satu deklarasi module, dan bentuknya
// `export module matematika:statistik;` (bukan `module ...`).
//
// File utama (matematika.cppm) melakukan `export import :statistik;`
// sehingga pemakai akhir tetap cukup menulis `import matematika;`.
// =============================================================================

module;   // global module fragment

#include <cmath>
#include <cstddef>
#include <vector>

export module matematika:statistik;

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

export namespace matematika::statistik {

double rata(const vector<double>& data);
double varian(const vector<double>& data);

}  // namespace matematika::statistik

// Definisi (masih bagian dari module, tidak perlu export ulang).
namespace matematika::statistik {

double rata(const vector<double>& data) {
    if (data.empty()) return 0.0;
    double total = 0.0;
    for (double d : data) total += d;
    return total / static_cast<double>(data.size());
}

double varian(const vector<double>& data) {
    if (data.empty()) return 0.0;
    double r = rata(data);
    double total = 0.0;
    for (double d : data) {
        double selisih = d - r;
        total += selisih * selisih;
    }
    return total / static_cast<double>(data.size());
}

}  // namespace matematika::statistik
