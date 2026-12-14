// =============================================================================
// MATERI 64 - PROJECT AKHIR C++23: ANALISIS PENJUALAN
// =============================================================================
//
// Ini project gabungan yang memakai hampir semua materi C++23 sebelumnya:
//
//   57 std::expected   -> parsing CSV yang bisa gagal dengan alasan
//   58 std::print      -> laporan tabel yang rapi
//   59 ranges           -> filter, transform, sort, fold, views
//   60 deducing this   -> (dipakai tipis di helper label)
//   61 flat_map         -> agregasi per produk/wilayah
//   62 mdspan           -> matriks produk x bulan
//   63 generator        -> aliran data & paginasi
//
// TUJUAN PROJECT
//   Membaca data penjualan (CSV), memvalidasi tiap baris, lalu menghasilkan
//   laporan:
//     1. ringkasan valid/tidak valid + alasan error per baris
//     2. total omzet per produk (urut terbesar)
//     3. total omzet per wilayah
//     4. matriks omzet produk x bulan (6 bulan pertama)
//     5. daftar transaksi per halaman
//
// FILOSOFI DESAIN
//   - Parsing TIDAK melempar exception; ia mengembalikan expected.
//   - Data mentah tidak disimpan semua; generator mengalirkan baris.
//   - Agregasi memakai flat_map (data dibangun sekali, dibaca sering).
//   - Matriks memakai mdspan (satu alokasi, indeks 2D).
//   - Output memakai println (format konsisten).
//
// CARA BUILD:
//   g++ -std=c++23 -Wall -Wextra -o analisis 64_project_analisis.cpp -lstdc++exp
//
// PETA FILE:
//   BAGIAN 1 model & error
//   BAGIAN 2 parser CSV
//   BAGIAN 3 generator aliran data
//   BAGIAN 4 agregasi
//   BAGIAN 5 matriks bulanan
//   BAGIAN 6 laporan
//   BAGIAN 7 main & data demo
// =============================================================================

#include <algorithm>
#include <array>
#include <charconv>
#include <cstddef>
#include <expected>
#include <flat_map>
#include <generator>
#include <iomanip>
#include <iostream>
#include <mdspan>
#include <numeric>
#include <print>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// BAGIAN 1 - MODEL & ERROR
// =============================================================================
//
// TANGGAL disimpan sebagai string "YYYY-MM-DD" (cukup untuk laporan).
// Untuk aritmetika tanggal yang serius, gunakan std::chrono::year_month_day.

struct Penjualan {
    string tanggal;
    string produk;
    string wilayah;
    int unit = 0;
    double harga = 0.0;

    double omzet() const { return static_cast<double>(unit) * harga; }
};

// Error parsing membawa nomor baris + pesan spesifik.
struct BarisError {
    int nomor = 0;
    string pesan;
};

// =============================================================================
// BAGIAN 2 - PARSER CSV
// =============================================================================
//
// Format: tanggal,produk,wilayah,unit,harga
// Contoh: 2026-01-03,Kopi,Utara,12,25000
//
// ATURAN VALIDASI:
//   - tepat 5 field (4 koma)
//   - tanggal berformat YYYY-MM-DD dan bulan 01..12
//   - produk & wilayah tidak kosong
//   - unit bilangan bulat > 0
//   - harga bilangan > 0
//
// SEMUA kegagalan dikembalikan sebagai expected, bukan exception.

// Helper: cek apakah semua karakter digit.
bool semuaDigit(string_view s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (c < '0' || c > '9') return false;
    }
    return true;
}

// Helper: parse int dari string_view. Mengembalikan false kalau gagal.
bool parseInt(string_view s, int& keluar) {
    if (s.empty()) return false;
    auto [ptr, ec] = from_chars(s.data(), s.data() + s.size(), keluar);
    return ec == errc{} && ptr == s.data() + s.size();
}

// Helper: parse double.
bool parseDouble(string_view s, double& keluar) {
    if (s.empty()) return false;
    auto [ptr, ec] = from_chars(s.data(), s.data() + s.size(), keluar);
    return ec == errc{} && ptr == s.data() + s.size();
}

expected<Penjualan, BarisError> parseBaris(string_view baris,
                                                int nomor) {
    auto gagal = [nomor](string pesan) {
        return unexpected(BarisError{nomor, move(pesan)});
    };

    // Pecah baris menjadi 5 field. find berulang lebih aman daripada split
    // karena kita butuh tahu kalau jumlah field salah.
    array<string_view, 5> f{};
    size_t awal = 0;
    for (size_t i = 0; i < 4; ++i) {
        size_t koma = baris.find(',', awal);   // cari koma berikutnya
        if (koma == string_view::npos) {
            return gagal("jumlah field kurang dari 5");
        }
        f[i] = baris.substr(awal, koma - awal);
        awal = koma + 1;
    }
    if (baris.find(',', awal) != string_view::npos) {
        return gagal("jumlah field lebih dari 5");
    }
    f[4] = baris.substr(awal);

    // Validasi tanggal: 10 karakter + tanda '-' di posisi 4 & 7.
    if (f[0].size() != 10 || f[0][4] != '-' || f[0][7] != '-') {
        return gagal("format tanggal bukan YYYY-MM-DD");
    }
    if (!semuaDigit(f[0].substr(0, 4)) ||
        !semuaDigit(f[0].substr(5, 2)) ||
        !semuaDigit(f[0].substr(8, 2))) {
        return gagal("tanggal mengandung karakter bukan angka");
    }
    int bulan = 0;
    if (!parseInt(f[0].substr(5, 2), bulan) || bulan < 1 || bulan > 12) {
        return gagal("bulan di luar 01..12");
    }

    if (f[1].empty()) return gagal("produk kosong");
    if (f[2].empty()) return gagal("wilayah kosong");

    int unit = 0;
    if (!parseInt(f[3], unit) || unit <= 0) {
        return gagal("unit harus bilangan bulat > 0");
    }

    double harga = 0.0;
    if (!parseDouble(f[4], harga) || harga <= 0.0) {
        return gagal("harga harus bilangan > 0");
    }

    return Penjualan{string(f[0]), string(f[1]),
                     string(f[2]), unit, harga};
}

// =============================================================================
// BAGIAN 3 - GENERATOR ALIRAN DATA
// =============================================================================
//
// Generator menghasilkan expected per baris. Pemakai memisahkan yang sukses
// dan yang gagal. Ini menjaga parsing tetap streaming: baris diproses satu
// per satu, tanpa vector<string> perantara untuk seluruh file.
//
// Baris pertama (header) dilewati.

generator<expected<Penjualan, BarisError>> aliranCsv(
    string_view csv) {
    size_t awal = 0;
    int nomor = 0;

    while (awal <= csv.size()) {
        size_t akhir = csv.find('\n', awal);
        if (akhir == string_view::npos) akhir = csv.size();

        string_view baris = csv.substr(awal, akhir - awal);
        if (!baris.empty() && baris.back() == '\r') {
            baris.remove_suffix(1);   // dukung CRLF
        }

        ++nomor;
        if (nomor == 1) {
            // header: lewati (bisa divalidasi di latihan)
        } else if (!baris.empty()) {
            co_yield parseBaris(baris, nomor);
        }

        if (akhir == csv.size()) break;
        awal = akhir + 1;
    }
}

// Paginasi daftar transaksi tanpa menyalin.
generator<span<const Penjualan>> halaman(
    span<const Penjualan> data, size_t ukuran) {
    if (ukuran == 0) co_return;
    for (size_t i = 0; i < data.size(); i += ukuran) {
        size_t n = min(ukuran, data.size() - i);
        co_yield data.subspan(i, n);
    }
}

// =============================================================================
// BAGIAN 4 - AGREGASI
// =============================================================================
//
// flat_map cocok di sini: data agregasi dibangun sekali lalu dibaca
// berulang untuk laporan.
//
// CATATAN: key flat_map selalu terurut. Kalau butuh urutan berdasarkan
// nilai (omzet terbesar), salin ke vector lalu sort.

struct Ringkasan {
    vector<Penjualan> valid;
    vector<BarisError> error;
    flat_map<string, double> perProduk;
    flat_map<string, double> perWilayah;
    double totalOmzet = 0.0;
    int totalUnit = 0;
};

void agregasi(Ringkasan& r) {
    for (const Penjualan& p : r.valid) {
        r.perProduk[p.produk] += p.omzet();
        r.perWilayah[p.wilayah] += p.omzet();
        r.totalOmzet += p.omzet();
        r.totalUnit += p.unit;
    }
}

// Ubah flat_map -> vector<pair> lalu urutkan menurun berdasarkan nilai.
vector<pair<string, double>> urutMenurun(
    const flat_map<string, double>& m) {
    vector<pair<string, double>> hasil(m.begin(), m.end());
    ranges::sort(hasil, ranges::greater{},
                      &pair<string, double>::second);
    return hasil;
}

// =============================================================================
// BAGIAN 5 - MATRIKS BULANAN (MDSPAN)
// =============================================================================
//
// Matriks omzet: baris = produk, kolom = bulan (Jan..Jun).
// Satu vector<double> sebagai penyimpanan; mdspan memberi indeks 2D.
//
// Produk yang tidak dikenal ditambahkan ke daftar produk secara dinamis
// (maksimal 8); ini demo sederhana, bukan desain produksi.

struct MatriksBulanan {
    static constexpr size_t maksProduk = 8;
    static constexpr size_t jumlahBulan = 6;

    vector<string> produk;
    vector<double> data =
        vector<double>(maksProduk * jumlahBulan, 0.0);
    mdspan<double, dextents<size_t, 2>> view{
        data.data(), maksProduk, jumlahBulan};

    int indeksProduk(const string& nama) {
        for (size_t i = 0; i < produk.size(); ++i) {
            if (produk[i] == nama) return static_cast<int>(i);
        }
        if (produk.size() >= maksProduk) return -1;
        produk.push_back(nama);
        return static_cast<int>(produk.size() - 1);
    }

    // Tanggal "YYYY-MM-DD" -> indeks bulan 0..5 (Jan=0). -1 kalau di luar.
    static int indeksBulan(const string& tanggal) {
        int bulan = 0;
        auto [ptr, ec] = from_chars(tanggal.data() + 5,
                                         tanggal.data() + 7, bulan);
        if (ec != errc{} || ptr != tanggal.data() + 7) return -1;
        if (bulan < 1 || bulan > 6) return -1;
        return bulan - 1;
    }

    void tambah(const Penjualan& p) {
        int pi = indeksProduk(p.produk);   // baris matriks
        int bi = indeksBulan(p.tanggal);   // kolom matriks (0..5)
        if (pi < 0 || bi < 0) return;   // penuh atau di luar Jan..Jun
        view[static_cast<size_t>(pi), static_cast<size_t>(bi)] +=
            p.omzet();
    }

    double barisTotal(size_t i) const {
        double total = 0.0;
        for (size_t j = 0; j < jumlahBulan; ++j) total += view[i, j];
        return total;
    }

    double kolomTotal(size_t j) const {
        double total = 0.0;
        for (size_t i = 0; i < produk.size(); ++i) total += view[i, j];
        return total;
    }
};

// =============================================================================
// BAGIAN 6 - LAPORAN
// =============================================================================

string_view namaBulan(int bulan) {
    static constexpr array<string_view, 12> nama{
        "Jan", "Feb", "Mar", "Apr", "Mei", "Jun",
        "Jul", "Agu", "Sep", "Okt", "Nov", "Des"};
    if (bulan < 1 || bulan > 12) return "???";
    return nama[static_cast<size_t>(bulan - 1)];
}

void cetakHeader(string_view judul) {
    cout << "\n" << string(60, '=') << "\n";
    println(" {}", judul);
    cout << string(60, '=') << "\n";
}

void laporanValidasi(const Ringkasan& r) {
    cetakHeader("1. VALIDASI DATA");
    println("  baris valid   : {}", r.valid.size());
    println("  baris gagal   : {}", r.error.size());

    if (!r.error.empty()) {
        cout << "  detail error:\n";
        for (const BarisError& e : r.error) {
            println("    baris {:>3}: {}", e.nomor, e.pesan);
        }
    }
}

void laporanPerProduk(const Ringkasan& r) {
    cetakHeader("2. OMZET PER PRODUK");

    auto urut = urutMenurun(r.perProduk);
    println("  {:<14} {:>14} {:>8}", "PRODUK", "OMZET", "SHARE");
    cout << "  " << string(38, '-') << "\n";

    for (const auto& [nama, omzet] : urut) {
        double share = r.totalOmzet > 0 ? omzet / r.totalOmzet * 100.0 : 0.0;
        println("  {:<14} {:>14.0f} {:>7.1f}%", nama, omzet, share);
    }
    println("  {:<14} {:>14.0f}", "TOTAL", r.totalOmzet);
}

void laporanPerWilayah(const Ringkasan& r) {
    cetakHeader("3. OMZET PER WILAYAH");

    auto urut = urutMenurun(r.perWilayah);
    for (const auto& [nama, omzet] : urut) {
        print("  {:<10} {:>12.0f}  ", nama, omzet);
        // Bar sederhana sepanjang 30 karakter.
        int panjang = r.totalOmzet > 0
            ? static_cast<int>(omzet / r.totalOmzet * 30.0)
            : 0;
        println("{}", string(static_cast<size_t>(panjang), '*'));
    }
}

void laporanMatriks(const Ringkasan& r) {
    cetakHeader("4. MATRIKS OMZET PRODUK x BULAN (JAN-JUN)");

    MatriksBulanan m;
    for (const Penjualan& p : r.valid) m.tambah(p);

    cout << "  ";
    print("{:<12}", "PRODUK");
    for (int b = 1; b <= 6; ++b) print("{:>10}", namaBulan(b));
    println("{:>12}", "TOTAL");
    cout << "  " << string(84, '-') << "\n";

    for (size_t i = 0; i < m.produk.size(); ++i) {
        print("  {:<12}", m.produk[i]);
        for (size_t j = 0; j < MatriksBulanan::jumlahBulan; ++j) {
            print("{:>10.0f}", m.view[i, j]);
        }
        println("{:>12.0f}", m.barisTotal(i));
    }

    cout << "  " << string(84, '-') << "\n";
    print("  {:<12}", "TOTAL");
    for (size_t j = 0; j < MatriksBulanan::jumlahBulan; ++j) {
        print("{:>10.0f}", m.kolomTotal(j));
    }
    double totalMatriks = 0.0;
    for (size_t i = 0; i < m.produk.size(); ++i) {
        totalMatriks += m.barisTotal(i);
    }
    println("{:>12.0f}", totalMatriks);

    // Catatan: total matriks bisa lebih kecil dari total omzet karena
    // transaksi bulan Juli..Desember tidak masuk matriks 6 bulan ini.
}

void laporanHalaman(const Ringkasan& r) {
    cetakHeader("5. DAFTAR TRANSAKSI (5 PER HALAMAN)");

    size_t no = 1;
    int nomorHalaman = 1;
    for (auto hal : halaman(span<const Penjualan>(r.valid), 5)) {
        println("  -- halaman {} --", nomorHalaman++);
        println("  {:>3} {:<12} {:<10} {:<8} {:>5} {:>10}",
                     "NO", "TANGGAL", "PRODUK", "WILAYAH", "UNIT", "OMZET");
        for (const Penjualan& p : hal) {
            println("  {:>3} {:<12} {:<10} {:<8} {:>5} {:>10.0f}",
                         no++, p.tanggal, p.produk, p.wilayah,
                         p.unit, p.omzet());
        }
    }
}

// =============================================================================
// BAGIAN 7 - MAIN & DATA DEMO
// =============================================================================
//
// Data sengaja mengandung beberapa baris rusak untuk menguji error handling:
//   - jumlah field kurang
//   - tanggal salah
//   - unit negatif
//   - harga bukan angka
//   - bulan di luar 1..6 (valid, tapi tidak masuk matriks)

constexpr string_view dataCsv = R"(tanggal,produk,wilayah,unit,harga
2026-01-03,Kopi,Utara,12,25000
2026-01-15,Teh,Selatan,20,15000
2026-02-02,Kopi,Utara,8,25000
2026-02-20,Susu,Timur,15,18000
2026-03-05,Teh,Selatan,30,15000
2026-03-18,Kopi,Barat,10,26000
2026-04-01,Susu,Timur,25,18000
2026-04-12,Teh,Utara,18,15500
2026-05-09,Kopi,Selatan,14,25000
2026-05-25,Susu,Barat,9,18500
2026-06-03,Teh,Timur,40,15000
2026-06-21,Kopi,Utara,7,27000
2026-07-04,Susu,Selatan,11,18000
2026-08-19,Kopi,Timur,13,26000
rusak,baris
2026-13-01,Kopi,Utara,10,25000
2026-02-30,Teh,Barat,0,15000
2026-03-15,Susu,Timur,5,gratis
2026-04-10,,Utara,5,10000
)";

int main() {
    cout << string(60, '=') << "\n";
    cout << " PROJECT C++23 - ANALISIS PENJUALAN\n";
    cout << string(60, '=') << "\n";

    Ringkasan ringkasan;

    // Streaming: generator -> valid/error.
    // Setiap baris diproses sekali; tidak perlu menyimpan semua string.
    for (auto&& hasil : aliranCsv(dataCsv)) {
        if (hasil) {
            ringkasan.valid.push_back(move(*hasil));
        } else {
            ringkasan.error.push_back(move(hasil.error()));
        }
    }

    // Agregasi sekali, dipakai banyak laporan.
    // perProduk/perWilayah diisi dengan menjumlahkan omzet tiap transaksi.
    agregasi(ringkasan);

    // Laporan.
    laporanValidasi(ringkasan);
    laporanPerProduk(ringkasan);
    laporanPerWilayah(ringkasan);
    laporanMatriks(ringkasan);
    laporanHalaman(ringkasan);

    cetakHeader("RINGKASAN AKHIR");
    println("  total transaksi valid : {}", ringkasan.valid.size());
    println("  total unit            : {}", ringkasan.totalUnit);
    println("  total omzet           : {:.0f}", ringkasan.totalOmzet);
    println("  omzet rata-rata/trx   : {:.0f}",
                 ringkasan.valid.empty()
                     ? 0.0
                     : ringkasan.totalOmzet /
                           static_cast<double>(ringkasan.valid.size()));

    cout << "\nSelesai. Kerjakan blok LATIHAN di bawah file ini.\n";
    return 0;
}

// =============================================================================
// LATIHAN PROJECT
// =============================================================================
//  1. Validasi header: pastikan baris pertama benar-benar
//     "tanggal,produk,wilayah,unit,harga". Kalau tidak, hentikan parsing
//     dengan satu BarisError dan jangan proses baris lain.
//  2. Tambahkan opsi filter wilayah/produk dari parameter (misal argv) atau
//     variabel konstanta di main. Tampilkan hanya transaksi yang cocok.
//  3. Ubah matriks agar mencakup 12 bulan (Jan-Des) dan produk maksimal 12.
//     Pastikan total matriks == total omzet setelah perubahan.
//  4. Buat fungsi `topN(const Ringkasan&, int n)` yang mengembalikan vector
//     produk teratas. Cetak dalam laporan baru.
//  5. Tambahkan laporan "omzet per hari" memakai flat_map<string,double>
//     dengan key tanggal, lalu tampilkan 5 hari terbaik.
//  6. Baca data dari file `penjualan.csv` memakai std::ifstream. Laporkan
//     kalau file tidak bisa dibuka (pakai expected).
//  7. Tulis laporan ke file `laporan.txt` memakai std::ofstream. Bandingkan
//     kode output file dengan versi std::print.
//  8. Tambahkan fungsi `double median(std::span<const double>)` yang
//     menyalin nilai, mengurutkan, lalu mengambil median. Pakai untuk omzet
//     per transaksi.
//  9. Tantangan: pecah file ini menjadi 3 modul (model, parser, laporan)
//     dengan header. Lalu ubah menjadi C++20 modules (materi 56) bila
//     compiler-mu mendukung.
// 10. Tantangan: buat versi yang menerima data lewat stdin secara streaming,
//     bukan string besar. Gunakan generator + std::getline.
// =============================================================================
