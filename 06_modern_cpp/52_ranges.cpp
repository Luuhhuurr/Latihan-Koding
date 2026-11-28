// =============================================================================
// MATERI 52 - C++20 RANGES (LAZY VIEWS)  *** MATERI INTI ***
// =============================================================================
//
// APA ITU RANGES?
//   Ranges (C++20) = cara BARU memproses kumpulan data di STL.
//   Konsep kuncinya: "RANGE" = sepasang iterator yang menunjuk area yang sama.
//   Istilah kunci yang perlu diingat:
//     - CONTAINER  : tempat data disimpan (vector, array, map, string...)
//     - RANGE      : pasangan begin() + end() yang menunjuk area data
//     - ALGORITHM  : aksi terhadap range (sort, find, jumlahkan)
//     - VIEW       : range "virtual" hasil transformasi (tidak menyimpan data)
//
// APA KENAPA HARUS ADA RANGES?
//   Pada STL lama (sebelum C++20), memproses data itu seperti "sup iterator":
//       std::sort(v.begin(), v.end());                       // ribet
//       std::transform(v.begin(), v.end(), v.begin(), f);    // ribet
//       std::remove_if(v.begin(), v.end(), pred);            // ribet
//   Problems-nya: setiap operasi harus menyebut iterator awal & akhir.
//   Kalau datanya bukan vector tapi array atau list, kodenya berubah lagi.
//   Dan yang paling terasa: TIDAK BISA DISUSUN jadi satu rangkaian yang rapi.
//   Di C++20 semua itu dirapikan. Satu range bisa "diolah", hasilnya otomatis
//   jadi range juga, bisa diolah lagi, dan seterusnya.
//   C++20 Ranges = standarisasi "ranges library" (dulu dikenal "range-v3").
//
// CONTOH BESAR PERBEDAAN:
//   STL LAMA (C++17): std::vector<int> hasil; for (int x : v)
//                       if (x % 2 == 0) hasil.push_back(x * 10);
//   RANGES (C++20) : auto hasil = v | std::views::filter(...)
//                                | std::views::transform(...);
//
// CATATAN PENTING SEBELUM MULAI:
//   - Semua kode file ini memakai -std=c++20, butuh header <ranges>.
//   - Compiler yang dipakai: g++ 13.2 (libstdc++ 13) - SUDAH mendukung ranges.
//   - PENTING: views::enumerate dan views::zip itu fitur C++23, BELUM ADA
//     di C++20. Jangan coba memakaikannya di file ini.
//
// =============================================================================

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <ranges>
#include <string>
#include <vector>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// Helper untuk mencetak isi sembarang range (container maupun view).
// Pakai R&& karena sebagian view (mis. filter_view) hanya bisa di-iterate
// dari objek yang tidak const.
template <class R>
void cetakRange(R&& r) {
    for (const auto& x : r) cout << x << " ";
}

struct Pegawai {
    string nama;
    int         umur;
    double      gaji;
};

// =============================================================================
// BAGIAN 1 - MASALAH ALGORITMA STL LAMA & KONSEP RANGE
// =============================================================================

// --- SUB-JUDUL: "SOPA ITERATOR" - CARA LAMA MEMPROSES DATA ---// Di STL lama, algoritma SELALU minta dua hal: iterator awal dan iterator
// akhir. Itulah yang disebut "sopa iterator" (iterator soup).
//   std::vector<int> v{5, 3, 8, 1};
//   std::sort(v.begin(), v.end());                       // mengurutkan
//   auto it = std::find(v.begin(), v.end(), 8);           // mencari
//   int total = std::accumulate(v.begin(), v.end(), 0);  // menjumlahkan
// Masalah nyata dari pola ini:
//   1) Repetisi: begin()/end() diulang di mana-mana.
//   2) Tipe data terikat: ganti vector -> array, semua call berubah.
//   3) TIDAK bisa dirangkai. Ingin "saring, ubah, ambil 3"? Harus loop manual
//      atau pakai container temporary (alokasi memori doBEL).
//
// --- SUB-JUDUL: RANGE = PASANGAN BEGIN/END ---// Konsep range di C++20: sebuah range itu SEDERHANA, punya dua hal:
//   - pointer/iterator ke elemen PERTAMA
//   - pointer/iterator ke elemen DI LUAR akhir (sentinel)
// Yang penting: range TIDAK HARUS punya method .begin()/.end()! Dia cukup
// punya begin()/end() yang bisa dipanggil sebagai fungsi bebas (ADL).
// Bentuk yang sudah kita kenal: std::vector, std::array, std::string, array
// mentah, std::map. Semua bisa diperlakukan sebagai RANGE tanpa diubah jadi
// satu tipe yang sama - itulah gunanya konsep range.
// Dua cara yang bisa dipakai bergantian:
//   std::ranges::sort(v)           -> range DIJAMIN bisa diurutkan
//   std::sort(v.begin(), v.end())  -> cara lama, masih jalan dan valid
// PERINGATAN: std::ranges::sort(v) TIDAK bisa dipakai pada view. View itu
// read-only (kecuali view yang dirancang bisa diubah). Mengurutkan view =
// compile error.

// =============================================================================
// BAGIAN 2 - ALGORITMA RANGES (std::ranges::)
// =============================================================================

// --- SUB-JUDUL: BEDANYA ALGORITMA LAMA VS ALGORITMA RANGES ---// Semua algoritma STL lama kini punya kembar di namespace std::ranges.
// Perbedaannya bukan pada algoritmanya, tapi pada CARA MEMASUKKAN DATA:
//   STL LAMA                          RANGES (C++20)
//   -------------------------------   -------------------------------
//   std::sort(v.begin(), v.end())     std::ranges::sort(v)
//   std::find(v.begin(), v.end(), 3)  std::ranges::find(v, 3)
//   std::count_if(b, e, pred)         std::ranges::count_if(v, pred)
//   std::transform(b, e, out, f)      std::ranges::transform(v, out, f)
//   std::max_element(b, e)            std::ranges::max_element(v)
//   std::all_of(b, e, pred)           std::ranges::all_of(v, pred)
// Keuntungan memakai std::ranges::*:
//   1) Batas range dicek compiler - tidak bisa "luber" begin/end.
//   2) Menerima range yang TIDAK punya member .begin()/.end().
//   3) Mendukung PROYEKSI (lihat BAGIAN 6).
//   4) Caller bisa meng-override constraint untuk range miliknya sendiri.
// CATATAN PENTING: std::ranges::find(v, 3) mengembalikan ITERATOR. Cara cek
// "tidak ketemu" adalah dengan membandingkannya dengan end():
//       std::ranges::find(v, 3) == v.end()   // -> true berarti tidak ada
// Algorithm range juga menerima parameter opsional di belakang:
//       std::ranges::sort(v)                        // sort biasa
//       std::ranges::sort(v, std::ranges::greater{}) // sort menurun
//       std::ranges::sort(v, {}, &Pegawai::nama)    // sort pakai proyeksi
// PERHATIKAN: std::ranges::accumulate BELUM ADA di libstdc++ 13 (GCC 13),
//   padahal di standar C++20 dia ada di header <numeric>. Jadi di file ini
//   kita tetap pakai std::accumulate versi klasik. Algoritma ranges lain
//   (sort, find, count_if, transform, max_element) semuanya tersedia penuh.
// PERINGATAN: untuk algorithms yang hasilnya disimpan (mis. transform),
//   range version BUTUH output yang cukup ruang:
//       std::vector<int> out(10);
//       std::ranges::transform(v, out.begin(), [](int x) { return x * 2; });
//   Kalau out.size() < v.size(), hasilnya TIDAK aman.

// =============================================================================
// BAGIAN 3 - VIEWS DASAR (std::views::)
// =============================================================================

// --- SUB-JUDUL: VIEW = RANGE VIRTUAL YANG MALAS (LAZY) ---// View adalah range hasil "pandangan" terhadap data lain. VIEW TIDAK MENYIMPAN
// DATA. Dia hanya menyimpan DESKRIPSI: "kalau ada yang mau baca, ambil dari
// sumber ini, lalu terapkan aturan ini".
// Analogi: view itu seperti FILTER Lensa di kamera. Lensa tidak menyimpan
// cahaya, cuma mengarahkan pandangan. Yang disimpan fotonya (data) tetap ada
// di sensor (container asli).
// VIEW DASAR YANG PALING SERING DIPAKAI:
//   views::filter(pred)     -> hanya elemen yang pred(element) == true
//   views::transform(f)     -> ubah tiap elemen dengan fungsi f
//   views::take(n)          -> ambil n elemen pertama
//   views::drop(n)          -> buang n elemen pertama
//   views::reverse          -> urutan dibalik
//   views::all(r)           -> ubah range biasa jadi view
//   views::common(r)        -> pastikan range-nya "common range"
// Contoh filter:
//   std::vector<int> v{1,2,3,4,5,6};
//   auto genap = v | std::views::filter([](int x) { return x % 2 == 0; });
//   // genap sekarang berisi "pandangan" atas elemen 2, 4, 6
// Contoh transform:  auto k10 = v | std::views::transform([](int x){x*10;});
// Contoh take & drop: auto tiga = v | std::views::take(3);  // 1,2,3
//                     auto dua  = v | std::views::drop(2);  // 3,4,5,6
// Contoh reverse:     auto kebalik = v | std::views::reverse;
// SEMUA view di atas masih LAZY: tidak ada satu pun elemen yang diproses
// sampai kamu benar-benar membacanya.
//
// --- SUB-JUDUL: views::all DAN views::common ---// views::all(r) mengubah range biasa (container) menjadi VIEW. Untuk vector
// lvalue hasilnya ref_view, yaitu "pandangan" langsung ke v tanpa menyalin:
//   auto v1 = std::views::all(data);   // view ke data
//   auto v2 = data | std::views::all;  // sama saja
// Gunanya: memberi titik masuk yang seragam, dan inilah cara resmi memakai
// range yang butuh sebuah view.
// views::common(r) memastikan r adalah "common range", yaitu range yang punya
// begin() dan end() dengan TIPE YANG SAMA (tidak ada sentinel berbeda).
// Kenapa penting? Beberapa iterator hanya bisa jalan pada common range:
//   auto c = std::views::common(v | std::views::filter(pred));
//   static_assert(std::ranges::common_range<decltype(c)>);
// views::common juga mengubah view "single-pass" (mis. filter_view) menjadi
// multi-pass.

// =============================================================================
// BAGIAN 4 - PIPELINE LAZY (MENGHUBUNGKAN VIEW DENGAN OPERATOR |)
// =============================================================================

// --- SUB-JUDUL: OPERATOR | SEBAGAI "PIPA AIR" ---// Nah ini inti Ranges: view bisa DIGABUNG dengan operator | menjadi pipeline.
//       data -> filter -> transform -> take -> hasil
// Contoh lengkap:
//   auto hasil = data
//              | std::views::filter([](int x) { return x > 2; })   // filter
//              | std::views::transform([](int x) { return x * x; }) // transform
//              | std::views::take(3);                              // take
// Secara teknis, "|" di sini adalah operator| (pipe) yang mengambil range
// di kiri dan adaptor di kanan, lalu mengembalikan VIEW BARU. Hasil pipeline
// itu masih berupa view, jadi bisa disambung lagi.
//
// --- SUB-JUDUL: KENAPA HARUS LAZY? (MENGHEMAT WAKTU & MEMORI) ---// Bayangkan pipeline ini dengan cara EAGER (lama):
//   std::vector<int> tmp1, tmp2, tmp3;
//   for (int x : data) if (x > 2) tmp1.push_back(x);
//   for (int x : tmp1) tmp2.push_back(x * x);
//   for (int x : tmp2) if (n++ < 3) tmp3.push_back(x);
// Hasilnya: 3 container tambahan, 3x alokasi memori, semua elemen diproses.
// Dengan LAZY (ranges): TIDAK ADA container tambahan. View cuma nyimpen
// deskripsi. Elemen baru dihitung ON DEMAND - satu per satu, saat dibutuhkan.
// Di pipeline di atas, take(3) berada di paling KANAN, artinya paling AKHIR
// dievaluasi. Maka hanya 3 elemen yang benar-benar dihitung, meskipun data
// berisi ratusan elemen.
// CATATAN: "lazy" berarti perhitungan ditunda. Kapan dihitung? Saat view itu
// DIBAKA (di-iterate), atau saat dipanggil algoritma eager.
// PENTING - LAZY BUKAN BERARTI TANPA EFEK SAMPING: kalau predicate/funsimu
// mencetak ke layar, cetakan itu baru muncul saat view dibaca. Urutan
// pencetakan mengikuti urutan pipeline. Kita buktikan ini di LATIHAN 4.
//
// --- SUB-JUDUL: MASALAH KLASIK - VIEW BERGANTUNG UMUR DATA ---// PERINGATAN KERAS: view yang punya "pandangan" ke container menJADI INVALID
// kalau container itu dihapus atau di-reallocate (resize) SEBELUM view dipakai:
//   std::vector<int> v{1,2,3};
//   auto vw = v | std::views::filter(pred);
//   v.push_back(4);        // BISA menyebabkan reallocasi
//   for (int x : vw) {}    // view bisa jadi salah / data rusak
// Solusi aman: pakai std::ranges::owning_view (view yang punya salinan data
// sendiri) atau pastikan container hidup lebih lama dari view-nya.

// =============================================================================
// BAGIAN 5 - VIEW LANJUTAN
// =============================================================================

// --- SUB-JUDUL: views::split DAN views::join ---// views::split: memotong string/range berdasarkan delimiter.
//   std::string_view kalimat = "satu dua tiga";
//   auto kata = kalimat | std::views::split(' ');   // -> 3 subrange
//   // kata[0] = "satu", kata[1] = "dua", kata[2] = "tiga"
// views::join: menggabungkan range-of-range jadi satu range datar.
//   std::vector<std::string> v{"satu", "dua", "tiga"};
//   auto gabung = v | std::views::join;   // -> "situdatiga" (tanpa spasi)
// CATATAN: di C++20 std::views::join TIDAK bisa menerima separator. Yang bisa
// menerima separator ("satu dua tiga") adalah std::views::join_with, itu fitur
// C++23 - JANGAN dipakai di file ini.
// Kombinasi klasik: memecah kalimat lalu mengambil setiap kata sebagai string:
//   auto kata = kalimat | std::views::split(' ')
//                          | std::views::transform([](auto s) {
//                                return std::string(s);
//                            });
//
// --- SUB-JUDUL: views::elements (MENGAMBIL KOLOM DARI TUPLE) ---// Untuk range berisi data bertipe pair / tuple, views::elements<N> mengambil
// elemen ke-N dari setiap elemennya:
//   std::vector<std::pair<int, std::string>> data{{1,"a"}, {2,"b"}};
//   auto kolom = data | std::views::elements<1>;   // -> "a", "b"
// Untuk std::map ada padanannya yang lebih ramah:
//   std::views::keys(m)     // -> kunci (pertama)
//   std::views::values(m)   // -> nilai (kedua)
//
// --- SUB-JUDUL: FITUR C++23 YANG BELUM ADA (JANGAN DIPAKAI!) ---// PENTING BANGET - kalau kamu baca tutorial C++23 di internet, akan jumpa
// view-view ini. Semuanya BELUM ADA di C++20 dan TIDAK BISA dipakai di file ini:
//   std::views::enumerate(r)  -> menghasilkan (index, elemen) BERPAKET
//   std::views::zip(r1, r2)   -> menggabungkan 2 range jadi range of pair
//   std::views::adjacent<2>   -> pasangan elemen berurutan
//   std::views::chunk(n)      -> memecah jadi potongan berisi n elemen
//   std::views::slide(n)      -> window yang bergeser
//   std::views::join_with(s)  -> join dengan string pemisah
//   std::views::stride(n)     -> ambil setiap n-th elemen
// ALTERNATIF kalau benar-benar butuh (semua bisa di C++20):
//   // enumerate -> pakai index manual ATAU ranges::iota
//   std::vector<int> v{10, 20, 30};
//   int idx = 0;
//   auto berindeks = v | std::views::transform([&](int x) {
//                          return std::pair{idx++, x};
//                      });
//   // zip -> pakai std::views::elements pada range of pair
//   // chunk -> pakai views::take + views::drop dalam loop
// Ingat: fondasinya (filter, transform, take, drop, reverse, split, join,
// elements, common, all, iota) sudah ada di C++20 dan itu yang kita pakai.

// =============================================================================
// BAGIAN 6 - PROYEKSI & KE MALASAN
// =============================================================================

// --- SUB-JUDUL: PROYEKSI = "LENS" UNTUK OPERASI PERBANDINGAN ---// Bayangkan kamu mau mengurutkan vector<Pegawai> berdasarkan NAMA.
// CARA LAMA (bikin struct pembanding khusus):
//   struct UrutNama {
//       bool operator()(const Pegawai& a, const Pegawai& b) const {
//           return a.nama < b.nama;
//       }
//   };
//   std::sort(v.begin(), v.end(), UrutNama{});
// CARA RANGES (pakai proyeksi):
//   std::ranges::sort(v, {}, &Pegawai::nama);
//                                          ^^^^^^^^^^^^^^
//                                          PROYEKSI: fungsi yang mengubah
//                                          tiap elemen jadi "kunci" yang
//                                          dibandingkan
// More lengkap, dengan comparator descending:
//   std::ranges::sort(v, std::ranges::greater{}, &Pegawai::gaji);
// Kata kuncinya: comparator TIDAK lagi menerima Pegawai, tapi menerima hasil
// proyeksi (yaitu std::string untuk &Pegawai::nama).
// Proyeksi juga dipakai oleh count_if:
//   std::ranges::count_if(v, [](const Pegawai& p) { return p.umur > 30; });
//   // atau dengan proyeksi:
//   std::ranges::count_if(v, [](int u) { return u > 30; }, &Pegawai::umur);
// Dan view transform bisa memakai member pointer sebagai proyeksi:
//   auto nama = v | std::views::transform(&Pegawai::nama);
//
// --- SUB-JUDUL: LAZY vs EAGER - RINGKASAN ---//   EAGER (algoritma klasik)
//     - containers baru dialokasikan, semua elemen diproses sekarang juga
//     - hasil disimpan penuh di memori
//     - contoh: std::vector hasil; ... push_back ...
//   LAZY (views)
//     - tidak ada container baru
//     - elemen dihitung saat dibutuhkan (on demand)
//     - bisa diulang (multi-pass) kalau view-nya multi-pass
//     - hemat memori, dan biasanya lebih cepat
// CATATAN PENTING: std::ranges::sort adalah EAGER (mengubah urutan aslinya),
// sedangkan views::filter adalah LAZY. Dua-duanya boleh disambung:
//   std::ranges::sort(v, {}, &Pegawai::nama);
//   auto tua = v | std::views::filter([](const Pegawai& p){ return p.umur>50; });
// Catatan kecil: view single-pass (misal filter_view) tak boleh dibaca dua kali.

// =============================================================================
// BAGIAN 7 - TABEL PERBANDINGAN & DUKUNGAN COMPILER
// =============================================================================

// --- SUB-JUDUL: TABEL PERBANDINGAN LAMA VS RANGES ---//   OPERASI          | STL LAMA (C++17)            | RANGES (C++20)
//   -----------------+------------------------------+------------------------------
//   Mengurutkan      | std::sort(b, e)              | std::ranges::sort(r)
//   Mencari nilai    | std::find(b, e, x)           | std::ranges::find(r, x)
//   Menghitung       | std::count_if(b, e, p)       | std::ranges::count_if(r, p)
//   Mengubah         | std::transform(b,e,out,f)    | std::ranges::transform(r,out,f)
//   Maksimum         | std::max_element(b, e)       | std::ranges::max_element(r)
//   Filter + ubah    | loop manual / container baru  | r | filter | transform
//   Ambil n pertama  | loop manual                  | r | take(n)
//
// --- SUB-JUDUL: DUKUNGAN COMPILER & LIBRARY ---//   Standar    : C++20 (header <ranges>)
//   Compiler   : g++ 13.2.0 (libstdc++ 13) -> SUDAH mendukung ranges penuh
//   Perintah   : g++ -std=c++20 -Wall -Wextra -o program program.cpp
//   Library lain yang mendukung ranges (C++20):
//     - libc++ 15 dan seterusnya (LLVM/Clang)
//     - MSVC STL (Visual Studio 2022 17.4+)
//   Kalau compiler-mu BELUM mendukung C++20 sama sekali:
//     - pakai -std=c++2b / -std=c++23
//     - atau pakai library range-v3 (header-only) dengan namespace ranges::v3
// CATATAN: views::enumerate dan views::zip tetap TIDAK ADA di C++20 walau
// compiler-mu sudah C++20 penuh. Itu fitur C++23.

// =============================================================================
// MAIN
// =============================================================================
int main() {
    vector<int> data{10, 3, 25, 7, 18, 42, 1, 30, 11, 5};

    // --- 1. SORT DENGAN std::ranges::sort (BUKAN std::sort(begin, end)) ---    std::cout << "=== LATIHAN 1: std::ranges::sort vs std::sort ===\n";
    vector<int> a = data;
    ranges::sort(a);
    cout << "  ranges::sort  : "; cetakRange(a); cout << "\n";
    vector<int> b = data;
    ranges::sort(b, ranges::greater{});
    cout << "  sort menurun  : "; cetakRange(b); cout << "\n";

    // --- 2. FIND / COUNT_IF / ACCUMULATE DARI NAMESPACE std::ranges ---    std::cout << "\n=== LATIHAN 2: Algoritma ranges (find/count_if/accumulate) ===\n";
    auto it = ranges::find(data, 25);
    if (it != data.end())
        cout << "  find(25) ketemu di indeks: " << (it - data.begin()) << "\n";
    cout << "  count_if (>10) : "
              << ranges::count_if(data, [](int x) { return x > 10; }) << "\n";
    cout << "  accumulate     : "
              << accumulate(data.begin(), data.end(), 0) << "\n";
    cout << "  max_element    : " << *ranges::max_element(data) << "\n";
    vector<int> kelipatan(10);
    ranges::transform(data, kelipatan.begin(), [](int x) { return x * 2; });
    cout << "  transform x2   : "; cetakRange(kelipatan); cout << "\n";

    // --- 3. VIEWS DASAR: filter, transform, take, drop, reverse ---    std::cout << "\n=== LATIHAN 3: Views dasar ===\n";
    auto genap = data | views::filter([](int x) { return x % 2 == 0; });
    cout << "  filter genap   : "; cetakRange(genap); cout << "\n";
    auto kali10 = data | views::transform([](int x) { return x * 10; });
    cout << "  transform x10  : "; cetakRange(kali10); cout << "\n";
    auto tiga = data | views::take(3);
    cout << "  take(3)        : "; cetakRange(tiga); cout << "\n";
    auto buang2 = data | views::drop(2);
    cout << "  drop(2)        : "; cetakRange(buang2); cout << "\n";
    auto kebalik = data | views::reverse;
    cout << "  reverse        : "; cetakRange(kebalik); cout << "\n";

    // --- 4. PIPELINE LAZY - BUKTIKAN TIDAK ADA DATA YANG DISIMPAN ---    std::cout << "\n=== LATIHAN 4: Pipeline lazy (data->filter->transform->take) ===\n";
    auto pipeline = data
                  | views::filter([](int x) {
                        cout << "    filter   : " << x << "\n";
                        return x % 2 == 0;
                    })
                  | views::transform([](int x) {
                        cout << "    transform: " << x << "\n";
                        return x * 10;
                    })
                  | views::take(3);
    cout << "  view sudah dibuat, belum ada elemen yang diproses.\n";
    cout << "  sekarang view dibaca:\n";
    cout << "  hasil          : ";
    for (int x : pipeline) cout << x << " ";
    cout << "\n  (data asli punya 10 elemen, tapi tak semua diproses)\n";

    // --- 5. VIEW LANJUTAN: split, join, elements ---    std::cout << "\n=== LATIHAN 5: split / join / elements ===\n";
    string_view kalimat = "satu dua tiga empat";
    auto kata = kalimat | views::split(' ');
    cout << "  split(' ')     : ";
    for (auto bagian : kata) {
        cout << "[";
        for (char c : bagian) cout << c;
        cout << "] ";
    }
    cout << "\n";
    vector<string> potongan{"satu", "dua", "tiga"};
    auto gabung = potongan | views::join;
    cout << "  join           : ";
    for (char c : gabung) cout << c;
    cout << "\n";
    vector<pair<int, string>> pasangan{{1, "andi"}, {2, "budi"}};
    auto kolom = pasangan | views::elements<1>;
    cout << "  elements<1>    : "; cetakRange(kolom); cout << "\n";
    map<string, int> umur{{"andi", 25}, {"budi", 31}};
    cout << "  keys(map)      : ";
    cetakRange(umur | views::keys);
    cout << "\n";

    // --- 6. PROYEKSI: sort & count_if berdasarkan member ---    std::cout << "\n=== LATIHAN 6: Proyeksi (sort/count_if/transform) ===\n";
    vector<Pegawai> tim{
        {"Andi",  30, 5000000},
        {"Budi",  45, 7000000},
        {"Citra", 28, 4500000},
        {"Dewi",  52, 9000000}
    };
    ranges::sort(tim, {}, &Pegawai::nama);
    cout << "  sort by nama   : ";
    for (const auto& p : tim) cout << p.nama << " ";
    cout << "\n";
    ranges::sort(tim, ranges::greater{}, &Pegawai::gaji);
    cout << "  sort by gaji   : ";
    for (const auto& p : tim)
        cout << p.nama << "(" << fixed << setprecision(0)
                  << p.gaji << ") ";
    cout << "\n";
    cout << "  count_if umur>30: "
              << ranges::count_if(tim, [](int u) { return u > 30; },
                                       &Pegawai::umur) << "\n";
    auto namaPegawai = tim | views::transform(&Pegawai::nama);
    cout << "  transform proyeksi: "; cetakRange(namaPegawai); cout << "\n";

    // --- 7. VIEWS::ALL, views::common, DAN IOTA ---    std::cout << "\n=== LATIHAN 7: views::all, views::common, views::iota ===\n";
    auto semua = views::all(data);
    cout << "  views::all     : "; cetakRange(semua); cout << "\n";
    auto umum = views::common(data | views::filter(
                                          [](int x) { return x % 3 == 0; }));
    cout << "  views::common  : "; cetakRange(umum); cout << "\n";
    auto deret = views::iota(1, 11);
    cout << "  iota(1,11)     : "; cetakRange(deret); cout << "\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ubah pipeline LATIHAN 4 supaya urutannya take(3) -> filter -> transform
//      (take paling kiri). Bandingkan jumlah cetakan: apakah lebih banyak
//      elemen yang diproses? Jelaskan kenapa posisi take di pipeline penting.
//   2. Buat struct "Produk" {nama, harga, stok} lalu gunakan
//      std::ranges::sort dengan proyeksi &Produk::harga, dan filter dengan
//      std::views::filter untuk produk yang stoknya > 0.
//   3. Pecah sebuah paragraf panjang dengan views::split(' '), lalu hitung
//      kata yang panjangnya lebih dari 4 huruf memakai views::filter + transform.
//   4. Bangun pipeline "laporan": dari vector<Pegawai> saring yang gaji di atas
//      5 juta, ambil 3 orang dengan take(3), lalu ubah nama jadi huruf besar
//      (transform + toUpper manual). Cetak hasilnya.
//   5. Tulis fungsi template printSemua(R&& r) yang bisa menerima vector biasa
//      maupun view, lalu panggil dengan data mentah, hasil filter, dan hasil
//      pipeline take(3).
//   6. Bandingkan eager vs lazy: buat versi manual (loop + vector baru) dari
//      pipeline filter->transform->take, lalu periksa apakah container tambahan
//      benar-benar dialokasikan. Jelaskan bedanya di catatan.
//   7. Karena enumerate/zip belum ada di C++20, buat fungsi sendiri
//      indexedView(range) yang mengembalikan range of pair<index, nilai> lalu
//      pakai untuk mencetak nomor urut alongside isi vector.
// =============================================================================
