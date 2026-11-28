// =============================================================================
// MATERI 05 - PERCABANGAN (IF / ELSE IF / ELSE)
// =============================================================================
//
// BENTUK DASAR:
//   if (kondisi) { ... }
//   if (kondisi) { ... } else { ... }
//   if (kondisi1) { ... } else if (kondisi2) { ... } else { ... }
//
// ATURAN PENTING:
//   - Kondisi harus berupa bool (true/false), boleh berupa hasil perbandingan
//   - Blok {} WAJIB dipakai jika statement lebih dari 1 baris
//   - Hanya satu cabang yang akan dieksekusi (yang pertama true)
//   - else diletakkan setelah if, tanpa kondisi
//
// MATEMATIKA: NILAI PEMBULATAN & KONDISI BERGANDA
//   && (AND), || (OR), ! (NOT)
//
// =============================================================================

#include <iostream>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

int main() {
    int nilai;

    cout << "=== LATIHAN 1: Konversi Nilai ke Huruf ===\n";
    cout << "Masukkan nilai (0-100): ";
    cin >> nilai;

    // Rentang dicek dari ATAS ke BAWAH, cek pertama yang cocok langsung dipakai
    if (nilai >= 85) {
        cout << "Grade A - Sangat Baik!\n";
    } else if (nilai >= 75) {
        cout << "Grade B - Baik\n";
    } else if (nilai >= 65) {
        cout << "Grade C - Cukup\n";
    } else if (nilai >= 50) {
        cout << "Grade D - Perlu meningkatkan belajar\n";
    } else {
        cout << "Grade E - Tidak lulus\n";
    }

    // -------------------------------------------------------------------------
    // 2. IF TANPA ELSE (hanya satu kondisi)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Cek Genap/Odd ===\n";
    int bilangan;
    cout << "Masukkan bilangan: ";
    cin >> bilangan;

    if (bilangan % 2 == 0) {
        cout << bilangan << " adalah bilangan GENAP\n";
    }
    if (bilangan % 2 != 0) {
        cout << bilangan << " adalah bilangan GANJIL\n";
    }

    // -------------------------------------------------------------------------
    // 3. IF / ELSE (dua kemungkinan)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Positif / Negatif / Nol ===\n";
    int angka;
    cout << "Masukkan angka: ";
    cin >> angka;

    if (angka > 0) {
        cout << angka << " adalah POSITIF\n";
    } else if (angka < 0) {
        cout << angka << " adalah NEGATIF\n";
    } else {
        cout << angka << " adalah NOL\n";
    }

    // Versi ringkas dengan ternary
    cout << "Status (ternary): "
              << (angka > 0 ? "POSITIF" : (angka < 0 ? "NEGATIF" : "NOL")) << "\n";

    // -------------------------------------------------------------------------
    // 4. KONDISI BERGANDA (&& dan ||)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Kondisi Majemuk ===\n";
    int tahun;
    cout << "Masukkan tahun: ";
    cin >> tahun;

    // Tahun kabisat: habis dibagi 4 TETAPI (tidak habis dibagi 100 ATAU habis dibagi 400)
    bool habis4     = (tahun % 4 == 0);
    bool habis100   = (tahun % 100 == 0);
    bool habis400   = (tahun % 400 == 0);
    bool kabisat    = habis4 && (!habis100 || habis400);

    cout << "Tahun " << tahun << (kabisat ? " adalah tahun KABISAT" :
                                       " bukan tahun kabisat") << "\n";
    cout << "  habis dibagi 4   : " << boolalpha << habis4 << "\n";
    cout << "  habis dibagi 100 : " << habis100 << "\n";
    cout << "  habis dibagi 400 : " << habis400 << "\n";
    cout << noboolalpha;

    // -------------------------------------------------------------------------
    // 5. VALIDASI INPUT (pola sangat umum)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Validasi Input ===\n";
    int umur;
    while (true) {
        cout << "Masukkan umur: ";
        cin >> umur;

        if (umur < 0 || umur > 150) {
            cout << "Umur tidak valid (0-150)! Coba lagi.\n";
        } else if (umur < 12) {
            cout << "Anda termasuk anak-anak.\n";
            break;
        } else if (umur < 18) {
            cout << "Anda remaja.\n";
            break;
        } else {
            cout << "Anda dewasa.\n";
            break;
        }
    }

    // -------------------------------------------------------------------------
    // 6. NILAI ABSOLUT (pakai std::abs) & nilai minimum 3 nilai
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Nilai Terbesar dari 3 angka ===\n";
    double a, b, c;
    cout << "Masukkan 3 angka (pisah spasi): ";
    cin >> a >> b >> c;

    double terbesar = a;
    if (b > terbesar) terbesar = b;
    if (c > terbesar) terbesar = c;

    cout << "Dari " << a << ", " << b << ", " << c
              << " yang terbesar adalah " << terbesar << "\n";

    // Versi dengan operator ?: (nested)
    double maks2 = (a > b) ? a : b;
    maks2 = (maks2 > c) ? maks2 : c;
    cout << "Dengan ternary, terbesar = " << maks2 << "\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Buat program "Cek Suhu" yang menentukan status: < 0 Dingin, 0-30 Dingin
//      Sejuk, 31-35 Hangat, > 35 Panas.
//   2. Buat program cek bilangan prima (harus cek pembagi dari 2 sampai sqrt(n)).
//   3. Ubah program tahun kabisat agar bisa menerima input sampai user ketik
//      "0" untuk berhenti (loop while).
//   4. Tulis ulang validasi umur dengan if/else if/else yang rapi dan
//      terdokumentasi.
//   5. Implementasikan "tebak angka" sederhana: computer memilih angka random
//      1-100, user menebak, program memberi petunjuk "lebih besar"/"lebih kecil".
// =============================================================================
