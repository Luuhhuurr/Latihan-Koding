// =============================================================================
// MATERI 10 - BREAK, CONTINUE, DAN RETURN DALAM PERULANGAN
// =============================================================================
//
// BREAK    : keluar langsung dari loop terdekat yang sedang berjalan
// CONTINUE : lewati sisa statement di iterasi ini, lanjut ke iterasi berikutnya
// RETURN   : keluar dari fungsi (dan juga dari loop di dalamnya)
//
// PERBEDAAN PENTING continue vs break pada loop bersarang (nested):
//   - break    : keluar dari loop PALING DALAM saja
//   - continue : juga hanya bekerja pada loop paling dalam
//   (gunakan flag/label untuk keluar dari semua loop sekaligus)
//
// =============================================================================

#include <iostream>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// Deklarasi fungsi di depan main (prototipe)
int cariFaktorial(int n);

int main() {
    // -------------------------------------------------------------------------
    // 1. BREAK - keluar dari loop
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Break ===\n";
    cout << "Mencari angka 7 dari 1..20:\n";
    for (int i = 1; i <= 20; i++) {
        if (i == 7) {
            cout << "  ditemukan di posisi " << i << " -> BREAK\n";
            break;                        // keluar dari loop
        }
        cout << "  memeriksa angka " << i << "...\n";
    }

    // -------------------------------------------------------------------------
    // 2. CONTINUE - melewati iterasi saat ini
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Continue (lewati bilangan genap) ===\n";
    for (int i = 1; i <= 20; i++) {
        if (i % 2 == 0) {
            continue;                    // lewati angka genap
        }
        cout << i << " ";
    }
    cout << "\n(hanya bilangan ganjil)\n";

    // -------------------------------------------------------------------------
    // 3. CONTINUE DI DALAM WHILE (PENTING!)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Continue di while (hati-hati infinite loop) ===\n";
    int i = 0;
    while (i < 10) {
        i++;                     // WAJIB: increment harus SEBELUM continue
        if (i % 2 == 0) {
            continue;            // kalau increment placed setelah continue -> infinite loop
        }
        cout << i << " ";
    }
    cout << "\n";

    // -------------------------------------------------------------------------
    // 4. BREAK PADA LOOP BERSARANG (hanya keluar dari loop terdalam)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Break pada loop bersarang ===\n";
    for (int baris = 1; baris <= 3; baris++) {
        for (int kolom = 1; kolom <= 5; kolom++) {
            if (kolom == 4) {
                break;            // keluar dari loop kolom saja
            }
            cout << "(" << baris << "," << kolom << ") ";
        }
    }
    cout << "\n(setiap baris berhenti di kolom 4)\n";

    // -------------------------------------------------------------------------
    // 5. CARA KELUAR DARI SEMUA LOOP BERSARANG (menggunakan flag)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Keluar dari semua loop (flag) ===\n";
    bool selesai = false;
    for (int baris = 1; baris <= 5 && !selesai; baris++) {
        for (int kolom = 1; kolom <= 5; kolom++) {
            if (baris * kolom > 12) {
                cout << "Kondisi terpenuhi di (" << baris << "," << kolom << ")\n";
                selesai = true;         // set flag
                break;                  // keluar dari loop terdalam
            }
        }
    }
    cout << "Loop berhenti total.\n";

    // -------------------------------------------------------------------------
    // 6. RETURN DALAM LOOP - keluar dari FUNGSI
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Return dalam loop ===\n";
    int hasil = cariFaktorial(6);
    cout << "6! = " << hasil << "\n";

    // -------------------------------------------------------------------------
    // 7. KASUS REAL: VALIDASI INPUT DENGAN BREAK
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Input dengan break ===\n";
    while (true) {
        string jawaban;
        cout << "Ketik 'ya' atau 'tidak': ";
        // Cek hasil baca: kalau EOF, >> gagal dan jawaban tetap kosong ->
        // program akan minta input lagi tanpa henti.
        if (!(cin >> jawaban)) {
            cout << "\n[Input tidak terbaca / EOF - perulangan dihentikan]\n";
            break;
        }

        if (jawaban == "ya" || jawaban == "YA") {
            cout << "Terima kasih!\n";
            break;
        } else if (jawaban == "tidak" || jawaban == "TIDAK") {
            cout << "Sampai jumpa.\n";
            break;
        } else {
            cout << "Input tidak valid, coba 'ya' atau 'tidak'.\n";
        }
    }

    return 0;
}

// Fungsi dengan return di dalam loop
int cariFaktorial(int n) {
    int hasil = 1;
    for (int i = 1; i <= n; i++) {
        if (i > 10) {
            cout << "  (nilai terlalu besar, dihentikan)\n";
            break;
        }
        hasil *= i;
    }
    return hasil;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ubah program tebak angka: batasi maksimal 7 tebakan dengan break.
//   2. Cetak bilangan prima 1..50; gunakan continue untuk melewati yang komposit.
//   3. Program pemrosesan data: gunakan continue untuk melewati data tidak valid
//      (misal nilai < 0 pada array nilai mahasiswa).
//   4. Tulis fungsi yang mencari sebuah angka di dalam array dan return
//      indeksnya, atau -1 jika tidak ditemukan.
//   5. Gunakan goto-free "exit loop" dengan flag pada nested loop 3 tingkat.
// =============================================================================
