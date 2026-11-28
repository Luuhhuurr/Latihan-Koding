// =============================================================================
// MATERI 34 - TEMPLATE FUNGSI (GENERIC FUNCTION)
// =============================================================================
//
// TEMPLATE = pola untuk membuat kode yang bekerja dengan BEBERAPA tipe data
//             tanpa menulis ulang berkali-kali. Compiler membuat instantiasi
//             khusus untuk setiap tipe yang dipakai (compile-time polymorphism).
//
// BENTUK DASAR:
//
//   template <typename T>
//   T namaFungsi(T a, T b) {
//       return a + b;
//   }
//
// ATAU (bentuk lama):
//
//   template <class T>
//   T namaFungsi(T a, T b) { ... }
//
// PANGGILAN:
//
//   tambah<int>(1, 2);      // tipe eksplisit
//   tambah(1, 2);           // tipe disimpulkan otomatis
//   tambah(1.5, 2.5);      // instantiate untuk double
//   tambah("a", "b");      // instantiate untuk const char*
//
// TIPE PARAMETER TEMPLATE:
//
//   | Bentuk                       | Keterangan                          |
//   |------------------------------|-------------------------------------|
//   | typename T                    | tipe tunggal                        |
//   | typename T, typename U       | dua tipe berbeda                   |
//   | typename T[N]                 | array berukuran compile-time         |
//   | typename T                    | tipe tak dikenal                    |
//   | typename T = int              | default template argument           |
//   | template <template<class> class C> | template parameter              |
//
// CATATAN PENTING:
//
//   - Template = POLYMORPHISM COMPILE-TIME (berbeda dengan virtual function
//     yang runtime polymorphism)
//   - Error template baru muncul saat INSTANTIATE (ketika tipe dipakai),
//     bukan saat file dikompilasi -> pesan error bisa membingungkan
//   - Parameter fungsi TKR (Type Constrained) di C++20: template <typename T>
//     std::integral
//
// =============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <type_traits>   // untuk std::is_integral_v, std::is_same_v, dll

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// ---------------------------------------------------------------------------
// 1. TEMPLATE FUNGSI SEDERHANA
// ---------------------------------------------------------------------------
template <typename T>
T tambah(T a, T b) {
    return a + b;
}

// ---------------------------------------------------------------------------
// 2. TEMPLATE DENGAN LEBIH DARI SATU TIPE
// ---------------------------------------------------------------------------
template <typename T, typename U>
void cetakDua(const T& a, const U& b) {
    cout << "  Nilai 1 : " << a << "\n";
    cout << "  Nilai 2 : " << b << "\n";
}

// ---------------------------------------------------------------------------
// 3. TEMPLATE DENGAN TIPE KHUSUS
// ---------------------------------------------------------------------------
template <typename T>
string tipeData(const T& nilai) {
    (void)nilai;   // parameter tidak dipakai, hanya tipenya yang penting
    if constexpr (is_integral_v<T>) {
        return "Tipe bulat (integer)";
    } else if constexpr (is_floating_point_v<T>) {
        return "Tipe desimal (floating point)";
    } else if constexpr (is_same_v<T, string>) {
        return "Tipe string";
    } else if constexpr (is_same_v<T, bool>) {
        return "Tipe boolean";
    } else {
        return "Tipe lainnya";
    }
}

// ---------------------------------------------------------------------------
// 4. TEMPLATE DENGAN PARAMETER ARRAY UKURAN COMPILE-TIME
// ---------------------------------------------------------------------------
template <typename T, int N>
T rataArray(const T (&arr)[N]) {
    T total = T{};
    for (int i = 0; i < N; i++) {
        total += arr[i];
    }
    return total / N;
}

// ---------------------------------------------------------------------------
// 5. TEMPLATE DENGAN DEFAULT ARGUMENT
// ---------------------------------------------------------------------------
template <typename T = int>
T kaliDefault(T a, T b) {
    return a * b;
}

// ---------------------------------------------------------------------------
// 6. TEMPLATE DENGAN PARAMETER NON-TYPE
// ---------------------------------------------------------------------------
template <typename T, int pengali>
T kaliKonstanta(T nilai) {
    return nilai * pengali;
}

// ---------------------------------------------------------------------------
// 7. TEMPLATE DENGAN KONSTRAIN (C++20) - versi sederhana pakai if constexpr
// ---------------------------------------------------------------------------
template <typename T>
T nilaiMaksimum(T a, T b) {
    return (a > b) ? a : b;
}

template <typename T>
T nilaiMinimum(T a, T b) {
    return (a < b) ? a : b;
}

// ---------------------------------------------------------------------------
// 8. TEMPLATE UNTUK KONTAINER (GENERIC CONTAINER HELPER)
// ---------------------------------------------------------------------------
template <typename T>
void cetakSemua(const vector<T>& data) {
    cout << "  [";
    for (size_t i = 0; i < data.size(); i++) {
        if (i > 0) cout << ", ";
        cout << data[i];
    }
    cout << "]\n";
}

template <typename T>
void cetakSemua(const vector<vector<T>>& data) {
    cout << "  [\n";
    for (const auto& baris : data) {
        cout << "    [";
        for (size_t i = 0; i < baris.size(); i++) {
            if (i > 0) cout << ", ";
            cout << baris[i];
        }
        cout << "]\n";
    }
    cout << "  ]\n";
}

// ---------------------------------------------------------------------------
// 9. TEMPLATE DENGAN VARIADIC (PACK)
// ---------------------------------------------------------------------------
template <typename... Args>
void cetakSemuaArgumen(Args... args) {
    cout << "  " << sizeof...(args) << " argumen: ";
    // gunakan fold expression (C++17)
    ((cout << args << " "), ...);
    cout << "\n";
}

template <typename T, typename... Sisa>
T jumlahSemua(T pertama, Sisa... args) {
    if constexpr (sizeof...(args) == 0) {
        return pertama;
    } else {
        return pertama + jumlahSemua(args...);
    }
}

// ---------------------------------------------------------------------------
// 10. TEMPLATE DENGAN TIPE SEBAGAI PARAMETER (template template parameter)
// ---------------------------------------------------------------------------
template <template <typename> class Kontainer, typename T>
void cetakKontainer(const Kontainer<T>& data) {
    cout << "  Elemen:";
    for (const auto& d : data) cout << " " << d;
    cout << "\n";
}

int main() {
    // -------------------------------------------------------------------------
    // 1. TEMPLATE SEDERHANA
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Template fungsi sederhana ===\n";
    cout << "  tambah(5, 3)          = " << tambah(5, 3) << "\n";
    cout << "  tambah(2.5, 3.7)      = " << tambah(2.5, 3.7) << "\n";
    cout << "  tambah<int>(10, 20)   = " << tambah<int>(10, 20) << "\n";
    cout << "  tambah(\"Halo\", \" Duni\") = "
              << tambah(string("Halo"), string(" Duni")) << "\n";

    // -------------------------------------------------------------------------
    // 2. DUA TIPE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Dua tipe berbeda ===\n";
    cetakDua(42, "string ini");
    cetakDua(3.14, true);

    // -------------------------------------------------------------------------
    // 3. MENDETEKSI TIPE (if constexpr - C++17)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Deteksi tipe dengan if constexpr ===\n";
    cout << "  42      -> " << tipeData(42) << "\n";
    cout << "  3.14    -> " << tipeData(3.14) << "\n";
    cout << "  \"halo\"  -> " << tipeData(string("halo")) << "\n";
    cout << "  true    -> " << tipeData(true) << "\n";
    cout << "  3.14f   -> " << tipeData(3.14f) << "\n";

    // -------------------------------------------------------------------------
    // 4. TEMPLATE DENGAN UKURAN ARRAY
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Template dengan ukuran array ===\n";
    int angka[] = {80, 90, 70, 100, 60};
    double nilai[] = {85.5, 90.25, 78.0};

    cout << "  Rata-rata angka : " << rataArray(angka) << "\n";
    cout << "  Rata-rata nilai : " << rataArray(nilai) << "\n";

    // -------------------------------------------------------------------------
    // 5. DEFAULT ARGUMENT & NON-TYPE PARAMETER
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Default & non-type parameter ===\n";
    cout << "  kaliDefault(3, 4)        = " << kaliDefault(3, 4) << "\n";
    cout << "  kaliDefault<double>(1.5, 2.0) = "
              << kaliDefault<double>(1.5, 2.0) << "\n";
    cout << "  kaliKonstanta<int,10>(5)  = " << kaliKonstanta<int, 10>(5) << "\n";
    cout << "  kaliKonstanta<double,2>(3.5) = " << kaliKonstanta<double, 2>(3.5) << "\n";

    // -------------------------------------------------------------------------
    // 6. MAKSIMUM & MINIMUM
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Maksimum & minimum ===\n";
    cout << "  max(10, 25)        = " << nilaiMaksimum(10, 25) << "\n";
    cout << "  max(3.5, 2.1)      = " << nilaiMaksimum(3.5, 2.1) << "\n";
    cout << "  max(\"a\", \"b\")      = " << nilaiMaksimum(string("a"), string("b")) << "\n";
    cout << "  min(10, 25)        = " << nilaiMinimum(10, 25) << "\n";

    // -------------------------------------------------------------------------
    // 7. GENERIC CONTAINER
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Fungsi generik untuk container ===\n";
    vector<int> vecInt = {1, 2, 3, 4, 5};
    vector<string> vecStr = {"a", "b", "c"};
    vector<vector<int>> matriks = {{1, 2}, {3, 4, 5}};

    cout << "  Vector int     : "; cetakSemua(vecInt);
    cout << "  Vector string  : "; cetakSemua(vecStr);
    cout << "  Matriks        : "; cetakSemua(matriks);

    // -------------------------------------------------------------------------
    // 8. VARIADIC TEMPLATE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: Variadic template ===\n";
    cetakSemuaArgumen(1, 2.5, "tiga", 'e');
    cout << "  jumlahSemua(1, 2, 3, 4, 5)    = "
              << jumlahSemua(1, 2, 3, 4, 5) << "\n";
    cout << "  jumlahSemua(1.5, 2.5, 3.0)   = "
              << jumlahSemua(1.5, 2.5, 3.0) << "\n";

    // -------------------------------------------------------------------------
    // 9. TEMPLATE SEBAGAI PARAMETER
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 9: Template template parameter ===\n";
    vector<int> data = {7, 8, 9};
    cetakKontainer<vector, int>(data);

    // -------------------------------------------------------------------------
    // 10. TEMPLATE VS OVERLOADING (perbandingan)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 10: Template vs overloading ===\n";
    cout << "  Overloading: butuh 1 fungsi per tipe\n";
    cout << "  Template   : 1 fungsi untuk SEMUA tipe\n";
    cout << "  Tapi template error muncul saat instantiate, bukan saat compile\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Buat template `void tukar(T& a, T& b)` untuk menukar 2 variabel.
//   2. Buat template `T rataRata(const std::vector<T>&)`.
//   3. Buat template `void cetakTerbalik(const std::vector<T>&)`.
//   4. Buat template fungsi yang menerima 2 container berbeda dan menggabungkan.
//   5. Buat template class `Stack<T>` (lihat materi 35) lalu tulis fungsi
//      template yang menerima Stack<T>.
//   6. Coba instantiate template dengan tipe yang tidak mendukung operator +
//      (mis. struct kosong) dan amati pesan error compiler.
// =============================================================================
