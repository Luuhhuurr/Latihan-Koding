// =============================================================================
// MATERI 06 - PERCABANGAN SWITCH
// =============================================================================
//
// BENTUK DASAR:
//   switch (nilai) {
//       case konstanta1:
//           statement;
//           break;      // mencegah fall-through (jatuh ke case berikutnya)
//       case konstanta2:
//           statement;
//           break;
//       default:          // dieksekusi jika tidak ada case yang cocok
//           statement;
//   }
//
// ATURAN PENTING:
//   - nilai yang di-switch harus bertipe integral (int, char, enum) atau enum class
//   - label case harus KONSTANTA (t boleh variabel, nilai yang sudah pasti)
//   - break WAJIB ada di setiap case, jika tidak akan terjadi fall-through
//   - boleh menggabungkan beberapa case tanpa statement di antaranya:
//       case 1: case 2: statement; break;
//   - scope di dalam switch perlu dibungkus { } jika ada deklarasi variabel
//
// KAPAN PAKAI SWITCH vs IF?
//   - switch : saat membandingkan SATU variabel dengan banyak nilai konstanta
//   - if     : saat kondisinya berupa perbandingan/ekspresi kompleks
//
// =============================================================================

#include <iostream>
#include <string>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

int main() {
    // -------------------------------------------------------------------------
    // 1. SWITCH SEDERHANA DENGAN INT
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Menu Kafe (switch int) ===\n";
    int menu;
    cout << "1. Kopi     (15000)\n";
    cout << "2. Teh      (8000)\n";
    cout << "3. Roti Bakar (12000)\n";
    cout << "4. Es Krim  (10000)\n";
    cout << "Pilih menu (1-4): ";
    cin >> menu;

    switch (menu) {
        case 1:
            cout << "Kopi     -> Rp 15000\n";
            break;
        case 2:
            cout << "Teh      -> Rp 8000\n";
            break;
        case 3:
            cout << "Roti Bakar -> Rp 12000\n";
            break;
        case 4:
            cout << "Es Krim  -> Rp 10000\n";
            break;
        default:
            cout << "Menu tidak valid!\n";
    }

    // -------------------------------------------------------------------------
    // 2. FALL-THROUGH (tanpa break) - berguna untuk menu bertingkat
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Menu Bertingkat (fall-through) ===\n";
    int kategori;
    cout << "Pilih kategori (1=Makanan, 2=Minuman): ";
    cin >> kategori;

    switch (kategori) {
        case 1:
            cout << "-> Kategori MAKANAN\n";
            cout << "  Pilihan: Nasi Goreng, Mie Goreng, Ayam Bakar\n";
            // tanpa break -> jatuh ke case 2
            // [[fallthrough]] memberi tahu compiler bahwa ini disengaja.
            // Tanpa atribut ini, compiler memberi warning -Wimplicit-fallthrough.
            [[fallthrough]];
        case 2:
            cout << "-> Kategori MINUMAN\n";
            cout << "   Pilihan: Kopi, Teh, Jus\n";
            break;
        default:
            cout << "Kategori tidak dikenal!\n";
    }

    // Fall-through yang disengaja dan aman (case kosong):
    cout << "\n--- Fall-through disengaja ---\n";
    int hari = 6;   // Sabtu
    switch (hari) {
        case 6:
        case 7:
            cout << "Akhir pekan - libur!\n";
            break;
        default:
            cout << "Hari kerja\n";
    }

    // -------------------------------------------------------------------------
    // 3. SWITCH DENGAN CHAR
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: switch dengan char ===\n";
    char pilihan;
    cout << "Masukkan huruf (A/B/C): ";
    cin >> pilihan;

    switch (pilihan) {
        case 'A':
        case 'a':
            cout << "Pilihan A: Kendaraan bermotor\n";
            break;
        case 'B':
        case 'b':
            cout << "Pilihan B: Pesawat\n";
            break;
        case 'C':
        case 'c':
            cout << "Pilihan C: Kapal\n";
            break;
        default:
            cout << "Input tidak dikenali!\n";
    }

    // -------------------------------------------------------------------------
    // 4. SWITCH DENGAN STRING (perlu perbandingan manual, std::string tidak
    //    bisa langsung dipakai sebagai label case)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: switch dengan string (dengan if tersembunyi) ===\n";
    string bahasa;
    cout << "Masukkan bahasa (C++/Java/Python): ";
    cin >> bahasa;

    if (bahasa == "C++") {
        cout << "C++ -> compiled, cepat\n";
    } else if (bahasa == "Java") {
        cout << "Java -> compiled ke bytecode, multi-platform\n";
    } else if (bahasa == "Python") {
        cout << "Python -> interpreted, mudah dipelajari\n";
    } else {
        cout << "Bahasa tidak dikenal\n";
    }

    // -------------------------------------------------------------------------
    // 5. SWITCH DENGAN RANGE / MULTIPLE CASE (C++20+, atau pakai if)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: switch dengan enum (pola yang bersih) ===\n";
    enum class Status { Aktif, Nonaktif, Tunda };
    Status status = Status::Tunda;

    switch (status) {
        case Status::Aktif:
            cout << "Status: AKTIF\n";
            break;
        case Status::Nonaktif:
            cout << "Status: NONAKTIF\n";
            break;
        case Status::Tunda:
            cout << "Status: TUNDA\n";
            break;
    }

    // -------------------------------------------------------------------------
    // 6. SWITCH DI DALAM LOOP (pola umum pada menu interaktif)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Switch dalam loop ===\n";
    for (int i = 0; i < 3; ++i) {
        cout << "\n--- Percobaan ke-" << (i + 1) << " ---\n";
        cout << "Pilih (1=hitung luas, 0=selesai): ";
        cin >> menu;

        switch (menu) {
            case 1: {
                double panjang, lebar;
                cout << "Panjang: "; cin >> panjang;
                cout << "Lebar  : "; cin >> lebar;
                cout << "Luas = " << panjang * lebar << "\n";
                break;
            }
            case 0:
                cout << "Selesai.\n";
                i = 3;   // memaksa loop berhenti
                break;
            default:
                cout << "Pilihan tidak dikenal.\n";
        }
    }

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ubah program kalkulator (input 2 angka + operator) menggunakan switch.
//   2. Buat menu EXIT yang mengulang loop sampai user memilih keluar
//      (gunakan variabel flag).
//   3. Demonstrasikan bug fall-through: hapus break pada case 1 lalu jalankan.
//   4. Buat program konversi satuan (meter <-> kilometer) memakai switch.
//   5. Gunakan enum class untuk merepresentasikan hari dalam seminggu, lalu
//      tampilkan jadwal dengan switch.
// =============================================================================
