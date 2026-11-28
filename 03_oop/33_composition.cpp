// =============================================================================
// MATERI 33 - COMPOSITION vs INHERITANCE ("HAS-A" vs "IS-A")
// =============================================================================
//
// COMPOSITION = sebuah objek MENGANDUNG objek lain sebagai member.
//               Relasi: "HAS-A" (memiliki)
//
// INHERITANCE = sebuah class MEWARISI anggota class lain.
//               Relasi: "IS-A" (adalah sebuah)
//
// KAIDAH EMAS:
//
//   1. UTAMAKAN COMPOSITION over inheritance ("Favor composition over
//      inheritance" - Effective C++, Scott Meyers)
//
//   2. Gunakan inheritance HANYA jika relasi "IS-A" benar-benar sesuai
//      DAN sifat turunan bisa diprediksi di masa depan.
//
//   3. "INHERITANCE COMPOSITION" (a.k.a. composite pattern) untuk cara
//      paling fleksibel.
//
// CONTOH MASALAH INHERITANCE (yang bisa dihindari dengan composition):
//   inheritance -> memakai objek harus tahu SEMUA detail implementasinya
//   composition  -> objek hanya Tau INTERFACE yang diekspos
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
// 1. INHERITANCE - RELASI "IS-A"
// =============================================================================
class Hewan {
protected:
    string nama;

public:
    explicit Hewan(const string& n) : nama(n) {}
    virtual ~Hewan() = default;

    virtual void bersuara() const {
        cout << "  ... (suara umum)\n";
    }
    virtual string getJenis() const { return "Hewan"; }
};

class Kucing : public Hewan {
public:
    explicit Kucing(const string& n) : Hewan(n) {}

    void bersuara() const override {
        cout << "  Meong!\n";
    }
    string getJenis() const override { return "Kucing"; }
};

// =============================================================================
// 2. COMPOSITION - RELASI "HAS-A"
// =============================================================================
class Mesin {
private:
    string tipe;
    int daya;

public:
    Mesin(const string& t, int d) : tipe(t), daya(d) {}

    void nyalakan() const {
        cout << "  Mesin " << tipe << " (" << daya << " HP) dinyalakan\n";
    }
    void matikan() const {
        cout << "  Mesin " << tipe << " dimatikan\n";
    }
    int getDaya() const { return daya; }
    string getTipe() const { return tipe; }
};

class Mobil {
private:
    string plat;         // data milik sendiri
    Mesin mesin;              // HAS-A: mobil memiliki mesin
    int speedometer;          // data milik sendiri

public:
    Mobil(const string& p, const string& tipeMesin, int daya)
        : plat(p), mesin(tipeMesin, daya), speedometer(0) {}

    void jalan(int kecepatan) {
        speedometer = kecepatan;
        cout << "Mobil " << plat << " berjalan:\n";
        mesin.nyalakan();
        cout << "  Speedometer: " << speedometer << " km/j\n";
    }

    void berhenti() {
        mesin.matikan();
        speedometer = 0;
    }
};

// =============================================================================
// 3. INHERITANCE COMPOSITION (COMPOSITE PATTERN)
//    Bagian-bagian bisa disusun & ditukar runtime
// =============================================================================
class Komponen {
public:
    virtual ~Komponen() = default;
    virtual void operation() const = 0;
    virtual string getNama() const = 0;
};

class Daun : public Komponen {
public:
    void operation() const override {
        cout << "    Daun: fotosintesis\n";
    }
    string getNama() const override { return "Daun"; }
};

class Batang : public Komponen {
public:
    void operation() const override {
        cout << "    Batang: menopang tumbuhan\n";
    }
    string getNama() const override { return "Batang"; }
};

class Akar : public Komponen {
public:
    void operation() const override {
        cout << "    Akar: menyerap air dari tanah\n";
    }
    string getNama() const override { return "Akar"; }
};

class Tumbuhan {
private:
    string nama;
    vector<unique_ptr<Komponen>> komponen;

public:
    explicit Tumbuhan(const string& n) : nama(n) {}

    // Composite pattern: method yang sama untuk leaf & composite
    void tambah(unique_ptr<Komponen> k) {
        komponen.push_back(move(k));
    }

    void operation() const {
        cout << "  " << nama << ":\n";
        for (const auto& k : komponen) {
            k->operation();
        }
    }

    int jumlahKomponen() const {
        return static_cast<int>(komponen.size());
    }
};

// =============================================================================
// 4. COMPOSITION DENGAN DELEGATION (ALTERNATIF INHERITANCE)
//    "Pergantian Inheritance dengan Delegation" - Effective C++ Item 23
// =============================================================================
class Isolir {
protected:
    string nama;
    double hargaDasar;

public:
    Isolir(const string& n, double h) : nama(n), hargaDasar(h) {}
    virtual ~Isolir() = default;

    virtual double hitungHarga(int jumlah) const {
        return hargaDasar * jumlah;
    }
    virtual string getInfo() const {
        return nama + " (dasar)";
    }
};

// Delegasi: BayarSewa MEWARISI interface Isolir tapi implementasinya DELEGATE
// ke objek Isolir yang dimiliki (composition, bukan inheritance data)
class BayarSewa : public Isolir {
private:
    Isolir& delegate;              // <-- COMPOSITION (memiliki objek)

public:
    BayarSewa(Isolir& d) : Isolir(d.getInfo(), 0.0), delegate(d) {}

    double hitungHarga(int jumlah) const override {
        double hargaDasar = delegate.hitungHarga(jumlah);
        double biayaAdmin = 5000.0;
        cout << "    [BayarSewa] Harga dasar Rp " << hargaDasar
                  << " + admin Rp " << biayaAdmin << "\n";
        return hargaDasar + biayaAdmin;
    }

    string getInfo() const override {
        return delegate.getInfo() + " + admin";
    }
};

// =============================================================================
// 5. AGREGASI (AGGREGATION) - "HAS-A" YANG LEBIH LEMAH
//    Objek bisa hidup sendiri tanpa aggregat-nya
// =============================================================================
class Alamat {
private:
    string kota;

public:
    explicit Alamat(const string& k) : kota(k) {}
    const string& getKota() const { return kota; }
};

class Pegawai {
private:
    string nama;
    shared_ptr<Alamat> alamat;      // agregasi (shared_ptr)

public:
    Pegawai(const string& n, shared_ptr<Alamat> a)
        : nama(n), alamat(move(a)) {}

    void tampilkan() const {
        cout << "  " << nama << " tinggal di " << alamat->getKota() << "\n";
    }
};

int main() {
    // -------------------------------------------------------------------------
    // 1. INHERITANCE (IS-A)
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Inheritance (IS-A) ===\n";
    Hewan* hewan = new Kucing("Manis");
    hewan->bersuara();
    cout << "  Jenis: " << hewan->getJenis() << "\n";
    delete hewan;

    // -------------------------------------------------------------------------
    // 2. COMPOSITION (HAS-A)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Composition (HAS-A) ===\n";
    Mobil mobil("B 1234 CD", "Diesel 1.5L", 100);
    mobil.jalan(80);
    mobil.berhenti();

    // Bandingkan: Mobil TIDAK bisa digunakan sebagai Hewan
    // (tidak ada hubungan inheritance)

    // -------------------------------------------------------------------------
    // 3. INHERITANCE COMPOSITION (COMPOSITE PATTERN)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Composite pattern ===\n";
    Tumbuhan pohon("Pohon Mangga");
    pohon.tambah(make_unique<Daun>());
    pohon.tambah(make_unique<Batang>());
    pohon.tambah(make_unique<Akar>());

    Tumbuhan bunga("Bunga Mawar");
    bunga.tambah(make_unique<Daun>());
    bunga.tambah(make_unique<Batang>());

    cout << "\n  Pohon:\n";
    pohon.operation();
    cout << "\n  Bunga:\n";
    bunga.operation();

    cout << "\n  Jumlah komponen pohon : " << pohon.jumlahKomponen() << "\n";
    cout << "  Jumlah komponen bunga  : " << bunga.jumlahKomponen() << "\n";

    // -------------------------------------------------------------------------
    // 4. DELEGATION (mengganti inheritance)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Delegation vs inheritance ===\n";
    Isolir normal("Isolir Normal", 100000);
    Isolir premium("Isolir Premium", 150000);

    BayarSewa bayarNormal(normal);
    BayarSewa bayarPremium(premium);

    cout << "  Info  : " << bayarNormal.getInfo() << "\n";
    cout << "  Total (5 hari): Rp " << bayarNormal.hitungHarga(5) << "\n";
    cout << "  Total (5 hari): Rp " << bayarPremium.hitungHarga(5) << "\n";

    // -------------------------------------------------------------------------
    // 5. AGREGASI
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Agregasi ===\n";
    auto alamat = make_shared<Alamat>("Bandung");
    Pegawai pegawai("Rina", alamat);
    pegawai.tampilkan();

    // Alamat masih hidup walau Pegawai dihapus (shared_ptr)
    cout << "  Alamat masih valid: " << alamat->getKota() << "\n";

    // -------------------------------------------------------------------------
    // 6. TABEL PERBANDINGAN
    // -------------------------------------------------------------------------
    cout << "\n=== TABEL PERBANDINGAN ===\n";
    cout << left << setw(22) << "Aspek" << setw(14)
              << "Inheritance" << "Composition\n";
    cout << string(48, '=') << "\n";
    cout << left << setw(22) << "Relasi" << setw(14)
              << "IS-A" << "HAS-A\n";
    cout << left << setw(22) << "Coupling" << setw(14)
              << "Tinggi" << "Rendah\n";
    cout << left << setw(22) << "Flexibilitas" << setw(14)
              << "Rendah" << "Tinggi\n";
    cout << left << setw(22) << "Ubah saat runtime" << setw(14)
              << "Sulit" << "Mudah\n";
    cout << left << setw(22) << "Jumlah kelas" << setw(14)
              << "Sedikit" << "Lebih banyak\n";
    cout << left << setw(22) << "Testability" << setw(14)
              << "Sedang" << "Baik\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ubah class Mobil dari inheritance menjadi composition murni dan
//      bandingkan dengan cara pemakaiannya.
//   2. Buat sistem "Perangkat" dengan komposisi: Printer, Scanner, Fax
//      (satu perangkat bisa punya banyak kemampuan, dipilih saat runtime).
//   3. Buat composite pattern untuk "Sistem File" (Folder berisi Folder & File).
//   4. Implementasikan delegation untuk class "Logger" yang bisa diganti
//     implementation-nya saat runtime (ConsoleLogger, FileLogger).
//   5. Tulis fungsi yang menerima std::vector<std::unique_ptr<Komponen>> dan
//      menghitung total "biaya" tiap komponen (tiap komponen punya biaya).
//   6. Jelaskan kapan inheritance MASIH lebih baik dari composition.
// =============================================================================
