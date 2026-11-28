// =============================================================================
// MATERI 03 - INPUT & OUTPUT (STANDARD INPUT / OUTPUT)
// =============================================================================
//
// PERBEDAAN std::cout vs std::cin vs std::cerr vs std::clog:
//
//   | Stream | Fungsi                    | Untuk                    |
//   |--------|---------------------------|--------------------------|
//   | cin    | membaca input             | input pengguna           |
//   | cout   | menulis output            | output normal            |
//   | cerr   | menulis output            | pesan error (unbuffered)  |
//   | clog   | writes output             | log informasi (buffered)  |
//
// CATATAN PENTING PADA std::cin:
//   - Whitespaces (spasi, enter, tab) akan dilewati secara otomatis
//   - getline() membaca satu baris penuh termasuk spasi
//   - Setelah pakai getline(), buffer cin perlu dibersihkan dulu
//     dengan cin.ignore(numeric_limits<streamsize>::max(), '\n')
//   - Selalu cek hasil >> dengan if (!(cin >> x)) untuk mendeteksi input salah
//
// =============================================================================

#include <iostream>
#include <string>
#include <limits>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

int main() {
    // -------------------------------------------------------------------------
    // 1. INPUT ANGKA (sederhana)
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Input Angka ===\n";

    int    umur;
    double tinggi;
    char   inisial;

    cout << "Masukkan umur Anda  : ";
    cin >> umur;

    // PERINGATAN: kalau input sudah habis (EOF) atau bukan angka, operator
    // >> BERGAGAL dan variabel diisi 0. Tanpa cek ini, program lanjut
    // memakai data sampah. Selalu cek status stream setelah input.
    if (!cin) {
        cout << "\n[Input tidak terbaca / EOF - program dihentikan]\n";
        return 0;
    }

    cout << "Masukkan tinggi (cm): ";
    cin >> tinggi;

    cout << "Masukkan huruf awal : ";
    cin >> inisial;

    cout << "\nHasil:\n";
    cout << "  Umur     : " << umur << "\n";
    cout << "  Tinggi  : " << tinggi << " cm\n";
    cout << "  Inisial : " << inisial << "\n";
    cout << "  Kuadrat tinggi : " << tinggi * tinggi << "\n";

    // -------------------------------------------------------------------------
    // 2. INPUT STRING TANPA SPASI (operator >>)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Input String (satu kata) ===\n";
    string username;
    cout << "Masukkan username: ";
    cin >> username;
    if (!cin) {
        cout << "\n[Input tidak terbaca / EOF - program dihentikan]\n";
        return 0;
    }
    cout << "Halo, " << username << "! Panjang username Anda: "
              << username.length() << " karakter\n";

    // -------------------------------------------------------------------------
    // 3. INPUT STRING DENGAN SPASI (getline)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Input String (banyak kata) ===\n";

    // Membersihkan sisa newline dari operator >> sebelumnya
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string namaLengkap, alamat;
    cout << "Masukkan nama lengkap: ";
    if (!getline(cin, namaLengkap)) {
        cout << "\n[Input tidak terbaca / EOF - program dihentikan]\n";
        return 0;
    }

    cout << "Masukkan alamat      : ";
    getline(cin, alamat);

    cout << "Nama  : " << namaLengkap << "\n";
    cout << "Alamat: " << alamat << "\n";

    // -------------------------------------------------------------------------
    // 4. VALIDASI INPUT - memastikan angka yang dimasukkan valid
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Input dengan Validasi ===\n";
    int angka;
    while (true) {
        cout << "Masukkan angka bulat (1-100): ";
        if (cin >> angka) {
            if (angka >= 1 && angka <= 100) {
                cout << "Angka valid: " << angka << "\n";
                break;
            }
            cout << "Di luar rentang! Coba lagi.\n";
        } else {
            // Kalau stream sudah EOF, tidak ada input lagi yang bisa datang.
            // Tanpa cek ini, program akan looping tanpa akhir.
            if (cin.eof()) {
                cout << "\n[Input habis (EOF) - validasi dihentikan]\n";
                break;
            }
            cout << "Input bukan angka! Coba lagi.\n";
            cin.clear();                               // reset status error
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    // -------------------------------------------------------------------------
    // 5. MENGGUNAKAN std::cerr untuk pesan error
    // -------------------------------------------------------------------------
    cerr << "[INFO] Program selesai normal.\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Tambahkan perhitungan BMI: bmi = tinggi / (tinggi/100)^2, lalu kategorikan
//      < 18.5 kurus, 18.5-24.9 normal, 25-29.9 berlebih, >= 30 obesitas.
//   2. Tanya ulang nama sampai pengguna mengetik "selesai" (loop input).
//   3. Ubah pesan error std::cerr menjadi std::clog, amati perbedaannya.
//   4. Buat program kalkulator sederhana yang membaca 2 angka + operator
//      dari user lalu menghitung hasilnya (gunakan switch pada operator).
// =============================================================================
