// =============================================================================
// MATERI 24 - INHERITANCE (PEWARISAN)
// =============================================================================
//
// INHERITANCE = class turunan mewarisi member dari class induk (base class).
//               Mewujudkan relasi "IS-A" (adalah sebuah).
//
// BENTUK DASAR:
//   class Base { ... };
//   class Derived : public Base { ... };
//
// JENIS INHERITANCE:
//
//   | Jenis            | public       | protected      | private       |
//   |------------------|--------------|----------------|---------------|
//   | public           | tetap public | tetap protected| tidak diwarisi|
//   | protected        | jadi protected| jadi protected| tidak diwarisi|
//   | private          | tidak diwarisi| tidak diwarisi| tidak diwarisi|
//
// HUBUNGAN "IS-A" (WAJIB benar):
//   Mobil IS-A Kendaraan        -> benar
//   Mobil IS-A Roda             -> SALAH (bukan warisan yang tepat)
//
// CATATAN PENTING:
//   - Base class diinisialisasi LEBIH DAHULU sebelum derived class
//   - Constructor derived HARUS memanggil constructor base (atau base default)
//   - Data member base yang private TIDAK bisa langsung diakses di derived,
//     harus lewat method protected/public
//
// =============================================================================

#include <iostream>
#include <string>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// ---------------------------------------------------------------------------
// BASE CLASS
// ---------------------------------------------------------------------------
class Kendaraan {
protected:                       // bisa diakses oleh class turunan
    string platNomor;
    int tahun;

public:
    Kendaraan(const string& plat, int thn)
        : platNomor(plat), tahun(thn) {
        cout << "    [Base] Kendaraan constructed: " << platNomor << "\n";
    }

    virtual ~Kendaraan() {
        cout << "    [Base] Kendaraan destroyed: " << platNomor << "\n";
    }

    // Method virtual -> bisa di-override oleh turunan
    virtual void tampilkanInfo() const {
        cout << "  Plat Nomor : " << platNomor << "\n";
        cout << "  Tahun      : " << tahun << "\n";
    }

    virtual double hitungBiayaSewa(int hari) const {
        return 100000.0 * hari;
    }

    void bergantiPlat(const string& platBaru) {
        platNomor = platBaru;
    }
};

// ---------------------------------------------------------------------------
// DERIVED CLASS 1
// ---------------------------------------------------------------------------
class Mobil : public Kendaraan {
private:
    int jumlahPintu;
    string jenisMesin;

public:
    Mobil(const string& plat, int thn, int pintu, const string& mesin)
        : Kendaraan(plat, thn),           // memanggil constructor base
          jumlahPintu(pintu), jenisMesin(mesin) {
        cout << "    [Derived] Mobil constructed\n";
    }

    ~Mobil() override {
        cout << "    [Derived] Mobil destroyed\n";
    }

    // OVERRIDE - mengganti perilaku method base
    void tampilkanInfo() const override {
        Kendaraan::tampilkanInfo();        // panggil versi base dulu
        cout << "  Pintu      : " << jumlahPintu << "\n";
        cout << "  Mesin      : " << jenisMesin << "\n";
    }

    double hitungBiayaSewa(int hari) const override {
        return 150000.0 * hari;            // tarif lebih tinggi dari kendaraan umum
    }
};

// ---------------------------------------------------------------------------
// DERIVED CLASS 2 (dari class yang sama -> HIERARCHICAL INHERITANCE)
// ---------------------------------------------------------------------------
class Motor : public Kendaraan {
private:
    int cc;

public:
    Motor(const string& plat, int thn, int kubikasi)
        : Kendaraan(plat, thn), cc(kubikasi) {
        cout << "    [Derived] Motor constructed\n";
    }

    void tampilkanInfo() const override {
        Kendaraan::tampilkanInfo();
        cout << "  CC         : " << cc << " cc\n";
    }

    double hitungBiayaSewa(int hari) const override {
        return 50000.0 * hari;
    }
};

// ---------------------------------------------------------------------------
// MULTI-LEVEL INHERITANCE (berantai)
// ---------------------------------------------------------------------------
class KendaraanListrik : public Mobil {
private:
    int bateraiKwh;

public:
    KendaraanListrik(const string& plat, int thn, int pintu,
                      const string& mesin, int kwh)
        : Mobil(plat, thn, pintu, mesin), bateraiKwh(kwh) {
        cout << "    [Derived] KendaraanListrik constructed\n";
    }

    void tampilkanInfo() const override {
        Mobil::tampilkanInfo();             // panggil versi Mobil
        cout << "  Baterai    : " << bateraiKwh << " kWh\n";
    }

    double hitungBiayaSewa(int hari) const override {
        return 80000.0 * hari;              // listrik lebih murah
    }
};

// ---------------------------------------------------------------------------
// MULTIPLE INHERITANCE (beberapa base class) - dipakai HATI-HATI
// ---------------------------------------------------------------------------
class Mesin {
protected:
    int tenaga;

public:
    Mesin(int t) : tenaga(t) {
        cout << "    [Base] Mesin constructed\n";
    }
    void infoMesin() const {
        cout << "  Tenaga     : " << tenaga << " HK\n";
    }
};

class Baterai {
protected:
    int kapasitas;

public:
    Baterai(int k) : kapasitas(k) {
        cout << "    [Base] Baterai constructed\n";
    }
    void infoBaterai() const {
        cout << "  Kapasitas  : " << kapasitas << " Ah\n";
    }
};

class MotorListrik : public Mesin, public Baterai {
public:
    MotorListrik(int t, int k) : Mesin(t), Baterai(k) {
        cout << "    [Derived] MotorListrik constructed\n";
    }
    void tampilkanSemua() const {
        infoMesin();
        infoBaterai();
    }
};

int main() {
    // -------------------------------------------------------------------------
    // 1. INHERITANCE SEDERHANA
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Inheritance sederhana ===\n";
    Mobil mobil("B 1234 ABC", 2022, 4, "1.5L Turbo");
    mobil.tampilkanInfo();

    // Method base bisa dipanggil pada objek turunan
    cout << "\nPanggil method base langsung:\n";
    mobil.Kendaraan::tampilkanInfo();  // operator :: (scope resolution)

    // -------------------------------------------------------------------------
    // 2. MENERIMA PARAMETER BASE CLASS
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Semua turunan punya anggota base ===\n";
    Motor motor("B 5678 XYZ", 2021, 125);
    motor.tampilkanInfo();

    // Method base yang di-override bisa dipanggil eksplisit
    cout << "\nHitung sewa sebagai kendaraan umum:\n";
    Kendaraan& refKendaraan = motor;
    refKendaraan.hitungBiayaSewa(3);   // memakai versi MOTOR (virtual dispatch)

    // -------------------------------------------------------------------------
    // 3. UPCASTING (pointer/reference ke base class)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Upcasting ===\n";
    Kendaraan* ptrKendaraan = &mobil;
    ptrKendaraan->tampilkanInfo();     // memanggil versi override dari Mobil
    cout << "Biaya sewa 3 hari : Rp " << ptrKendaraan->hitungBiayaSewa(3)
              << "\n";

    // -------------------------------------------------------------------------
    // 4. MULTI-LEVEL INHERITANCE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Multi-level inheritance ===\n";
    KendaraanListrik mobilListrik("B 9999 EV", 2024, 4, "Listrik", 75);
    mobilListrik.tampilkanInfo();

    // -------------------------------------------------------------------------
    // 5. MULTIPLE INHERITANCE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Multiple inheritance ===\n";
    MotorListrik motorListrik(5, 60);
    motorListrik.tampilkanSemua();

    // -------------------------------------------------------------------------
    // 6. ACCESS MODIFIER PADA INHERITANCE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Akses member turunan ===\n";
    cout << "platNomor (protected) diakses dari kelas turunannya: OK\n";
    // std::cout << motor.platNomor;   // ERROR: protected tidak bisa dari luar

    // -------------------------------------------------------------------------
    // 7. HIERARCHICAL INHERITANCE (BANYAK TURUNAN DARI SATU BASE)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Hierarchical inheritance ===\n";
    Kendaraan* armada[3] = {&mobil, &motor, &mobilListrik};

    cout << "Total biaya sewa 2 hari untuk semua armada:\n";
    double total = 0;
    for (int i = 0; i < 3; i++) {
        double biaya = armada[i]->hitungBiayaSewa(2);
        cout << "  Armada " << i + 1 << " : Rp " << biaya << "\n";
        total += biaya;
    }
    cout << "TOTAL : Rp " << total << "\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Buat hierarki: Hewan (Dasar) -> Mamalia -> Kucing, Anjing.
//      (virtual void bersuara() di setiap level)
//   2. Buat hierarki: Bentuk (Dasar, virtual hitungLuas()) -> Lingkaran,
//      Persegi, Segitiga. Panggil lewat array pointer Bentuk*.
//   3. Buat class Pegawai (base) dengan hitungGaji() virtual, lalu class
//      Manajer dan Karyawan yang mengoverride dengan perhitungan berbeda.
//   4. Demonstrasikan multiple inheritance: class HybridCombustion yang
//      mewarisi dari Mesin dan Baterai.
//   5. Ubah public menjadi protected pada inheritance, amati error yang muncul.
//   6. Tulis base class dengan constructor yang ARGUMEN DEFAULT, lalu derived
//      class yang memanggilnya dengan argumen berbeda.
// =============================================================================
