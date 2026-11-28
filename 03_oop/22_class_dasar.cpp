// =============================================================================
// MATERI 22 - CLASS DASAR (PENGANTAR OOP)
// =============================================================================
//
// OOP (Object Oriented Programming) menyatukan data (variabel) dan
// perilaku (fungsi) ke dalam satu kesatuan: CLASS.
//
// ANATOMI CLASS:
//
//   class NamaClass {
//   private:                       // akses default untuk class
//       // member data (atribut)
//       int variabel;
//   public:                        // bisa diakses dari luar
//       // member function (method)
//       void fungsi();
//   protected:                      // bisa diakses class turunan saja
//       int variabelTerlindungi;
//   };
//
// AKSES MEMBER (ACCESS MODIFIER):
//
//   | Modifier  | Sendiri | Turunan | Objek luar |
//   |-----------|---------|---------|------------|
//   | private   |   ya    |  tidak  |  tidak     |
//   | protected |   ya    |   ya    |  tidak     |
//   | public    |   ya    |   ya    |   ya       |
//
// OBJEK = instance dari sebuah class.
//   Mobil mobil1;              // membuat objek
//   Mobil mobil2("Bekas");     // membuat objek dengan constructor
//
// POINTER THIS:
//   Pointer tersembunyi yang menunjuk ke objek yang sedang berjalan.
//   Dipakai untuk mengakses member objek di dalam method-nya sendiri.
//
// =============================================================================

#include <iostream>
#include <string>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// ---------------------------------------------------------------------------
// CLASS SEDERHANA
// ---------------------------------------------------------------------------
class Mobil {
private:                     // default untuk class
    string merek;
    int tahun;
    double cc;

public:
    // Constructor
    Mobil(const string& m, int t, double volume)
        : merek(m), tahun(t), cc(volume) {
        cout << "  [Constructor] Mobil " << merek << " dibuat.\n";
    }

    // Member function
    void tampilkan() const {
        cout << "  Merek : " << merek << "\n";
        cout << "  Tahun : " << tahun << "\n";
        cout << "  CC    : " << cc << " cc\n";
    }

    void setTahun(int t) {
        tahun = t;
    }

    int getTahun() const {
        return tahun;
    }

    // Method yang memakai pointer this
    void perbarui(int tahunBaru) {
        this->tahun = tahunBaru;          // this -> objek ini
    }

    bool lebihTuaDari(const Mobil& lain) const {
        return this->tahun < lain.tahun;
    }
};

// ---------------------------------------------------------------------------
// CLASS DENGAN METHOD STATIC (tidak butuh objek)
// ---------------------------------------------------------------------------
class Penghitung {
private:
    static int totalObjek;          // variabel static (dipakai bersama)

public:
    Penghitung() {
        totalObjek++;               // menambah counter setiap objek dibuat
    }

    static int getTotalObjek() {    // method static
        return totalObjek;
    }

    void tampilkan() const {
        cout << "  Total objek Penghitung: " << totalObjek << "\n";
    }
};

// Definisi variabel static (hanya sekali, di luar class)
int Penghitung::totalObjek = 0;

// ---------------------------------------------------------------------------
// STRUCT YANG BERPERILAKU SEPERTI CLASS (member function)
// ---------------------------------------------------------------------------
struct Titik {
    double x = 0.0;
    double y = 0.0;

    void geser(double dx, double dy) {
        x += dx;
        y += dy;
    }

    double jarakDariAsal() const {
        return x * x + y * y;       // jarak kuadrat (lebih sederhana)
    }
};

int main() {
    // -------------------------------------------------------------------------
    // 1. MEMBUAT DAN MENGGUNAKAN OBJEK
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Membuat objek ===\n";
    Mobil mobil1("Toyota", 2020, 1496);
    mobil1.tampilkan();

    cout << "\n";
    Mobil mobil2("Honda", 2018, 1500);
    mobil2.tampilkan();

    // -------------------------------------------------------------------------
    // 2. AKSES MEMBER PUBLIC
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Akses member ===\n";
    cout << "Tahun mobil1 (getter) : " << mobil1.getTahun() << "\n";
    mobil1.setTahun(2022);
    cout << "Setelah setTahun(2022)  : " << mobil1.getTahun() << "\n";

    // mobil1.merek = "X";     // ERROR: merek itu private

    // -------------------------------------------------------------------------
    // 3. POINTER THIS
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Pointer this ===\n";
    mobil2.perbarui(2023);
    cout << "mobil2 setelah perbarui : " << mobil2.getTahun() << "\n";

    // -------------------------------------------------------------------------
    // 4. OBJEK SEBAGAI PARAMETER & PERBANDINGAN
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Objek sebagai parameter ===\n";
    if (mobil1.lebihTuaDari(mobil2)) {
        cout << "mobil1 lebih tua dari mobil2\n";
    } else {
        cout << "mobil2 lebih tua dari mobil1\n";
    }

    // -------------------------------------------------------------------------
    // 5. METHOD STATIC & VARIABEL STATIC
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Static member ===\n";
    cout << "Sebelum membuat objek : " << Penghitung::getTotalObjek() << "\n";

    Penghitung p1;
    Penghitung p2;
    Penghitung p3;

    cout << "Setelah 3 objek        : " << Penghitung::getTotalObjek() << "\n";
    p1.tampilkan();

    // -------------------------------------------------------------------------
    // 6. STRUCT DENGAN METHOD
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Struct dengan method ===\n";
    Titik t;
    t.geser(3.0, 4.0);
    t.geser(1.0, 1.0);
    cout << "x = " << t.x << ", y = " << t.y << "\n";
    cout << "jarak kuadrat dari asal : " << t.jarakDariAsal() << "\n";

    // -------------------------------------------------------------------------
    // 7. ARRAY DARI OBJEK
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Array of objects ===\n";
    Mobil armada[3] = {
        Mobil("Toyota", 2020, 1496),
        Mobil("Honda", 2021, 1500),
        Mobil("Suzuki", 2019, 1200)
    };

    for (int i = 0; i < 3; i++) {
        cout << "Armada " << i + 1 << ":\n";
        armada[i].tampilkan();
    }

    // -------------------------------------------------------------------------
    // 8. OBJEK SEBAGAI MEMBER CLASS (komposisi sederhana)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: Objek di dalam objek ===\n";
    Mobil mobil3("Daihatsu", 2022, 1300);
    Mobil* ptr = &mobil3;            // pointer ke objek

    cout << " thru pointer : " << ptr->getTahun() << "\n";
    cout << " thru objek   : " << mobil3.getTahun() << "\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Buat class "Mahasiswa" dengan members: nama, nim, ipk. Constructor,
//      method tampilkan(), method getNilaiHuruf().
//   2. Buat class "Kalkulator" dengan method tambah, kurang, kali, bagi.
//   3. Buat class "Lingkaran" dengan radius, method luas() dan keliling(),
//      dan static method hitungLuasSemua(vector<Lingkaran>).
//   4. Demonstrasikan perbedaan_this-> dan this-> di dalam method.
//   5. Buat class dengan variabel static yang menghitung jumlah instance.
//   6. Buat array dari objek dan cari objek dengan property terbesar.
// =============================================================================
