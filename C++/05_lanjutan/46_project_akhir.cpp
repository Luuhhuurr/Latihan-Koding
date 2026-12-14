// =============================================================================
// MATERI 46 - PROYEK AKHIR: SISTEM MANAJEMEN PERPUSTAKAAN
// =============================================================================
//
// PROYEK INI MENGGABUNGKAN SEMUA MATERI SEBELUMNYA:
//
//   [01-12] Dasar            : variabel, operator, percabangan, perulangan
//   [13-21] Struktur data    : array, string, pointer, reference, fungsi,
//                              rekursif, struct, enum, scope
//   [22-33] OOP             : class, encapsulation, inheritance, POLYMORPHISM,
//                              abstract class, constructor/destructor,
//                              operator overloading, static/const, friend,
//                              virtual destructor, composition
//   [34-39] Template & STL   : template fungsi/kelas, vector, map, set,
//                              algorithm, lambda
//   [40-45] Lanjutan         : namespace, file I/O, exception handling,
//                              smart pointer, move semantics, optional/variant
//
// FITUR APLIKASI:
//
//   1. Polymorphism: berbagai jenis produk (Buku, Majalah, Komik) sebagai turunan
//      dari class dasar ItemPerpus)
//   2. Abstract class: ItemPerpus punya pure virtual fungsi
//   3. STL: vector untuk koleksi, map untuk indeks, algorithm untuk sorting
//   4. Template: fungsi generik untuk printing & pencarian
//   5. Exception handling: validasi input & penanganan error
//   6. Smart pointer: unique_ptr untuk item, shared_ptr untuk peminjam
//   7. File I/O: menyimpan & memuat data dari file
//   8. Lambda: sorting & filtering
//   9. Enum class: status peminjaman
//
// CARA MENJALANKAN:
//
//   g++ -std=c++17 46_project_akhir.cpp -o project
//   ./project
//
// =============================================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <memory>
#include <optional>
#include <fstream>
#include <sstream>
#include <stdexcept>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// ENUM CLASS - STATUS & KATEGORI
// =============================================================================
enum class StatusItem {
    Tersedia,
    Dipinjam,
    Rusak,
    Hilang
};

enum class Kategori {
    Buku,
    Majalah,
    Komik,
    DVD
};

string toString(StatusItem s) {
    switch (s) {
        case StatusItem::Tersedia: return "Tersedia";
        case StatusItem::Dipinjam:  return "Dipinjam";
        case StatusItem::Rusak:     return "Rusak";
        case StatusItem::Hilang:    return "Hilang";
    }
    return "Tidak Diketahui";
}

string toString(Kategori k) {
    switch (k) {
        case Kategori::Buku:    return "Buku";
        case Kategori::Majalah: return "Majalah";
        case Kategori::Komik:   return "Komik";
        case Kategori::DVD:     return "DVD";
    }
    return "Tidak Diketahui";
}

// =============================================================================
// ABSTRACT CLASS - DASAR ITEM PERPUSTAKAAN
// =============================================================================
class ItemPerpus {
protected:
    string kode;
    string judul;
    StatusItem status;

public:
    ItemPerpus(const string& k, const string& j)
        : kode(k), judul(j), status(StatusItem::Tersedia) {}

    virtual ~ItemPerpus() = default;

    // Pure virtual -> class ini abstrak
    virtual Kategori getKategori() const = 0;
    virtual double hitungDenda(int hariTerlambat) const = 0;

    // Virtual dengan default implementation
    virtual string getInfoTambahan() const {
        return "";
    }

    // Method yang memakai pure virtual (kontrak)
    void tampilkan() const {
        cout << "  " << left << setw(10) << kode
                  << setw(28) << judul
                  << setw(12) << toString(getKategori())
                  << setw(12) << toString(status);
        string tambahan = getInfoTambahan();
        if (!tambahan.empty()) cout << setw(18) << tambahan;
        cout << "\n";
    }

    // Getter
    const string& getKode() const { return kode; }
    const string& getJudul() const { return judul; }
    StatusItem getStatus() const { return status; }

    void setStatus(StatusItem s) { status = s; }

    bool bisaDipinjam() const {
        return status == StatusItem::Tersedia;
    }
};

// =============================================================================
// TURUNAN 1: BUKU
// =============================================================================
class Buku : public ItemPerpus {
private:
    string penulis;
    int tahunTerbit;
    int halaman;

public:
    Buku(const string& k, const string& j, const string& p,
         int thn, int hal)
        : ItemPerpus(k, j), penulis(p), tahunTerbit(thn), halaman(hal) {}

    Kategori getKategori() const override {
        return Kategori::Buku;
    }

    // Denda buku: Rp 2000 per hari
    double hitungDenda(int hariTerlambat) const override {
        return 2000.0 * hariTerlambat;
    }

    string getInfoTambahan() const override {
        return penulis + " (" + to_string(tahunTerbit) + ")";
    }

    int getHalaman() const { return halaman; }
    const string& getPenulis() const { return penulis; }
};

// =============================================================================
// TURUNAN 2: MAJALAH
// =============================================================================
class Majalah : public ItemPerpus {
private:
    string penerbit;
    int edisi;

public:
    Majalah(const string& k, const string& j, const string& p, int ed)
        : ItemPerpus(k, j), penerbit(p), edisi(ed) {}

    Kategori getKategori() const override {
        return Kategori::Majalah;
    }

    // Denda majalah: Rp 1000 per hari
    double hitungDenda(int hariTerlambat) const override {
        return 1000.0 * hariTerlambat;
    }

    string getInfoTambahan() const override {
        return penerbit + " ed." + to_string(edisi);
    }
};

// =============================================================================
// TURUNAN 3: KOMIK
// =============================================================================
class Komik : public ItemPerpus {
private:
    string karakterUtama;
    int volume;

public:
    Komik(const string& k, const string& j, const string& kar, int vol)
        : ItemPerpus(k, j), karakterUtama(kar), volume(vol) {}

    Kategori getKategori() const override {
        return Kategori::Komik;
    }

    // Denda komik: Rp 1500 per hari
    double hitungDenda(int hariTerlambat) const override {
        return 1500.0 * hariTerlambat;
    }

    string getInfoTambahan() const override {
        return karakterUtama + " vol." + to_string(volume);
    }
};

// =============================================================================
// PEMINJAM
// =============================================================================
struct Peminjam {
    string id;
    string nama;
    int totalPinjaman = 0;

    void tampilkan() const {
        cout << "  " << left << setw(12) << id
                  << setw(24) << nama
                  << "Pinjaman: " << totalPinjaman << "\n";
    }
};

// =============================================================================
// CLASS UTAMA: PERPUSTAKAAN
// =============================================================================
class Perpustakaan {
private:
    vector<unique_ptr<ItemPerpus>> koleksi;
    map<string, unique_ptr<ItemPerpus>> indeksKode;
    map<string, Peminjam> peminjam;
    map<string, string> riwayatPinjaman;   // itemKode -> idPeminjam

public:
    // ---------- TAMBAH ITEM ----------
    void tambahItem(unique_ptr<ItemPerpus> item) {
        if (indeksKode.count(item->getKode())) {
            throw invalid_argument("Kode item sudah ada: " + item->getKode());
        }
        string kode = item->getKode();
        indeksKode[kode] = move(item);
        cout << "  Item '" << kode << "' berhasil ditambahkan.\n";
    }

    // ---------- CARI ITEM (mengembalikan optional) ----------
    optional<ItemPerpus*> cariItem(const string& kode) {
        auto it = indeksKode.find(kode);
        if (it == indeksKode.end()) {
            return nullopt;
        }
        return it->second.get();
    }

    // ---------- DAFTAR SEMUA ITEM ----------
    void daftarSemua() const {
        if (koleksi.empty()) {
            cout << "  (Koleksi kosong)\n";
            return;
        }
        cout << "  " << left << setw(10) << "KODE"
                  << setw(28) << "JUDUL"
                  << setw(12) << "KATEGORI"
                  << setw(12) << "STATUS"
                  << "INFO\n";
        cout << "  " << string(96, '-') << "\n";
        for (const auto& item : koleksi) {
            item->tampilkan();
        }
    }

    // ---------- PINJAM (menggunakan optional + exception) ----------
    void pinjam(const string& kode, const string& idPeminjam,
                int hariTerlambat = 0) {
        auto item = cariItem(kode);
        if (!item.has_value()) {
            throw out_of_range("Item dengan kode '" + kode + "' tidak ditemukan");
        }

        ItemPerpus* ptr = item.value();
        if (!ptr->bisaDipinjam()) {
            throw runtime_error("Item '" + ptr->getJudul() +
                                     "' sedang dipinjam / tidak tersedia");
        }

        ptr->setStatus(StatusItem::Dipinjam);
        riwayatPinjaman[kode] = idPeminjam;

        auto it = peminjam.find(idPeminjam);
        if (it != peminjam.end()) {
            it->second.totalPinjaman++;
        }

        cout << "  '" << ptr->getJudul() << "' dipinjam oleh " << idPeminjam << "\n";

        if (hariTerlambat > 0) {
            double denda = ptr->hitungDenda(hariTerlambat);
            cout << "  Denda keterlambatan (" << hariTerlambat
                      << " hari): Rp " << fixed << setprecision(0)
                      << denda << "\n";
        }
    }

    // ---------- KEMBALIKKAN ----------
    void kembalikan(const string& kode) {
        auto item = cariItem(kode);
        if (!item.has_value()) {
            throw out_of_range("Item dengan kode '" + kode + "' tidak ditemukan");
        }

        ItemPerpus* ptr = item.value();
        ptr->setStatus(StatusItem::Tersedia);

        auto it = riwayatPinjaman.find(kode);
        if (it != riwayatPinjaman.end()) {
            auto p = peminjam.find(it->second);
            if (p != peminjam.end() && p->second.totalPinjaman > 0) {
                p->second.totalPinjaman--;
            }
            riwayatPinjaman.erase(it);
        }

        cout << "  '" << ptr->getJudul() << "' telah dikembalikan.\n";
    }

    // ---------- TAMBAH PEMINJAM ----------
    void tambahPeminjam(const string& id, const string& nama) {
        if (peminjam.count(id)) {
            throw invalid_argument("ID peminjam sudah ada: " + id);
        }
        Peminjam p;
        p.id = id;
        p.nama = nama;
        peminjam[id] = p;
        cout << "  Peminjam '" << nama << "' (ID: " << id << ") ditambahkan.\n";
    }

    void daftarPeminjam() const {
        if (peminjam.empty()) {
            cout << "  (Belum ada peminjam)\n";
            return;
        }
        for (const auto& [id, p] : peminjam) {
            p.tampilkan();
        }
    }

    // ---------- URUTKAN DENGAN LAMBDA ----------
    void urutkanByJudul() {
        sort(koleksi.begin(), koleksi.end(),
                  [](const unique_ptr<ItemPerpus>& a,
                     const unique_ptr<ItemPerpus>& b) {
                      return a->getJudul() < b->getJudul();
                  });
        cout << "  Koleksi diurutkan berdasarkan judul.\n";
    }

    void urutkanByKode() {
        sort(koleksi.begin(), koleksi.end(),
                  [](const unique_ptr<ItemPerpus>& a,
                     const unique_ptr<ItemPerpus>& b) {
                      return a->getKode() < b->getKode();
                  });
        cout << "  Koleksi diurutkan berdasarkan kode.\n";
    }

    // ---------- FILTER DENGAN LAMBDA ----------
    vector<ItemPerpus*> filterByKategori(Kategori k) const {
        vector<ItemPerpus*> hasil;
        for (const auto& item : koleksi) {
            if (item->getKategori() == k) {
                hasil.push_back(item.get());
            }
        }
        return hasil;
    }

    void tampilkanKategori(Kategori k) const {
        auto hasil = filterByKategori(k);
        cout << "  Item kategori " << toString(k) << " (" << hasil.size() << "):\n";
        for (const auto* item : hasil) {
            item->tampilkan();
        }
    }

    // ---------- STATISTIK ----------
    void tampilkanStatistik() const {
        cout << "  Total item        : " << koleksi.size() << "\n";
        cout << "  Total peminjam    : " << peminjam.size() << "\n";

        int tersedia = 0, dipinjam = 0;
        for (const auto& item : koleksi) {
            if (item->getStatus() == StatusItem::Tersedia) ++tersedia;
            else if (item->getStatus() == StatusItem::Dipinjam) ++dipinjam;
        }
        cout << "  Item tersedia     : " << tersedia << "\n";
        cout << "  Item dipinjam     : " << dipinjam << "\n";

        // Hitung jumlah per kategori dengan map
        map<Kategori, int> perKategori;
        for (const auto& item : koleksi) {
            perKategori[item->getKategori()]++;
        }
        cout << "  Jumlah per kategori:\n";
        for (const auto& [kategori, jumlah] : perKategori) {
            cout << "    " << setw(12) << toString(kategori)
                      << " : " << jumlah << " item\n";
        }
    }

    // ---------- SIMPAN KE FILE ----------
    void simpanKeFile(const string& namaFile) const {
        ofstream file(namaFile);
        if (!file.is_open()) {
            throw runtime_error("Gagal membuka file untuk penulisan: " + namaFile);
        }

        file << "PERPUSTAKAAN|" << koleksi.size() << "\n";
        for (const auto& item : koleksi) {
            file << item->getKode() << "|" << item->getJudul() << "|"
                 << static_cast<int>(item->getKategori()) << "|"
                 << item->getInfoTambahan() << "|"
                 << static_cast<int>(item->getStatus()) << "\n";
        }
        file.close();
        cout << "  Data disimpan ke '" << namaFile << "'\n";
    }

    // ---------- MUAT DARI FILE ----------
    void muatDariFile(const string& namaFile) {
        ifstream file(namaFile);
        if (!file.is_open()) {
            throw runtime_error("File tidak ditemukan: " + namaFile);
        }

        string baris;
        getline(file, baris);        // lewati header

        int jumlah = 0;
        while (getline(file, baris)) {
            if (baris.empty()) continue;

            stringstream ss(baris);
            string kode, judul, tambahan;
            string katStr, statStr;

            getline(ss, kode, '|');
            getline(ss, judul, '|');
            getline(ss, katStr, '|');
            getline(ss, tambahan, '|');
            getline(ss, statStr, '|');

            Kategori kat = static_cast<Kategori>(stoi(katStr));

            unique_ptr<ItemPerpus> item;
            switch (kat) {
                case Kategori::Buku: {
                    // format tambahan: "penulis (tahun)"
                    stringstream ts(tambahan);
                    string penulis, tahunStr;
                    getline(ts, penulis, ' ');
                    getline(ts, tahunStr, ')');
                    item = make_unique<Buku>(kode, judul, penulis,
                                                  stoi(tahunStr), 0);
                    break;
                }
                case Kategori::Majalah: {
                    stringstream ts(tambahan);
                    string penerbit, edisiStr;
                    getline(ts, penerbit, ' ');
                    getline(ts, edisiStr, '.');
                    item = make_unique<Majalah>(kode, judul, penerbit,
                                                     stoi(edisiStr));
                    break;
                }
                case Kategori::Komik: {
                    stringstream ts(tambahan);
                    string karakter, volStr;
                    getline(ts, karakter, ' ');
                    getline(ts, volStr, '.');
                    item = make_unique<Komik>(kode, judul, karakter,
                                                   stoi(volStr));
                    break;
                }
                default:
                    item = make_unique<Majalah>(kode, judul, "-", 0);
            }

            item->setStatus(static_cast<StatusItem>(stoi(statStr)));

            string k = item->getKode();
            indeksKode[k] = move(item);
            koleksi.push_back(move(indeksKode[k]));
            jumlah++;
        }

        file.close();
        cout << "  " << jumlah << " item dimuat dari '" << namaFile << "'\n";
    }

    size_t jumlahItem() const { return koleksi.size(); }
};

// =============================================================================
// TEMPLATE FUNCTION - GENERIC OUTPUT
// =============================================================================
template <typename T>
void cetakDaftar(const vector<T>& data) {
    for (const auto& d : data) {
        cout << "    " << d << "\n";
    }
}

// =============================================================================
// FUNGSI UTAMA
// =============================================================================
int main() {
    Perpustakaan perpustakaan;

    cout << "========================================================\n";
    cout << "   SISTEM MANAJEMEN PERPUSTAKAAN (PROJECT AKHIR)\n";
    cout << "========================================================\n";

    // -------------------------------------------------------------------------
    // 1. DATA AWAL (POLYMORPHISM: semua disimpan sebagai ItemPerpus)
    // -------------------------------------------------------------------------
    cout << "\n[1] Menambahkan koleksi...\n";
    try {
        perpustakaan.tambahItem(make_unique<Buku>(
            "B001", "Clean Code", "Robert C. Martin", 2008, 464));
        perpustakaan.tambahItem(make_unique<Buku>(
            "B002", "Design Patterns", "Erich Gamma", 1994, 395));
        perpustakaan.tambahItem(make_unique<Majalah>(
            "M001", "National Geographic", "NatGeo", 145));
        perpustakaan.tambahItem(make_unique<Majalah>(
            "M002", "Kompas Sains", "Kompas", 88));
        perpustakaan.tambahItem(make_unique<Komik>(
            "K001", "Naruto", "Naruto", 60));
        perpustakaan.tambahItem(make_unique<Komik>(
            "K002", "One Piece", "Luffy", 105));
    } catch (const exception& e) {
        cout << "  Error: " << e.what() << "\n";
    }

    // -------------------------------------------------------------------------
    // 2. PEMINJAM
    // -------------------------------------------------------------------------
    cout << "\n[2] Menambahkan peminjam...\n";
    perpustakaan.tambahPeminjam("P001", "Andi Pratama");
    perpustakaan.tambahPeminjam("P002", "Budi Santoso");
    perpustakaan.tambahPeminjam("P003", "Citra Lestari");

    // -------------------------------------------------------------------------
    // 3. DAFTAR KOLEKSI (POLYMORPHIC CALL)
    // -------------------------------------------------------------------------
    cout << "\n[3] Daftar koleksi:\n";
    perpustakaan.daftarSemua();

    // -------------------------------------------------------------------------
    // 4. PEMINJAMAN & DENDA (POLYMORPHISM - hitungDenda berbeda per tipe)
    // -------------------------------------------------------------------------
    cout << "\n[4] Proses peminjaman:\n";
    try {
        perpustakaan.pinjam("B001", "P001");
        perpustakaan.pinjam("M001", "P002", 3);       // terlambat 3 hari
        perpustakaan.pinjam("K001", "P003", 5);       // terlambat 5 hari
    } catch (const exception& e) {
        cout << "  Error: " << e.what() << "\n";
    }

    // -------------------------------------------------------------------------
    // 5. ERROR HANDLING
    // -------------------------------------------------------------------------
    cout << "\n[5] Demonstrasi penanganan error:\n";
    try {
        perpustakaan.pinjam("X999", "P001");         // item tidak ada
    } catch (const out_of_range& e) {
        cout << "  [out_of_range] " << e.what() << "\n";
    }

    try {
        perpustakaan.pinjam("B001", "P002");         // sudah dipinjam
    } catch (const runtime_error& e) {
        cout << "  [runtime_error] " << e.what() << "\n";
    }

    try {
        perpustakaan.tambahItem(make_unique<Buku>(
            "B001", "Duplikat", "-", 2020, 0));       // kode bentrok
    } catch (const invalid_argument& e) {
        cout << "  [invalid_argument] " << e.what() << "\n";
    }

    // -------------------------------------------------------------------------
    // 6. PENGETAHUAN YANG TIDAK ADA (OPTIONAL)
    // -------------------------------------------------------------------------
    cout << "\n[6] Pencarian item:\n";
    auto hasilCari = perpustakaan.cariItem("B002");
    if (hasilCari.has_value()) {
        cout << "  B002 ditemukan: " << hasilCari.value()->getJudul() << "\n";
    }

    auto hasilCari2 = perpustakaan.cariItem("Z999");
    cout << "  Z999: "
              << (hasilCari2.has_value() ? "ditemukan" : "TIDAK DITEMUKAN")
              << "\n";

    // -------------------------------------------------------------------------
    // 7. FILTER & URUTKAN (LAMBDA)
    // -------------------------------------------------------------------------
    cout << "\n[7] Filter kategori Buku:\n";
    perpustakaan.tampilkanKategori(Kategori::Buku);

    cout << "\n[8] Pengurutan:\n";
    perpustakaan.urutkanByJudul();
    perpustakaan.daftarSemua();

    // -------------------------------------------------------------------------
    // 8. STATISTIK
    // -------------------------------------------------------------------------
    cout << "\n[9] Statistik perpustakaan:\n";
    perpustakaan.tampilkanStatistik();

    cout << "\n  Daftar peminjam:\n";
    perpustakaan.daftarPeminjam();

    // -------------------------------------------------------------------------
    // 9. PENGEMBALIAN
    // -------------------------------------------------------------------------
    cout << "\n[10] Pengembalian buku:\n";
    perpustakaan.kembalikan("B001");
    perpustakaan.kembalikan("M001");

    // -------------------------------------------------------------------------
    // 10. SIMPAN & MUAT FILE
    // -------------------------------------------------------------------------
    cout << "\n[11] Menyimpan ke file...\n";
    try {
        perpustakaan.simpanKeFile("perpustakaan.txt");
        cout << "\n[12] Memuat dari file...\n";
        Perpustakaan p2;
        p2.muatDariFile("perpustakaan.txt");
        p2.daftarSemua();
    } catch (const exception& e) {
        cout << "  Error file: " << e.what() << "\n";
    }

    // -------------------------------------------------------------------------
    // 11. TEMPLATE GENERIC
    // -------------------------------------------------------------------------
    cout << "\n[13] Template generic:\n";
    vector<string> kategoriList = {"Buku", "Majalah", "Komik"};
    cout << "  Daftar kategori:\n";
    cetakDaftar(kategoriList);

    cout << "\n========================================================\n";
    cout << "   PROGRAM SELESAI\n";
    cout << "========================================================\n";

    return 0;
}

// =============================================================================
// IDE LATIHAN TAMBahan (PICK YOUR CHALLENGE):
//
//   1. Tambahkan turunan baru: "Video" atau "Album Musik" dengan aturan
//      denda sendiri, lalu buat menu Filter berdasarkan kategori itu.
//
//   2. Tambahkan fitur: batas maksimum peminjaman per peminjam (misal 3).
//      Lempar exception jika terlAMPau.
//
//   3. Tambahkan fitur: riwayat peminjaman lengkap (tanggal pinjam &
//      kembali) yang disimpan di map<pair<string,string>, string>.
//
//   4. Tambahkan menu interaktif (loop while) agar user bisa memilih operasi
//      (tambah, pinjam, kembalikan, daftar, statistik, keluar).
//
//   5. Pisahkan kode ke beberapa file (.hpp / .cpp) dengan benar - ini
//     enal latihan untukC++ yang lebih besar.
//
//   6. Tambahkan "//.txt" -> ubah ke file biner dengan write/read struct.
//
//   7. Gunakan std::variant untuk menyimpan data peminjam yang bisa berupa
//      Mahasiswa / Dosen / Umum (dengan diskon denda berbeda).
//
// =============================================================================
