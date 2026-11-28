// =============================================================================
// MATERI 26 - POLYMORPHISM LANJUTAN & POLYMORPHIC DESIGN PATTERNS
// =============================================================================
//
// MATERI INI MENDALAMKAN MATERI 25 (POLYMORPHISM).
//
// TOPIK YANG DIBHAS:
//
//   1. PURE VIRTUAL FUNCTION & ABSTRACT CLASS
//   2. OVERRIDE, FINAL, DAN virtual override
//   3. VIRTUAL DESTRUCTOR (WAJIB untuk polymorphic base)
//   4. HIDING vs OVERRIDING (nama sama, tapi beda makna)
//   5. POLYMORPHIC CONTAINER (vector<unique_ptr<Base>>)
//   6. POLYMORPHIC METHOD CHAINING (fluent interface)
//   7. TEMPLATE METHOD PATTERN (polymorphism via inheritance)
//   8. STRATEGY PATTERN (polymorphism via composition)
//   9. PERINGATAN: virtual di constructor/destructor TIDAK bekerja
//  10. SLICING PROBLEM (potongan objek saat assignment by value)
//
// =============================================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <memory>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// 1. PURE VIRTUAL & ABSTRACT CLASS
// =============================================================================
class Dokumen {
public:
    virtual ~Dokumen() = default;

    // PURE VIRTUAL: tidak punya implementasi, WAJIB di-override
    virtual void cetak() const = 0;

    // Virtual dengan implementasi default (bisa di-override, tidak wajib)
    virtual string deskripsi() const {
        return "Dokumen umum";
    }
};

class Laporan : public Dokumen {
private:
    int jumlahHalaman;

public:
    Laporan(int h) : jumlahHalaman(h) {}

    void cetak() const override {
        cout << "  [Laporan] Mencetak " << jumlahHalaman
                  << " halaman...\n";
    }

    string deskripsi() const override {
        return "LaporanTahunan";
    }
};

class Surat : public Dokumen {
public:
    void cetak() const override {
        cout << "  [Surat] Mencetak surat...\n";
    }
};

// =============================================================================
// 2. OVERRIDE vs HIDING  (nama sama, berbeda makna)
// =============================================================================
class Induk {
public:
    virtual ~Induk() = default;

    virtual void pola() const {
        cout << "  Induk::pola() (virtual)\n";
    }
    void statis() const {
        cout << "  Induk::statis()\n";
    }
};

class Turun : public Induk {
public:
    // OVERRIDE - mengganti perilaku virtual
    void pola() const override {
        cout << "  Turun::pola() (override)\n";
    }

    // HIDING - method sama nama tapi TIDAK virtual, yang base disembunyikan
    void statis() const {
        cout << "  Turun::statis() (hiding)\n";
    }
};

// =============================================================================
// 3. FINAL - menutup method agar tidak bisa di-override lagi
// =============================================================================
class Yayasan {
public:
    virtual ~Yayasan() = default;

    virtual void donasi(double nominal) {
        cout << "  Donasi umum: Rp " << nominal << "\n";
    }
};

class YayasanSpesial : public Yayasan {
public:
    // final -> kelas turunan berikutnya TIDAK boleh meng-override method ini
    void donasi(double nominal) final {
        cout << "  Donasi khusus (final): Rp " << nominal << "\n";
    }
};

// =============================================================================
// 4. POLYMORPHIC CONTAINER dengan vector<unique_ptr<Base>>
// =============================================================================
class Employee {
protected:
    string nama;

public:
    explicit Employee(const string& n) : nama(n) {}
    virtual ~Employee() = default;

    virtual double calculatePay() const = 0;
    virtual string getRole() const = 0;
    string getNama() const { return nama; }
};

class SalariedEmployee : public Employee {
    double salary;

public:
    SalariedEmployee(const string& n, double s)
        : Employee(n), salary(s) {}

    double calculatePay() const override { return salary; }
    string getRole() const override { return "Salaried"; }
};

class HourlyEmployee : public Employee {
    double rate;
    int hours;

public:
    HourlyEmployee(const string& n, double r, int h)
        : Employee(n), rate(r), hours(h) {}

    double calculatePay() const override { return rate * hours; }
    string getRole() const override { return "Hourly"; }
};

class CommissionEmployee : public Employee {
    double base, rate, sales;

public:
    CommissionEmployee(const string& n, double b, double r, double s)
        : Employee(n), base(b), rate(r), sales(s) {}

    double calculatePay() const override { return base + rate * sales; }
    string getRole() const override { return "Commission"; }
};

// =============================================================================
// 5. STRATEGY PATTERN - polymorphism via COMPOSITION
//    (alternatif modern dari inheritance - lebih fleksibel)
// =============================================================================
class DiskonStrategy {
public:
    virtual ~DiskonStrategy() = default;
    virtual double hitung(double harga) const = 0;
    virtual string nama() const = 0;
};

class TanpaDiskon : public DiskonStrategy {
public:
    double hitung(double harga) const override { return harga; }
    string nama() const override { return "Tanpa Diskon"; }
};

class DiskonPersen : public DiskonStrategy {
    double persen;

public:
    explicit DiskonPersen(double p) : persen(p) {}
    double hitung(double harga) const override { return harga * (1 - persen / 100); }
    string nama() const override {
        return "Diskon " + to_string(static_cast<int>(persen)) + "%";
    }
};

class DiskonNominal : public DiskonStrategy {
    double nominal;

public:
    explicit DiskonNominal(double n) : nominal(n) {}
    double hitung(double harga) const override {
        return (harga > nominal) ? harga - nominal : 0.0;
    }
    string nama() const override {
        return "Potongan Rp " + to_string(static_cast<int>(nominal));
    }
};

class KeranjangBelanja {
private:
    vector<unique_ptr<DiskonStrategy>> strategi;
    double hargaBarang = 0.0;

public:
    void tambahBarang(double harga) { hargaBarang += harga; }

    void setStrategi(unique_ptr<DiskonStrategy> s) {
        strategi.push_back(move(s));
    }

    double hitungTotal() const {
        double total = hargaBarang;
        for (const auto& s : strategi) {
            total = s->hitung(total);
        }
        return total;
    }

    void tampilkanStrategi() const {
        for (const auto& s : strategi) {
            cout << "  Strategi: " << s->nama() << "\n";
        }
    }
};

// =============================================================================
// 6. TEMPLATE METHOD PATTERN - polymorphism via inheritance
// =============================================================================
class ProsesPengOlahan {
public:
    virtual ~ProsesPengOlahan() = default;

    // Template method: alur steps tetap, langkah detail di-override
    void proses() {
        cout << "  1. Persiapan\n";
        langkahKhusus();                 // langkah yang di-override
        cout << "  3. Penyimpanan\n";
    }

protected:
    virtual void langkahKhusus() {
        cout << "  2. Proses standar\n";
    }
};

class ProsesKopi : public ProsesPengOlahan {
protected:
    void langkahKhusus() override {
        cout << "  2. Menggiling & menyeduh kopi\n";
    }
};

class ProsesTeh : public ProsesPengOlahan {
protected:
    void langkahKhusus() override {
        cout << "  2. Merebus daun teh\n";
    }
};

// =============================================================================
// 7. SLICING PROBLEM -_assignment by value_ memotong bagian derived
// =============================================================================
class BasePotong {
public:
    virtual void who() const { cout << "  BasePotong\n"; }
};

class DerivedPotong : public BasePotong {
public:
    void who() const override { cout << "  DerivedPotong\n"; }
};

void fungsiTSlice(const BasePotong& b) {
    b.who();                 // aman: polymorphic, tidak ada slicing
}

int main() {
    // -------------------------------------------------------------------------
    // 1. PURE VIRTUAL & ABSTRACT CLASS
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Abstract class & pure virtual ===\n";
    vector<unique_ptr<Dokumen>> dokumen;
    dokumen.push_back(make_unique<Laporan>(10));
    dokumen.push_back(make_unique<Surat>());

    for (const auto& d : dokumen) {
        d->cetak();
        cout << "  Deskripsi : " << d->deskripsi() << "\n";
    }

    // Dokumen d;      // ERROR: abstract class tidak bisa diinstansiasi

    // -------------------------------------------------------------------------
    // 2. OVERRIDE vs HIDING
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Override vs Hiding ===\n";
    Induk* ptr = new Turun();

    cout << " Lewat pointer ke Induk:\n";
    ptr->pola();      // -> Turun::pola()  (override, dynamic binding)
    ptr->statis();    // -> Induk::statis() (hiding, static binding)

    cout << " Lewat objek Turun langsung:\n";
    Turun t;
    t.pola();         // -> Turun::pola()
    t.statis();       // -> Turun::statis() (menyembunyikan Induk::statis)

    cout << " Memanggil via base class eksplisit:\n";
    t.Induk::statis(); // -> Induk::statis()

    delete ptr;

    // -------------------------------------------------------------------------
    // 3. FINAL
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Method final ===\n";
    Yayasan* y = new YayasanSpesial();
    y->donasi(500000);
    delete y;

    // -------------------------------------------------------------------------
    // 4. POLYMORPHIC CONTAINER
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Polymorphic container ===\n";
    vector<unique_ptr<Employee>> employees;
    employees.push_back(make_unique<SalariedEmployee>("Andi", 5000000));
    employees.push_back(make_unique<HourlyEmployee>("Budi", 100000, 40));
    employees.push_back(make_unique<CommissionEmployee>("Citra", 2000000, 0.1, 5000000));

    double totalPay = 0;
    cout << "\n" << left << setw(10) << "Nama"
              << setw(14) << "Peran" << "Gaji\n";
    cout << string(40, '-') << "\n";
    for (const auto& e : employees) {
        cout << left << setw(10) << e->getNama()
                  << setw(14) << e->getRole()
                  << e->calculatePay() << "\n";
        totalPay += e->calculatePay();
    }
    cout << string(40, '-') << "\n";
    cout << "Total : " << totalPay << "\n";

    // -------------------------------------------------------------------------
    // 5. STRATEGY PATTERN (polymorphism via composition)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Strategy pattern ===\n";
    KeranjangBelanja keranjang;
    keranjang.tambahBarang(500000);
    keranjang.setStrategi(make_unique<DiskonPersen>(10.0));
    keranjang.setStrategi(make_unique<DiskonNominal>(50000));

    keranjang.tampilkanStrategi();
    cout << "  Harga barang : 500000\n";
    cout << "  Total akhir   : " << keranjang.hitungTotal() << "\n";

    // -------------------------------------------------------------------------
    // 6. TEMPLATE METHOD PATTERN
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Template method pattern ===\n";
    ProsesKopi kopi;
    ProsesTeh teh;

    cout << " Kopi:\n";
    kopi.proses();
    cout << " Teh:\n";
    teh.proses();

    // -------------------------------------------------------------------------
    // 7. SLICING PROBLEM
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Slicing problem ===\n";
    DerivedPotong dp;
    BasePotong bp = dp;          // SLICING! bagian Derived terpotong
    cout << " Setelah slicing (by value):\n";
    bp.who();                     // -> BasePotong

    cout << " Tanpa slicing (by reference):\n";
    BasePotong& ref = dp;
    ref.who();                    // -> DerivedPotong

    cout << " Lewat parameter reference:\n";
    fungsiTSlice(dp);                   // -> DerivedPotong (aman)

    // -------------------------------------------------------------------------
    // 8. VIRTUAL DI CONSTRUCTOR TIDAK BEKERJA
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: Virtual di constructor ===\n";
    cout << " Method virtual yang dipanggil dari constructor akan\n";
    cout << " memanggil versi BASE (dispatch belum aktif saat konstruksi).\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ubah `virtual` -> `final` pada salah satu method dan coba override di
//      subclass berikutnya (compiler akan menolak).
//   2. Buat class Shape dengan pure virtual hitungLuas(), lalu buat subclass
//      Lingkaran, Persegi, Segitiga dan simpan di vector<unique_ptr<Shape>>.
//   3. Implementasikan ulang Strategy pattern dengan PaymentMethod
//      (Cash, CreditCard, TransferBank).
//   4. Demonstrasikan slicing dengan class Hewan (Anjing/Kucing) yang di-copy
//      by value - jelaskan kenapa terjadi.
//   5. Buat sistem "Notifikasi" dengan virtual void kirim(string pesan) -
//      Email, SMS, WhatsApp, Push Notification.
//   6. Ubah destructor base class menjadi non-virtual, jalankan dengan
//      delete lewat pointer base, dan amati memory leak (lihat materi 32).
// =============================================================================
