// =============================================================================
// MATERI 08 - PERULANGAN WHILE
// =============================================================================
//
// BENTUK DASAR:
//   while (kondisi) { ... }
//
// CARA KERJA:
//   1. Kondisi dicek DULUAN -> jika false, loop TIDAK PERNAH dieksekusi
//      (berbeda dengan do-while yang minimal 1x)
//   2. Selama kondisi true, statement di dalam loop diulang
//   3. WAJIB ada yang mengubah variabel kondisi, jika tidak -> infinite loop!
//
// KAPAN PAKAI WHILE?
//   - Jumlah perulangan TIDAK diketahui di awal (loop berbasis kondisi)
//   - Contoh: validasi input, menu interaktif, memproses antrean
//
// PERBANDINGAN DENGAN FOR:
//   - for  : jumlah iterasi diketahui (umumnya)
//   - while : jumlah iterasi tidak diketahui / berbasis kondisi
//
// =============================================================================

#include <iostream>
#include <iomanip>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

int main() {
    // -------------------------------------------------------------------------
    // 1. WHILE SEDERHANA (hitung mundur)
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Hitung mundur ===\n";
    int hitung = 10;
    while (hitung > 0) {
        cout << hitung << " ";
        hitung--;                       // WAJIB, agar tidak infinite loop
    }
    cout << "0 ... LIFTOFF!\n";

    // -------------------------------------------------------------------------
    // 2. WHILE UNTUK MENGAMBIL INPUT SAMPAI VALID
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Input validasi (while) ===\n";
    int angka = 0;
    while (true) {
        cout << "Masukkan angka 1-10: ";
        // Cek hasil baca: kalau EOF, operator >> gagal dan angka berisi 0.
        // Tanpa cek ini, validasi selalu gagal -> loop tak terbatas!
        if (!(cin >> angka)) {
            cout << "\n[Input tidak terbaca / EOF - loop dihentikan]\n";
            break;
        }

        if (angka < 1 || angka > 10) {
            cout << "Tidak valid, coba lagi!\n";
        } else {
            cout << "Angka valid: " << angka << "\n";
            break;                       // keluar dari loop
        }
    }

    // -------------------------------------------------------------------------
    // 3. WHILE UNTUK MENGUKUR WAKTU / HITUNG MUNDUR
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Simulasi proses (3 detik) ===\n";
    int sisaDetik = 3;
    while (sisaDetik > 0) {
        cout << "Proses berjalan... sisa " << sisaDetik << " detik\n";
        sisaDetik--;
    }
    cout << "Selesai!\n";

    // -------------------------------------------------------------------------
    // 4. WHILE DENGAN KONDISI KOMPLEKS (dua kondisi)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Jumlah digit ===\n";
    int bilangan = 12345;
    int jumlahDigit = 0;
    int sisa = bilangan;

    while (sisa != 0) {
        jumlahDigit++;
        sisa /= 10;      // bagi 10 -> buang digit terakhir
    }
    cout << bilangan << " memiliki " << jumlahDigit << " digit\n";

    // -------------------------------------------------------------------------
    // 5. WHILE UNTUK MENGHILANGKAN SEMUA DIGIT 0 DI TENGAH
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Hilangkan digit 0 ===\n";
    int asli = 1002003;
    int hasil = 0;
    int pangkat10 = 1;
    int temp = asli;

    while (temp > 0) {
        int digit = temp % 10;
        if (digit != 0) {
            hasil += digit * pangkat10;
            pangkat10 *= 10;
        }
        temp /= 10;
    }
    cout << asli << " -> " << hasil << "\n";

    // -------------------------------------------------------------------------
    // 6. WHILE UNTUK MENJumlahKAN SAMPAI KONDISI TERTENTU
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Jumlahkan sampai > 100 ===\n";
    int total = 0, termasuk = 0;
    while (total <= 100) {
        termasuk++;
        total += termasuk;
    }
    cout << "Butuh " << termasuk << " angka, jumlah = " << total << "\n";

    // -------------------------------------------------------------------------
    // 7. MENU INTERAKTIF DENGAN WHILE + FLAG
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Menu interaktif ===\n";
    int pilihan = 0;
    string namaBarang;
    int jumlahBarang = 0;

    while (pilihan != 4) {
        cout << "\n--- MENU ---\n";
        cout << "1. Tambah barang\n";
        cout << "2. Tampilkan daftar\n";
        cout << "3. Reset\n";
        cout << "4. Keluar\n";
        cout << "Pilihan: ";

        // Cek hasil baca: kalau stream sudah EOF, operator >> BERGAGAL dan
        // pilihan TETAP bernilai sebelumnya (0). Tanpa cek ini, program
        // selalu masuk case "default" lalu mengulang tanpa henti.
        if (!(cin >> pilihan)) {
            cout << "\n[Input tidak terbaca / EOF - menu dihentikan]\n";
            break;
        }

        switch (pilihan) {
            case 1:
                cout << "Nama barang  : ";
                if (!(cin >> namaBarang)) {
                    cout << "\n[Input tidak terbaca / EOF - keluar]\n";
                    pilihan = 4;
                    break;
                }
                cout << "Jumlah       : ";
                if (!(cin >> jumlahBarang)) {
                    cout << "\n[Input tidak terbaca / EOF - keluar]\n";
                    pilihan = 4;
                    break;
                }
                break;
            case 2:
                cout << "Barang: " << namaBarang << " x " << jumlahBarang << "\n";
                break;
            case 3:
                namaBarang = "-";
                jumlahBarang = 0;
                cout << "Daftar direset.\n";
                break;
            case 4:
                cout << "Sampai jumpa!\n";
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }
    }

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ubah program tebak angka: computer pilih random 1-100, user menebak,
//      beri petunjuk "lebih besar"/"lebih kecil" (gunakan while).
//   2. Program konversi desimal <-> biner dengan while.
//   3. Menghitung pangkat dengan while (tanpa std::pow).
//   4. Program kasir sederhana: loop sampai total belanja >= 100000.
//   5. Cetak pola bintang segitiga terbalik memakai while.
// =============================================================================
