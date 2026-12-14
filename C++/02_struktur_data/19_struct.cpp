// =============================================================================
// MATERI 19 - STRUCT (STRUKTUR DATA)
// =============================================================================
//
// STRUCT = kumpulan data (field) yang saling berhubungan, diperlakukan sebagai
//           satu kesatuan.Biasanya dipakai untuk merepresentasikan objek nyata.
//
// DEKLARASI:
//   struct Murid {
//       std::string nama;
//       int umur;
//       double nilai;
//   };
//
// PENGGUNAAN:
//   Murid m1;                 // deklarasi variabel
//   Murid m2 = {"Andi", 20, 85.5};   // inisialisasi
//   m1.nama = "Budi";         // akses member memakai titik (.)
//   Murid kelas[30];         // array of struct
//
// OPERASI PADA STRUCT:
//   - Assignment : m1 = m2;        (menyalin SEMUA member)
//   - Pass by value/reference
//   - Pointer ke struct : ptr->nama
//   - Nested struct : struct yang berisi struct lain
//
// CATATAN: struct tanpa constructor -> semua member bisa diisi langsung.
//          Struct bisa punya member function (seperti class), tapi defaultnya
//          semua member PUBLIK.
//
// =============================================================================

#include <iostream>
#include <string>
#include <vector>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// ---------------------------------------------------------------------------
// STRUCT SEDERHANA
// ---------------------------------------------------------------------------
struct Murid {
    string nama;
    int umur = 0;                // default member initializer
    double nilai = 0.0;          // jadi tidak ada "nilai sampah" kalau
    string jurusan = "-";   // sebagian field tidak diisi saat deklarasi
};

// ---------------------------------------------------------------------------
// STRUCT DENGAN MEMBER FUNCTION
// ---------------------------------------------------------------------------
struct Rectangle {
    double panjang = 0.0;
    double lebar  = 0.0;

    double luas() const {
        return panjang * lebar;
    }

    double keliling() const {
        return 2 * (panjang + lebar);
    }

    bool adalahPersegi() const {
        return panjang == lebar;
    }
};

// ---------------------------------------------------------------------------
// STRUCT DENGAN CONSTRUCTOR DAN METHOD
// ---------------------------------------------------------------------------
struct MenuMakanan {
    string nama;
    double harga;
    int porsi;

    MenuMakanan() : nama("Tanpa Nama"), harga(0.0), porsi(1) {}   // default constructor
    MenuMakanan(string n, double h, int p) : nama(n), harga(h), porsi(p) {}

    double totalHarga() const {
        return harga * porsi;
    }

    void tampilkan() const {
        cout << "  " << nama << " x" << porsi
                  << " @ Rp " << harga << " = Rp " << totalHarga() << "\n";
    }
};

// ---------------------------------------------------------------------------
// NESTED STRUCT (struct di dalam struct)
// ---------------------------------------------------------------------------
struct Alamat {
    string jalan;
    string kota;
    int nomor;
};

struct Pegawai {
    string nama;
    int nik;
    Alamat alamat;          // nested struct
    double gaji;

    void tampilkanAlamat() const {
        cout << "  Alamat: Jl. " << alamat.jalan << " No. "
                  << alamat.nomor << ", " << alamat.kota << "\n";
    }
};

int main() {
    // -------------------------------------------------------------------------
    // 1. MEMBUAT & MENGAKSES STRUCT
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Dasar struct ===\n";

    Murid m1;                                  // deklarasi
    m1.nama = "Budi Santoso";
    m1.umur = 20;
    m1.nilai = 85.5;

    cout << "Nama : " << m1.nama << "\n";
    cout << "Umur : " << m1.umur << "\n";
    cout << "Nilai: " << m1.nilai << "\n";

    // Inisialisasi langsung
    Murid m2 = {"Andi Wijaya", 21, 78.0};
    cout << "\nM2: " << m2.nama << ", " << m2.umur << ", " << m2.nilai << "\n";

    // Inisialisasi dengan nilai default sebagian
    Murid m3 = {"Citra Lestari", 22};
    cout << "M3: " << m3.nama << ", " << m3.umur << ", " << m3.nilai << "\n";

    // -------------------------------------------------------------------------
    // 2. STRUCT DALAM ARRAY
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Array of struct ===\n";
    Murid kelas[3] = {
        {"Andi", 20, 85.0},
        {"Budi", 21, 90.5},
        {"Citra", 19, 78.25}
    };

    for (int i = 0; i < 3; i++) {
        cout << "Mahasiswa " << i + 1 << ": " << kelas[i].nama
                  << " (" << kelas[i].umur << " tahun) nilai " << kelas[i].nilai << "\n";
    }

    // Rata-rata nilai kelas
    double totalNilai = 0;
    for (const auto& m : kelas) {
        totalNilai += m.nilai;
    }
    cout << "Rata-rata kelas : " << (totalNilai / 3) << "\n";

    // -------------------------------------------------------------------------
    // 3. STRUCT DALAM VECTOR (pola yang paling umum di aplikasi nyata)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Vector of struct ===\n";
    vector<Murid> daftar;
    daftar.push_back({"Dewi", 20, 88.0});
    daftar.push_back({"Eko", 22, 75.5});
    daftar.push_back({"Fajar", 21, 91.0});

    cout << "Jumlah mahasiswa : " << daftar.size() << "\n";
    for (const auto& m : daftar) {
        cout << "  - " << m.nama << ": " << m.nilai << "\n";
    }

    // Cari mahasiswa dengan nilai tertinggi
    Murid terbaik = daftar[0];
    for (const auto& m : daftar) {
        if (m.nilai > terbaik.nilai) {
            terbaik = m;
        }
    }
    cout << "Terbaik: " << terbaik.nama << " (" << terbaik.nilai << ")\n";

    // -------------------------------------------------------------------------
    // 4. MEMBER FUNCTION
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Member function ===\n";
    Rectangle r{10.0, 5.0};
    cout << "Panjang  : " << r.panjang << "\n";
    cout << "Lebar    : " << r.lebar << "\n";
    cout << "Luas     : " << r.luas() << "\n";
    cout << "Keliling : " << r.keliling() << "\n";
    cout << "Persegi? : " << (r.adalahPersegi() ? "ya" : "tidak") << "\n";

    // -------------------------------------------------------------------------
    // 5. STRUCT DENGAN CONSTRUCTOR
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Constructor pada struct ===\n";
    MenuMakanan mkn1;                                  // pakai default constructor
    MenuMakanan mkn2("Nasi Goreng", 25000.0, 2);        // pakai constructor 3 param

    cout << "Pesanan:\n";
    mkn1.tampilkan();
    mkn2.tampilkan();

    // -------------------------------------------------------------------------
    // 6. NESTED STRUCT
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Nested struct ===\n";
    Pegawai p = {
        "Sarah Putri",
        320123456,
        {"Merdeka Raya No. 45", "Jakarta", 45},
        8500000.0
    };

    cout << "Nama  : " << p.nama << "\n";
    cout << "NIK   : " << p.nik << "\n";
    p.tampilkanAlamat();
    cout << "Gaji  : Rp " << p.gaji << "\n";

    // Akses nested struct bertingkat
    p.alamat.kota = "Bandung";
    cout << "Kota setelah diubah : " << p.alamat.kota << "\n";

    // -------------------------------------------------------------------------
    // 7. ASSIGNMENT STRUCT (menyalin semua member)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Copy struct ===\n";
    Murid asli = {"Tono", 20, 77.0};
    Murid salinan = asli;        // copy semua member
    salinan.nilai = 99.0;        // ubah salinan saja

    cout << "Asli    : " << asli.nama << " nilai " << asli.nilai << "\n";
    cout << "Salinan : " << salinan.nama << " nilai " << salinan.nilai << "\n";

    // -------------------------------------------------------------------------
    // 8. POINTER KE STRUCT
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: Pointer ke struct ===\n";
    Murid m = {"Rina", 23, 88.5};
    Murid* ptr = &m;

    cout << "Akses dengan pointer : " << ptr->nama << "\n";
    ptr->nilai = 95.0;                 // ubah lewat pointer
    cout << "Setelah ptr->nilai=95 : " << m.nilai << "\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Buat struct "Mahasiswa" (nama, NIM, semester, IPK) dengan member function
//      untuk menampilkan data dan mengecek status kelulusan (IPK >= 3.0).
//   2. Buat struct "Buku" dengan data: judul, penulis, tahun, stok. Buat array
//      dari struct tersebut dan implementasikan pencarian judul.
//   3. Buat struct "Titik" (x, y) dengan method jarak ke titik lain.
//   4. Nested struct: struct "Pekerjaan" yang berisi struct "Alamat" dan
//      struct "Kontak".
//   5. Gunakan vector<struct> untuk membuat aplikasi "Data Nilai"
//      (tambah, cari, hapus, tampilkan).
//   6. Tulis fungsi yang menerima vector<Mahasiswa>& dan mengembalikan
//      vector berisi mahasiswa yang_beasiswa.
// =============================================================================
