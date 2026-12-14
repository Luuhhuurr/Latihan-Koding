// =============================================================================
// MATERI 02 - VARIABEL, KONSTANTA & TIPE DATA
// =============================================================================
//
// TIPE DATA DASAR (primitive):
//   | Tipe    | Contoh  | Ukuran  | Keterangan                    |
//   |---------|---------|---------|-------------------------------|
//   | int     | 10      | 4 byte  | bilangan bulat                |
//   | long    | 10L     | 8 byte  | bilangan bulat besar          |
//   | short   | 10      | 2 byte  | bilangan bulat kecil          |
//   | float   | 3.14f   | 4 byte  | desimal, presisi 6 digit       |
//   | double  | 3.14    | 8 byte  | desimal, presisi 15 digit      |
//   | char    | 'A'     | 1 byte  | satu karakter                 |
//   | bool    | true    | 1 byte  | true / false                  |
//   | string  | "Halo"  | -       | teks (std::string, bukan dasar)|
//
// ATURAN PEMBERIAN NAMA VARIABEL (identifier):
//   - Dimulai huruf atau '_' (tidak boleh angka)
//   - Hanya huruf, angka, dan '_' (tanpa spasi)
//   - Tidak boleh keyword C++ (int, class, return, dll)
//   - Case-sensitive: umur != Umur
//   - Konvensi umum: camelCase (namaVariabel) atau snake_case (nama_variabel)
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
    // 1. DEKLARASI VARIABEL (tanpa nilai awal)
    // -------------------------------------------------------------------------
    int umur;                     // nilainya akan diacak / tidak pasti
    umur = 20;                    // baru diisi di baris berikutnya
    cout << "Umur          : " << umur << " tahun\n";

    // -------------------------------------------------------------------------
    // 2. INISIALISASI (memberi nilai saat deklarasi) - LEBIH DISARANKAN
    // -------------------------------------------------------------------------
    double tinggiBadan = 170.5;
    char gender = 'P';           // (kebetulan: 'P' untuk contoh gender)
    bool aktif = true;
    string namaLengkap = "Budi Santoso";

    cout << "Nama          : " << namaLengkap << "\n";
    cout << "Tinggi        : " << tinggiBadan << " cm\n";
    cout << "Gender        : " << gender << "\n";
    cout << "Aktif         : " << (aktif ? "ya" : "tidak") << "\n";

    // -------------------------------------------------------------------------
    // 3. MULTIPLE VARIABLE DECLARATION (satu baris, beberapa variabel)
    // -------------------------------------------------------------------------
    int x = 10, y = 20, z;        // z belum diinisialisasi
    z = x + y;
    cout << "\nx + y = " << z << "\n";

    // Cara lain (semua harus tipe sama):
    double p = 1.5, q = 2.5, r = 3.5;
    cout << "p * q * r = " << p * q * r << "\n";

    // -------------------------------------------------------------------------
    // 4. KONSTANTA - nilai yang TIDAK bisa diubah setelah dideklarasikan
    // -------------------------------------------------------------------------
    const double PI = 3.141592653589793;
    const int MAKS_SKOR = 100;
    const char NIM[] = "2024001";   // array char konstanta (C-style string)

    cout << "\nPi           : " << PI << "\n";
    cout << "Maks skor    : " << MAKS_SKOR << "\n";
    cout << "NIM          : " << NIM << "\n";

    // PI = 3.14;   // <-- ERROR! Cannot assign to const variable

    // -------------------------------------------------------------------------
    // 5. TIPE DATA AKHIR (trailing type) - C++11 ke atas
    // -------------------------------------------------------------------------
    auto nilaiUjian   = 85;              // int
    auto nilaiTambahan = 85.5;           // double
    auto namaLengkap2 = "Andi";          // const char*
    cout << "\nauto nilaiUjian    : " << nilaiUjian << "\n";
    cout << "auto nilaiTambahan : " << nilaiTambahan << "\n";
    cout << "auto namaLengkap2  : " << namaLengkap2 << "\n";

    // -------------------------------------------------------------------------
    // 6. KONVERSI TIPE (type casting)
    // -------------------------------------------------------------------------
    int    bulat    = 10;
    double desimal  = 3.99;
    char   karakter = 'A';

    cout << "\n--- Konversi Tipe ---\n";
    cout << "int 10 / 3            = " << bulat / 3 << " (pembagian bulat)\n";
    cout << "10 / 3.0 (double)     = " << bulat / 3.0 << " (pembagian nyata)\n";
    cout << "static_cast<int>(3.99)= " << static_cast<int>(desimal) << " (dipotong)\n";
    cout << "double(bulat)         = " << static_cast<double>(bulat) << "\n";
    cout << "int('A')              = " << static_cast<int>(karakter) << "\n";

    // Konversi implisit (otomatis) - lebih baik dihindari, gunakan explicit
    long bilanganBesar = bulat;    // int -> long (aman, tidak kehilangan data)
    cout << "\nKonversi implisit int -> long : " << bilanganBesar << "\n";

    // -------------------------------------------------------------------------
    // 7. UKURAN TIPE DATA - sizeof()
    // -------------------------------------------------------------------------
    cout << "\n--- Ukuran Memori (byte) ---\n";
    cout << "int    : " << sizeof(int) << "\n";
    cout << "long   : " << sizeof(long) << "\n";
    cout << "short  : " << sizeof(short) << "\n";
    cout << "float  : " << sizeof(float) << "\n";
    cout << "double : " << sizeof(double) << "\n";
    cout << "char   : " << sizeof(char) << "\n";
    cout << "bool   : " << sizeof(bool) << "\n";
    cout << "string : " << sizeof(string) << "\n";

    // -------------------------------------------------------------------------
    // 8. NILAI MIN/MAX tiap tipe (memakai <limits>)
    // -------------------------------------------------------------------------
    cout << "\n--- Nilai Minimum & Maksimum ---\n";
    cout << "int  : " << numeric_limits<int>::min() << " .. "
              << numeric_limits<int>::max() << "\n";
    cout << "long : " << numeric_limits<long>::min() << " .. "
              << numeric_limits<long>::max() << "\n";

    // -------------------------------------------------------------------------
    // 9. VARIABEL KONSTAN & variabel yang tidak boleh diubah
    // -------------------------------------------------------------------------
    constexpr int JUMLAH_MAHASISWA = 30;   // harus dihitung saat compile time
    cout << "\nJumlah mahasiswa (constexpr): " << JUMLAH_MAHASISWA << "\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ubah PI menjadi variabel biasa, lalu hapus constexpr/const dan buktikan
//      program bisa error saat assignment.
//   2. Cetak sizeof untuk semua tipe di mesin Anda, bandingkan dengan tabel.
//   3. Coba deklarasi variabel dengan nama yang tidak valid (2nama, class, dll)
//      dan baca pesan error yang muncul.
//   4. Gunakan std::numeric_limits untuk menampilkan min/max float & double.
// =============================================================================
