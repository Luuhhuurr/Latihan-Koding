// =============================================================================
// MATERI 59 - RANGES C++23 (ZIP, ENUMERATE, CHUNK, SLIDE, JOIN_WITH)  *** INTI ***
// =============================================================================
//
// DI MATERI 52 kita belajar ranges C++20: filter, transform, take, drop,
// reverse, split, join, iota, keys, values, elements.
//
// C++23 MENAMBAH view yang dulu harus ditulis manual (atau pakai library):
//
//   +----------------------+--------------------------------------------------+
//   | View                 | Gunanya                                          |
//   +----------------------+--------------------------------------------------+
//   | views::zip           | gabung beberapa range jadi tuple per posisi      |
//   | views::zip_transform | zip + langsung transform                         |
//   | views::enumerate     | pasangan (indeks, nilai)                         |
//   | views::chunk(n)      | potong jadi potongan berukuran n                 |
//   | views::chunk_by(f)   | potong saat predikat berubah                     |
//   | views::slide(n)      | jendela bergeser berukuran n                     |
//   | views::join_with(x)  | gabung range-of-range dengan pemisah x           |
//   | views::stride(n)     | ambil tiap n elemen (offset: drop lalu stride)   |
//   | views::cartesian_product | semua kombinasi antar range                 |
//   | views::adjacent<n>   | tuple n elemen bertetangga                       |
//   | views::repeat(x)     | ulang nilai (bisa tak hingga)                    |
//   | ranges::to<C>()      | "materialisasi" view menjadi container           |
//   +----------------------+--------------------------------------------------+
//
// INGAT SIFAT DASAR VIEW (dari materi 52):
//   1. LAZY     -> baru dihitung saat di-iterasi.
//   2. NON-OWNING -> view hanya "menunjuk" data. Jangan simpan view dari
//      container temporary (dangling).
//   3. SINGLE-PASS -> sebagian view (filter, generator) hanya boleh dibaca
//      sekali. Kalau butuh dua kali, salin ke container dulu (ranges::to).
//
// PETA FILE:
//   BAGIAN 1 zip & zip_transform
//   BAGIAN 2 enumerate
//   BAGIAN 3 chunk & chunk_by
//   BAGIAN 4 slide (moving window)
//   BAGIAN 5 join_with, stride, cartesian_product, adjacent, repeat
//   BAGIAN 6 ranges::to
//   BAGIAN 7 jebakan & performa
//   BAGIAN 8 demo: laporan penjualan
// =============================================================================

#include <cstddef>
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// Helper cetak generik: menerima container biasa MAUPUN view.
// Parameter R&& + konsep range membuat fungsi ini fleksibel.
template <ranges::range R>
void cetak(string_view judul, R&& r) {
    print("  {:<22}: ", judul);
    bool pertama = true;
    for (const auto& x : r) {
        if (!pertama) print(" ");
        print("{}", x);
        pertama = false;
    }
    println("");
}

// =============================================================================
// BAGIAN 1 - views::zip & views::zip_transform
// =============================================================================
//
// MASALAH: sering kita punya beberapa array paralel:
//     vector<string> nama{"Andi", "Budi", "Citra"};
//     vector<int>    umur{20, 21, 22};
//     vector<double> ipk{3.4, 3.8, 3.6};
// Dan ingin mengiterasi "per orang" tanpa index manual.
//
// SOLUSI C++23:
//     for (auto [n, u, i] : views::zip(nama, umur, ipk)) { ... }
//
// zip menghasilkan tuple<referensi...>. Mengubah tuple = mengubah aslinya
// (karena referensi), kecuali elemennya dipakai sebagai nilai salinan.
// Panjang hasil = range TERPENDEK (bukan error kalau beda panjang).
//
// zip_transform: seperti zip, tapi hasil tuple langsung diolah fungsi:
//     views::zip_transform(f, a, b) -> f(a0,b0), f(a1,b1), ...

void demoZip() {
    cout << "=== BAGIAN 1: zip & zip_transform ===\n";

    vector<string> nama{"Andi", "Budi", "Citra"};
    vector<int> umur{20, 21, 22};
    vector<double> ipk{3.4, 3.8, 3.6};

    cout << "  --- zip 3 range ---\n";
    // zip mengambil satu elemen dari tiap range -> tuple (nama, umur, ipk).
    for (auto [n, u, i] : views::zip(nama, umur, ipk)) {
        println("  {:<8} umur {:>2} ipk {:.2f}", n, u, i);
    }

    // zip dengan range sementara? Hati-hati dangling. Di sini aman karena
    // semua sumber adalah lvalue yang hidup lebih lama.
    vector<int> nilaiA{80, 90, 70};
    vector<int> nilaiB{85, 75, 95};
    auto rataRata = views::zip_transform(
        [](int a, int b) { return (a + b) / 2; }, nilaiA, nilaiB);
    cetak("zip_transform rata2", rataRata);

    // zip untuk mengubah dua container sekaligus (tuple berisi referensi).
    for (auto [a, b] : views::zip(nilaiA, nilaiB)) {
        a += 1;   // mengubah nilaiA
        b -= 1;   // mengubah nilaiB
    }
    cetak("nilaiA setelah ++", nilaiA);
    cetak("nilaiB setelah --", nilaiB);

    // Beda panjang: hasil mengikuti yang terpendek (3 vs 5 -> 3).
    vector<int> pendek{1, 2, 3};
    vector<int> panjang{10, 20, 30, 40, 50};
    size_t jumlah = 0;
    for ([[maybe_unused]] auto t : views::zip(pendek, panjang)) ++jumlah;
    cout << "  zip(3,5) menghasilkan " << jumlah << " elemen\n";
}

// =============================================================================
// BAGIAN 2 - views::enumerate
// =============================================================================
//
// Dulu: for (size_t i = 0; i < v.size(); ++i) ... atau iota + zip.
// Sekarang: for (auto [i, x] : views::enumerate(v)).
//
// Tipe indeks: ptrdiff_t-like (bukan size_t), bisa negatif secara tipe.
// Ada juga views::enumerate dengan custom index type (C++23):
//     views::enumerate<size_t>(v)
//
// enumerate = zip(iota, v) versi malas & efisien.

void demoEnumerate() {
    cout << "\n=== BAGIAN 2: enumerate ===\n";

    const vector<string> belanja{"beras", "minyak", "telur"};

    // enumerate = zip dengan indeks otomatis 0,1,2,...
    for (auto [i, item] : views::enumerate(belanja)) {
        println("  {}. {}", i + 1, item);
    }

    // Tipe indeks mengikuti difference_type view. Kalau butuh size_t,
    // konversi eksplisit saat menggunakannya.
    for (auto [i, item] : views::enumerate(belanja)) {
        println("  [{}] {} (index view)", static_cast<size_t>(i), item);
    }

    // Main-main: enumerate + filter untuk nomor baris ganjil saja.
    auto barisGanjil = views::enumerate(belanja)
                     | views::filter([](auto&& t) {
                           return get<0>(t) % 2 == 0;
                       });
    cout << "  baris ganjil (1-based): ";
    for (auto [i, item] : barisGanjil) {
        cout << (i + 1) << "=" << item << " ";
    }
    cout << "\n";
}

// =============================================================================
// BAGIAN 3 - views::chunk & views::chunk_by
// =============================================================================
//
// chunk(n): potong range jadi potongan berukuran n. Potongan TERAKHIR boleh
//           kurang dari n. n harus > 0.
// chunk_by(pred): potong setiap kali predikat(sebelumnya, sekarang) == false.
//           Cocok untuk "group by yang berurutan" (run-length grouping).
//
// Keduanya lazy: potongan baru dibuat saat diminta.
// Untuk mengubah tiap potongan jadi vector, gunakan ranges::to.

void demoChunk() {
    cout << "\n=== BAGIAN 3: chunk & chunk_by ===\n";

    vector<int> angka{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    cout << "  chunk(3): ";
    // chunk(3) memotong menjadi [1 2 3] [4 5 6] ... (tidak tumpang tindih).
    for (auto potongan : angka | views::chunk(3)) {
        cout << "[";
        for (int x : potongan) cout << x << " ";
        cout << "] ";
    }
    cout << "\n";

    // chunk_by: kelompokkan angka yang sama berurutan.
    vector<int> berulang{1, 1, 2, 3, 3, 3, 4, 4, 5};
    cout << "  chunk_by(sama): ";
    for (auto kelompok : berulang | views::chunk_by(
                                     [](int a, int b) { return a == b; })) {
        cout << "{" << kelompok.size() << "x" << *kelompok.begin() << "} ";
    }
    cout << "\n";

    // chunk_by pada string: kelompokkan huruf besar vs kecil.
    string_view teks = "ABCdefGHIj";
    cout << "  chunk_by(kapital): ";
    for (auto bagian : teks | views::chunk_by([](char a, char b) {
            return (a >= 'A' && a <= 'Z') == (b >= 'A' && b <= 'Z');
        })) {
        cout << "[";
        for (char c : bagian) cout << c;
        cout << "] ";
    }
    cout << "\n";

    // Mengubah tiap chunk menjadi vector<double> (materialisasi).
    auto potonganDouble = angka
        | views::chunk(4)
        | views::transform([](auto r) {
              return r | ranges::to<vector<double>>();
          })
        | ranges::to<vector<vector<double>>>();
    cout << "  chunk -> vector<vector<double>>: ";
    for (const auto& p : potonganDouble) {
        cout << "(size " << p.size() << ") ";
    }
    cout << "\n";
}

// =============================================================================
// BAGIAN 4 - views::slide (JENDELA BERGERAK)
// =============================================================================
//
// slide(n): jendela berukuran n yang bergeser satu elemen tiap langkah.
//           Hasil = size - n + 1 jendela (kalau size >= n), selain itu kosong.
//
// Berguna untuk:
//   - moving average (rata-rata bergerak)
//   - mendeteksi pola berurutan (3 kenaikan berturut-turut)
//   - sliding window algorithm
//
// BEDA chunk vs slide:
//   chunk(3) pada 1..6 -> [1 2 3] [4 5 6]       (tidak tumpang tindih)
//   slide(3) pada 1..6 -> [1 2 3] [2 3 4] [3 4 5] [4 5 6]  (tumpang tindih)

void demoSlide() {
    cout << "\n=== BAGIAN 4: slide ===\n";

    vector<double> suhu{27.0, 28.5, 30.0, 31.5, 29.0, 31.0, 33.0, 32.0};

    cout << "  data suhu : ";
    for (double d : suhu) cout << d << " ";
    cout << "\n";

    cout << "  slide(3)  : ";
    // slide(3) = jendela bergeser: [1 2 3] [2 3 4] ... (tumpang tindih).
    for (auto jendela : suhu | views::slide(3)) {
        double rata = accumulate(jendela.begin(), jendela.end(), 0.0)
                    / static_cast<double>(jendela.size());
        print("{:.2f} ", rata);
    }
    cout << "\n";

    // Deteksi 3 kenaikan berturut-turut memakai slide(4): a<b<c<d.
    cout << "  naik 3x   : posisi ";
    int pos = 0;
    for (auto j : suhu | views::slide(4)) {
        auto it = j.begin();
        double a = *it++;
        double b = *it++;
        double c = *it++;
        double d = *it;
        if (a < b && b < c && c < d) cout << pos << " ";
        ++pos;
    }
    cout << "\n";

    // Jika n > size: tidak ada jendela.
    vector<int> kecil{1, 2};
    cout << "  slide(5) pada 2 elemen: "
              << ranges::distance(kecil | views::slide(5))
              << " jendela\n";
}

// =============================================================================
// BAGIAN 5 - join_with, strided, cartesian_product, adjacent, repeat
// =============================================================================

void demoLainnya() {
    cout << "\n=== BAGIAN 5: view lain ===\n";

    // --- join_with: gabung range-of-range dengan pemisah --------------------
    // Di C++20, views::join TIDAK bisa memberi pemisah. C++23 punya join_with.
    vector<string> kata{"aku", "sedang", "belajar", "C++23"};
    cout << "  join_with(' ')   : ";
    for (char c : kata | views::join_with(' ')) cout << c;
    cout << "\n";

    vector<vector<int>> baris{{1, 2}, {3}, {4, 5, 6}};
    cout << "  join_with(-1)    : ";
    for (int x : baris | views::join_with(-1)) cout << x << " ";
    cout << "\n";

    // --- stride: ambil tiap n, offset lewat drop ---------------------------
    // Catatan: namanya views::stride (bukan strided); hanya menerima satu
    // argumen langkah. Untuk offset, gabungkan dengan views::drop.
    vector<int> v{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    cetak("stride(3)", v | views::stride(3));                    // 0 3 6 9
    cetak("drop(1)|stride(3)", v | views::drop(1) | views::stride(3));

    // --- cartesian_product: semua kombinasi --------------------------------
    vector<string> warna{"merah", "biru"};
    vector<string> ukuran{"S", "M", "L"};
    cout << "  cartesian_product: ";
    for (auto [w, u] : views::cartesian_product(warna, ukuran)) {
        cout << w << "-" << u << " ";
    }
    cout << "\n";

    // --- adjacent: tuple n elemen bertetangga ------------------------------
    // adjacent<3> pada 1..5 -> (1,2,3) (2,3,4) (3,4,5)
    vector<int> deret{1, 2, 3, 4, 5};
    cout << "  adjacent<3>      : ";
    for (auto [a, b, c] : deret | views::adjacent<3>) {
        cout << "(" << a << "," << b << "," << c << ") ";
    }
    cout << "\n";

    // adjacent_transform: langsung olah tuple-nya.
    cout << "  adjacent_transform jumlah: ";
    for (int s : deret | views::adjacent_transform<3>(
                            [](int a, int b, int c) { return a + b + c; })) {
        cout << s << " ";
    }
    cout << "\n";

    // --- repeat: ulang nilai (bisa tak hingga) -----------------------------
    cout << "  repeat(\"ho\", 3) : ";
    for (auto s : views::repeat(string("ho"), 3)) cout << s << " ";
    cout << "\n";

    // repeat tanpa batas WAJIB dipotong dengan take, kalau tidak infinite.
    cout << "  repeat(7) | take(5): ";
    for (int x : views::repeat(7) | views::take(5)) cout << x << " ";
    cout << "\n";
}

// =============================================================================
// BAGIAN 6 - ranges::to & MATERIALISASI
// =============================================================================
//
// View itu malas dan bisa "mengintip" data lain. Kadang kita butuh
// container nyata (misal untuk dikembalikan dari fungsi, diurutkan, atau
// dibaca dua kali).
//
//     auto v = view | std::ranges::to<std::vector>();
//     auto s = stringView | std::ranges::to<std::string>();
//     auto m = pairs | std::ranges::to<std::map>();
//
// Sintaks lain yang juga sah:
//     std::ranges::to<std::vector<int>>(view)
//
// ranges::to bisa menerima argumen konstruktor container:
//     ... | std::ranges::to<std::vector>(reserve_hint?)  // tidak standar
// Lebih aman: materialisasi lalu reserve manual bila perlu.
//
// PERINGATAN: materialisasi = alokasi. Jangan lakukan di dalam loop panas
// hanya untuk "biar rapi".

void demoMaterialisasi() {
    cout << "\n=== BAGIAN 6: ranges::to ===\n";

    vector<int> angka{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Hasil pipeline masih "view" (malas). ranges::to membuat vector nyata.
    auto genap = angka
        | views::filter([](int x) { return x % 2 == 0; })
        | views::transform([](int x) { return x * x; })
        | ranges::to<vector>();

    cout << "  filter genap -> kuadrat -> vector: ";
    for (int x : genap) cout << x << " ";
    cout << " (size " << genap.size() << ")\n";

    // Bisa dibaca dua kali karena sudah container.
    int jumlah = accumulate(genap.begin(), genap.end(), 0);
    cout << "  dibaca ulang, total = " << jumlah << "\n";

    // String dari view karakter.
    string teks = "Halo C++23";
    auto kapital = teks
        | views::transform([](char c) {
              return static_cast<char>(c >= 'a' && c <= 'z' ? c - 32 : c);
          })
        | ranges::to<string>();
    cout << "  transform huruf -> string: " << kapital << "\n";

    // map dari vector<pair>.
    vector<pair<string, int>> pasangan{
        {"apel", 3}, {"jeruk", 5}, {"apel", 2}};
    auto stok = pasangan | ranges::to<map<string, int>>();
    cout << "  to<map> (duplikat: yang pertama menang): ";
    for (auto [k, v] : stok) cout << k << "=" << v << " ";
    cout << "\n";

    // CATATAN: map tidak menerima key duplikat; elemen duplikat diabaikan.
}

// =============================================================================
// BAGIAN 7 - JEBAKAN & PERFORMA
// =============================================================================
//
// 1. DANGLING VIEW
//      auto v = std::vector{1,2,3} | std::views::filter(...);
//      // vector temporary sudah hancur -> v menunjuk memori mati
//    Solusi: simpan container sumber dulu, atau langsung ranges::to.
//
// 2. SINGLE-PASS
//      auto v = sumber | std::views::filter(...);
//      for (...) // habiskan
//      for (...) // BISA KOSONG / tidak valid untuk view tertentu
//    Filter/istream/generator bersifat single-pass. Salin ke container
//    kalau butuh multi-pass.
//
// 3. ZIP MEMOTONG KE YANG TERPENDEK
//    Kalau butuh cek panjang sama, validasi sendiri sebelum zip.
//
// 4. CHUNK TERAKHIR TIDAK PENUH
//    Jangan asumsikan setiap chunk berukuran n. Cek chunk.size().
//
// 5. SLIDE(n) DENGAN n > SIZE = KOSONG
//    Bukan exception; hasilnya nol jendela.
//
// 6. COMPILER ERROR PANJANG
//    Ranges menghasilkan pesan error sangat panjang saat tipe salah.
//    Trik: pecah pipeline menjadi beberapa variabel bertipe auto, atau
//    batasi dengan konsep.
//
// 7. PERFORMANCE
//    View tidak selalu "lebih cepat". Pipeline panjang bisa menghasilkan
//    banyak lapisan iterator. Untuk loop panas, ukur. Sering kali loop
//    manual tetap lebih cepat, tapi selisihnya kecil.
//    Materialisasi (ranges::to) = alokasi; jangan di loop dalam.
//
// 8. VIEW TIDAK MEMILIKI size() KALAU TIDAK O(1)
//    Sebagian view (filter) tidak menyediakan size(); pakai
//    std::ranges::distance (O(n)) kalau perlu.
//
// 9. MODIFIKASI SAAT ITERASI
//    Menambah/menghapus elemen container saat view sedang diiterasi =
//    iterator invalid. Sama seperti STL biasa.
//
// 10. C++23 BELUM TENTU ADA DI SEMUA COMPILER
//     GCC 13 tidak punya sebagian view ini. File ini butuh GCC 14+
//     (mesin ini: GCC 16.1 di C:\msys64\ucrt64\bin).

// =============================================================================
// BAGIAN 8 - DEMO: LAPORAN PENJUALAN
// =============================================================================
//
// Gabungan beberapa view C++23:
//   enumerate + chunk + slide + zip + ranges::to
//
// Skenario: data penjualan 12 bulan. Kita ingin:
//   - tabel bernomor
//   - total & rata-rata
//   - moving average 3 bulan
//   - 3 bulan terbaik berurutan

struct Penjualan {
    string bulan;
    int unit;
};

void demoLaporan() {
    cout << "\n=== BAGIAN 8: laporan penjualan ===\n";

    vector<Penjualan> data{
        {"Jan", 120}, {"Feb", 135}, {"Mar", 128}, {"Apr", 160},
        {"Mei", 172}, {"Jun", 150}, {"Jul", 145}, {"Agu", 190},
        {"Sep", 210}, {"Okt", 205}, {"Nov", 230}, {"Des", 260},
    };

    // 1. Tabel dengan enumerate.
    println("{:>3} {:<6} {:>6}", "NO", "BULAN", "UNIT");
    for (auto [i, p] : views::enumerate(data)) {
        println("{:>3} {:<6} {:>6}", i + 1, p.bulan, p.unit);
    }

    // 2. Total & rata-rata memakai view transform (tanpa container baru).
    auto unitSaja = data | views::transform(&Penjualan::unit);
    int total = accumulate(unitSaja.begin(), unitSaja.end(), 0);
    println("total = {}, rata-rata = {:.1f}", total,
                 static_cast<double>(total) / static_cast<double>(data.size()));

    // 3. Moving average 3 bulan dengan slide + transform.
    auto unitView = data | views::transform(&Penjualan::unit);
    auto ma3 = unitView | views::slide(3)
             | views::transform([](auto jendela) {
                   int s = accumulate(jendela.begin(), jendela.end(), 0);
                   return static_cast<double>(s) / 3.0;
               })
             | ranges::to<vector>();

    cout << "moving average 3 bulan: ";
    for (double d : ma3) print("{:.1f} ", d);
    cout << "\n";

    // 4. Tiga bulan terbaik berurutan (slide(3) + max_element).
    auto jendela = unitView | views::slide(3);
    auto terbaik = ranges::max_element(
        jendela, {}, [](auto w) {
            return accumulate(w.begin(), w.end(), 0);
        });
    // CATATAN: max_element pada view single-pass bisa bermasalah; di sini
    // slide_view dapat di-iterasi ulang selama sumbernya masih valid.

    if (terbaik != ranges::end(jendela)) {
        auto awal = ranges::distance(jendela.begin(), terbaik);
        cout << "3 bulan terbaik berurutan mulai indeks " << awal << ": ";
        for (int u : *terbaik) cout << u << " ";
        cout << "\n";
    }

    // 5. zip dua kolom + chunk: cetak 4 pasangan per baris.
    vector<string> namaBulan;
    vector<int> unitBulan;
    for (const auto& p : data) {
        namaBulan.push_back(p.bulan);
        unitBulan.push_back(p.unit);
    }
    cout << "  zip + chunk(4):\n";
    for (auto baris : views::zip(namaBulan, unitBulan)
                    | views::chunk(4)) {
        cout << "    ";
        for (auto [b, u] : baris) {
            print("{:<3}={:>3}  ", b, u);
        }
        cout << "\n";
    }

    // 6. chunk data per kuartal, hitung total per kuartal.
    cout << "total per kuartal: ";
    int kuartal = 1;
    for (auto potongan : data | views::chunk(3)) {
        int s = 0;
        for (const auto& p : potongan) s += p.unit;
        cout << "Q" << kuartal++ << "=" << s << " ";
    }
    cout << "\n";
}

// =============================================================================
// MAIN
// =============================================================================
int main() {
    cout << "=============================================\n";
    cout << " MATERI 59 - Ranges C++23\n";
    cout << "=============================================\n\n";

    demoZip();
    demoEnumerate();
    demoChunk();
    demoSlide();
    demoLainnya();
    demoMaterialisasi();
    demoLaporan();

    cout << "\n=============================================\n";
    cout << " SELESAI. Kerjakan blok LATIHAN di bawah.\n";
    cout << "=============================================\n";
    return 0;
}

// =============================================================================
// LATIHAN
// =============================================================================
//  1. Buat dua vector (nama barang & harga), lalu cetak tabel memakai zip.
//     Tambahkan kolom nomor memakai enumerate dan kolom diskon 10%.
//  2. Dari vector<int> 1..100, pakai chunk(10) untuk membuat 10 baris matriks.
//     Cetak sebagai tabel 10x10 dengan format lebar 4.
//  3. Hitung rata-rata bergerak 5 hari dari data suhu memakai slide(5).
//     Tandai hari di mana rata-rata naik dibanding jendela sebelumnya.
//  4. Pakai cartesian_product untuk mencetak semua kombinasi warna x ukuran
//     x bahan, lalu filter kombinasi yang mengandung "merah".
//  5. Pecah kalimat menjadi kata (views::split), lalu join_with('|') untuk
//     membuat versi "a|b|c". Lalu hitung kata yang panjangnya > 4.
//  6. Buat struct Mahasiswa{nama, nilai}. Urutkan memakai std::ranges::sort
//     dengan proyeksi, lalu pakai enumerate untuk memberi peringkat. Ambil
//     top-3 memakai take(3).
//  7. Implementasikan "group by" memakai chunk_by pada vector<pair<string,int>>
//     yang sudah diurutkan berdasarkan key, lalu cetak total per grup.
//  8. Tantangan: tanpa ranges, tulis ulang demo moving average memakai loop
//     manual. Bandingkan jumlah baris kode & keterbacaannya.
// =============================================================================
