// =============================================================================
// MATERI 25 - POLYMORPHISM (POLIMORFISME)  *** MATERI INTI ***
// =============================================================================
//
// POLYMORPHISM = "banyak bentuk" (poly = banyak, morph = bentuk).
//                Satu interface/nama, banyak implementasi berbeda.
//
// 2 JENIS POLYMORPHISM DI C++:
//
//   1. COMPILE-TIME (static binding) - Overloading / Operator Overloading
//      -> Resolved oleh compiler saat compile
//
//   2. RUN-TIME (dynamic binding) - VIRTUAL FUNCTION  *** YANG INI UTAMA ***
//      -> Resolved saat program BERJALAN, memakai vtable + vptr
//
// CARA KERJA VIRTUAL FUNCTION:
//
//   - Base class punya "virtual function table" (vtable)
//   - Tiap objek punya pointer ke vtable (vptr)
//   - Saat program berjalan, compiler membuat kode yang: "ambil vptr ->
//     cari fungsi di vtable -> panggil fungsi yang BENAR"
//
// CONTOH KASUS: Bentuk (Lingkaran, Persegi, Segitiga)
//   Semua bentuk punya method yang sama: hitungLuas()
//   Tapi hasilnya berbeda -> butuh runtime polymorphism
//
// KAPAN METHOD HARUS VIRTUAL?
//   - Method yang akan di-override oleh turunan
//   - Method yang dipanggil melalui pointer/reference ke base class
//   - Destructor pada base class (WAJIB virtual jika polymorphic)
//
// PERINGATAN:
//   - Method yang dipanggil dari CONSTRUCTOR atau DESTRUCTOR TIDAK virtual
//     (dipanggil versi base class - virtual dispatch belum aktif)
//
// =============================================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <memory>
#include <cmath>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// BAGIAN 1 - KLASIK: BENTUK (Lingkaran, Persegi, Segitiga)
// =============================================================================

// ---------------------------------------------------------------------------
// BASE CLASS dengan virtual function
// ---------------------------------------------------------------------------
class Bentuk {
protected:
    string nama;

public:
    Bentuk(const string& n) : nama(n) {
        cout << "  [Ctor] " << nama << " dibuat\n";
    }

    virtual ~Bentuk() {
        cout << "  [Dtor] " << nama << " dihapus\n";
    }

    // VIRTUAL FUNCTION - ini kunci polymorphism
    virtual double hitungLuas() const {
        return 0.0;
    }

    // Method biasa (bukan virtual) - perilaku sama untuk semua turunan
    void tampilkanInfo() const {
        cout << "  " << left << setw(12) << nama
                  << " Luas = " << fixed << setprecision(2)
                  << setw(10) << hitungLuas()      // pemanggilan virtual!
                  << " Keliling = " << keliling() << "\n";
    }

    virtual double keliling() const {
        return 0.0;
    }
};

// ---------------------------------------------------------------------------
// DERIVED CLASS 1
// ---------------------------------------------------------------------------
class Lingkaran : public Bentuk {
private:
    double radius;

public:
    Lingkaran(double r) : Bentuk("Lingkaran"), radius(r) {
        cout << "  [Ctor] " << nama << " dibuat (r=" << r << ")\n";
    }

    ~Lingkaran() override {
        cout << "  [Dtor] " << nama << " dihapus\n";
    }

    double hitungLuas() const override {
        constexpr double PI = 3.14159265358979323846;
        return PI * radius * radius;
    }

    double keliling() const override {
        constexpr double PI = 3.14159265358979323846;
        return 2 * PI * radius;
    }

    double getRadius() const {
        return radius;
    }
};

// ---------------------------------------------------------------------------
// DERIVED CLASS 2
// ---------------------------------------------------------------------------
class Persegi : public Bentuk {
private:
    double sisi;

public:
    Persegi(double s) : Bentuk("Persegi"), sisi(s) {
        cout << "  [Ctor] " << nama << " dibuat (s=" << s << ")\n";
    }

    double hitungLuas() const override {
        return sisi * sisi;
    }

    double keliling() const override {
        return 4 * sisi;
    }
};

// ---------------------------------------------------------------------------
// DERIVED CLASS 3
// ---------------------------------------------------------------------------
class Segitiga : public Bentuk {
private:
    double alas, tinggi;

public:
    Segitiga(double a, double t) : Bentuk("Segitiga"), alas(a), tinggi(t) {
        cout << "  [Ctor] " << nama << " dibuat\n";
    }

    double hitungLuas() const override {
        return 0.5 * alas * tinggi;
    }

    double keliling() const override {
        // contoh sederhana: asumsikan segitiga siku-siku
        double miring = sqrt(alas * alas + tinggi * tinggi);
        return alas + tinggi + miring;
    }
};

// =============================================================================
// BAGIAN 2 - DEMONSTRASI STATIC vs DYNAMIC BINDING
// =============================================================================

class BaseSederhana {
public:
    // Destructor HARUS virtual kalau class ini dipakai sebagai base class
    // polymorphic. Tanpa itu, `delete` lewat pointer base tidak memanggil
    // destructor turunan -> undefined behavior.
    virtual ~BaseSederhana() = default;

    void tampil() {
        cout << "  BaseSederhana::tampil() dipanggil\n";
    }
    virtual void tampilVirtual() {
        cout << "  BaseSederhana::tampilVirtual() dipanggil\n";
    }
};

class TurunSederhana : public BaseSederhana {
public:
    void tampil() {
        cout << "  TurunSederhana::tampil() dipanggil\n";
    }
    void tampilVirtual() override {
        cout << "  TurunSederhana::tampilVirtual() dipanggil\n";
    }
};

// =============================================================================
// BAGIAN 3 - POLYMORPHISM DI DUNIA NYATA: SISTEM PEGAWAI
// =============================================================================

class Pegawai {
protected:
    string nama;
    int nomorInduk;

public:
    Pegawai(const string& n, int no) : nama(n), nomorInduk(no) {}
    virtual ~Pegawai() = default;

    virtual double hitungGaji() const = 0;    // PURE VIRTUAL (lihat materi 27)

    virtual string getJabatan() const {
        return "Pegawai";
    }

    virtual void tampilkan() const {
        cout << "  " << nama << " (" << nomorInduk << ") - "
                  << getJabatan() << " - Gaji: Rp "
                  << hitungGaji() << "\n";
    }
};

class PegawaiTetap : public Pegawai {
private:
    double gajiPokok;

public:
    PegawaiTetap(const string& n, int no, double gaji)
        : Pegawai(n, no), gajiPokok(gaji) {}

    double hitungGaji() const override {
        return gajiPokok;
    }

    string getJabatan() const override {
        return "Pegawai Tetap";
    }
};

class PegawaiKontrak : public Pegawai {
private:
    double tarifPerJam;
    int jamKerja;

public:
    PegawaiKontrak(const string& n, int no, double tarif, int jam)
        : Pegawai(n, no), tarifPerJam(tarif), jamKerja(jam) {}

    double hitungGaji() const override {
        return tarifPerJam * jamKerja;
    }

    string getJabatan() const override {
        return "Pegawai Kontrak";
    }
};

class Manajer : public Pegawai {
private:
    double gajiDasar;
    double bonus;

public:
    Manajer(const string& n, int no, double dasar, double b)
        : Pegawai(n, no), gajiDasar(dasar), bonus(b) {}

    double hitungGaji() const override {
        return gajiDasar + bonus;
    }

    string getJabatan() const override {
        return "Manajer";
    }
};

// ---------------------------------------------------------------------------
// Fungsi template yang bekerja polymorphic
// (didefinisikan sebelum main agar bisa dipakai)
// ---------------------------------------------------------------------------
template <typename T>
double totalLuasBentuk(T* const bentuk[], int n) {
    double total = 0;
    for (int i = 0; i < n; i++) {
        total += bentuk[i]->hitungLuas();
    }
    return total;
}

template <typename T>
double totalGajiKaryawan(const vector<T>& karyawan) {
    double total = 0;
    for (const auto& p : karyawan) {
        total += p->hitungGaji();
    }
    return total;
}

// =============================================================================
// MAIN
// =============================================================================
int main() {
    // -------------------------------------------------------------------------
    // 1. POLYMORPHISM DASAR - memanggil lewat POINTER BASE
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Polymorphism via pointer base ===\n";
    Lingkaran lingkaran(3.0);
    Persegi persegi(4.0);
    Segitiga segitiga(6.0, 4.0);

    cout << "\nMemanggil lewat pointer ke base class:\n";
    Bentuk* ptr = &lingkaran;
    cout << "Lingkaran luas     : " << ptr->hitungLuas() << "\n";

    ptr = &persegi;
    cout << "Persegi luas       : " << ptr->hitungLuas() << "\n";

    ptr = &segitiga;
    cout << "Segitiga luas      : " << ptr->hitungLuas() << "\n";

    // -------------------------------------------------------------------------
    // 2. STATIC vs DYNAMIC BINDING (INILAH BEDANYA!)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Static vs Dynamic binding ===\n";
    BaseSederhana* ptrBase = new TurunSederhana();

    cout << "\nMethod NON-virtual (static binding - compiler tahu tipenya):\n";
    ptrBase->tampil();                 // memanggil BaseSederhana::tampil()

    cout << "\nMethod VIRTUAL (dynamic binding - ditentukan saat runtime):\n";
    ptrBase->tampilVirtual();          // memanggil TurunSederhana::tampilVirtual()

    delete ptrBase;

    // -------------------------------------------------------------------------
    // 3. KUMPULAN POLYMORPHIC (array / vector pointer base)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Kumpulan polymorphic ===\n";
    Bentuk* daftarBentuk[4] = {&lingkaran, &persegi, &segitiga, &lingkaran};

    double totalLuas = 0;
    cout << "\nMemproses semua bentuk:\n";
    for (int i = 0; i < 4; i++) {
        daftarBentuk[i]->tampilkanInfo();     // polymorphic call
        totalLuas += daftarBentuk[i]->hitungLuas();
    }
    cout << "  TOTAL LUAS : " << totalLuas << "\n";

    // -------------------------------------------------------------------------
    // 4. POLYMORPHISM DENGAN VECTOR<UNIQUE_PTR>
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: vector<unique_ptr<Bentuk>> ===\n";
    vector<unique_ptr<Bentuk>> koleksi;
    koleksi.push_back(make_unique<Lingkaran>(2.5));
    koleksi.push_back(make_unique<Persegi>(5.0));
    koleksi.push_back(make_unique<Segitiga>(4.0, 3.0));

    cout << "\nIsi koleksi:\n";
    for (const auto& b : koleksi) {
        cout << "  Luas = " << fixed << setprecision(2)
                  << b->hitungLuas() << "\n";
    }

    // -------------------------------------------------------------------------
    // 5. DOWNCASTING dengan dynamic_cast
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Downcasting ===\n";
    Bentuk* bentukUmum = &lingkaran;

    // Downcasting: dari base ke derived (butuh dynamic_cast)
    Lingkaran* ptrLingkaran = dynamic_cast<Lingkaran*>(bentukUmum);
    if (ptrLingkaran != nullptr) {
        cout << "Berhasil downcast ke Lingkaran, radius = "
                  << ptrLingkaran->getRadius() << "\n";
    } else {
        cout << "Gagal: objek ini bukan Lingkaran.\n";
    }

    // Coba downcast ke tipe yang salah
    Persegi* ptrSalah = dynamic_cast<Persegi*>(bentukUmum);
    cout << "Downcast ke Persegi : "
              << (ptrSalah == nullptr ? "nullptr (gagal, aman)" : "berhasil")
              << "\n";

    // -------------------------------------------------------------------------
    // 6. POLYMORPHISM DI DUNIA NYATA - SISTEM PEGAWAI
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Sistem pegawai (polymorphism) ===\n";
    vector<unique_ptr<Pegawai>> karyawan;
    karyawan.push_back(make_unique<PegawaiTetap>("Andi", 101, 5000000));
    karyawan.push_back(make_unique<PegawaiKontrak>("Budi", 102, 100000, 40));
    karyawan.push_back(make_unique<Manajer>("Citra", 103, 8000000, 5000000));

    double totalGaji = 0;
    cout << "\nDaftar karyawan:\n";
    for (const auto& p : karyawan) {
        p->tampilkan();                       // polymorphic call
        totalGaji += p->hitungGaji();
    }
    cout << "  TOTAL GAJI : Rp " << totalGaji << "\n";

    // -------------------------------------------------------------------------
    // 7. TEMPLATE POLYMORPHISM - satu fungsi bekerja untuk semua tipe
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Fungsi generic (template) ===\n";
    cout << "Total luas semua bentuk : " << totalLuasBentuk(daftarBentuk, 4)
              << "\n";
    cout << "Total gaji semua pegawai : " << totalGajiKaryawan(karyawan)
              << "\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ubah `virtual` pada hitungLuas() menjadi non-virtual, jalankan, dan
//      amati perbedaan hasilnya (semua menjadi 0.00 = static binding).
//   2. Buat class baru "Kendaraan" dengan virtual void bersuara(), lalu
//      Motor (brum), Mobil (toot), Pesawat (whoooosh) - tampilkan lewat
//      vector<unique_ptr<Kendaraan>>.
//   3. Buat sistem "Media": Musik, Video, Foto (toko streaming) dengan
//      virtual double hitungHarga(int hari) dan virtual string getTipe().
//   4. Implementasikan pola "Rule of Three/Five" pada kelas yang mengelola
//      resource (lihat materi 28).
//   5. Demonstrasikan bahwa method virtual yang dipanggil dari constructor
//      akan memanggil versi BASE (bukan versi turunan).
//   6. Buat hierarki Hewan dengan virtual void bersuara() dan virtual
//      void makan().
//   7. Gunakan std::unique_ptr untuk polymorphic collection (best practice).
// =============================================================================
