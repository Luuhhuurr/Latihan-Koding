// =============================================================================
// MATERI 09 - PERULANGAN DO WHILE
// =============================================================================
//
// BENTUK DASAR:
//   do { ... } while (kondisi);
//
// CARA KERJA (BEDA DENGAN WHILE!):
//   1. Statement di dalam loop PASTI dieksekusi minimal 1 KALI
//   2. Baru kemudian kondisi dicek
//   3. Jika true, statement diulang lagi
//
//   while  -> cek dulu, baru jalan  (bisa 0 kali)
//   do-while -> jalan dulu, baru cek (PASTI minimal 1 kali)
//
// KAPAN PAKAI DO WHILE?
//   - Saat statement PASTI harus dijalankan minimal satu kali
//   - Contoh: validasi input (meminta input sampai benar), menu yang selalu
//     ditampilkan setidaknya sekali, game yang selalu punya minimal 1 giliran
//
// CATATAN: titik koma di akhir while (); WAJIB ada!
//
// =============================================================================

#include <iostream>
#include <string>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

int main() {
    // -------------------------------------------------------------------------
    // 1. DEMONSTRASI PERBEDAAN WHILE vs DO WHILE
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: while vs do-while ===\n";
    int nilai = 100;   // kondisi langsung false

    cout << "--- while (nilai = 100) ---\n";
    while (nilai < 50) {
        cout << "Ini TIDAK akan tercetak\n";
        nilai++;
    }
    cout << "(while: body tidak dijalankan sama sekali)\n";

    cout << "--- do-while (nilai = 100) ---\n";
    do {
        cout << "Ini PASTI tercetak minimal 1 kali\n";
        nilai++;
    } while (nilai < 50);
    cout << "(do-while: bodyminimal dijalankan 1 kali)\n";

    // -------------------------------------------------------------------------
    // 2. VALIDASI INPUT (pola paling umum pakai do-while)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Validasi input dengan do-while ===\n";
    int umur = 0;
    do {
        cout << "Masukkan umur (1-150): ";
        // Cek hasil baca: tanpa ini, saat EOF umur berisi 0 -> validasi
        // selalu gagal -> do-while berjalan tanpa akhir.
        if (!(cin >> umur)) {
            cout << "\n[Input tidak terbaca / EOF - validasi dihentikan]\n";
            break;
        }
        if (umur < 1 || umur > 150) {
            cout << "Tidak valid! Coba lagi.\n";
        }
    } while (umur < 1 || umur > 150);

    if (umur >= 1 && umur <= 150) {
        cout << "Umur tersimpan: " << umur << "\n";
    }

    // -------------------------------------------------------------------------
    // 3. MENU INTERAKTIF (menu selalu tampil minimal sekali)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Menu interaktif ===\n";
    int pilihan = 0;
    int totalBelanja = 0;
    string daftar;

    do {
        cout << "\n=== MENU TOKO ===\n";
        cout << "1. Beli Baju    (Rp 75.000)\n";
        cout << "2. Beli Sepatu  (Rp 150.000)\n";
        cout << "3. Beli Topi    (Rp 35.000)\n";
        cout << "4. Lihat Total\n";
        cout << "5. Selesai\n";
        cout << "Pilihan: ";
        if (!(cin >> pilihan)) {
            cout << "\n[Input tidak terbaca / EOF - menu dihentikan]\n";
            break;
        }

        switch (pilihan) {
            case 1:
                totalBelanja += 75000;
                daftar += "Baju, ";
                break;
            case 2:
                totalBelanja += 150000;
                daftar += "Sepatu, ";
                break;
            case 3:
                totalBelanja += 35000;
                daftar += "Topi, ";
                break;
            case 4:
                cout << "\nTotal belanja: Rp " << totalBelanja << "\n";
                cout << "Item        : " << daftar << "\n";
                break;
            case 5:
                cout << "\nTerima kasih! Total: Rp " << totalBelanja << "\n";
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 5);

    // -------------------------------------------------------------------------
    // 4. MENGHITUNG TOTAL SAMPAI HARGA MENCAPAI BATAS
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Kumpulkan minimal 100.000 ===\n";
    int hargaBarang = 25000;
    int total = 0;
    int barangDibeli = 0;

    do {
        total += hargaBarang;
        barangDibeli++;
        cout << "  Beli barang ke-" << barangDibeli
                  << ", total = Rp " << total << "\n";
    } while (total < 100000);

    cout << "Selesai! Total: Rp " << total << " (" << barangDibeli << " barang)\n";

    // -------------------------------------------------------------------------
    // 5. DO WHILE DENGAN VARIABEL DI DALAM BLOK
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: scope variabel di dalam do-while ===\n";
    int i = 0;
    do {
        int nilaiDalam = i * 10;     // variabel ini hanya hidup di dalam blok
        cout << "nilaiDalam = " << nilaiDalam << "\n";
        i++;
    } while (i < 3);

    // std::cout << nilaiDalam;   // ERROR: di luar scope

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ubah validasi umur di atas agar memakai while, bandingkan perilakunya.
//   2. Buat program "input PIN" maksimal 3 percobaan dengan do-while.
//   3. Program tebak angka (computer random 1-100, maksimal 7 tebakan)
//      pakai do-while.
//   4. Tulis program yang meminta banyak kata lalu menghitung jumlah kata.
//   5. Ubah menu toko: tambahkan opsi "hapus barang terakhir" dengan stack
//      sederhana (array) + do-while.
// =============================================================================
