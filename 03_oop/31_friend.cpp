// =============================================================================
// MATERI 31 - FRIEND (TEMAN)
// =============================================================================
//
// FRIEND = memberi hak akses PRIVACY ke class lain (atau fungsi) tertentu.
//
// 3 JENIS FRIEND:
//
//   1. FRIEND FUNCTION    : void fungsi() { ... }  (dideklarasi di dalam class)
//   2. FRIEND CLASS       : friend class KelasLain;  (seluruh member punya akses)
//   3. FRIEND METHOD      : friend void KelasLain::metod();
//
// TUJUAN:
//
//   1. OPERATOR OVERLOADING yang butuh akses ke member private
//      (mis. operator<<, operator==)
//
//   2. Mengubah class yang SUDAH jadi tanpa mengubah interface publiknya
//      (backward compatibility)
//
//   3. Mengakses 2 object's private members secara bersamaan
//      (mis. operator== yang membandingkan 2 objek)
//
// CATATAN PENTING:
//
//   - Friend BUKAN member class (tidak ada this, tidak ada akses protected
//     turunan, TIDAK ada pewarisan)
//   - Friend TIDAK bisa di-inherit (tidak ada virtual friend)
//   - Akses friend TIDAK bersifat transitif
//   - TAPI friend MEWARISI akses dari class-nya (jika A friend B, maka
//     turunan B juga punya akses ke A)
//
// KAIDAH DESAIN: pakai friend SEDIKIT mungkin.-more encapsulation = lebih baik.
//
// =============================================================================

#include <iostream>
#include <string>
#include <algorithm>    // untuk std::sort

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// 1. FRIEND FUNCTION
// =============================================================================
class Kotak {
private:
    int panjang, lebar;

public:
    Kotak(int p, int l) : panjang(p), lebar(l) {}

    int getPanjang() const { return panjang; }
    int getLebar() const { return lebar; }

    // Friend function: punya akses ke private member Kotak
    friend int hitungLuas(const Kotak& k);
    friend void cetakKotak(const Kotak& k);
};

// Definisi friend function (harus di luar class, TANPA keyword friend)
int hitungLuas(const Kotak& k) {
    return k.panjang * k.lebar;      // akses private OK karena friend
}

void cetakKotak(const Kotak& k) {
    cout << "  Kotak " << k.panjang << " x " << k.lebar
              << " = luas " << hitungLuas(k) << "\n";
}

// =============================================================================
// 2. FRIEND CLASS
// =============================================================================
class Rekening {
private:
    string nomor;
    double saldo;

public:
    Rekening(const string& n, double s) : nomor(n), saldo(s) {}

    double getSaldo() const { return saldo; }

    // Semua method class Auditor punya akses ke private Rekening
    friend class Auditor;
};

class Auditor {
public:
    void periksa(const Rekening& r) {
        cout << "  [Audit] Rekening " << r.nomor
                  << " | Saldo: Rp " << r.saldo
                  << " | " << (r.saldo > 1000000 ? "PERLU DICEK" : "AMAN")
                  << "\n";
    }

    void sesuaikan(Rekening& r, double jumlah) {
        r.saldo += jumlah;
        cout << "  [Audit] Penyesuaian +" << jumlah
                  << " pada rekening " << r.nomor << "\n";
    }
};

// =============================================================================
// 3. FRIEND UNTUK OPERATOR OVERLOADING
// =============================================================================
class Kompleks {
private:
    double real, imajiner;

public:
    Kompleks(double r = 0, double i = 0) : real(r), imajiner(i) {}

    double getReal() const { return real; }
    double getImajiner() const { return imajiner; }

    // Deklarasi friend supaya operator bisa akses member private
    friend Kompleks operator+(const Kompleks& a, const Kompleks& b);
    friend ostream& operator<<(ostream& out, const Kompleks& k);
    friend bool operator==(const Kompleks& a, const Kompleks& b);
};

// Definisi friend function (TANPA keyword friend di sini)
Kompleks operator+(const Kompleks& a, const Kompleks& b) {
    return Kompleks(a.real + b.real, a.imajiner + b.imajiner);
}

ostream& operator<<(ostream& out, const Kompleks& k) {
    out << k.real;
    if (k.imajiner >= 0) out << " + " << k.imajiner << "i";
    else out << " - " << (-k.imajiner) << "i";
    return out;
}

bool operator==(const Kompleks& a, const Kompleks& b) {
    return a.real == b.real && a.imajiner == b.imajiner;
}

// =============================================================================
// 4. FRIEND METHOD DARI CLASS LAIN
// =============================================================================
class Gudang;

class Petugas {
public:
    void catatStok(Gudang& g, int jumlah);      // akan jadi friend
};

class Gudang {
private:
    string nama;
    int stok;

public:
    Gudang(const string& n, int s) : nama(n), stok(s) {}

    // Hanya method INI dari Petugas yang punya akses
    friend void Petugas::catatStok(Gudang& g, int jumlah);

    void tampilkan() const {
        cout << "  Gudang " << nama << " stok: " << stok << "\n";
    }
};

void Petugas::catatStok(Gudang& g, int jumlah) {
    g.stok += jumlah;                    // akses private karena friend
    cout << "  [Petugas] Stok gudang diupdate -> " << g.stok << "\n";
}

// =============================================================================
// 5. FRIEND UNTUK MEMBANDINGKAN DUA OBJEK (SOLUSI SLICING)
// =============================================================================
class Tanggal {
private:
    int hari, bulan, tahun;

public:
    Tanggal(int h, int b, int t) : hari(h), bulan(b), tahun(t) {}

    // Comparator sebagai friend agar bisa akses private kedua objek
    friend bool operator<(const Tanggal& a, const Tanggal& b);
    friend ostream& operator<<(ostream& out, const Tanggal& t);
};

bool operator<(const Tanggal& a, const Tanggal& b) {
    if (a.tahun != b.tahun) return a.tahun < b.tahun;
    if (a.bulan != b.bulan) return a.bulan < b.bulan;
    return a.hari < b.hari;
}

ostream& operator<<(ostream& out, const Tanggal& t) {
    out << t.hari << "/" << t.bulan << "/" << t.tahun;
    return out;
}

int main() {
    // -------------------------------------------------------------------------
    // 1. FRIEND FUNCTION
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Friend function ===\n";
    Kotak k(5, 4);
    cetakKotak(k);
    cout << "  hitungLuas(k) = " << hitungLuas(k) << "\n";

    // -------------------------------------------------------------------------
    // 2. FRIEND CLASS
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Friend class ===\n";
    Rekening rek("1234567890", 5000000);
    Auditor auditor;

    auditor.periksa(rek);
    auditor.sesuaikan(rek, 2500000);
    auditor.periksa(rek);

    // -------------------------------------------------------------------------
    // 3. FRIEND UNTUK OPERATOR OVERLOADING
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Friend untuk operator ==\n";
    Kompleks k1(3, 4);
    Kompleks k2(1, 2);
    Kompleks k3 = k1 + k2;

    cout << "  k1 = " << k1 << "\n";
    cout << "  k2 = " << k2 << "\n";
    cout << "  k1 + k2 = " << k3 << "\n";
    cout << "  k1 == k2 ? " << (k1 == k2) << "\n";
    cout << "  k1 == k3 ? " << (k1 == k3) << "\n";

    // -------------------------------------------------------------------------
    // 4. FRIEND METHOD
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Friend method ===\n";
    Gudang gudang("Jakarta", 100);
    Petugas petugas;
    petugas.catatStok(gudang, 50);
    gudang.tampilkan();

    // -------------------------------------------------------------------------
    // 5. FRIEND UNTUK COMPARATOR
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Friend comparator (tanggal) ===\n";
    Tanggal t1(25, 12, 2024);
    Tanggal t2(1, 1, 2025);
    Tanggal t3(15, 6, 2024);

    cout << "  t1 = " << t1 << "\n";
    cout << "  t2 = " << t2 << "\n";
    cout << "  t3 = " << t3 << "\n";
    cout << "  t1 < t2 ? " << (t1 < t2) << "\n";
    cout << "  t3 < t1 ? " << (t3 < t1) << "\n";

    // Urutkan dengan std::sort (memakai operator<)
    Tanggal daftar[] = {t2, t3, t1};
    sort(daftar, daftar + 3);
    cout << "  Setelah diurutkan: ";
    for (int i = 0; i < 3; i++) cout << daftar[i] << "  ";
    cout << "\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ubah `friend int hitungLuas(const Kotak& k);` menjadi member function
//      biasa - amati bedanya (lebih banyak kode tapi lebih aman).
//   2. Buat class "Matriks" dengan operator+ yang membandingkan ukuran matriks
//      (butuh akses private kedua objek -> friend).
//   3. Buat friend function `double jarak(const Titik& a, const Titik& b)`.
//   4. Demonstrasikan bahwa friend class bisa mengakses private member class
//      lain, tapi class biasa TIDAK bisa.
//   5. Buat friend class untuk class "Dompet" yang bisa menjumlahkan saldo
//      dua dompet tanpa mengubah saldo.
//   6. Jelaskan kapan sebaiknya TIDAK memakai friend.
// =============================================================================
