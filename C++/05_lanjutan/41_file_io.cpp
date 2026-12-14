// =============================================================================
// MATERI 41 - FILE I/O (INPUT/OUTPUT FILE)
// =============================================================================
//
// BACA FILE TEKS:
//   std::ifstream file("nama.txt");
//   std::string baris;
//   while (std::getline(file, baris)) { ... }
//
// TULIS FILE TEKS:
//   std::ofstream file("nama.txt");
//   file << "isi" << std::endl;
//
// BACA & TULIS (append / tambah di akhir):
//   std::ofstream file("nama.txt", std::ios::app);
//
// MODE FILE (std::ios):
//   | Flag              | Arti                                     |
//   |-------------------|------------------------------------------|
//   | std::ios::in      | untuk input (baca)                      |
//   | std::ios::out     | untuk output (tulis)                    |
//   | std::ios::app     | append (tambah di akhir)                |
//   | std::ios::ate     | langsung ke akhir file saat dibuka       |
//   | std::ios::trunc   | truncate (hapus isi lama)                |
//   | std::ios::binary  | mode binary                             |
//
// FILE BINARY:
//   std::ofstream file("data.dat", std::ios::binary);
//   file.write(reinterpret_cast<char*>(&data), sizeof(data));
//
// CEK KONDISI FILE:
//   if (!file.is_open()) { ... }
//   if (file.good()) { ... }
//   if (file.eof())  { ... }
//   if (file.fail()) { ... }
//
// CATATAN PENTING:
//   - Selalu TUTUP file (file.close() atau andalkan destructor)
//   - Cek hasil open SEBELUM membaca
//   - Mode text vs binary BERBEDA di Windows (perlu flag binary)
//
// =============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cstring>
#include <cstdio>    // untuk std::remove (hapus file)

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// ---------------------------------------------------------------------------
// STRUKTUR DATA UNTUK DISIMPAN KE FILE
// ---------------------------------------------------------------------------
struct Produk {
    string kode;
    string nama;
    int stok;
    double harga;

    void tampilkan() const {
        cout << "  " << kode << " | " << left << setw(20) << nama
                  << setw(8) << stok << " | Rp " << setw(12) << harga << "\n";
    }
};

int main() {
    const string namaFile = "data_produk.txt";

    // -------------------------------------------------------------------------
    // 1. MENULIS FILE (DENGAN MODE TULIS)
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Menulis file ===\n";
    {
        ofstream file(namaFile);
        if (!file.is_open()) {
            cerr << "Error: tidak bisa membuka file " << namaFile << "\n";
            return 1;
        }

        file << "=== DATA PRODUK TOKO ===\n";
        file << "KODE|NAMA|STOK|HARGA\n";
        file << "P001|Baju Kemeja|25|150000\n";
        file << "P002|Sepatu Formal|10|350000\n";
        file << "P003|Topi Baseball|50|75000\n";
        file << "P004|Celana Chino|30|180000\n";

        file.close();
        cout << "  Data berhasil ditulis ke '" << namaFile << "'\n";
    }

    // -------------------------------------------------------------------------
    // 2. MEMBACA FILE BARIS PER BARIS
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Membaca file ===\n";
    {
        ifstream file(namaFile);
        if (!file.is_open()) {
            cerr << "Error: file tidak ditemukan!\n";
            return 1;
        }

        string baris;
        int nomorBaris = 0;
        while (getline(file, baris)) {
            nomorBaris++;
            cout << "  Baris " << nomorBaris << ": " << baris << "\n";
        }
        file.close();
    }

    // -------------------------------------------------------------------------
    // 3. MEMBACA FILE DAN MENGUBAH KE STRUCT
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Parsing file ke struct ===\n";
    vector<Produk> daftarProduk;
    {
        ifstream file(namaFile);
        string baris;

        // Lewati 2 baris pertama (judul & header)
        getline(file, baris);
        getline(file, baris);

        while (getline(file, baris)) {
            if (baris.empty()) continue;

            // Pisahkan berdasarkan delimiter '|'
            stringstream ss(baris);
            string kode, nama, stokStr, hargaStr;

            getline(ss, kode, '|');
            getline(ss, nama, '|');
            getline(ss, stokStr, '|');
            getline(ss, hargaStr, '|');

            try {
                Produk p;
                p.kode = kode;
                p.nama = nama;
                p.stok = stoi(stokStr);
                p.harga = stod(hargaStr);
                daftarProduk.push_back(p);
            } catch (const exception& e) {
                cerr << "  Error parsing baris: " << e.what() << "\n";
            }
        }
        file.close();
    }

    cout << "  Produk yang terbaca (" << daftarProduk.size() << "):\n";
    for (const auto& p : daftarProduk) {
        p.tampilkan();
    }

    // -------------------------------------------------------------------------
    // 4. MENAMBAH DATA (MODE APPEND)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Menambah data (append) ===\n";
    {
        ofstream file(namaFile, ios::app);
        if (file.is_open()) {
            file << "P005|Jaket Varsity|15|275000\n";
            file.close();
            cout << "  Data baru ditambahkan.\n";
        }
    }

    // Verifikasi jumlah data bertambah
    {
        ifstream file(namaFile);
        string baris;
        int jumlah = 0;
        while (getline(file, baris)) {
            if (!baris.empty() && baris[0] == 'P') jumlah++;
        }
        cout << "  Jumlah produk sekarang: " << jumlah << "\n";
    }

    // -------------------------------------------------------------------------
    // 5. MENULIS FILE BULAN (DENGAN FORMATTING)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Menulis file dengan formatting ===\n";
    const string fileLaporan = "laporan_stok.txt";
    {
        ofstream file(fileLaporan);
        if (!file.is_open()) {
            cerr << "Error: tidak bisa membuat file laporan\n";
            return 1;
        }

        file << "============================================\n";
        file << "            LAPORAN STOK GUDANG             \n";
        file << "============================================\n";
        file << left << setw(10) << "KODE" << setw(20) << "NAMA"
             << setw(10) << "STOK" << "HARGA\n";
        file << "--------------------------------------------\n";

        double totalNilai = 0;
        for (const auto& p : daftarProduk) {
            file << left << setw(10) << p.kode << setw(20) << p.nama
                 << setw(10) << p.stok << "Rp " << setw(10) << p.harga << "\n";
            totalNilai += p.stok * p.harga;
        }

        file << "--------------------------------------------\n";
        file << "Total nilai persediaan: Rp " << fixed << setprecision(2)
             << totalNilai << "\n";
        file.close();

        cout << "  Laporan ditulis ke '" << fileLaporan << "'\n";
    }

    // Tampilkan isi laporan
    {
        ifstream file(fileLaporan);
        string baris;
        while (getline(file, baris)) {
            cout << "  | " << baris << "\n";
        }
    }

    // -------------------------------------------------------------------------
    // 6. MENGHAPUS FILE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Menghapus file ===\n";
    remove(fileLaporan.c_str());
    cout << "  File '" << fileLaporan << "' dihapus.\n";

    // -------------------------------------------------------------------------
    // 7. MEMERIKSA KONDISI FILE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Memeriksa kondisi file ===\n";
    ifstream fileTidakAda("file_yang_tidak_ada.txt");
    cout << "  is_open() : " << fileTidakAda.is_open() << "\n";
    cout << "  fail()    : " << fileTidakAda.fail() << "\n";
    fileTidakAda.close();

    // -------------------------------------------------------------------------
    // 8. FILE BINARY (menulis data struct mentah)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: File binary ===\n";
    const string fileBinary = "data.bin";
    {
        ofstream file(fileBinary, ios::binary);
        int dataAngka[] = {10, 20, 30, 40, 50};
        file.write(reinterpret_cast<char*>(dataAngka), sizeof(dataAngka));
        file.close();
        cout << "  Data binary ditulis (" << sizeof(dataAngka) << " byte)\n";
    }
    {
        ifstream file(fileBinary, ios::binary);
        int dataBaca[5] = {0};
        file.read(reinterpret_cast<char*>(dataBaca), sizeof(dataBaca));
        cout << "  Data binary dibaca: ";
        for (int x : dataBaca) cout << x << " ";
        cout << "\n";
        file.close();
    }
    remove(fileBinary.c_str());

    // -------------------------------------------------------------------------
    // 9. MENGHITUNG STATISTIK DARI FILE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 9: Statistik dari file ===\n";
    {
        ifstream file(namaFile);
        string baris;
        int jumlahBaris = 0, jumlahKata = 0, jumlahKarakter = 0;

        while (getline(file, baris)) {
            jumlahBaris++;
            jumlahKarakter += static_cast<int>(baris.length());
            stringstream ss(baris);
            string kata;
            while (ss >> kata) {
                jumlahKata++;
            }
        }

        cout << "  Jumlah baris     : " << jumlahBaris << "\n";
        cout << "  Jumlah kata      : " << jumlahKata << "\n";
        cout << "  Jumlah karakter  : " << jumlahKarakter << "\n";
        file.close();
    }

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Buat program "Buku Tamu" sederhana: simpan nama & pesan ke file, lalu
//      tampilkan semua isinya.
//   2. Buat program salin file (copy file) dari file sumber ke file tujuan.
//   3. Hitung frekuensi kata pada file teks dan simpan hasilnya ke file baru.
//   4. Buat program yang membaca file CSV sederhana dan mengubahnya ke
//      struct (pakai stringstream).
//   5. Tambahkan fitur: sorting produk berdasarkan harga, lalu tulis ulang
//      ke file (urutan sudah rapi).
//   6. Tulis file binary berisi vector<Produk> lalu baca kembali.
// =============================================================================
