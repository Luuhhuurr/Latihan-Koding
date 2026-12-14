// =============================================================================
// MATERI 23 - ENCAPSULATION (ENKAPSULASI)
// =============================================================================
//
// ENCAPSULATION = menyembunyikan detail internal (data) dan menyediakan
//                 jalan yang AMAN untuk mengaksesnya (method getter/setter).
//
// PRINSIP:
//   - Data disimpan di bagian PRIVATE
//   - Data hanya bisa diubah melalui method yang berarti (setter)
//   - Setter bisa memvalidasi input sehingga data selalu dalam keadaan valid
//
// CONTOH NYATA:
//   Setter untuk "umur" tidak boleh menerima nilai negatif.
//   Setter untuk "nama" tidak boleh menerima string kosong.
//
// PRINSIP OOP LAINNYA:
//   1. Encapsulation : menyembunyikan detail (what)
//   2. Abstraction   : menampilkan yang penting saja (how - interface)
//   3. Inheritance   : mewarisi sifat (is-a)
//   4. Polymorphism  : banyak bentuk (many)
//   5. Modularity    : memecah program jadi bagian terkecil
//
// CATATAN: Di C++ ada juga `struct` (default public) dan `class` (default
//          private). Keduanya SAMA secara teknis, hanya berbeda defaultnya.
//
// =============================================================================

#include <iostream>
#include <string>
#include <limits>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// ---------------------------------------------------------------------------
// CLASS DENGAN ENCAPSULATION LENGKAP
// ---------------------------------------------------------------------------
class RekeningBank {
private:
    string nomorRekening;
    string pemilik;
    double saldo;
    static int jumlahRekening;         // counter (shared, read-only dari luar)

    // Method private: hanya bisa dipanggil dari dalam class
    bool validasiSaldo(double jumlah) const {
        return jumlah >= 0;
    }

public:
    // Constructor
    RekeningBank(const string& nomor, const string& nama,
                  double saldoAwal = 0.0)
        : nomorRekening(nomor), pemilik(nama), saldo(0.0) {
        jumlahRekening++;
        if (saldoAwal > 0) {
            setor(saldoAwal);           // pakai setter -> ada validasi
        }
    }

    // Destructor
    ~RekeningBank() {
        jumlahRekening--;
        cout << "  [Destructor] Rekening " << nomorRekening
                  << " ditutup.\n";
    }

    // GETTER - hanya membaca
    const string& getNomorRekening() const {
        return nomorRekening;
    }

    const string& getPemilik() const {
        return pemilik;
    }

    double getSaldo() const {
        return saldo;
    }

    static int getJumlahRekening() {
        return jumlahRekening;
    }

    // SETTER - mengubah dengan validasi
    void setPemilik(const string& namaBaru) {
        if (namaBaru.empty()) {
            cout << "  [Error] Nama pemilik tidak boleh kosong!\n";
            return;
        }
        pemilik = namaBaru;
    }

    // OPERASI BISNIS - method yang memvalidasi & mengubah saldo
    bool setor(double jumlah) {
        if (!validasiSaldo(jumlah)) {
            cout << "  [Error] Nominal setor harus lebih dari 0.\n";
            return false;
        }
        saldo += jumlah;
        cout << "  Setor Rp " << jumlah << " berhasil. Saldo: Rp "
                  << saldo << "\n";
        return true;
    }

    bool tarikTunai(double jumlah) {
        if (!validasiSaldo(jumlah)) {
            cout << "  [Error] Nominal penarikan harus lebih dari 0.\n";
            return false;
        }
        if (jumlah > saldo) {
            cout << "  [Error] Saldo tidak cukup! Saldo saat ini: Rp "
                      << saldo << "\n";
            return false;
        }
        saldo -= jumlah;
        cout << "  Tarik Rp " << jumlah << " berhasil. Saldo: Rp "
                  << saldo << "\n";
        return true;
    }

    void transferRekening(RekeningBank& tujuan, double jumlah) {
        if (tarikTunai(jumlah)) {
            tujuan.setor(jumlah);
            cout << "  Transfer ke " << tujuan.getPemilik()
                      << " berhasil.\n";
        }
    }

    void tampilkan() const {
        cout << "  Rekening : " << nomorRekening << "\n";
        cout << "  Pemilik  : " << pemilik << "\n";
        cout << "  Saldo    : Rp " << saldo << "\n";
    }
};

int RekeningBank::jumlahRekening = 0;

// ---------------------------------------------------------------------------
// CLASS DENGAN OPERATOR OVERLOADING SEDERHANA UNTUK VALIDASI
// ---------------------------------------------------------------------------
class Umur {
private:
    int nilai;

public:
    Umur(int n) : nilai(n) {
        if (n < 0) {
            cout << "  [Warning] Umur negatif diubah menjadi 0.\n";
            nilai = 0;
        }
    }

    int get() const { return nilai; }
};

int main() {
    // -------------------------------------------------------------------------
    // 1. ENCAPSULATION DASAR
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Encapsulation ===\n";
    RekeningBank rek1("1234567890", "Budi Santoso", 5000000.0);

    cout << "\nData awal:\n";
    rek1.tampilkan();

    // Tidak bisa akses langsung:
    // rek1.saldo = 100;         // ERROR: saldo itu private
    // std::cout << rek1.saldo; // ERROR

    // Harus lewat getter
    cout << "\nSaldo via getter : Rp " << rek1.getSaldo() << "\n";

    // -------------------------------------------------------------------------
    // 2. SETTER DENGAN VALIDASI
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Setter dengan validasi ===\n";
    rek1.setPemilik("Budi S.");
    cout << "Pemilik setelah diubah : " << rek1.getPemilik() << "\n";

    rek1.setPemilik("");            // nama kosong -> ditolak
    cout << "Pemilik tetap        : " << rek1.getPemilik() << "\n";

    // -------------------------------------------------------------------------
    // 3. METHOD YANG MENJAGA KONSISTENSI DATA
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Konsistensi data ===\n";
    rek1.setor(1500000);
    rek1.setor(-500000);            // ditolak oleh validasi
    rek1.tarikTunai(2000000);
    rek1.tarikTunai(999999999);     // saldo tidak cukup -> ditolak

    cout << "\nSaldo akhir : Rp " << rek1.getSaldo() << "\n";

    // -------------------------------------------------------------------------
    // 4. TRANSFER ANTAR OBJEK
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Transfer antar objek ===\n";
    RekeningBank rek2("9876543210", "Andi Wijaya", 1000000.0);
    rek1.transferRekening(rek2, 500000);
    cout << "Saldo rek1 : Rp " << rek1.getSaldo() << "\n";
    cout << "Saldo rek2 : Rp " << rek2.getSaldo() << "\n";

    // -------------------------------------------------------------------------
    // 5. VALIDASI DI CONSTRUCTOR
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Validasi di constructor ===\n";
    RekeningBank rek3("5555555555", "Citra", -500000);   // saldo awal negatif
    cout << "Saldo rek3 (tidak boleh negatif) : Rp "
              << rek3.getSaldo() << "\n";

    // -------------------------------------------------------------------------
    // 6. STATIC MEMBER UNTUK MENGHITUNG JUMLAH OBJEK
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Static member counter ===\n";
    cout << "Jumlah rekening aktif : "
              << RekeningBank::getJumlahRekening() << "\n";

    {   // scope terbatas - objek dihapus saat keluar blok
        RekeningBank rek4("1111222233", "Dewi", 50000);
        cout << "Setelah buat rek4 : "
                  << RekeningBank::getJumlahRekening() << "\n";
    }
    cout << "Setelah rek4 hancur : "
              << RekeningBank::getJumlahRekening() << "\n";

    // -------------------------------------------------------------------------
    // 7. KONSEP: VALIDASI DI LAPIS DOMAIN
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Validasi di constructor ===\n";
    Umur u(25);
    cout << "Umur valid   : " << u.get() << "\n";
    Umur uNegatif(-5);
    cout << "Umur negatif : " << uNegatif.get() << " (dikoreksi otomatis)\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Buat class "Mahasiswa" dengan encapsulation penuh:
//      - private: nama, nim, ipk
//      - setter yang menolak NIM duplikat/kosong dan IPK di luar 0.0-4.0
//      - getter untuk semua field
//      - method hitungNilaiHuruf()
//   2. Buat class "Mahasiswa" dengan validasi IPK: harus 0.0 s.d. 4.0.
//   3. Buat class "Persegi" dengan validasi sisi > 0 di constructor.
//   4. Buat class "Karyawan" dengan private salary, method naikGaji(double),
//      dan method getGaji() yang disembunyikan (salary hidden pattern).
//   5. Tulis class "KonverterSuhu" yang private semua, dan hanya menyediakan
//      interface publik yang jelas.
//   6. Demonstrasikan bahwa encapsulation membuat program LEBIH AMAN dengan
//      mencoba mengakses member private langsung (dapat error compile).
// =============================================================================
