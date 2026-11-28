// =============================================================================
// MATERI 07 - PERULANGAN FOR
// =============================================================================
//
// BENTUK DASAR:
//   for (inisialisasi; kondisi; increment) { ... }
//
//   for (int i = 0; i < 5; i++) { ... }
//   |     |          |     |
//   |     |          |     +-- bagian increment (dijalankan SETELAH per iterasi)
//   |     |          +-------- kondisi (dicek SEBELUM per iterasi)
//   |     +------------------- inisialisasi (dijalankan SEKALI di awal)
//   +------------------------- variabel kontrol perulangan
//
// VARIAN:
//   - for dengan lebih dari 1 variabel: for (int i = 0, j = 10; i < j; i++, j--)
//   - for tanpa variabel:     for (;;) { ... break; }  (setara while(true))
//   - for dengan langkah lain: for (int i = 0; i <= 20; i += 5)
//
// PERINGATAN: HATI-HATI dengan kondisi perulangan tak berujung (infinite loop)!
//
// =============================================================================

#include <iostream>
#include <iomanip>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

int main() {
    // -------------------------------------------------------------------------
    // 1. FOR SEDERHANA
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: For sederhana (0 sampai 4) ===\n";
    for (int i = 0; i < 5; i++) {
        cout << "Hello, nomor " << i << "!\n";
    }

    // -------------------------------------------------------------------------
    // 2. FOR DENGAN VARIABEL DI LUAR BLOK
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Variabel i di luar blok ===\n";
    int i;   // deklarasi di luar, supaya bisa dipakai setelah loop
    for (i = 1; i <= 10; i++) {
        if (i % 2 == 0) {
            continue;   // lewati ke iterasi berikutnya
        }
        cout << "Bilangan ganjil: " << i << "\n";
    }
    cout << "Nilai i setelah loop: " << i << " (sudah 11)\n";

    // -------------------------------------------------------------------------
    // 3. FOR DENGAN LANGKAH BERBEDA
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: For dengan langkah +5 ===\n";
    for (int x = 0; x <= 100; x += 5) {
        cout << x << " ";
    }
    cout << "\n";

    // Hitung mundur
    cout << "Hitung mundur: ";
    for (int t = 10; t > 0; t--) {
        cout << t << " ";
    }
    cout << "LIFTOFF!\n";

    // -------------------------------------------------------------------------
    // 4. FOR DENGAN DUA VARIABEL
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Dua variabel kontrol ===\n";
    for (int baris = 1, kolom = 1; baris <= 3 && kolom <= 3; baris++, kolom++) {
        cout << "(" << baris << "," << kolom << ") ";
    }
    cout << "\n";

    // -------------------------------------------------------------------------
    // 5. FOR MENYISIPKAN SPACE DI AWAL (indentasi tabel)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Menampilkan tabel (indentasi) ===\n";
    for (int baris = 1; baris <= 5; baris++) {
        for (int kolom = 1; kolom <= 5; kolom++) {
            cout << setw(5) << baris * kolom;
        }
        cout << "\n";
    }

    // -------------------------------------------------------------------------
    // 6. PERULANGAN DENGAN KONDISI KOMPLEKS
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Bilangan prima (2 sampai 50) ===\n";
    for (int n = 2; n <= 50; n++) {
        bool prima = true;
        for (int d = 2; d * d <= n; d++) {   // cukup cek sampai akar kuadrat
            if (n % d == 0) {
                prima = false;
                break;
            }
        }
        if (prima) {
            cout << n << " ";
        }
    }
    cout << "\n";

    // -------------------------------------------------------------------------
    // 7. MENJumlahKAN DARI 1 SAMPAI N (rumus & loop)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Jumlah 1..N ===\n";
    int n = 10;
    int total = 0;
    for (int k = 1; k <= n; k++) {
        total += k;
    }
    cout << "Loop     : 1+2+...+" << n << " = " << total << "\n";
    cout << "Rumus    : n(n+1)/2 = " << (n * (n + 1) / 2) << "\n";

    // -------------------------------------------------------------------------
    // 8. FOR TANPA VARIABEL KONTROL
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: for(;;) dengan break ===\n";
    int hitungan = 0;
    for (;;) {
        hitungan++;
        if (hitungan >= 5) {
            cout << "Berhenti setelah " << hitungan << " iterasi\n";
            break;
        }
    }

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Cetak tabel perkalian 1-10 untuk angka yang diinput user.
//   2. Cetak pola segitiga dengan for bersarang (baris 1..5, kolom 1..baris).
//   3. Cetak pola piramida angka terbalik (5, 4 5, 3 4 5, dst).
//   4. Hitung faktorial dengan loop (n! = 1*2*3*...*n).
//   5. Tulis program yang membalik angka (1234 -> 4321).
//   6. Perhatikan infinite loop: hapus kondisi penutupnya dan Ctrl+C untuk stop.
// =============================================================================
