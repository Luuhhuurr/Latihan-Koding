// =============================================================================
// MATERI 63 - STD::GENERATOR (COROUTINE RANGE, C++23)  *** MATERI INTI ***
// =============================================================================
//
// APA ITU std::generator?
//   Generator adalah fungsi coroutine yang MENGHASILKAN nilai satu per satu
//   secara MALAS (lazy) memakai `co_yield`, dan hasilnya LANGSUNG bisa
//   dipakai sebagai range:
//
//       std::generator<int> hitung(int n) {
//           for (int i = 0; i < n; ++i) co_yield i;
//       }
//
//       for (int x : hitung(5)) std::print("{} ", x);   // 0 1 2 3 4
//
//   Tidak ada vector perantara. Nilai dibuat saat diminta. Setelah
//   di-yield, eksekusi BERHENTI di situ dan dilanjutkan saat nilai
//   berikutnya diminta.
//
// BANDINGKAN DENGAN CARA LAIN:
//
//   +-------------------------+--------------------------------------------+
//   | Cara                    | Kelemahan                                  |
//   +-------------------------+--------------------------------------------+
//   | vector + return         | semua nilai dibuat & disimpan dulu         |
//   | callback (yield(f))     | susah dirangkai, kontrol terbalik          |
//   | iterator class manual   | banyak boilerplate (state, ==, ++)         |
//   | coroutine + co_yield    | ringkas, lazy, bisa tak hingga             |
//   +-------------------------+--------------------------------------------+
//
// DI MATERI 54 kita menulis Generator SENDIRI (promise_type manual).
// std::generator C++23 adalah versi standar yang siap pakai: tidak perlu
// menulis promise_type, iterator, dan sentinel sendiri.
//
// KAPAN DIPAKAI?
//   - Deret tak hingga (fibonacci, bilangan prima) + take(n).
//   - Membaca data bertahap (baris file, halaman, stream).
//   - Traversal struktur (tree, graph) tanpa menyimpan hasil.
//   - Pipeline ranges yang butuh sumber data dinamis.
//
// STATUS: C++23. GCC 14+ mendukung <generator>. Butuh -std=c++23.
//
// PETA FILE:
//   BAGIAN 1 generator pertama & sifat lazy
//   BAGIAN 2 parameter, nilai, dan urutan eksekusi
//   BAGIAN 3 deret tak hingga + ranges pipeline
//   BAGIAN 4 delegasi rekursif (elements_of)
//   BAGIAN 5 generator dari data yang ada (paginasi, baris)
//   BAGIAN 6 generator<T&> & reference
//   BAGIAN 7 jebakan
//   BAGIAN 8 demo: pipeline laporan bertahap
// =============================================================================

#include <concepts>
#include <algorithm>
#include <charconv>
#include <cstddef>
#include <functional>
#include <generator>
#include <iomanip>
#include <iostream>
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
// BAGIAN 1 - GENERATOR PERTAMA & SIFAT LAZY
// =============================================================================
//
// SINTAKS:
//   std::generator<T> nama_fungsi(parameter) {
//       ...
//       co_yield nilai;     // menghasilkan satu nilai, lalu berhenti
//       ...
//   }
//
// SYARAT:
//   - return type HARUS std::generator<T> (atau spesialisasi reference).
//   - fungsi mengandung co_yield (atau co_return).
//   - T harus bisa disimpan sebagai nilai hasil.
//
// LAZY: badan fungsi TIDAK berjalan saat generator dibuat. Baru berjalan
// saat iterasi pertama. Setiap co_yield = suspend. Setelah loop selesai,
// generator berakhir (end).
//
// CATATAN: generator adalah range, jadi bisa dipakai di range-for,
// std::ranges::distance, views::take/filter/transform, dll.

generator<int> hitungSampai(int batas) {
    cout << "    [generator] mulai\n";
    for (int i = 0; i < batas; ++i) {
        cout << "    [generator] sebelum yield " << i << "\n";
        co_yield i;   // kirim i ke pemanggil, lalu BERHENTI di sini
        cout << "    [generator] setelah yield " << i << " dilanjutkan\n";
    }
    cout << "    [generator] selesai\n";
}

void demoDasar() {
    cout << "=== BAGIAN 1: generator pertama ===\n";

    cout << "  membuat objek generator...\n";
    auto gen = hitungSampai(3);
    cout << "  objek dibuat, TAPI badan belum jalan.\n";

    cout << "  mulai iterasi:\n";
    for (int x : gen) {
        cout << "  main menerima " << x << "\n";
    }
    cout << "  iterasi selesai\n";

    // Generator boleh dipanggil ulang; setiap pemanggilan = state baru.
    cout << "  generator baru:\n";
    for (int x : hitungSampai(2)) cout << "  -> " << x << "\n";
}

// =============================================================================
// BAGIAN 2 - PARAMETER, NILAI, DAN URUTAN EKSEKUSI
// =============================================================================
//
// PARAMETER:
//   - Disimpan di coroutine frame. Parameter by value aman.
//   - Parameter by reference bisa dangling kalau yang dirujuk sudah mati.
//   - PERHATIAN: coroutine frame dibuat saat fungsi DIPANGGIL, tetapi
//     parameter by-value disalin ke frame. Referensi TIDAK disalin.
//
// NILAI YANG DI-YIELD:
//   - `co_yield expr` menyalin/memindahkan expr ke hasil.
//   - Untuk tipe besar, pindahkan: co_yield std::move(besar);
//   - Setelah co_yield, eksekusi berhenti sampai permintaan berikutnya.
//
// URUTAN EKSEKUSI (penting untuk debug):
//   1. pemanggil meminta elemen
//   2. generator melanjutkan dari titik suspend
//   3. co_yield mengembalikan nilai
//   4. pemanggil memproses nilai
//   5. ulangi
//
// PERBEDAAN dengan fungsi biasa: fungsi biasa "jalan sampai selesai lalu
// return". Generator "jalan sampai co_yield, berhenti, lalu dilanjutkan".

generator<int> kuadrat(int batas) {
    for (int i = 0; i < batas; ++i) co_yield i * i;
}

generator<string> pecahKata(string_view kalimat) {
    // string_view aman selama pemanggil menjamin umurnya. Di sini pemanggil
    // memakai string literal / string yang hidup selama loop.
    size_t pos = 0;
    while (pos < kalimat.size()) {
        size_t spasi = kalimat.find(' ', pos);
        if (spasi == string_view::npos) spasi = kalimat.size();
        if (spasi > pos) co_yield string(kalimat.substr(pos, spasi - pos));
        pos = spasi + 1;
    }
}

void demoParam() {
    cout << "\n=== BAGIAN 2: parameter & nilai ===\n";

    cout << "  kuadrat(6): ";
    for (int x : kuadrat(6)) cout << x << " ";
    cout << "\n";

    cout << "  pecah kata: ";
    for (string_view kata : pecahKata("generator itu lazy dan hemat")) {
        cout << "[" << kata << "] ";
    }
    cout << "\n";

    // co_return untuk berhenti lebih awal bisa dipakai di generator;
    // badan fungsi tidak wajib memiliki co_yield di setiap jalur.
    // (Contoh co_return ada di inOrder() dan halaman().)

    // CATATAN: generator tidak menyimpan seluruh hasil, jadi cocok untuk
    // memproses data besar satu per satu.
}

// =============================================================================
// BAGIAN 3 - DERET TAK HINGGA + RANGES PIPELINE
// =============================================================================
//
// Karena lazy, generator BISA tak hingga. Selama pemakai memotongnya
// (take, find, dll), program aman.
//
//     std::generator<int> fibonacci() { ... for(;;) co_yield ...; }
//     for (int x : fibonacci() | std::views::take(10)) ...
//
// HATI-HATI: range-for biasa pada generator tak hingga = infinite loop.
// Jangan pernah `for (auto x : fibonacci())` tanpa take/break.
//
// Pipeline ranges bekerja karena generator memenuhi konsep range:
//   filter, transform, take, drop, chunk, zip, enumerate, ranges::to.

generator<unsigned long long> fibonacci() {
    unsigned long long a = 0, b = 1;
    for (;;) {                 // tak hingga; pemakai wajib memotong (take)
        co_yield a;
        unsigned long long c = a + b;   // a,b -> b,c (geser)
        a = b;
        b = c;
    }
}

generator<int> bilanganAsli() {
    for (int i = 1;; ++i) co_yield i;
}

generator<int> primaTakHingga() {
    // Saringan sederhana (bukan yang tercepat, tapi jelas).
    co_yield 2;
    for (int kandidat = 3;; kandidat += 2) {
        bool prima = true;
        for (int d = 3; d * d <= kandidat; d += 2) {
            if (kandidat % d == 0) { prima = false; break; }
        }
        if (prima) co_yield kandidat;
    }
}

void demoTakHingga() {
    cout << "\n=== BAGIAN 3: deret tak hingga ===\n";

    cout << "  fibonacci(10): ";
    for (auto x : fibonacci() | views::take(10)) cout << x << " ";
    cout << "\n";

    cout << "  fibonacci genap < 100: ";
    for (auto x : fibonacci()
                | views::filter([](auto v) { return v % 2 == 0; })
                | views::take_while([](auto v) { return v < 100; })) {
        cout << x << " ";
    }
    cout << "\n";

    cout << "  prima ke-1..10: ";
    int n = 0;
    for (int p : primaTakHingga()) {
        cout << p << " ";
        if (++n == 10) break;
    }
    cout << "\n";

    // Ambil 5 bilangan asli yang habis dibagi 7.
    cout << "  asli % 7 == 0 (5 pertama): ";
    for (int x : bilanganAsli()
                | views::filter([](int v) { return v % 7 == 0; })
                | views::take(5)) {
        cout << x << " ";
    }
    cout << "\n";

    // Materialisasi hasil generator berhingga ke vector.
    vector<int> sepuluh = bilanganAsli()
        | views::take(10)
        | ranges::to<vector>();
    cout << "  materialisasi 10: " << sepuluh.size()
              << " elemen (terakhir " << sepuluh.back() << ")\n";
}

// =============================================================================
// BAGIAN 4 - DELEGASI REKURSIF (elements_of)
// =============================================================================
//
// Kadang generator ingin "menyerahkan" seluruh isi generator lain.
// Di C++23, gunakan:
//
//     co_yield std::ranges::elements_of(inner());
//
// Ini bukan me-yield satu nilai, tetapi SELURUH range inner, satu per satu.
// Sangat berguna untuk traversal rekursif (tree) tanpa menyimpan stack
// hasil secara manual.
//
// Tanpa elements_of, kita harus menulis loop:
//     for (auto x : inner()) co_yield x;
// (juga benar, tapi elements_of lebih ringkas & efisien untuk range besar).

struct Pohon {
    int nilai;
    vector<Pohon> anak;
};

// Pre-order: node dulu, lalu anak-anak.
generator<int> preOrder(const Pohon& node) {
    co_yield node.nilai;
    for (const auto& anak : node.anak) {
        // "Serahkan" seluruh isi generator anak, satu per satu.
        co_yield ranges::elements_of(preOrder(anak));
    }
}

// Post-order: anak dulu, lalu node.
generator<int> postOrder(const Pohon& node) {
    for (const auto& anak : node.anak) {
        co_yield ranges::elements_of(postOrder(anak));
    }
    co_yield node.nilai;
}

// In-order untuk binary tree (kiri, node, kanan).
struct PohonBiner {
    int nilai;
    const PohonBiner* kiri = nullptr;
    const PohonBiner* kanan = nullptr;
};

generator<int> inOrder(const PohonBiner* node) {
    if (!node) co_return;
    co_yield ranges::elements_of(inOrder(node->kiri));
    co_yield node->nilai;
    co_yield ranges::elements_of(inOrder(node->kanan));
}

void demoRekursif() {
    cout << "\n=== BAGIAN 4: delegasi rekursif ===\n";

    Pohon akar{1, {
        {2, {{4, {}}, {5, {}}}},
        {3, {{6, {}}, {7, {}}}}
    }};

    cout << "  pre-order : ";
    for (int x : preOrder(akar)) cout << x << " ";
    cout << "\n";

    cout << "  post-order: ";
    for (int x : postOrder(akar)) cout << x << " ";
    cout << "\n";

    PohonBiner d{4, nullptr, nullptr};
    PohonBiner e{5, nullptr, nullptr};
    PohonBiner b{2, &d, &e};
    PohonBiner f{6, nullptr, nullptr};
    PohonBiner c{3, &f, nullptr};
    PohonBiner a{1, &b, &c};

    cout << "  in-order  : ";
    for (int x : inOrder(&a)) cout << x << " ";
    cout << "\n";

    // Catatan: rekursi coroutine membuat frame per level. Untuk pohon
    // sangat dalam, perhatikan penggunaan memori.
}

// =============================================================================
// BAGIAN 5 - GENERATOR DARI DATA YANG ADA
// =============================================================================
//
// Generator tidak harus membuat data baru; bisa membungkus data yang sudah
// ada dan memberi "tampilan" bertahap:
//
//   - paginasi vector tanpa membuat vector halaman
//   - baris dari string multi-line
//   - potongan tetap (chunk) tanpa views::chunk
//   - pencarian berhenti lebih awal
//
// Ini berguna saat data besar dan pemrosesannya bisa berhenti di tengah.

generator<string_view> baris(string_view teks) {
    size_t awal = 0;
    while (awal <= teks.size()) {
        size_t akhir = teks.find('\n', awal);
        if (akhir == string_view::npos) akhir = teks.size();
        co_yield teks.substr(awal, akhir - awal);
        if (akhir == teks.size()) break;
        awal = akhir + 1;
    }
}

template <class T>
generator<span<const T>> halaman(span<const T> data,
                                           size_t ukuran) {
    if (ukuran == 0) co_return;
    for (size_t i = 0; i < data.size(); i += ukuran) {
        size_t n = min(ukuran, data.size() - i);
        co_yield data.subspan(i, n);
    }
}

void demoDataAda() {
    cout << "\n=== BAGIAN 5: generator dari data yang ada ===\n";

    const string teks =
        "baris pertama\n"
        "baris kedua\n"
        "\n"
        "baris keempat";

    cout << "  baris:\n";
    for (string_view b : baris(teks)) {
        cout << "    [" << b << "]\n";
    }

    // Paginasi: 7 item, halaman 3 -> 3 halaman.
    vector<int> data{10, 20, 30, 40, 50, 60, 70};
    int nomor = 1;
    for (auto hal : halaman<int>(data, 3)) {
        cout << "  halaman " << nomor++ << ": ";
        for (int x : hal) cout << x << " ";
        cout << "\n";
    }

    // Berhenti lebih awal: hanya butuh 4 item pertama yang > 25.
    cout << "  cari 4 item > 25: ";
    for (int x : data
                | views::filter([](int v) { return v > 25; })
                | views::take(4)) {
        cout << x << " ";
    }
    cout << "\n";
}

// =============================================================================
// BAGIAN 6 - GENERATOR<T&> & REFERENSI
// =============================================================================
//
// std::generator<T> menyimpan nilai hasil (salinan/pindahan).
// Untuk mengembalikan REFERENSI ke elemen container, pakai:
//
//     std::generator<T&>        // referensi non-const
//     std::generator<const T&>  // referensi const
//
// Ini menghindari salinan untuk tipe besar. TAPI referensi bisa dangling
// kalau container sumber dihancurkan atau elemen dipindah.
//
// ATURAN PRAKTIS:
//   - Pakai generator<const T&> bila sumber hidup selama iterasi.
//   - Pakai generator<T> bila hasil bisa berdiri sendiri / sumber sementara.
//   - Jangan simpan referensi dari generator melewati iterasi berikutnya
//     kalau generator memodifikasi container.

generator<const string&> namaPanjang(
    const vector<string>& nama, size_t minimal) {
    for (const auto& n : nama) {
        if (n.size() >= minimal) co_yield n;
    }
}

// Generator yang memodifikasi elemen lewat referensi.
generator<int&> elemenGanjil(vector<int>& data) {
    for (int& x : data) {
        if (x % 2 != 0) co_yield x;
    }
}

void demoReference() {
    cout << "\n=== BAGIAN 6: generator referensi ===\n";

    vector<string> nama{"Andi", "Budi Santoso", "Citra", "Dewi Lestari"};
    cout << "  nama >= 5 huruf: ";
    for (const string& n : namaPanjang(nama, 5)) cout << n << " ";
    cout << "\n";

    vector<int> angka{1, 2, 3, 4, 5, 6, 7};
    for (int& x : elemenGanjil(angka)) x *= 10;   // ubah aslinya
    cout << "  setelah ganjil x10: ";
    for (int x : angka) cout << x << " ";
    cout << "\n";
}

// =============================================================================
// BAGIAN 7 - JEBAKAN
// =============================================================================
//
// 1. GENERATOR TAK HINGGA TANPA PEMOTONG
//      for (auto x : fibonacci()) { ... }   // infinite loop
//    Selalu pakai take / break / berhenti berdasarkan kondisi.
//
// 2. UMUR PARAMETER REFERENSI
//      std::generator<int> f(const std::vector<int>& v) { ... }
//      auto g = f(std::vector<int>{1,2,3});   // v dangling!
//    Coroutine frame menyimpan REFERENSI, bukan salinan vector. Pastikan
//    sumber hidup selama generator dipakai.
//
// 3. SINGLE-PASS
//    Generator hanya bisa dibaca SEKALI. Setelah selesai, tidak bisa
//    di-rewind. Untuk multi-pass, materialisasi dengan ranges::to.
//
// 4. MOVE-ONLY
//    std::generator tidak bisa disalin. Pindahkan dengan std::move.
//    Tidak bisa disimpan di std::function yang copyable.
//
// 5. EXCEPTION
//    Exception yang dilempar di dalam coroutine akan keluar saat elemen
//    berikutnya diminta (bukan saat generator dibuat). Tangkap di sekitar
//    loop.
//
// 6. `co_yield` BUKAN `return`
//    Setelah co_yield, fungsi akan dilanjutkan. Jangan mengira nilai
//    berikutnya dibuat seketika; semuanya malas.
//
// 7. GENERATOR DALAM GENERATOR TANPA elements_of
//    Menulis `co_yield inner()` salah tipe. Gunakan
//    `co_yield std::ranges::elements_of(inner())` atau loop manual.
//
// 8. PERFORMA
//    Coroutine punya biaya frame (alokasi bisa dioptimasi compiler).
//    Untuk loop kecil yang panas, loop biasa lebih cepat. Ukur dulu.
//
// 9. SIZE TIDAK TERSEDIA
//    Generator tidak punya size(); gunakan ranges::distance (yang akan
//    menghabiskan generator!) atau hitung saat iterasi.
//
// 10. JANGAN MODIFIKASI CONTAINER SAAT ITERASI
//     Menambah/menghapus elemen vector saat generator menunjuk ke dalamnya
//     = iterator/referensi invalid.

// =============================================================================
// BAGIAN 8 - DEMO: PIPELINE LAPORAN BERTAHAP
// =============================================================================
//
// Kasus: data penjualan besar. Kita ingin:
//   1. generator membaca "baris" data mentah (simulasi CSV)
//   2. parse menjadi record, lewati baris rusak
//   3. pipeline filter & transform
//   4. cetak laporan per halaman
//
// Tidak ada vector besar perantara; semua mengalir.

struct Rekor {
    string produk;
    int unit;
    double harga;
};

// Generator baris CSV (tanpa header).
generator<string_view> barisCsv(string_view csv) {
    size_t awal = 0;
    bool pertama = true;
    while (awal <= csv.size()) {
        size_t akhir = csv.find('\n', awal);
        if (akhir == string_view::npos) akhir = csv.size();
        string_view line = csv.substr(awal, akhir - awal);
        if (pertama) {           // lewati header
            pertama = false;
        } else if (!line.empty()) {
            co_yield line;
        }
        if (akhir == csv.size()) break;
        awal = akhir + 1;
    }
}

// Parse "nama,unit,harga" -> Rekor. Mengembalikan bool sukses.
bool parseRekor(string_view line, Rekor& keluar) {
    size_t c1 = line.find(',');
    if (c1 == string_view::npos) return false;
    size_t c2 = line.find(',', c1 + 1);
    if (c2 == string_view::npos) return false;

    string nama(line.substr(0, c1));
    int unit = 0;
    double harga = 0.0;
    // from_chars untuk int & double (double didukung GCC 11+).
    auto [p1, e1] = from_chars(line.data() + c1 + 1,
                                    line.data() + c2, unit);
    auto [p2, e2] = from_chars(line.data() + c2 + 1,
                                    line.data() + line.size(), harga);
    if (e1 != errc{} || p1 != line.data() + c2) return false;
    if (e2 != errc{} || p2 != line.data() + line.size()) return false;
    if (unit < 0 || harga < 0) return false;

    keluar = Rekor{move(nama), unit, harga};
    return true;
}

generator<Rekor> rekorValid(string_view csv) {
    // barisCsv menghasilkan baris; parse, lalu hanya yang valid di-yield.
    for (string_view line : barisCsv(csv)) {
        Rekor r;
        if (parseRekor(line, r)) co_yield move(r);
    }
}

void demoLaporan() {
    cout << "\n=== BAGIAN 8: pipeline laporan ===\n";

    const string csv =
        "produk,unit,harga\n"
        "kopi,10,25000\n"
        "teh,4,15000\n"
        "rusak,baris\n"
        "roti,7,20000\n"
        "gula,-1,12000\n"
        "susu,3,18000\n";

    vector<Rekor> valid;
    for (Rekor r : rekorValid(csv)) valid.push_back(move(r));
    cout << "  rekor valid = " << valid.size() << "\n";

    // Pipeline ranges di atas vector hasil (bisa juga langsung di generator,
    // tetapi generator single-pass; materialisasi membuatnya bisa dipakai
    // beberapa kali).
    auto omzet = valid
        | views::transform([](const Rekor& r) {
              return pair{r.produk, r.unit * r.harga};
          })
        | ranges::to<vector>();

    println("  {:<10} {:>12}", "PRODUK", "OMZET");
    for (const auto& [nama, total] : omzet) {
        println("  {:<10} {:>12.2f}", nama, total);
    }

    auto totalSemua = ranges::fold_left(
        omzet | views::values, 0.0, plus<>{});
    println("  TOTAL = {:.2f}", totalSemua);

    // Laporan per halaman 2 baris, memakai generator halaman.
    cout << "  laporan per halaman:\n";
    int nomorHalaman = 1;
    auto rek = valid | views::transform(&Rekor::produk)
                    | ranges::to<vector>();
    for (auto hal : halaman<string>(rek, 2)) {
        cout << "    halaman " << nomorHalaman++ << ": ";
        for (const auto& s : hal) cout << s << " ";
        cout << "\n";
    }
}

// =============================================================================
// MAIN
// =============================================================================
int main() {
    cout << "=============================================\n";
    cout << " MATERI 63 - std::generator (C++23)\n";
    cout << "=============================================\n\n";

    demoDasar();
    demoParam();
    demoTakHingga();
    demoRekursif();
    demoDataAda();
    demoReference();
    demoLaporan();

    cout << "\n=============================================\n";
    cout << " SELESAI. Kerjakan blok LATIHAN di bawah.\n";
    cout << "=============================================\n";
    return 0;
}

// =============================================================================
// LATIHAN
// =============================================================================
//  1. Buat generator `ganjil(int n)` yang menghasilkan bilangan ganjil < n.
//     Cetak hasilnya. Lalu pakai filter untuk yang habis dibagi 3.
//  2. Buat generator tak hingga `kelipatan(int k)` dan ambil 12 pertama
//     memakai views::take. Jelaskan kenapa program berhenti.
//  3. Buat generator yang membaca string dan menghasilkan setiap karakter
//     huruf besar (transform manual), lalu materialisasi ke string.
//  4. Implementasikan traversal level-order (BFS) dari Pohon memakai
//     generator dan queue manual. Bandingkan dengan pre-order rekursif.
//  5. Buat generator `pasanganJumlah(vector<int>, target)` yang menghasilkan
//     semua pasangan (i,j) dengan data[i]+data[j] == target. Hentikan lebih
//     awal setelah 3 pasangan memakai break.
//  6. Buat generator halaman yang menerima iterator (bukan span), lalu
//     gunakan untuk paginasi std::list<int>.
//  7. Ubah demo laporan agar menghitung total memakai fold_left langsung
//     pada generator (tanpa materialisasi). Apakah bisa dipakai dua kali?
//     Jelaskan.
//  8. Tantangan: bandingkan generator fibonacci dengan versi loop manual
//     yang mengisi vector 1.000.000 elemen. Ukur memori & waktu.
// =============================================================================
