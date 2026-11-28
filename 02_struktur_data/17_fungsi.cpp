// =============================================================================
// MATERI 17 - FUNGSI (FUNCTION)
// =============================================================================
//
// ANATOMI FUNGSI:
//   [tipeKembalian] namaFungsi([parameter]) { ... return nilai; }
//
//   int tambah(int a, int b) {
//       return a + b;
//   }
//
// JENIS FUNGSI BERDASARKAN PARAMETER:
//
//   1. Pass by value  : int f(int x)        -> salinan, asli tidak berubah
//   2. Pass by reference : int f(int& x)     -> asli berubah
//   3. Pass by pointer : int f(int* x)      -> asli berubah
//   4. Default argument : int f(int x, int y = 10)
//   5. Reference return : int& f()           -> mengembalikan referensi
//   6. Overloading   : fungsi dengan nama sama tapi parameter berbeda
//
// PARAMETER KONSTANTA (const) - best practice:
//   void cetak(const std::string& nama)  -> jelas read-only, tanpa copy
//
// CATATAN PENTING:
//   - Fungsi yang TIDAK mengembalikan nilai harus bertipe void
//   - Fungsi boleh dipanggil SEBELUM dideklarasikan jika ada prototipe
//   -.return pada fungsi non-void WAJIB ada di semua jalur
//   - void main() TIDAK Standar (pakai int main())
//
// =============================================================================

#include <iostream>
#include <string>
#include <algorithm>    // untuk std::minmax_element

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// ---------------------------------------------------------------------------
// Prototipe fungsi (deklarasi) - dipakai jika fungsi didefinisikan SETELAH main
// ---------------------------------------------------------------------------
int bagi(int a, int b);
void salam(string nama, string sapaan = "Halo");
int faktorial(int n);
void cetakTabel(int baris, int kolom);
void variabelLokal();

// ---------------------------------------------------------------------------
// 1. FUNGSI SEDERHANA (nilai balik)
// ---------------------------------------------------------------------------
int tambah(int a, int b) {
    return a + b;
}

// ---------------------------------------------------------------------------
// 2. FUNGSI VOID (tanpa nilai balik)
// ---------------------------------------------------------------------------
void cetakJudul(const string& judul) {
    cout << "\n===== " << judul << " =====\n";
}

// ---------------------------------------------------------------------------
// 3. FUNGSI DENGAN DEFAULT ARGUMENT
// ---------------------------------------------------------------------------
double luasPersegiPanjang(double panjang, double lebar = 5.0) {
    return panjang * lebar;
}

// ---------------------------------------------------------------------------
// 4. FUNGSI YANG MENGEMBALIKAN LEBIH DARI SATU NILAI (lewat pointer/reference)
// ---------------------------------------------------------------------------
void hitungStatistik(const int arr[], int n, int& min, int& max, double& rata) {
    min = arr[0];
    max = arr[0];
    int total = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] < min) min = arr[i];
        if (arr[i] > max) max =arr[i];
        total += arr[i];
    }
    rata = static_cast<double>(total) / n;
}

// ---------------------------------------------------------------------------
// 5. FUNGSI REKURSIF (memanggil dirinya sendiri)
// ---------------------------------------------------------------------------
int faktorialRekursif(int n) {
    if (n <= 1) return 1;              // base case
    return n * faktorialRekursif(n - 1);
}

// ---------------------------------------------------------------------------
// 6. FUNGSI DENGAN ARRAY SEBAGAI PARAMETER
// ---------------------------------------------------------------------------
void cetakArray(const int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << "\n";
}

int main() {
    // -------------------------------------------------------------------------
    // 1. MEMANGGIL FUNGSI SEDERHANA
    // -------------------------------------------------------------------------
    cetakJudul("LATIHAN 1: Fungsi sederhana");

    int hasil = tambah(15, 25);
    cout << "tambah(15, 25) = " << hasil << "\n";

    // Langsung dipakai dalam ekspresi
    cout << "tambah(10, 5) * 2 = " << (tambah(10, 5) * 2) << "\n";

    // -------------------------------------------------------------------------
    // 2. FUNGSI VOID
    // -------------------------------------------------------------------------
    cetakJudul("LATIHAN 2: Fungsi void");
    cetakJudul("Ini dipanggil dari fungsi void");

    // -------------------------------------------------------------------------
    // 3. DEFAULT ARGUMENT
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Default argument ===\n";
    cout << "luas(10, 5)     = " << luasPersegiPanjang(10, 5) << "\n";
    cout << "luas(10)        = " << luasPersegiPanjang(10) << " (lebar default 5)\n";

    salam("Budi");
    salam("Andi", "Selamat pagi");

    // -------------------------------------------------------------------------
    // 4. FUNGSI DENGAN BANYAK NILAI KEMBALI
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Banyak nilai balik ===\n";
    int data[6] = {45, 78, 22, 91, 60, 33};
    int minVal, maxVal;
    double rataVal;

    hitungStatistik(data, 6, minVal, maxVal, rataVal);
    cout << "Array     : ";
    cetakArray(data, 6);
    cout << "Minimum   : " << minVal << "\n";
    cout << "Maksimum  : " << maxVal << "\n";
    cout << "Rata-rata : " << rataVal << "\n";

    // Alternatif modern: std::tuple (C++11)
    auto hasilTuple = minmax_element(data, data + 6);
    cout << "\nDengan std::minmax_element:\n";
    cout << "  min = " << *hasilTuple.first
              << ", max = " << *hasilTuple.second << "\n";

    // -------------------------------------------------------------------------
    // 5. FUNGSI REKURSIF
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Rekursif ===\n";
    cout << "faktorial(5)  = " << faktorial(5) << "\n";
    cout << "faktorial(10) = " << faktorial(10) << "\n";
    cout << "faktorial rekursif(10) = " << faktorialRekursif(10) << "\n";

    // -------------------------------------------------------------------------
    // 6. PROTO TIPE FUNGSI (fungsi yang dipakai sebelum didefinisikan)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Prototipe fungsi ===\n";
    cout << "bagi(20, 4) = " << bagi(20, 4) << "\n";

    // -------------------------------------------------------------------------
    // 7. LOKASI VARIABLE (scope) DALAM FUNGSI
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Scope fungsi ===\n";
    int nilaiMain = 100;
    cout << "nilai di main : " << nilaiMain << "\n";
    variabelLokal();
    cout << "nilai di main setelah fungsi : " << nilaiMain << "\n";

    return 0;
}

// ---------------------------------------------------------------------------
// Fungsi dengan divide-by-zero protection
// ---------------------------------------------------------------------------
int bagi(int a, int b) {
    if (b == 0) {
        cout << "Error: tidak bisa membagi dengan nol!\n";
        return 0;
    }
    return a / b;
}

// ---------------------------------------------------------------------------
// Fungsi dengan default argument
// (nilai default hanya ditulis di DEKLARASI/prototipe, bukan di definisi)
// ---------------------------------------------------------------------------
void salam(string nama, string sapaan) {
    cout << sapaan << ", " << nama << "!\n";
}

// ---------------------------------------------------------------------------
// Fungsi faktorial iteratif
// ---------------------------------------------------------------------------
int faktorial(int n) {
    int hasil = 1;
    for (int i = 2; i <= n; i++) {
        hasil *= i;
    }
    return hasil;
}

// ---------------------------------------------------------------------------
// Fungsi yang mendemonstrasikan scope lokal
// ---------------------------------------------------------------------------
void variabelLokal() {
    int nilaiMain = 999;        // variabel LOKAL yang berbeda
    cout << "nilai di dalam fungsi : " << nilaiMain << "\n";
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Tulis fungsi `bool prima(int n)` dan `bool primaRekursif(int n)`.
//   2. Tulis fungsi konversi suhu (Celsius <-> Fahrenheit) dengan 2 fungsi.
//   3. Tulis fungsi `void tukar(int& a, int& b)` dan bandingkan dengan versi pointer.
//   4. Tulis fungsi yang menerima array + panjang, mengembalikan nilai terbesar.
//   5. Tulis fungsi Fibonacci rekursif dan iteratif, bandingkan hasilnya.
//   6. Gunakan parameter default untuk fungsi diskon(harga, diskon = 10).
// =============================================================================
