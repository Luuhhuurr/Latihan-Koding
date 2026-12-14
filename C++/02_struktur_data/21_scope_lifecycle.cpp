// =============================================================================
// MATERI 21 - SCOPE, LIFETIME, DAN INISIALISASI VARIABEL
// =============================================================================
//
// SCOPE (RUANG LINGKUP) - di mana sebuah variabel bisa diakses:
//
//   1. Scope lokal    : di dalam blok { }  -> hanya bisa diakses di dalam blok
//   2. Scope file     : di file .cpp (global) -> bisa diakses di seluruh file
//   3. Scope kelas    : member class       -> bisa diakses sesuai modifier
//   4. Scope fungsi   : parameter & variabel di dalam fungsi
//
// HURUF BESAR vs KECIL (konvensi C++):
//
//   int umur;              -> variabel biasa (bisa diubah)
//   int UMUR_MAX;          -> konstanta (konvensi: screaming snake case)
//   int Umur;              -> non-_unused
//
// URUTAN INISIALISASI VARIABEL GLOBAL (PENTING!):
//   Variabel global diinisialisasi SEBELUM main() berjalan, dalam urutan
//   file dari atas ke bawah.
//
// LIFETIME (MASA HIDUP):
//   - Variabel lokal  : hidup dari deklarasi sampai keluar dari blok
//   - Variabel global : hidup selama program berjalan
//   - Variabel statis : hidup selama program berjalan (tetap ada di memory)
//
// INITIALIZATION ORDER (PENTING BANGET untuk OOP):
//   1. Member class diinisialisasi SEBELUM constructor body berjalan
//   2. Base class diinisialisasi SEBELUM derived class
//
// =============================================================================

#include <iostream>
#include <string>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// ---------------------------------------------------------------------------
// VARIABEL GLOBAL
// ---------------------------------------------------------------------------
int hitunganGlobal = 0;                 // diinisialisasi SEBELUM main()
const int UKURAN_AWAL = 10;

// Fungsi dengan variabel statis (nilai dipertahankan antar pemanggilan)
int panggilCounter() {
    static int counter = 0;             // hanya diinisialisasi SEKALI
    counter++;
    return counter;
}

// ---------------------------------------------------------------------------
// Variabel global yang dipakai untuk demonstrasi urutan inisialisasi
// ---------------------------------------------------------------------------
int a = 1;
int b = a + 1;      // memakai a -> nilainya 2
int c = b + 1;      // memakai b -> nilainya 3

// ---------------------------------------------------------------------------
// STRUKTUR untuk mendemonstrasikan scope kelas
// ---------------------------------------------------------------------------
class Kotak {
private:
    int tinggi;         // scope kelas, private

public:
    int lebar;          // scope kelas, public

    Kotak(int t, int l) : tinggi(t), lebar(l) {}

    int tinggiAccessor() const {
        return tinggi;
    }
};

// ---------------------------------------------------------------------------
// Base class - diinisialisasi LEBIH DAHULU
// ---------------------------------------------------------------------------
class Dasar {
protected:
    int nilaiDasar;

public:
    Dasar(int n) : nilaiDasar(n) {
        cout << "  [Dasar] constructor dijalankan, nilaiDasar = "
                  << nilaiDasar << "\n";
    }
    virtual ~Dasar() {
        cout << "  [Dasar] destructor dijalankan\n";
    }
    void tampilkan() const {
        cout << "  nilaiDasar = " << nilaiDasar << "\n";
    }
};

// ---------------------------------------------------------------------------
// Derived class - diinisialisasi SETELAH base class
// ---------------------------------------------------------------------------
class Turunan : public Dasar {
private:
    int nilaiTurunan;

public:
    Turunan() : Dasar(100), nilaiTurunan(200) {
        cout << "  [Turunan] constructor dijalankan, nilaiTurunan = "
                  << nilaiTurunan << "\n";
    }
    ~Turunan() override {
        cout << "  [Turunan] destructor dijalankan\n";
    }
    void tampilkan() const {
        Dasar::tampilkan();
        cout << "  nilaiTurunan = " << nilaiTurunan << "\n";
    }
};

int main() {
    // -------------------------------------------------------------------------
    // 1. SCOPE LOKAL
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Scope lokal ===\n";
    int luar = 10;

    {
        int dalam = 20;
        cout << "Di dalam blok  : luar = " << luar
                  << ", dalam = " << dalam << "\n";
    }

    // std::cout << dalam << "\n";     // ERROR: 'dalam' di luar scope

    cout << "Di luar blok   : luar = " << luar << "\n";

    // Shadowing (variabel dalam menyembunyikan yang luar)
    {
        int luar = 99;        // variabel baru dengan nama sama
        cout << "Shadowing     : luar = " << luar << "\n";
    }
    cout << "Setelah blok   : luar = " << luar << " (nilai asli kembali)\n";

    // -------------------------------------------------------------------------
    // 2. VARIABEL GLOBAL
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Variabel global ===\n";
    cout << "hitunganGlobal : " << hitunganGlobal << "\n";
    hitunganGlobal = 100;
    cout << "Setelah diubah  : " << hitunganGlobal << "\n";
    cout << "UKURAN_AWAL    : " << UKURAN_AWAL << "\n";

    // -------------------------------------------------------------------------
    // 3. VARIABEL STATIS (mempertahankan nilai antar pemanggilan)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Variabel static di fungsi ===\n";
    cout << "Panggilan 1 : " << panggilCounter() << "\n";
    cout << "Panggilan 2 : " << panggilCounter() << "\n";
    cout << "Panggilan 3 : " << panggilCounter() << "\n";
    cout << "<< nilai static DIpertahankan antar pemanggilan >>\n";

    // -------------------------------------------------------------------------
    // 4. URUTAN INISIALISASI GLOBAL
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Urutan inisialisasi global ===\n";
    cout << "a = " << a << " (nilai 1)\n";
    cout << "b = " << b << " (a + 1 = 2)\n";
    cout << "c = " << c << " (b + 1 = 3)\n";

    // -------------------------------------------------------------------------
    // 5. SCOPE KELAS
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Scope kelas ===\n";
    Kotak k(10, 20);
    cout << "tinggi (via accessor) : " << k.tinggiAccessor() << "\n";
    cout << "lebar  (public)        : " << k.lebar << "\n";
    // std::cout << k.tinggi << "\n";   // ERROR: tinggi itu private

    // -------------------------------------------------------------------------
    // 6. VARIABEL DI DALAM KONDISI / LOOP (scope paling sempit)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Scope di loop & kondisi ===\n";
    for (int i = 0; i < 3; i++) {
        int hasilKali = i * 10;
        cout << "  i = " << i << ", hasilKali = " << hasilKali << "\n";
    }
    // std::cout << i << "\n";         // ERROR: i di luar scope loop

    if (true) {
        int nilaiKondisi = 50;
        cout << "  nilaiKondisi = " << nilaiKondisi << "\n";
    }

    // -------------------------------------------------------------------------
    // 7. URUTAN INISIALISASI DALAM OOP (base class -> derived class)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Urutan inisialisasi OOP ===\n";
    cout << "Perhatikan urutan pesan di bawah:\n";
    Turunan turunan;
    turunan.tampilkan();

    return 0;
}


// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Buat variabel global `waktu` dan `waktu2 = waktu + 1` di dua file berbeda
//      untuk melihat urutan inisialisasi antar file.
//   2. Demonstrasikanshadowing dengan menggunakan `this->nilai` di dalam class.
//   3. Buat fungsi dengan variabel static yang menghitung berapa kali dipanggil.
//   4. Tulis class dengan member yang diinisialisasi langsung di deklarasi
//      (int nilai = 0;) lalu perhatikan urutannya.
//   5. Ubah urutan deklarasi member di class dan amati perubahan urutan output.
// =============================================================================
