// =============================================================================
// MATERI 11 - PERULANGAN BERSARANG (NESTED LOOP)
// =============================================================================
//
// Loop di dalam loop = untuk membuat pola 2 dimensi (tabel, matriks, pola).
//
// CARA KERJA:
//   - Loop luar (baris) controlling iterasi dari luar
//   - Loop dalam (kolom) diulang SETIAP ITERASI loop luar
//   - Total iterasi = jumlah iterasi luar x jumlah iterasi dalam
//
// CONTOH POLA:
//   *          **
//   ***        ****
//   *****      ******
//
// CATATAN: INDEX NESTED 0..n-1 (atau 1..n) konsisten, jangan sampai campur.
//
// =============================================================================

#include <iostream>
#include <iomanip>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

int main() {
    // -------------------------------------------------------------------------
    // 1. TABEL PERKALIAN (loop baris x kolom)
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Tabel perkalian 5x5 ===\n";
    cout << "     ";
    for (int k = 1; k <= 5; k++) cout << setw(5) << k;
    cout << "\n";

    for (int baris = 1; baris <= 5; baris++) {
        cout << setw(4) << baris << " |";
        for (int kolom = 1; kolom <= 5; kolom++) {
            cout << setw(5) << baris * kolom;
        }
        cout << "\n";
    }

    // -------------------------------------------------------------------------
    // 2. POLA SEGITIGA (bintang bertambah)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Segitiga bintang ===\n";
    for (int baris = 1; baris <= 5; baris++) {
        for (int kolom = 1; kolom <= baris; kolom++) {
            cout << "* ";
        }
        cout << "\n";
    }

    // -------------------------------------------------------------------------
    // 3. POLA SEGITIGA TERBALIK (bintang berkurang)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Segitiga terbalik ===\n";
    for (int baris = 5; baris >= 1; baris--) {
        for (int kolom = 1; kolom <= baris; kolom++) {
            cout << "* ";
        }
        cout << "\n";
    }

    // -------------------------------------------------------------------------
    // 4. POLA PIRAMIDA TERBALIK (nomor 5, 4 5, 3 4 5, ...)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Piramida angka ===\n";
    int n = 5;
    for (int baris = n; baris >= 1; baris--) {
        for (int kolom = baris; kolom <= n; kolom++) {
            cout << kolom << " ";
        }
        cout << "\n";
    }

    // -------------------------------------------------------------------------
    // 5. POLA PIRAMIDA TENGAH (piramidaterbalik)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Piramida dengan spasi ===\n";
    for (int baris = 1; baris <= 5; baris++) {
        // cetak spasi: 5 - baris
        for (int s = 0; s < (5 - baris); s++) {
            cout << " ";
        }
        // cetak bintang: 2*baris - 1
        for (int b = 0; b < (2 * baris - 1); b++) {
            cout << "*";
        }
        cout << "\n";
    }

    // -------------------------------------------------------------------------
    // 6. MATRIKS (array 2 dimensi)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Matriks 3x3 ===\n";
    int matriks[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    for (int baris = 0; baris < 3; baris++) {
        for (int kolom = 0; kolom < 3; kolom++) {
            cout << setw(4) << matriks[baris][kolom];
        }
        cout << "\n";
    }

    // Jumlah diagonal utama
    int jumlahDiagonal = 0;
    for (int i = 0; i < 3; i++) {
        jumlahDiagonal += matriks[i][i];
    }
    cout << "Jumlah diagonal utama: " << jumlahDiagonal << "\n";

    // -------------------------------------------------------------------------
    // 7. LOOP BERSARANG DENGAN KONDISI (pola angka hollow / hollow)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Kotak hollow ===\n";
    int ukuran = 5;
    for (int baris = 1; baris <= ukuran; baris++) {
        for (int kolom = 1; kolom <= ukuran; kolom++) {
            if (baris == 1 || baris == ukuran || kolom == 1 || kolom == ukuran) {
                cout << "* ";
            } else {
                cout << "  ";
            }
        }
        cout << "\n";
    }

    // -------------------------------------------------------------------------
    // 8. LOOP 3 TINGKAT
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: Loop 3 tingkat ===\n";
    int hasil = 0;
    for (int a = 1; a <= 3; a++) {
        for (int b = 1; b <= 3; b++) {
            for (int c = 1; c <= 3; c++) {
                hasil += a * b * c;
            }
        }
    }
    cout << "Jumlah (a*b*c) untuk a,b,c = 1..3 : " << hasil << "\n";
    cout << "Harapan: (1+2+3)^3 = " << (1 + 2 + 3) * (1 + 2 + 3) * (1 + 2 + 3) << "\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Cetak pola angka segitiga: 1 / 1 2 / 1 2 3 / 1 2 3 4
//   2. Cetak pola Pascal (segitiga binomial).
//   3. Cetak pola X: 5x5 dengan diagonal 'X' dan sisanya spasi.
//   4. Cetak pola zigzag / wave.
//   5. Tampilkan tabelScheduling (jadwal pelajaran 5 hari x 6 jam) memakai
//      array 2 dimensi + loop bersarang.
//   6. Hitung Determinan matriks 3x3 dengan loop bersarang.
// =============================================================================
