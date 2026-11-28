// =============================================================================
// CONTOH MODULE NYATA - PROGRAM PEMAKAI
// File: 06_modern_cpp/mods/main_mod.cpp
// =============================================================================
//
// Perhatikan: TIDAK ADA #include "matematika.h". Cukup:
//
//     import matematika;
//
// Semua simbol yang di-export (termasuk partisi :statistik) langsung
// terlihat. Urutan import tidak penting; tidak ada include guard.
//
// Build (dari folder 06_modern_cpp):
//   MSVC  : cl /std:c++latest /interface /c mods\matematika.cppm mods\statistik.cppm
//           cl /std:c++latest mods\main_mod.cpp /Fe:mods\main_mod.exe
//   Clang : clang++ -std=c++20 -fmodules-ts -c mods/matematika.cppm -o mods/matematika.o
//           clang++ -std=c++20 -fmodules-ts -c mods/main_mod.cpp   -o mods/main_mod.o
//           clang++ mods/*.o -o mods/main_mod
//   GCC   : g++ -std=c++20 -fmodules-ts -c mods/matematika.cppm -o mods/matematika.o
//           g++ -std=c++20 -fmodules-ts -c mods/main_mod.cpp   -o mods/main_mod.o
//           g++ mods/*.o -o mods/main_mod
//
// CATATAN: GCC 13.2 (compiler materi 01-06) BELUM bisa. File ini referensi.
// =============================================================================

#include <iostream>
#include <vector>

import matematika;

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

int main() {
    using matematika::Bentuk;

    cout << "=== CONTOH C++20 MODULES ===\n";
    cout << "PI = " << matematika::PI << "\n";
    cout << "luasLingkaran(3) = " << matematika::luasLingkaran(3.0) << "\n";
    cout << "luasPersegi(4)   = " << matematika::luasPersegi(4.0) << "\n";
    cout << "luasSegitiga(6,4)= " << matematika::luasSegitiga(6.0, 4.0) << "\n";

    vector<Bentuk> daftar{
        {"lingkaran", 3.0},
        {"persegi", 4.0},
        {"segitiga", 6.0},
    };

    cout << "\nDispatch lewat interface:\n";
    for (const auto& b : daftar) {
        cout << "  " << b.nama << " -> " << matematika::luas(b) << "\n";
    }

    vector<double> data{2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0};
    cout << "\nDari partisi :statistik\n";
    cout << "  rata   = " << matematika::statistik::rata(data) << "\n";
    cout << "  varian = " << matematika::statistik::varian(data) << "\n";

    // Baris berikut TIDAK bisa dikompilasi karena internal tidak di-export:
    //   std::cout << matematika::internal::deskripsiInternal();
    return 0;
}
