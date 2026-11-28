// =============================================================================
// MATERI 13 - ARRAY (LARIK)
// =============================================================================
//
// ARRAY = kumpulan variabel dengan TIPE DATA dan UKURAN yang sama, diakses
//         lewat INDEKS (posisi), dimulai dari 0.
//
// BENTUK DASAR:
//   tipeData namaArray[ukuran];
//
// CONTOH:
//   int nilai[5];              // deklarasi
//   int nilai[5] = {80,90,70,85,95};  // inisialisasi
//   int nilai[5] = {80};      // sisanya otomatis 0
//   int nilai[]  = {80,90,70}; // ukuran ditentukan otomatis (3)
//
// INDEKS:
//   - Berawal dari 0, bukan 1
//   - Elemen terakhir = indeks (ukuran - 1)
//   - Akses di luar jangkauan = UNDEFINED BEHAVIOR (bisa crash)
//
// JENIS ARRAY:
//   1. Array 1 dimensi : int a[5];
//   2. Array 2 dimensi : int matriks[3][3];
//   3. Array multi dimensi : int kubik[2][3][4];
//
// CATATAN: sizeof(array) = ukuran total byte. Jumlah elemen = sizeof/sizeof(elem).
//
// =============================================================================

#include <iostream>
#include <iomanip>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// Deklarasi fungsi di depan main
int jumlahArray(const int arr[], int n);
double rataRata(const int arr[], int n);
void kaliSemua(int arr[], int n);

int main() {
    // -------------------------------------------------------------------------
    // 1. DEKLARASI & INISIALISASI
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Deklarasi array ===\n";

    int nilai[5];                       // deklarasi (isi acak)
    nilai[0] = 85;
    nilai[1] = 90;
    nilai[2] = 78;
    nilai[3] = 92;
    nilai[4] = 88;

    cout << "Isi array: ";
    for (int i = 0; i < 5; i++) {
        cout << nilai[i] << " ";
    }
    cout << "\n";

    // Inisialisasi langsung
    int tahunLahir[] = {2000, 2001, 2002, 2003};
    cout << "\nJumlah elemen tahunLahir : " << sizeof(tahunLahir) / sizeof(tahunLahir[0]) << "\n";
    cout << "Isi: ";
    for (int t : tahunLahir) cout << t << " ";
    cout << "\n";

    // Inisialisasi sebagian -> sisanya 0
    int parsial[5] = {10, 20};
    cout << "\nArray parsial: ";
    for (int p : parsial) cout << p << " ";
    cout << "\n";

    // -------------------------------------------------------------------------
    // 2. MENGHITUNG UKURAN ARRAY
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Ukuran array ===\n";
    double harga[4] = {1000.5, 2000.0, 3000.25, 4000.75};
    int jumlahElemen = sizeof(harga) / sizeof(harga[0]);

    cout << "sizeof(harga)      : " << sizeof(harga) << " byte\n";
    cout << "sizeof(harga[0])   : " << sizeof(harga[0]) << " byte\n";
    cout << "Jumlah elemen      : " << jumlahElemen << "\n";
    cout << "Elemen terakhir    : indeks " << (jumlahElemen - 1) << "\n";

    // -------------------------------------------------------------------------
    // 3. MENJELAJAHI ARRAY (loop + range-for)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Menjelajahi array ===\n";
    int total = 0;
    for (int i = 0; i < jumlahElemen; i++) {
        cout << "harga[" << i << "] = " << fixed << setprecision(2)
                  << harga[i] << "\n";
        total += harga[i];
    }
    cout << "Total   : " << total << "\n";
    cout << "Rata-rata: " << (total / jumlahElemen) << "\n";

    // -------------------------------------------------------------------------
    // 4. OPERASI PADA ARRAY: cari max/min
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Cari max & min ===\n";
    int skor[8] = {72, 95, 88, 60, 100, 77, 83, 91};

    int maks = skor[0];
    int min  = skor[0];
    int indeksMaks = 0;

    for (int i = 1; i < 8; i++) {
        if (skor[i] > maks) {
            maks = skor[i];
            indeksMaks = i;
        }
        if (skor[i] < min) {
            min = skor[i];
        }
    }

    cout << "Nilai tertinggi: " << maks << " (indeks " << indeksMaks << ")\n";
    cout << "Nilai terendah : " << min << "\n";

    // -------------------------------------------------------------------------
    // 5. MENCARI ELEMEN (linear search)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Linear search (cari nilai 83) ===\n";
    int cari = 83;
    int posisi = -1;                       // -1 = tidak ditemukan
    for (int i = 0; i < 8; i++) {
        if (skor[i] == cari) {
            posisi = i;
            break;
        }
    }
    if (posisi != -1) {
        cout << "Nilai " << cari << " ditemukan pada indeks " << posisi << "\n";
    } else {
        cout << "Nilai " << cari << " tidak ditemukan\n";
    }

    // -------------------------------------------------------------------------
    // 6. ARRAY 2 DIMENSI (MATRIKS)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Matriks 3x3 ===\n";
    int matriks[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    cout << "Matriks:\n";
    for (int baris = 0; baris < 3; baris++) {
        for (int kolom = 0; kolom < 3; kolom++) {
            cout << setw(4) << matriks[baris][kolom];
        }
        cout << "\n";
    }

    // Transpos matriks (baris <-> kolom)
    int transpos[3][3];
    for (int b = 0; b < 3; b++) {
        for (int k = 0; k < 3; k++) {
            transpos[k][b] = matriks[b][k];
        }
    }

    cout << "Transpos:\n";
    for (int b = 0; b < 3; b++) {
        for (int k = 0; k < 3; k++) {
            cout << setw(4) << transpos[b][k];
        }
        cout << "\n";
    }

    // -------------------------------------------------------------------------
    // 7. ARRAY SEBAGAI PARAMETER FUNGSI
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Array sebagai parameter fungsi ===\n";
    int data[5] = {10, 20, 30, 40, 50};
    cout << "Jumlah data: " << jumlahArray(data, 5) << "\n";
    cout << "Rata-rata  : " << rataRata(data, 5) << "\n";

    // -------------------------------------------------------------------------
    // 8. ARRAY SEBAGAI PARAMETER YANG DIUBAH (isi array berubah setelah fungsi)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: Ubah isi array lewat fungsi ===\n";
    int dataKali[4] = {1, 2, 3, 4};

    cout << "Sebelum : ";
    for (int d : dataKali) cout << d << " ";
    cout << "\n";

    kaliSemua(dataKali, 4);

    cout << "Sesudah : ";
    for (int d : dataKali) cout << d << " ";
    cout << "\n";

    // -------------------------------------------------------------------------
    // 9. ARRAY 3 DIMENSI
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 9: Array 3 dimensi (kubik 2x2x2) ===\n";
    int kubik[2][2][2];
    int angka = 1;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            for (int k = 0; k < 2; k++) {
                kubik[i][j][k] = angka++;
            }
        }
    }
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            for (int k = 0; k < 2; k++) {
                cout << setw(4) << kubik[i][j][k];
            }
            cout << "\n";
        }
        cout << "---\n";
    }

    return 0;
}

// ---------------------------------------------------------------------------
// Helper: menjumlahkan isi array
// ---------------------------------------------------------------------------
int jumlahArray(const int arr[], int n) {
    int total = 0;
    for (int i = 0; i < n; i++) {
        total += arr[i];
    }
    return total;
}

// ---------------------------------------------------------------------------
// Helper: menghitung rata-rata
// ---------------------------------------------------------------------------
double rataRata(const int arr[], int n) {
    if (n == 0) return 0.0;              // hindari pembagian dengan nol
    return static_cast<double>(jumlahArray(arr, n)) / n;
}

// ---------------------------------------------------------------------------
// Helper: mengalikan semua elemen array dengan 10
// Array yang dikirim sebagai parameter AKAN berubah isinya (pass by reference
// lewat pointer yang otomatis deklarasi array).
// ---------------------------------------------------------------------------
void kaliSemua(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] *= 10;
    }
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Buat program yang membaca 5 nilai dari user, lalu menampilkan:
//      nilai tertinggi, terendah, rata-rata, dan jumlah nilai di atas rata-rata.
//   2. Implementasikan pengurutan array (sorting) ascend & descend TANPA
//      memakai std::sort (gunakan algoritma bubble sort).
//   3. Hitung Determinan matriks 3x3 memakai array 2 dimensi.
//   4. Buat program "kalkulator matriks": jumlah matriks 3x3, kalikan matriks.
//   5. Ubah fungsi jumlahArray agar bisa bekerja pada array double.
//   6. Tampilkan pesan error yang terjadi saat mengakses indeks di luar jangkauan
//      (tidak direkomendasikan, tapi untuk memahami UB).
// =============================================================================

