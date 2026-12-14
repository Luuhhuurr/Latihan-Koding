// =============================================================================
// MATERI 11 - RANGE-BASED FOR LOOP (FOR EACH) - C++11
// =============================================================================
//
// BENTUK DASAR:
//   for (tipe variabel : container) { ... }
//
// BEDANYA DENGAN FOR BIASA:
//   - Tidak perlu indeks, tidak perlu batas atas, tidak perlu increment
//   - Aman dari error "index di luar jangkauan"
//   - Cocok untuk iterasi container: array, vector, string, map, set, dll
//
// ATURAN PENTING:
//   - Variabel dalam range-for harus bisa di-assign DARI elemen container
//     (oleh karena itu pakai & untuk referensi atau auto&)
//   - for (auto x : v)      -> membuat salinan (perubahan tidak memengaruhi v)
//   - for (auto& x : v)     -> referensi ke elemen asli (perubahan MEMPENGARUHI v)
//   - for (const auto& x : v) -> referensi konstanta (tanpa salinan, read-only)
//
// =============================================================================

#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <map>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

int main() {
    // -------------------------------------------------------------------------
    // 1. RANGE FOR PADA ARRAY
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Range for pada array ===\n";
    int nilai[5] = {85, 90, 78, 92, 88};

    int total = 0;
    for (int n : nilai) {
        cout << n << " ";
        total += n;
    }
    cout << "\nTotal: " << total << " | Rata-rata: "
              << (total / 5) << "\n";

    // -------------------------------------------------------------------------
    // 2. MENGGUNAKAN auto
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: auto dalam range for ===\n";
    double harga[4] = {15000.5, 8000.0, 23500.75, 9900.25};
    for (auto h : harga) {
        cout << "Rp " << h << "\n";
    }

    // -------------------------------------------------------------------------
    // 3. PERBEDAAN: SALINAN vs REFERENSI
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Salinan vs Referensi ===\n";
    vector<int> angka = {1, 2, 3, 4, 5};

    cout << "--- for (auto x : angka) - SALINAN ---\n";
    for (auto x : angka) {
        x = x * 10;          // hanya mengubah salinan, angka asli tidak berubah
    }
    cout << "Isi vector: ";
    for (auto x : angka) cout << x << " ";
    cout << "\n";

    cout << "--- for (auto& x : angka) - REFERENSI ---\n";
    for (auto& x : angka) {
        x = x * 10;          // mengubah elemen asli
    }
    cout << "Isi vector: ";
    for (auto x : angka) cout << x << " ";
    cout << "\n";

    cout << "--- for (const auto& x : angka) - READ ONLY ---\n";
    int jumlah = 0;
    for (const auto& x : angka) {
        jumlah += x;
    }
    cout << "Jumlah = " << jumlah << "\n";

    // -------------------------------------------------------------------------
    // 4. RANGE FOR PADA std::vector
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Range for pada vector ===\n";
    vector<string> buah = {"Apel", "Jeruk", "Mangga", "Pisang"};
    for (const auto& b : buah) {
        cout << "- " << b << " (" << b.length() << " huruf)\n";
    }

    // -------------------------------------------------------------------------
    // 5. RANGE FOR PADA std::string (mengulang karakter)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Range for pada string ===\n";
    string kata = "C++";
    for (char c : kata) {
        cout << "[" << c << "] ";
    }
    cout << "\n";

    // Menghitung frekuensi huruf sederhana
    int jumlahVokal = 0;
    for (char c : string("Pemrograman C++ Bahasa Indonesia")) {
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ||
            c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U') {
            jumlahVokal++;
        }
    }
    cout << "Jumlah vokal: " << jumlahVokal << "\n";

    // -------------------------------------------------------------------------
    // 6. RANGE FOR PADA std::array
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Range for pada std::array ===\n";
    array<double, 3> koordinat = {10.5, 20.0, 30.25};
    for (double k : koordinat) {
        cout << k << " ";
    }
    cout << "\n";

    // -------------------------------------------------------------------------
    // 7. RANGE FOR PADA std::map (mendapat key dan value)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Range for pada map ===\n";
    map<string, int> nilaiMurid = {
        {"Andi", 85}, {"Budi", 90}, {"Citra", 78}
    };
    for (const auto& pasangan : nilaiMurid) {
        cout << pasangan.first << " -> " << pasangan.second << "\n";
    }

    // -------------------------------------------------------------------------
    // 8. RANGE FOR DENGAN INDEKS MANUAL (jika butuh indeks)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: Butuh indeks? tetap pakai range-for + counter ===\n";
    int nomor = 1;
    for (const auto& b : buah) {
        cout << nomor++ << ". " << b << "\n";
    }

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ubah seluruh program ini menjadi satu program "Data Nilai Mahasiswa"
//      yang memakai struct + vector + range-for untuk:
//      - menambah data, menampilkan data, mencari nilai tertinggi & terendah,
//        menghitung rata-rata.
//   2. Tulis fungsi yang menerima vector<int> dan mengembalikan vector baru
//      berisi angka yang genap saja (gunakan range-for).
//   3. Bandingkan kode program dengan range-for dan tanpa range-for
//      (manual dengan indeks) - mana yang lebih mudah dibaca?
//   4. Gunakan std::array untuk menyimpan 10 nilai dan cari nilai terbesar.
// =============================================================================
