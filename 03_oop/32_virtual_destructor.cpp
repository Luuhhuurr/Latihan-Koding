// =============================================================================
// MATERI 32 - VIRTUAL DESTRUCTOR & MASALAH MEMORY LEAK
// =============================================================================
//
// MASALAH KLASIK:
//
//   Base* ptr = new Derived();
//   delete ptr;      <-- HANYA destructor Base() yang dipanggil!
//                     <-- destructor Derived() TIDAK dipanggil
//                     <-- MEMORY LEAK + resource tidak dibebaskan
//
// SOLUSI: Jadikan destructor base class VIRTUAL.
//
//   virtual ~Base() = default;
//
// ATURAN EMAS:
//
//   1. Jika sebuah class dipakai sebagai BASE CLASS dan bisa di-delete lewat
//      pointer ke base -> destructor HARUS virtual.
//
//   2. Jika destructor virtual, maka destructor TIDAK boleh pure virtual
//      (pure virtual destructor tetap boleh, tapi WAJIB ada definisi
//      destructor yang mengosongkan/memanggil base).
//
//   3. Sebaliknya, jika destructor base NON-virtual, derived TIDAK boleh
//      punya destructor virtual (bingung tapi compiler warning).
//
// 4. Urutan pemanggilan destructor saat delete lewat pointer base:
//
//      Derived::~Derived()  ->  Derived::~Base()  ->  operator delete()
//
// CATATAN: setiap kelas yang punya destructor virtual akan punya vtable,
//          sehingga objeknya sedikit lebih besar dan perlu 1 pointer ekstra.
//
// ALTERNATIF: pakai std::unique_ptr<T> yang secara OTOMATIS memanggil
//             destructor yang benar (tidak butuh virtual destructor).
//
// =============================================================================

#include <iostream>
#include <string>
#include <memory>
#include <vector>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// BAGIAN 1 - DEMONSTRASI MASALAH (BASE NON-VIRTUAL DESTRUCTOR)
// =============================================================================
// Versi yang benar-benar menunjukkan masalah
class BaseTanpaVirtual {
protected:
    int* data;

public:
    BaseTanpaVirtual() : data(new int[100]) {
        cout << "    [Ctor] BaseTanpaVirtual (alokasi 100 int)\n";
    }
    // Destructor NON-VIRTUAL (menyebabkan masalah)
    ~BaseTanpaVirtual() {
        cout << "    [Dtor] BaseTanpaVirtual (dealokasi)\n";
        delete[] data;
    }
    virtual void info() {
        cout << "    Info dari Base\n";
    }
};

class TurunanTanpaVirtual : public BaseTanpaVirtual {
private:
    int* dataTurunan;

public:
    TurunanTanpaVirtual() : dataTurunan(new int[50]) {
        cout << "    [Ctor] TurunanTanpaVirtual (alokasi 50 int)\n";
    }
    ~TurunanTanpaVirtual() {
        cout << "    [Dtor] TurunanTanpaVirtual (dealokasi)\n";
        delete[] dataTurunan;
    }
    void info() override {
        cout << "    Info dari Turunan\n";
    }
};

// =============================================================================
// BAGIAN 2 - SOLUSI: BASE DENGAN VIRTUAL DESTRUCTOR
// =============================================================================
class BaseDenganVirtual {
protected:
    string nama;
    int* data;

public:
    explicit BaseDenganVirtual(const string& n)
        : nama(n), data(new int[100]) {
        cout << "    [Ctor] " << nama << " (base)\n";
    }

    // VIRTUAL DESTRUCTOR - kunci dari materi ini
    virtual ~BaseDenganVirtual() {
        cout << "    [Dtor] " << nama << " (base)\n";
        delete[] data;
    }

    virtual void info() const {
        cout << "    " << nama << " (base)\n";
    }
};

class TurunanDenganVirtual : public BaseDenganVirtual {
private:
    int* dataTurunan;

public:
    explicit TurunanDenganVirtual(const string& n)
        : BaseDenganVirtual(n), dataTurunan(new int[50]) {
        cout << "    [Ctor] " << nama << " (turunan)\n";
    }

    ~TurunanDenganVirtual() override {
        cout << "    [Dtor] " << nama << " (turunan)\n";
        delete[] dataTurunan;
    }

    void info() const override {
        cout << "    " << nama << " (turunan)\n";
    }
};

// =============================================================================
// BAGIAN 3 - POLYMORPHIC DELETION YANG BENAR
// =============================================================================
class BentukDasar {
public:
    virtual ~BentukDasar() = default;
    virtual string nama() const { return "Dasar"; }
    virtual double luas() const { return 0.0; }
};

class Segitiga : public BentukDasar {
public:
    string nama() const override { return "Segitiga"; }
    double luas() const override { return 0.5 * 10 * 5; }
};

class Persegi : public BentukDasar {
public:
    string nama() const override { return "Persegi"; }
    double luas() const override { return 4 * 4; }
};

class Lingkaran : public BentukDasar {
public:
    string nama() const override { return "Lingkaran"; }
    double luas() const override { return 3.14 * 3 * 3; }
};

// =============================================================================
// BAGIAN 4 - POLYMORPHIC DELETION DENGAN UNIQUE_PTR (TANPA BUTUH VIRTUAL DTOR)
// =============================================================================
class ResourceA {
public:
    virtual ~ResourceA() = default;
    virtual string deskripsi() const { return "ResourceA"; }
};

class ResourceB : public ResourceA {
public:
    string deskripsi() const override { return "ResourceB"; }
};

// =============================================================================
// MAIN
// =============================================================================
int main() {
    // -------------------------------------------------------------------------
    // 1. MASALAH: BASE DESTRUCTOR NON-VIRTUAL
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Masalah base destructor non-virtual ===\n";
    cout << "  Hanya destructor BASE yang dipanggil:\n";
    {
        BaseTanpaVirtual* ptr = new TurunanTanpaVirtual();
        ptr->info();                       // polymorphic call OK

        // PERINGATAN: delete lewat pointer base dengan destructor base yang
        // NON-VIRTUAL adalah undefined behavior - dan itu PERSIS yang sedang
        // kita demonstrasikan di bagian ini (destructor Turunan tidak jalan).
        // Warning -Wdelete-non-virtual-dtor sengaja kita redam di sini saja,
        // supaya file ini tetap kompilasi tanpa warning.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdelete-non-virtual-dtor"
        delete ptr;                         // <-- destructor Turunan TIDAK jalan
#pragma GCC diagnostic pop
    }
    cout << "  Perhatikan: [Dtor] TurunanTanpaVirtual TIDAK muncul!\n";

    // -------------------------------------------------------------------------
    // 2. SOLUSI: VIRTUAL DESTRUCTOR
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Solusi virtual destructor ===\n";
    cout << "  Sekarang KEDUA destructor dipanggil:\n";
    {
        BaseDenganVirtual* ptr = new TurunanDenganVirtual("Bendera");
        ptr->info();
        delete ptr;
        cout << "  (lihat: Dtor turunan muncul SEBELUM Dtor base)\n";
    }

    // -------------------------------------------------------------------------
    // 3. URUTAN DESTRUCTOR DALAM HIERARKI (dari turunan ke base)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Urutan destructor berjenjang ===\n";
    {
        TurunanDenganVirtual* ptr = new TurunanDenganVirtual("Nilai");
        delete ptr;
    }

    // -------------------------------------------------------------------------
    // 4. POLYMORPHIC DELETION DENGAN ARRAY POINTER
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Polymorphic deletion via array ===\n";
    BentukDasar* daftar[] = {new Segitiga(), new Persegi(), new Lingkaran()};

    for (int i = 0; i < 3; i++) {
        cout << "  " << daftar[i]->nama() << " luas = "
                  << daftar[i]->luas() << "\n";
    }

    cout << "  Menghapus semua...\n";
    for (int i = 0; i < 3; i++) {
        delete daftar[i];      // destructor virtual -> semua ikut hancur
    }

    // -------------------------------------------------------------------------
    // 5. SOLUSI LEBIH AMAN: unique_ptr (tidak butuh virtual destructor)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: unique_ptr = aman tanpa virtual destructor ===\n";
    {
        unique_ptr<ResourceA> ptr = make_unique<ResourceB>();
        cout << "  " << ptr->deskripsi() << "\n";
        // ptr otomatis dihapus dengan destructor yang BENAR (ResourceB)
    }

    // -------------------------------------------------------------------------
    // 6. VECTOR DENGAN POINTER (POLYMORPHIC CONTAINER)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: vector<unique_ptr<BentukDasar>> ===\n";
    vector<unique_ptr<BentukDasar>> bentuk;
    bentuk.push_back(make_unique<Segitiga>());
    bentuk.push_back(make_unique<Persegi>());
    bentuk.push_back(make_unique<Lingkaran>());

    double total = 0;
    for (const auto& b : bentuk) {
        cout << "  " << b->nama() << " = " << b->luas() << "\n";
        total += b->luas();
    }
    cout << "  Total luas : " << total << "\n";
    cout << "  (semua objek dihapus otomatis saat vector keluar scope)\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ubah destructor BaseDenganVirtual menjadi NON-virtual, jalankan, dan
//      amati destructor turunan tidak dipanggil.
//   2. Buat class "File" dengan destructor yang menutup file, lalu delete lewat
//      pointer base - demonstrasikan resource leak tanpa virtual destructor.
//   3. Demonstrasikan bahwa std::unique_ptr<T> menghapus dengan benar meskipun
//      destructor base tidak virtual (perhatikan tipe deleter).
//   4. Jelaskan kenapa kelas dengan virtual destructor sebaiknya TIDAK punya
//      member data yang perlu di-copy, tapi memiliki virtual copy constructor.
//   5. Bandingkan ukuran objek (sizeof) dengan dan tanpa virtual destructor.
//   6. Tulis RAII wrapper kecil untuk FILE* dari <cstdio>.
// =============================================================================
