// =============================================================================
// MATERI 16 - REFERENCE (REFERENSI)
// =============================================================================
//
// REFERENCE = "nama lain" (alias) untuk sebuah variabel yang SUDAH ADA.
// Berbeda dengan pointer: reference TIDAK bisa di-null dan TIDAK bisa
// di-reassign setelah dibuat.
//
// BENTUK DASAR:
//   int nilai = 10;
//   int& ref = nilai;    // ref adalah nama lain untuk nilai
//   ref = 20;            // nilai ikut berubah jadi 20
//
// PERBEDAAN POINTER vs REFERENCE:
//
//   | Aspek            | Pointer                 | Reference            |
//   |------------------|-------------------------|----------------------|
//   | Inisialisasi     | boleh nullptr           | WAJIB ada target     |
//   | Bisa di-null?    | ya                      | tidak                |
//   | Bisa di-reassign?| ya                      | tidak                |
//   | Perlu * saat akses| ya                     | tidak                |
//   | Ukuran           | 8 byte (alamat)         | sizeof tipe aslinya  |
//
// FUNGSI DENGAN REFERENCE (pass by reference) - paling umum di C++:
//   void ubah(int& x) { x = 100; }   -> variabel asli di main berubah
//
// CATATAN: reference di parameter fungsi = cara TERBAIK menghindari salinan
// data besar (misal std::vector) sekaligus bisa diubah.
//
// =============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// ---------------------------------------------------------------------------
// Struct yang dipakai pada LATIHAN 5
// ---------------------------------------------------------------------------
struct DataKaryawan {
    string nama;
    int umur;
    long gaji;

    void tampilkan() const {
        cout << "  Nama : " << nama << ", umur " << umur
                  << ", gaji " << gaji << "\n";
    }
};

void naikkanGaji(DataKaryawan& k, long tambahan) {
    k.gaji += tambahan;
}

// Deklarasi fungsi di depan main
void tukarNilai(int& a, int& b);
int jumlahElemen(const vector<int>& data);

// Pass by reference: variabel asal BERUBAH
void ubahNilai(int& ref) {
    ref = ref * 2;
    cout << "  (dalam fungsi, ref = " << ref << ")\n";
}

// Pass by value: variabel asal TIDAK berubah
void ubahNilaiSalinan(int salinan) {
    salinan = salinan * 2;
    cout << "  (dalam fungsi, salinan = " << salinan << ")\n";
}

// Reference ke string, hanya dibaca (const reference)
int panjangString(const string& teks) {
    return static_cast<int>(teks.length());
}

// Reference ke array
void tampilkanArray(const int arr[], int n) {
    cout << "  Isi array: ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << "\n";
}

int main() {
    // -------------------------------------------------------------------------
    // 1. DASAR REFERENCE
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Dasar reference ===\n";
    int nilai = 10;
    int& ref = nilai;              // ref = nama lain dari nilai

    cout << "nilai  : " << nilai << "\n";
    cout << "ref    : " << ref << "\n";
    cout << "&nilai : " << &nilai << "\n";
    cout << "&ref   : " << &ref << " (alamat sama -> satu variabel)\n";

    ref = 50;
    cout << "Setelah ref = 50 -> nilai = " << nilai << "\n";

    nilai = 75;
    cout << "Setelah nilai = 75 -> ref = " << ref << "\n";

    // -------------------------------------------------------------------------
    // 2. PASS BY REFERENCE vs PASS BY VALUE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Reference vs Value ===\n";
    int angka = 10;

    cout << "Pass by value:\n";
    ubahNilaiSalinan(angka);
    cout << "  di main, angka = " << angka << " (TIDAK berubah)\n";

    cout << "Pass by reference:\n";
    ubahNilai(angka);
    cout << "  di main, angka = " << angka << " (BERUBAH)\n";

    // -------------------------------------------------------------------------
    // 3. REFERENCE SEBAGAI PARAMETER (pola paling umum)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Tukar nilai dua variabel ===\n";
    int a = 10, b = 20;
    cout << "Sebelum tukar : a = " << a << ", b = " << b << "\n";
    tukarNilai(a, b);
    cout << "Sesudah tukar : a = " << a << ", b = " << b << "\n";

    // -------------------------------------------------------------------------
    // 4. CONST REFERENCE (hanya baca, tanpa salinan)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: const reference ===\n";
    string teks = "Belajar C++ Reference";
    cout << "Panjang (const ref) : " << panjangString(teks) << "\n";

    // Menghemat memory: tanpa reference, vector akan di-copy
    vector<int> data = {1, 2, 3, 4, 5};
    cout << "Jumlah elemen : " << jumlahElemen(data) << "\n";

    // -------------------------------------------------------------------------
    // 5. REFERENCE DI DALAM STRUCT DAN CLASS
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Reference di struct ===\n";
    DataKaryawan karyawan = {"Andi", 25, 5000000};
    cout << "Nama  : " << karyawan.nama << "\n";
    cout << "Gaji  : " << karyawan.gaji << "\n";

    naikkanGaji(karyawan, 1000000);
    cout << "Setelah naik gaji : " << karyawan.gaji << "\n";

    // -------------------------------------------------------------------------
    // 6. RETURN REFERENCE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Return reference ===\n";
    int x = 5, y = 9;
    const int& lebihBesar = max(x, y);   // std::max mengembalikan referensi
    cout << "Nilai lebih besar : " << lebihBesar << "\n";

    // -------------------------------------------------------------------------
    // 7. KONSEP PENTING: ALIASING DAN DEAD STORE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Aliasing (satu variabel, banyak nama) ===\n";
    int nilaiAsli = 100;
    int& alias1 = nilaiAsli;
    int& alias2 = alias1;
    alias2 = 777;
    cout << "nilaiAsli = " << nilaiAsli
              << ", alias1 = " << alias1
              << ", alias2 = " << alias2 << "\n";
    cout << "Semua menunjuk variabel yang sama.\n";

    return 0;
}

// ---------------------------------------------------------------------------
// Tukar dua nilai memakai reference
// ---------------------------------------------------------------------------
void tukarNilai(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

// ---------------------------------------------------------------------------
// Jumlah elemen vector tanpa menyalin datanya (const reference)
// ---------------------------------------------------------------------------
int jumlahElemen(const vector<int>& data) {
    int total = 0;
    for (int nilai : data) {
        total += nilai;
    }
    return total;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Tulis fungsi `void tukarPointer(int* a, int* b)` lalu bandingkan hasilnya
//      dengan fungsi tukarNilai(int& a, int& b).
//   2. Buat fungsi yang menerima std::vector<int>& dan mengurutkannya di tempat.
//   3. Demonstrasikan bahwa reference harus diinisialisasi: `int& ref;` -> error.
//   4. Tulis fungsi yang mengembalikan reference ke elemen terbesar sebuah array.
//   5. Gunakan reference dalam fungsi yang menerima banyak parameter (misal
//      hitungVolume(double& panjang, double& lebar, double& tinggi)).
// =============================================================================
