// =============================================================================
// MATERI 56 - C++20 MODULES (MODUL C++20 - PENGGANTI HEADER)  *** MATERI INTI ***
// =============================================================================
// APA ITU MODULE?
//   Module (modul) adalah SATUAN COMPILASI mandiri. Satu file module berisi
//   kode + implementasinya, dikompilasi SEKALI menjadi sebuah BMI (Binary
//   Module Interface). File lain yang memakainya cukup writes:
//       import nama_module;
//   Bandingkan dengan header yang cuma "menempelkan teks":
//       #include <vector>
//   Include itu kayak MENYALIN isi file vector ke program kita. Diparse ulang
//   di SETIAP file .cpp yang memakainya. Module di-build sekali, hasilnya
//   disimpan sebagai BMI -> dipakai berulang tanpa parse ulang.
// CONTOH SINGKAT (module nyata, File: matematika.cppm)
//       export module matematika;                // <- nama modul
//       export double luasLingkaran(double r) {   // <- yang di-"export"
//           return 3.14159 * r * r;
//       }
//       double helper(double x) {                 // <- TIDAK di-export = private
//           return x * 2;
//       }
// DAN DI FILE PEMAKAI (main_mod.cpp): import matematika;  <- 1 baris saja
// ---------------------------------------------------------------------------
// PENTING / JUJUR SOAL STATUS DUKUNGAN DI INDONESIA (per akhir 2026)
//   1. Standar C++20 sudah MEMASUKKAN modules (final 2019), tapi
//      IMPLEMENTASI-nya belum merata antar compiler.
//   2. Compiler yang dipakai file ini (g++ 13.2 MinGW) BELUM bisa membuat
//      BMI dari file .cppm. Build-nya GAGAL.
//   3. Yang sudah mendukung penuh: MSVC 2022 17.8+ (/std:c++latest),
//      Clang 16+ (-fmodules-ts), GCC 14+ (-fmodules-ts).
//   4. Maka file UTAMA ini sengaja dibuat program NORMAL yang jalan dengan
//      -std=c++20 tanpa flag module. File contoh NYATA ada di folder mods/.
//      Folder mods/ sudah diuji build dengan GCC 16.1 (-fmodules-ts); contoh
//      perintah build (termasuk urutan partisi) ada di mods/README.md.
// STRUKTUR: BAGIAN 1 masalah header | 2 kunci module | 3 interface vs
// implementasi | 4 file contoh di mods/ | 5 tabel | 6 demo program
// =============================================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// BAGIAN 1 - MASALAHNYA: KENAPA HEADER ITU LAMBAT & RAPIH
// =============================================================================
// MASALAH 1: PARSING BERULANG (paling mahal)
//   Program dengan 50 file .cpp yang semuanya meng-include <vector> memaksa
//   compiler parse ulang isi <vector> sebanyak 50 kali, padahal hasilnya
//   sama persis. Untuk pustaka besar (<iostream> saja bisa ribuan baris
//   setelah preprocessor) ini terasa banget di build pertama.
//   Header graph sederhana pada program kita:
//       main.cpp
//         |
//         +--> shape.h -------> math.h ------> <vector>
//         |
//         +--> player.h ------> <string>
//   Satu file .cpp = satu "translation unit" (TU). Header yang dipakai 3 TU
//   berarti di-parse 3 kali. Module: di-parse 1 kali (-> BMI) lalu di-reuse.
// MASALAH 2: URUTAN INCLUDE FRAGILE
//   Header saling bergantung dan hanya jalan kalau urutannya benar. Include
//   terbalik = error "type not found". Dengan module, URUTAN tidak penting:
//   `import` selalu melihat SEMUA simbol yang di-export.
// MASALAH 3: MACRO & TYPEDEF BOCOR KE SELURUH PROGRAM
//   Dua baris di bawah ini, kalau ada di header pihak ketiga, langsung
//   berlaku untuk SELURUH program. Nama bentrok -> error membingungkan.
//
#define VERSI_PUSTAKA 3            // simulasi macro dari header pihak ketiga
using IdPengguna = unsigned long;  // simulasi typedef yang bocor ke global
//
// MASALAH 4: #include <vector> ITU BESAR
//   Header itu teks mentah. Yang dibutuhkan compiler sebenarnya cuma KODE
//   (bukan deklarasi). Module memisahkan "apa yang dilihat user" dari "apa
//   yang dikompilasi di belakang layar" -> user cuma lihat interface.

// ---------------------------------------------------------------------------
// MODEL SEDERHANA untuk menghitung "biaya parse" sebuah header
// ---------------------------------------------------------------------------
struct InfoHeader {
    string nama;   // nama header
    int barisKode;      // perkiraan jumlah baris yang diparse
    double msParsing;   // estimasi waktu parse (ms)
    int jumlahMakro;    // berapa macro yang dia sisipkan ke program kita
    bool pernahBocor;   // pernah bikin konflik nama?
};

struct BiayaParse {
    double totalMs;
    long   totalBaris;
    int    totalMakroBocor;
};

// Data simulasi untuk satu "pustaka standar" fiktif
vector<InfoHeader> modelPustakaStandar() {
    return {
        {"<vector>",    1820, 41.5, 3, false},
        {"<string>",    1560, 35.2, 2, false},
        {"<iostream>",  2610, 58.9, 5, true},
        {"<map>",       1440, 33.1, 4, false},
        {"<algorithm>",  890, 21.7, 6, true},
    };
}

// Hitung total biaya parse untuk N translation unit
BiayaParse hitungBiayaParse(const vector<InfoHeader>& daftar, int jumlahTU) {
    BiayaParse hasil{0.0, 0, 0};
    for (const auto& h : daftar) {
        hasil.totalMs += h.msParsing * jumlahTU;
        hasil.totalBaris += static_cast<long>(h.barisKode) * jumlahTU;
        hasil.totalMakroBocor += h.pernahBocor ? h.jumlahMakro : 0;
    }
    return hasil;
}

// Cetak diagram "include graph" versi ASCII
void cetakIncludeGraph() {
    cout << R"ART(
        main.cpp
          |
          +--> shape.h -------> math.h ------> <vector>
          |
          +--> player.h ------> <string>
    )ART"
    << "\n";
}

// Tunjukkan efek "bocor": typedef pihak ketiga langsung bisa dipakai di
// scope mana pun, dan macro ikut ter-expanded di mana pun.
void demoKebocoranHeader() {
    IdPengguna id = 4242;   // typedef global, langsung tampil
    cout << "  typedef bocor -> IdPengguna id = " << id << "\n"
              << "  macro bocor   -> VERSI_PUSTAKA = " << VERSI_PUSTAKA << "\n"
              << "  Risiko: nama \"id\" atau \"VERSI_PUSTAKA\" milikmu bentrok!\n";
}

// =============================================================================
// BAGIAN 2 - APA ITU MODULE: EMPAT KUNCI UTAMA
// =============================================================================
// (1) export module <nama>;
//     Deklarasi "ini adalah modul bernama X". WAJIB ada di file interface
//     unit, di baris paling atas SETELAH global module fragment.
// (2) import <nama>;
//     Menyisipkan modul ke program, menggantikan #include untuk kode milik
//     project sendiri. (Pustaka standar juga punya `import <vector>;` di
//     C++20, tapi dukungannya belum merata.)
// (3) GLOBAL MODULE FRAGMENT
//     Bagian paling atas file module, diawali baris `module;` (dengan titik
//     koma), tempat kita BOLEH menulis #include (untuk header yang belum
//     jadi module):
//         module;
//         #include <cstdint>   // <-- boleh, tapi TERBUKA ke semua user
// (4) MODULE PARTITION (pembagian modul jadi beberapa file)
//     Di file partisi:  module nama:partisi;
//     Modul utama meng-import partisinya sendiri (memecah modul besar).
// CATATAN PENTING SOAL "EKSPOR":
//   - Hanya simbol yang diberi awalan `export` yang terlihat dari luar.
//   - Simbol lain di file module = private (efektifnya internal linkage).
//   - Import module = import SEMUA simbol yang di-export (bukan per-nama).
// CONTOH PARTISI (versi lengkapnya ada di folder mods/):
//     // matematika.cppm
//     export module matematika;
//     import :statistik;        // <- import partisi sendiri
//     export module :statistik; // <- deklarasi partisi
//     // statistik.cppm
//     module matematika:statistik;   // <- SATU-SATUNYA deklarasi di file ini
//     export double rata(const double* d, int n);
// =============================================================================

// =============================================================================
// BAGIAN 3 - BENTUK KODE MODULE: INTERFACE vs IMPLEMENTASI
// =============================================================================
// Bentuk file module paling umum itu DUA unit:
//   1. INTERFACE UNIT (file .cppm)  -> yang dilihat user
//        export module matematika;
//        export double luas(double r);
//        double helperPakai();          // tidak di-export = tidak terlihat
//   2. IMPLEMENTATION UNIT (file .cpp) -> di-backend
//        module matematika;             // BUKAN "export module"!
// Bedanya "export module" vs "module":
//        - "export module X" = MODUL BARU, antarmuka publik.
//        - "module X"       = IMPLEMENTASI modul yang SUDAH ada. Wajib
//                             menaruh SEMUA implementasinya di sini.
//        - "export module :part" = hanya berlaku di file interface unit.
// APA YANG DI-EKSPOR VS TIDAK:
//        export         -> terlihat oleh siapa pun yang import
//        (bukan export) -> hanya terlihat DI DALAM module itu sendiri
// Karena user cuma `import`, dia TIDAK bisa salah "menyentuh" kode internal.
// Bandingkan dengan header: user bisa saja tak sengaja memakai fungsi bocor.
// DI BAWAH INI kita SIMULASI module pakai namespace biasa, supaya bisa
// dijalankan compiler yang belum mendukung modules.
// ---------------------------------------------------------------------------

namespace matematika {

// === BAGIAN INTERFACE: simbol yang di-"export" (modul aslinya pakai
//     awalan `export` di depan masing-masing nama) ===
struct Bentuk {
    string nama;
    double ukuran;
};

double luasLingkaran(double radius);
double luasPersegi(double sisi);
double luasSegitiga(double alas, double tinggi);
double luas(const Bentuk& b);

// === BAGIAN INTERNAL: TIDAK di-"export", jadi tidak boleh dipakai user.
//     Di modul asli, kode ini biasanya dipindah ke implementation unit. ===
namespace internal {
double konversiKeSatuan(double nilai);
const char* deskripsiInternal();
} // namespace internal

// === PARTISI SIMULASI ===
// Di modul asli: `export module matematika:statistik;`
namespace statistik {
double rata(const vector<double>& data);
double varian(const vector<double>& data);
} // namespace statistik

// ---------------------------------------------------------------------------
// IMPLEMENTASI (dalam modul asli: file .cpp terpisah dengan `module X;`)
// ---------------------------------------------------------------------------
double luasLingkaran(double radius) {
    constexpr double PI = 3.14159265358979323846;
    return PI * radius * radius;
}
double luasPersegi(double sisi) { return sisi * sisi; }
double luasSegitiga(double alas, double tinggi) { return 0.5 * alas * tinggi; }

double luas(const Bentuk& b) {
    if (b.nama == "lingkaran") return luasLingkaran(b.ukuran);
    if (b.nama == "persegi")   return luasPersegi(b.ukuran);
    if (b.nama == "segitiga")  return luasSegitiga(b.ukuran, b.ukuran);
    return internal::konversiKeSatuan(b.ukuran);
}

namespace internal {
double konversiKeSatuan(double nilai) {
    return nilai < 0.0 ? -nilai : nilai;   // nilai mutlak
}
const char* deskripsiInternal() {
    return "kode internal modul: user modul TIDAK boleh memanggil ini";
}
} // namespace internal

namespace statistik {
double rata(const vector<double>& data) {
    if (data.empty()) return 0.0;
    double jumlah = 0.0;
    for (double d : data) jumlah += d;
    return jumlah / static_cast<double>(data.size());
}
double varian(const vector<double>& data) {
    if (data.size() < 2) return 0.0;
    const double m = rata(data);
    double total = 0.0;
    for (double d : data) { const double selisih = d - m; total += selisih * selisih; }
    return total / static_cast<double>(data.size() - 1);
}
} // namespace statistik

} // namespace matematika

// ---------------------------------------------------------------------------
// SIMULASI GLOBAL MODULE FRAGMENT
// ---------------------------------------------------------------------------
// Di modul asli, blok ini ditulis di bagian paling atas file .cppm, dan
// semua isinya ikut TER-EXPORT ke user (yang di-include jadi terlihat publik).
// Kita simulasikan dengan namespace terpisah.
namespace fragmenGlobal {
    using Pecahan = double;   // "module; #include <cstdint>" -> tipe dasar
    const char* versiPustaka() {
        return "fragmen global module (module; #include ...)";
    }
}

// =============================================================================
// BAGIAN 4 - FILE CONTOH NYATA DI FOLDER mods/
// =============================================================================
// Folder: 06_modern_cpp/mods/
//   - matematika.cppm   -> interface unit  : `export module matematika;`
//   - statistik.cppm    -> partisi         : `module matematika:statistik;`
//   - main_mod.cpp      -> program pemakai : `import matematika;`
// CARA MEMBUILDNYA (compiler yang mendukung modules):
//   MSVC : cl /std:c++latest /interface /c mods\matematika.cppm mods\statistik.cppm
//          cl /std:c++latest main_mod.cpp /Fe:mods\main_mod.exe
//   Clang: clang++ -std=c++20 -fmodules-ts -c mods/matematika.cppm -o mods/matematika.o
//          clang++ -std=c++20 -fmodules-ts -c mods/main_mod.cpp   -o mods/main_mod.o
//          clang++ mods/*.o -o mods/main_mod
//   GCC  : g++ -std=c++20 -fmodules-ts -c mods/matematika.cppm -o mods/matematika.o
//          g++ -std=c++20 -fmodules-ts -c mods/main_mod.cpp   -o mods/main_mod.o
//          g++ mods/*.o -o mods/main_mod
// CATATAN UNTUK SISWA: dengan g++ 13.2 MinGW (compiler laptop kelas)
// perintah di atas akan GAGAL - toolchain-nya memang belum mendukung
// modules. File utama ini sengaja dibuat supaya tetap bisa dikompilasi &
// dijalankan apa adanya.
// =============================================================================

// =============================================================================
// BAGIAN 5 - PERBANDINGAN HEADER vs MODULE
// =============================================================================
struct BarisPerbandingan {
    string aspek;
    string header;
    string modul;
};

vector<BarisPerbandingan> tabelPerbandingan() {
    return {
        {"Waktu compile (build pertama)", "lambat, parse ulang tiap file", "cepat, BMI di-cache"},
        {"Build incremental berikutnya", "header tetap di-parse ulang", "cukup reuse BMI"},
        {"Isolasi simbol", "bocor (macro/typedef global)", "hanya yang di-export terlihat"},
        {"Ketergantungan urutan include", "sensibel, sering error", "tidak ada, import utuh"},
        {"Dukungan compiler 2026", "semua compiler sejak C++98", "MSVC/Clang 16+/GCC 14+"},
        {"Kecepatan vs Swift/Go", "lambat saat build besar", "mendekati"},
        {"Standardisasi", "sejak lama", "masuk C++20"},
    };
}

void cetakTabelPerbandingan() {
    cout << left << setw(34) << "ASPEK" << setw(36) << "HEADER"
              << "MODULE\n";
    cout << string(100, '-') << "\n";
    for (const auto& b : tabelPerbandingan()) {
        cout << left << setw(34) << b.aspek << setw(36) << b.header
                  << b.modul << "\n";
    }
}

// =============================================================================
// BAGIAN 6 - DEMO PROGRAM: FUNGSI YANG "SEHARUSNYA" DI-EKSPOR MODULE
// =============================================================================
// Di modul nyata, fungsi-fungsi di bawah ini akan ditulis dengan awalan
// `export`, lalu dipanggil dari file lain lewat `import`.
// Bentuknya kalau jadi module sungguhan:
//     // demo_modul.cppm
//     export module demo_modul;
//     export namespace demoModul {      // export seluruh namespace
//         void cetakRingkasan();
//         int hitungModulDipakai();
//     }
//     // main.cpp : import demoModul; lalu demoModul::cetakRingkasan();
// Di sini namespace `demoModul` jadi PENGGANTI module supaya tetap bisa
// dijalankan di compiler biasa.
// ---------------------------------------------------------------------------

namespace demoModul {

// Fungsi yang diekspor ke user
void cetakRingkasan(const vector<matematika::Bentuk>& daftar) {
    double total = 0.0;
    for (const auto& b : daftar) total += matematika::luas(b);
    cout << "  Ringkasan " << daftar.size() << " bentuk, total luas = "
              << fixed << setprecision(2) << total << "\n";
}

int hitungModulDipakai() {
    return 1;   // satu user modul mengimpor 1 modul demo
}

string statusDukungan() {
    return "Modul: fitur C++20, toolchain lokal BELUM siap (g++ 13.2 MinGW)";
}

// Fungsi privat yang TIDAK diekspor (user modul tidak boleh akses)
namespace privat {
string privatPesan() {
    return "fungsi privat: tidak bisa dipanggil dari luar modul";
}
} // namespace privat

} // namespace demoModul

// =============================================================================
// MAIN
// =============================================================================
int main() {
    // -------------------------------------------------------------------------
    // 1. MODEL BIAYA PARSE HEADER
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Berapa mahal header? (model parse ulang) ===\n";
    auto pustaka = modelPustakaStandar();
    cout << "\n  Header       Baris    ms/parse   Makro\n"
              << "  " << string(46, '-') << "\n";
    for (const auto& h : pustaka) {
        cout << "  " << left << setw(12) << h.nama << setw(9)
                  << h.barisKode << fixed << setprecision(1)
                  << setw(10) << h.msParsing << setw(8) << h.jumlahMakro << "\n";
    }
    const int jumlahTU = 50;   // 50 file .cpp di satu project
    auto header        = hitungBiayaParse(pustaka, jumlahTU);
    auto sebagaiModule = hitungBiayaParse(pustaka, 1);  // module: parse 1x
    cout << "\n  Dengan " << jumlahTU << " translation unit:\n"
              << "    header : " << fixed << setprecision(1) << header.totalMs
              << " ms, " << header.totalBaris << " baris diparse\n"
              << "    module : " << sebagaiModule.totalMs << " ms, " << sebagaiModule.totalBaris
              << " baris diparse (lalu di-cache)\n"
              << "    hemat  : " << fixed << setprecision(1)
              << (header.totalMs - sebagaiModule.totalMs) << " ms\n";

    // -------------------------------------------------------------------------
    // 2. INCLUDE GRAPH
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Include graph program kita ===\n";
    cetakIncludeGraph();
    cout << "  Setiap '.h' yang dipakai 3 file berarti di-parse 3 kali.\n"
              << "  Dengan module: di-parse 1 kali, hasilnya BMI.\n";

    // -------------------------------------------------------------------------
    // 3. MACRO & TYPEDEF YANG BOCOR
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Macro & typedef bocor ke seluruh program ===\n";
    demoKebocoranHeader();
    cout << "  Solusi module: pakai 'export' -> yang tidak di-export tidak\n"
              << "  pernah bocor ke user modul.\n";

    // -------------------------------------------------------------------------
    // 4. SIMULASI MODULE: INTERFACE vs INTERNAL
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Simulasi module (interface vs internal) ===\n";
    vector<matematika::Bentuk> bentuk = {
        {"lingkaran", 3.0},
        {"persegi",   4.0},
        {"segitiga",  6.0},
    };
    cout << "\n  [iface ] exported -> bisa dipanggil user:\n"
              << "    luasLingkaran(3.0) = " << fixed << setprecision(4)
              << matematika::luasLingkaran(3.0) << "\n"
              << "    luasPersegi(4.0)   = " << matematika::luasPersegi(4.0) << "\n"
              << "    luasSegitiga(6,4)  = " << matematika::luasSegitiga(6.0, 4.0) << "\n"
              << "\n  [internal] tidak exported -> user modul tidak boleh akses.\n"
              << "    " << matematika::internal::deskripsiInternal() << "\n";
    cout << "\n  Dispatch lewat interface (bentuk -> luas):\n";
    for (const auto& b : bentuk) {
        cout << "    " << left << setw(12) << b.nama << " -> "
                  << fixed << setprecision(2) << matematika::luas(b) << "\n";
    }

    // -------------------------------------------------------------------------
    // 5. PARTISI MODULE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Module partition (pembagian file) ===\n"
              << "  Modul 'matematika' dipecah jadi partisi ':statistik'.\n"
              << "  Di file partisi, hanya boleh ada SATU deklarasi module:\n"
              << "      module matematika:statistik;\n"
              << "  (di interface unit boleh deklarasi partisi:\n"
              << "      export module matematika:statistik;)\n";
    vector<double> data = {2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0};
    cout << "\n  Data : ";
    for (double d : data) cout << d << " ";
    cout << "\n  rata (dari partisi)   = " << fixed << setprecision(3)
              << matematika::statistik::rata(data) << "\n"
              << "  varian (dari partisi) = " << matematika::statistik::varian(data) << "\n";

    // -------------------------------------------------------------------------
    // 6. TABEL PERBANDINGAN
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Header vs Module ===\n\n";
    cetakTabelPerbandingan();

    // -------------------------------------------------------------------------
    // 7. DEMO "EKSPOR" MODULE + STATUS DUKUNGAN COMPILER
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Demo modul + status toolchain ===\n";
    demoModul::cetakRingkasan(bentuk);
    cout << "  modul di-import : " << demoModul::hitungModulDipakai() << "\n"
              << "  status          : " << demoModul::statusDukungan() << "\n"
              << "  fragmen global  : " << fragmenGlobal::versiPustaka() << "\n"
              << "  pesan privat    : " << demoModul::privat::privatPesan() << "\n"
              << "\n  Cara build file contoh (mods/):\n"
              << "    MSVC  : cl /std:c++latest /interface /c mods\\matematika.cppm\n"
              << "    Clang : clang++ -std=c++20 -fmodules-ts -c mods/matematika.cppm\n"
              << "    GCC   : g++   -std=c++20 -fmodules-ts -c mods/matematika.cppm\n"
              << "  (pakai GCC 14+ / Clang 16+ / MSVC 17.8+; g++ 13.2 BELUM bisa)\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ubah `modelPustakaStandar()` supaya `pernahBocor` semua true, lalu
//      hitung ulang totalMakroBocor - berapa program "kena" bentrok nama.
//   2. Tulis file module BENARAN: mods/kuadrat.cppm (export module kuadrat;)
//      dengan fungsi export double akar(double) dan fungsi internal
//      NewtonInternal(). Build dengan MSVC/Clang/GCC 14+ lalu bandingkan.
//   3. Buat partisi baru: modul "pembantu" dipecah jadi ":teks" dan
//      ":angka", lalu tunjukkan file partisi hanya boleh 1 deklarasi module.
//   4. Tulis "laporan build": hitung waktu (pakai <chrono>) dari program yang
//      meng-include <iostream> vs program yang cuma include <cstdint>.
//   5. Simulasikan "precompiled header" (cara lama sebelum modules): buat
//      header aggregator, lalu hitung berapa kali tiap header di-parse di 3 TU.
//   6. Rancang rencana migrasi project dummy kamu dari header ke module:
//      file mana jadi interface unit, mana implementation unit, mana partisi.
//   7. Tulis fungsi yang "meniru" perilaku `import`: mengembalikan daftar
//      simbol yang diekspor suatu "modul" (pakai std::map) - lalu cetak.
// =============================================================================
