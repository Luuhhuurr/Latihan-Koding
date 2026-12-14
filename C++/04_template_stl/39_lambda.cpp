// =============================================================================
// MATERI 39 - LAMBDA EXPRESSION (C++11)
// =============================================================================
//
// LAMBDA = fungsi ANONIM (tanpa nama) yang bisa ditulis INLINE di tempat
//           yang dibutuhkan. Sangat berguna sebagai callback / predicate.
//
// BENTUK DASAR:
//
//   [capture](parameter) mutable -> return_type { body }
//
//   | Bagian      | Arti                                                   |
//   |-------------|--------------------------------------------------------|
//   | []          | daftar variabel yang "ditangkap" dari scope luar   |
//   | (params)    | parameter fungsi                                        |
//   | mutable     | boleh modify captured variables by value (default: const) |
//   | -> Tipe    | tipe return (opsional, bisa deduced)                  |
//   | { body }    | isi fungsi                                             |
//
// JENIS CAPTURE:
//
//   | Capture    | Arti                                                      |
//   |-------------|-----------------------------------------------------------|
//   | []         | TIDAK menangkap apa pun (hanya yang global)              |
//   | [x]        | tangkap x BY VALUE (salinan)                             |
//   | [&x]       | tapture x BY REFERENCE (bisa diubah di dalam lambda)     |
//   | [=]        | tapture semua variabel by value (default)                |
//   | [&]        | tapture semua variabel by reference (default)            |
//   | [this]     | tapture pointer this (untuk memakai member di lambda)    |
//
// CONTOH PENGGUNAAN:
//
//   - std::sort dengan comparator
//   - std::find_if / remove_if dengan predicate
//   - std::for_each dengan aksi
//   - Callback ke fungsi (mis. std::function)
//
// CATATAN:
//
//   - Lambda yang hanya dipakai SEKALI sebagai argumen langsung bisa ditulis
//     tanpa perlu disimpan ke variabel.
//   - Simpan ke variabel dengan auto jika perlu dipakai berkali-kali.
//
// =============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <functional>
#include <numeric>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// ---------------------------------------------------------------------------
// Class yang methodnya menerima callback
// ---------------------------------------------------------------------------
class Processor {
public:
    // Menerima std::function (generic callable)
    template <typename F>
    int proses(const vector<int>& data, F callback) {
        int total = 0;
        for (int x : data) {
            total += callback(x);
        }
        return total;
    }
};

// ---------------------------------------------------------------------------
// Class untuk mendemonstrasikan capture [this]
// ---------------------------------------------------------------------------
class PenghitungPengali {
private:
    int faktor = 2;

public:
    int kalikan(int nilai) {
        // [this] capturing pointer this -> bisa akses member kelas
        auto lambda = [this](int x) {
            return x * faktor;
        };
        return lambda(nilai);
    }

    void naikkanFaktor() {
        faktor++;
    }
};

// ---------------------------------------------------------------------------
// Fungsi yang menerima std::function sebagai callback
// ---------------------------------------------------------------------------
int hitungDengan(const vector<int>& data, function<int(int)> f) {
    int total = 0;
    for (int x : data) {
        total += f(x);
    }
    return total;
}

int main() {
    vector<int> angka = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // -------------------------------------------------------------------------
    // 1. LAMBDA SEDERHANA (TANPA CAPTURE)
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Lambda sederhana ===\n";
    auto tambahSatu = [](int x) {
        return x + 1;
    };
    cout << "  tambahSatu(10) = " << tambahSatu(10) << "\n";

    // Langsung dipakai (tanpa disimpan)
    cout << "  Langsung       = " << [](int x) { return x * 2; }(5) << "\n";

    // -------------------------------------------------------------------------
    // 2. CAPTURE BY VALUE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Capture by value [=] ===\n";
    int pengali = 3;
    auto kaliPengali = [pengali](int x) {
        return x * pengali;
    };

    cout << "  kaliPengali(5) = " << kaliPengali(5) << "\n";

    // Mengubah variabel luar TIDAK berpengaruh ke lambda (karena by value)
    pengali = 10;
    cout << "  Setelah pengali=10, kaliPengali(5) = "
              << kaliPengali(5) << " (tetap 3, by value)\n";

    // Capture semua by value
    int a = 5, b = 10;
    auto jumlah = [=]() {
        return a + b;
    };
    cout << "  jumlah() = " << jumlah() << "\n";

    // -------------------------------------------------------------------------
    // 3. CAPTURE BY REFERENCE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Capture by reference [&] ===\n";
    int counter = 0;
    auto tambahCounter = [&counter]() {
        counter++;
        return counter;
    };

    tambahCounter();
    tambahCounter();
    cout << "  counter setelah 2 panggilan = " << counter << "\n";
    cout << "  (by reference -> counter ikut berubah)\n";

    // Capture by reference eksplisit
    int x = 1, y = 2;
    auto kaliXY = [&x, &y]() {
        x *= 10;
        y *= 10;
        return x * y;
    };
    cout << "  kaliXY() = " << kaliXY() << " (x=" << x << ", y=" << y << ")\n";

    // -------------------------------------------------------------------------
    // 4. CAPTURE THIS (DALAM MEMBER FUNCTION)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Capture this ===\n";
    PenghitungPengali objPengali;
    cout << "  objPengali.kalikan(5) = " << objPengali.kalikan(5) << "\n";
    cout << "  objPengali.kalikan(10) = " << objPengali.kalikan(10) << "\n";
    cout << "  (nilai faktor bertambah -> capture this by reference)\n";

    // -------------------------------------------------------------------------
    // 5. LAMBDA DENGAN PARAMETER & TIPE RETURN
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Parameter & return type ===\n";
    auto pangkat = [](int basis, int eksponen) -> int {
        int hasil = 1;
        for (int i = 0; i < eksponen; i++) hasil *= basis;
        return hasil;
    };
    cout << "  pangkat(2, 10) = " << pangkat(2, 10) << "\n";

    // Return type deduced (tanpa ->)
    auto bagi = [](double a, double b) {
        return b == 0 ? 0.0 : a / b;
    };
    cout << "  bagi(10, 4)   = " << bagi(10, 4) << "\n";

    // -------------------------------------------------------------------------
    // 6. LAMBDA UNTUK ALGORITMA STL
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Lambda dengan algoritma STL ===\n";

    // sort dengan lambda
    vector<int> data = {5, 2, 8, 1, 9, 3};
    sort(data.begin(), data.end(), [](int a, int b) { return a < b; });
    cout << "  sort ascend  : ";
    for (int v : data) cout << v << " ";

    sort(data.begin(), data.end(), [](int a, int b) { return a > b; });
    cout << "\n  sort descend : ";
    for (int v : data) cout << v << " ";

    // find_if
    auto cari = find_if(angka.begin(), angka.end(),
                             [](int v) { return v > 7; });
    cout << "\n  find_if(>7)  : " << (cari != angka.end() ? *cari : -1) << "\n";

    // remove_if + erase
    vector<int> untukFilter = angka;
    untukFilter.erase(remove_if(untukFilter.begin(), untukFilter.end(),
                                     [](int v) { return v % 3 == 0; }),
                      untukFilter.end());
    cout << "  remove_if(kali 3): ";
    for (int v : untukFilter) cout << v << " ";

    // for_each dengan aksi
    cout << "\n  for_each (print): ";
    for_each(angka.begin(), angka.end(),
                  [](int v) { cout << v * 2 << " "; });
    cout << "\n";

    // any_of / all_of / none_of
    cout << "  any_of (>9)   : " << any_of(angka.begin(), angka.end(),
                     [](int v) { return v > 9; }) << "\n";
    cout << "  all_of (>0)   : " << all_of(angka.begin(), angka.end(),
                     [](int v) { return v > 0; }) << "\n";

    // -------------------------------------------------------------------------
    // 7. LAMBDA SEBAGAI CALLBACK
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Lambda sebagai callback ===\n";
    Processor processor;

    cout << "  Sum          : " << processor.proses(angka, [](int x) { return x; }) << "\n";
    cout << "  Sum x2       : " << processor.proses(angka, [](int x) { return x * 2; }) << "\n";
    cout << "  Sum x(x+1)   : " << processor.proses(angka, [](int x) { return x * (x + 1); }) << "\n";

    // Lambda dengan capture dipakai sebagai callback
    int pengaliCallback = 3;
    cout << "  Sum x3       : "
              << processor.proses(angka, [pengaliCallback](int x) { return x * pengaliCallback; })
              << "\n";

    // std::function
    cout << "  std::function: "
              << hitungDengan(angka, function<int(int)>([](int x) { return x + 1; }))
              << "\n";

    // -------------------------------------------------------------------------
    // 8. LAMBDA DISIMPAN DI std::function (DIGUNAKAN BERKALI-KALI)
// -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: Lambda di std::function ===\n";
    function<int(int)> operation;

    operation = [](int x) { return x + 10; };
    cout << "  +10  : " << operation(5) << "\n";

    operation = [](int x) { return x * 10; };
    cout << "  *10  : " << operation(5) << "\n";

    operation = [](int x) { return x * x; };
    cout << "  ^2   : " << operation(5) << "\n";

    // -------------------------------------------------------------------------
    // 9. MUTABLE LAMBDA
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 9: Mutable lambda ===\n";
    int total = 0;
    auto tambah = [total](int x) mutable {
        total += x;       // boleh mengubah capture by value karena mutable
        return total;
    };
    cout << "  tambah(10) = " << tambah(10) << "\n";
    cout << "  tambah(20) = " << tambah(20) << "\n";
    cout << "  (total di luar tetap " << total << " -> capture by value)\n";

    // -------------------------------------------------------------------------
    // 10. GENERIC LAMBDA (C++14) - auto pada parameter
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 10: Generic lambda (auto parameter) ===\n";
    auto cetakTipe = [](auto nilai) {
        cout << "    nilai = " << nilai << "\n";
    };
    cetakTipe(42);
    cetakTipe(3.14);
    cetakTipe(string("teks"));

    // Generic lambda untuk sort container berbeda
    vector<string> kata = {"banana", "apel", "jeruk"};
    sort(kata.begin(), kata.end(),
              [](const auto& a, const auto& b) { return a.size() < b.size(); });
    cout << "  Kata urut panjang: ";
    for (const auto& k : kata) cout << k << " ";
    cout << "\n";

    // -------------------------------------------------------------------------
    // 11. IMMEDIATE FUNCTION (C++20) -eksekusi langsung
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 11: Catatan C++20 ===\n";
    cout << "  std::invoke / std::bind / immediate function [=]() { ... }()\n";
    cout << "  adalah fitur C++20 yang bisa dipelajari sebagai materi lanjutan.\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Buat program yang memakai lambda untuk sorting dengan kriteria custom.
//   2. Gunakan lambda untuk memvalidasi input (dengan capture pesan error).
//   3. Buat std::vector<std::function<...>> berisi beberapa operasi matematika,
//      lalu jalankan semuanya.
//   4. Tulis lambda yang mengembalikan std::vector hasil filter.
//   5. Bandingkan: gunakan std::function vs template untuk callback -
//      Mana yang lebih baik? (lihat trade-off di materi 35).
//   6. Buat lambda rekursif memakai std::function (C++17).
// =============================================================================
