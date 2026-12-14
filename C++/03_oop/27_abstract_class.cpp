// =============================================================================
// MATERI 27 - ABSTRACT CLASS & INTERFACE (DALAM LEBIH DALAM)
// =============================================================================
//
// ABSTRACT CLASS = class yang TIDAK bisa diinstansiasi, minimal punya satu
//                  PURE VIRTUAL FUNCTION.
//
//   class Bentuk {
//   public:
//       virtual double hitungLuas() const = 0;   // pure virtual
//   };
//
//   Bentuk b;        // ERROR: abstract class tidak bisa dibuat objeknya
//
// PURE VIRTUAL vs VIRTUAL:
//
//   | Aspek              | virtual          | pure virtual (= 0)  |
//   |--------------------|------------------|--------------------|
//   | Punya implementasi | ya              | TIDAK              |
//   | Wajib di-override  | tidak           | YA                 |
//   | Class bisa diinst.| ya              | tidak (abstract)   |
//   | Dipanggil dari base| boleh (default) | TIDAK BOLEH        |
//
// SYARAT CLASS MENJADI ABSTRACT: minimal satu pure virtual function.
//
// POLIMORPHIC BASE CLASS DAN DESTRUKTOR:
//   - Base class yang punya pure virtual function harus punya virtual destructor
//   - Best practice: virtual ~NamaClass() = default;
//
// POLA PENGGUNAAN (dipakai luas di framework & game):
//   Abstract Class = "kontrak": apa yang harus bisa dilakukan oleh turunannya
//
// CATATAN: abstract class TIDAK bisa diinstansiasi, tapi pointer & reference
//          ke abstract class TIDAK MASALAH (justru itulah gunanya).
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
// 1. ABSTRACT CLASS SEDERHANA - POLA KONTRAK
// =============================================================================
class Kendaraan {
public:
    virtual ~Kendaraan() = default;

    // Method virtual biasa (memiliki default implementation)
    virtual string getJenis() const {
        return "Kendaraan";
    }

    // Pure virtual - WAJIB diimplementasikan oleh setiap turunan
    virtual void Sound() const = 0;

    // Method yang memakai pure virtual (memanggil apa yang dikontrak)
    void start() const {
        cout << "  Starting " << getJenis() << "...";
        Sound();
    }
};

class Mobil : public Kendaraan {
public:
    string getJenis() const override {
        return "Mobil";
    }
    void Sound() const override {
        cout << " -> VOOM VROOM!\n";
    }
};

class Motor : public Kendaraan {
public:
    string getJenis() const override {
        return "Motor";
    }
    void Sound() const override {
        cout << " -> BRUMMMMM!\n";
    }
};

class Pesawat : public Kendaraan {
public:
    string getJenis() const override {
        return "Pesawat";
    }
    void Sound() const override {
        cout << " -> WHOOOOSH!\n";
    }
};

// =============================================================================
// 2. ABSTRACT CLASS DENGAN MULTIPLE PURE VIRTUAL (INTERFACE)
// =============================================================================
class Printable {
public:
    virtual ~Printable() = default;
    virtual void print() const = 0;
    virtual string getLabel() const = 0;
};

class Serializable {
public:
    virtual ~Serializable() = default;
    virtual string serialize() const = 0;
};

// Class bisa mewarisi dari LEBIH SATU abstract class
class Laporan : public Printable, public Serializable {
private:
    string isi;

public:
    explicit Laporan(const string& i) : isi(i) {}

    void print() const override {
        cout << "  [Print] " << getLabel() << ":\n" << isi << "\n";
    }

    string getLabel() const override {
        return "Laporan";
    }

    string serialize() const override {
        return "{ \"type\": \"laporan\", \"isi\": \"" + isi + "\" }";
    }
};

class Faktur : public Printable, public Serializable {
private:
    double total;

public:
    explicit Faktur(double t) : total(t) {}

    void print() const override {
        cout << "  [Print] " << getLabel() << ": Rp " << total << "\n";
    }

    string getLabel() const override {
        return "Faktur";
    }

    string serialize() const override {
        return "{ \"type\": \"faktur\", \"total\": " + to_string(total) + " }";
    }
};

// =============================================================================
// 3. ABSTRACT CLASS UNTUK SISTEM PEMBAYARAN (POLA REAL WORLD)
// =============================================================================
class MetodePembayaran {
public:
    virtual ~MetodePembayaran() = default;

    // Setiap metode WAJIB punya: validasi, nama, dan proses pembayaran
    virtual bool validasi(double nominal) const = 0;
    virtual string getNama() const = 0;
    virtual bool proses(double nominal, string& pesan) const = 0;
};

class PembayaranTunai : public MetodePembayaran {
public:
    bool validasi(double nominal) const override {
        return nominal > 0;
    }
    string getNama() const override {
        return "Tunai";
    }
    bool proses(double nominal, string& pesan) const override {
        if (!validasi(nominal)) {
            pesan = "Nominal tidak valid";
            return false;
        }
        pesan = "Pembayaran tunai Rp " + to_string(static_cast<int>(nominal)) + " diterima";
        return true;
    }
};

class PembayaranKartu : public MetodePembayaran {
private:
    string nomorKartu;
    string pin;

public:
    PembayaranKartu(const string& no, const string& p)
        : nomorKartu(no), pin(p) {}

    bool validasi(double nominal) const override {
        return nominal > 0 && nomorKartu.size() >= 12 && !pin.empty();
    }
    string getNama() const override {
        return "Kartu Kredit";
    }
    bool proses(double nominal, string& pesan) const override {
        if (!validasi(nominal)) {
            pesan = "Kartu tidak valid / nominal tidak valid";
            return false;
        }
        pesan = "Kartu " + nomorKartu.substr(0, 4) + "**** berhasil membayar Rp "
              + to_string(static_cast<int>(nominal));
        return true;
    }
};

class PembayaranTransfer : public MetodePembayaran {
private:
    string rekening;

public:
    explicit PembayaranTransfer(const string& r) : rekening(r) {}

    bool validasi(double nominal) const override {
        return nominal > 0 && rekening.size() >= 10;
    }
    string getNama() const override {
        return "Transfer Bank";
    }
    bool proses(double nominal, string& pesan) const override {
        if (!validasi(nominal)) {
            pesan = "Rekening tidak valid";
            return false;
        }
        pesan = "Transfer ke rekening " + rekening + " sebesar Rp "
              + to_string(static_cast<int>(nominal)) + " diproses";
        return true;
    }
};

// =============================================================================
// 4. FUNGSI YANG MENERIMA ABSTRACT CLASS SEBAGAI PARAMETER
//    (INI polymorphic parameter passing)
// =============================================================================
void prosesPembayaran(const MetodePembayaran& metode, double nominal) {
    cout << "  Metode: " << metode.getNama() << "\n";
    string pesan;
    if (metode.proses(nominal, pesan)) {
        cout << "  [OK] " << pesan << "\n";
    } else {
        cout << "  [GAGAL] " << pesan << "\n";
    }
}

// =============================================================================
// 5. ABSTRACT CLASS DENGAN TEMPLATE METHOD (kombinasi pola)
// =============================================================================
class GameEntity {
protected:
    string nama;

public:
    explicit GameEntity(const string& n) : nama(n) {}
    virtual ~GameEntity() = default;

    // Alur tetap
    void update() {
        cout << "  " << nama << " update: ";
        updateLogic();
    }

    //Langkah yang wajib diimplementasikan tiap jenis entity
    virtual void updateLogic() const = 0;
};

class Monster : public GameEntity {
public:
    explicit Monster(const string& n) : GameEntity(n) {}
    void updateLogic() const override {
        cout << "menyerang pemain!\n";
    }
};

class NPC : public GameEntity {
public:
    explicit NPC(const string& n) : GameEntity(n) {}
    void updateLogic() const override {
        cout << "berjalan patroli keliling!\n";
    }
};

int main() {
    // -------------------------------------------------------------------------
    // 1. ABSTRACT CLASS DASAR
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Abstract class dasar ===\n";
    vector<unique_ptr<Kendaraan>> armada;
    armada.push_back(make_unique<Mobil>());
    armada.push_back(make_unique<Motor>());
    armada.push_back(make_unique<Pesawat>());

    cout << "\nMenyalakan semua kendaraan:\n";
    for (const auto& k : armada) {
        k->start();
    }

    // Kendaraan k;    // ERROR: abstract class tidak bisa diinstansiasi

    // -------------------------------------------------------------------------
    // 2. MULTIPLE PURE VIRTUAL (MULTIPLE INHERITANCE DARI INTERFACE)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Multiple interface ===\n";
    vector<unique_ptr<Printable>> printable;
    printable.push_back(make_unique<Laporan>("Laporan keuangan bulan ini"));
    printable.push_back(make_unique<Faktur>(150000.0));

    for (const auto& p : printable) {
        p->print();
    }

    // Object yang juga Serializable
    cout << "\nSerialisasi:\n";
    Laporan laporan("Data penjualan");
    Faktur faktur(75000);

    cout << "  Laporan : " << laporan.serialize() << "\n";
    cout << "  Faktur  : " << faktur.serialize() << "\n";

    // -------------------------------------------------------------------------
    // 3. SISTEM PEMBAYARAN POLYMORPHIC
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Sistem pembayaran ===\n";
    vector<unique_ptr<MetodePembayaran>> metode;

    cout << "\nPercobaan 1 - Tunai:\n";
    metode.push_back(make_unique<PembayaranTunai>());
    prosesPembayaran(*metode.back(), 250000);

    cout << "\nPercobaan 2 - Kartu:\n";
    metode.push_back(make_unique<PembayaranKartu>("4111111111111234", "1234"));
    prosesPembayaran(*metode.back(), 1500000);

    cout << "\nPercobaan 3 - Kartu tidak valid:\n";
    metode.push_back(make_unique<PembayaranKartu>("123", ""));
    prosesPembayaran(*metode.back(), 1500000);

    cout << "\nPercobaan 4 - Transfer:\n";
    metode.push_back(make_unique<PembayaranTransfer>("1234567890"));
    prosesPembayaran(*metode.back(), 3000000);

    // -------------------------------------------------------------------------
    // 4. ABSTRACT CLASS DENGAN TEMPLATE METHOD
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Template method dengan abstract class ===\n";
    vector<unique_ptr<GameEntity>> entities;
    entities.push_back(make_unique<Monster>("Slime"));
    entities.push_back(make_unique<NPC>("Pedagang"));

    for (const auto& e : entities) {
        e->update();
    }

    // -------------------------------------------------------------------------
    // 5. MEMBUKA DAN MENUTUP ABSTRACT CLASS SECARA BENAR
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Lifecycle abstract class ===\n";
    {
        unique_ptr<Kendaraan> k = make_unique<Mobil>();
        cout << "  Objek: " << k->getJenis() << "\n";
        // pointer ke abstract class TIDAK MASALAH
    }   // destructor virtual akan dipanggil dengan benar di sini

    cout << "  Selesai (destructor virtual bekerja)\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Buat abstract class "Peminjaman" dengan pure virtual hitungDenda() dan
//      getJenisPeminjaman(), lalu turunan: Buku, DVD, Alat.
//   2. Buat abstract class "Notification" dengan virtual void send(string)
//      dan turunan: Email, SMS, WhatsApp, Telegram.
//   3. Buat abstract class "Shape" dengan pure virtual area() dan
//      perimeter(), lalu segitiga, persegi, lingkaran, trapesium.
//   4. Demonstrasikan bahwa abstract class bisa diinstansiasi LEWAT pointer
//      tapi TIDAK bisa langsung.
//   5. Buat interface "Closable" (pure virtual close()) lalu kelas file &
//      database yang mengimplementasikannya.
//   6. Tambahkan method virtual pada abstract class yang memakai pure virtual
//      (seperti contoh start() di atas) untuk demonstrasi pola yang sama.
// =============================================================================
