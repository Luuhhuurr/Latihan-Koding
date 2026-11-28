// =============================================================================
// MATERI 37 - STL MAP, SET, PAIR, DAN UNORDERED CONTAINER
// =============================================================================
//
// STD::MAP<K,V>  : peta ASOSIATIF (key -> value), TERURUTAN berdasarkan key.
//                   Key harus unique, menggunakan pohon RED-BLACK (log n).
//   STD::SET<T>   : himpunan UNIK, TERURUTAN, tanpa duplikat.
//   STD::MULTIMAP : map yang boleh punya key duplikat.
//   STD::MULTISET : set yang boleh punya elemen duplikat.
//   STD::UNORDER_MAP / UNORDER_SET : versi TIDAK terurut (hash table, avg O(1)).
//
// OPERATOR [] PADA MAP:
//   map[k] = v     -> membuat entry baru dengan default value jika belum ada
//   map.at(k)       -> melempar exception jika key tidak ada
//   map.count(k)    -> 0 atau 1 (tidak melempar exception)
//
// PERBEDAAN PENTING map vs unordered_map:
//   | Aspek          | map             | unordered_map    |
//   |----------------|-----------------|------------------|
//   | Urutan         | terurut (key)   | tidak terurut    |
//   | Performa akses | O(log n)        | O(1) rata-rata   |
//   | Memori         | lebih besar     | lebih kecil      |
//   | Iterator       | stabil          | bisa tidak stabil|
//
// =============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <utility>     // untuk std::pair
#include <iterator>    // untuk std::inserter
#include <stdexcept>   // untuk std::out_of_range

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// ---------------------------------------------------------------------------
// STRUKTUR UNTUK CONTOH MAP
// ---------------------------------------------------------------------------
struct Produk {
    string nama;
    int stok;
    double harga;

    void tampilkan() const {
        cout << "  " << nama << " | stok: " << stok
                  << " | harga: Rp " << harga << "\n";
    }
};

int main() {
    // -------------------------------------------------------------------------
    // 1. STD::PAIR - pasangan key-value
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: std::pair ===\n";
    pair<string, int> pasangan = {"Andi", 85};
    cout << "  first  : " << pasangan.first << "\n";
    cout << "  second : " << pasangan.second << "\n";

    pasangan.second = 90;
    cout << "  setelah diubah: " << pasangan.second << "\n";

    // Structured binding (C++17)
    auto [nama, nilai] = pasangan;
    cout << "  structured binding -> nama=" << nama
              << ", nilai=" << nilai << "\n";

    // -------------------------------------------------------------------------
    // 2. STD::MAP DASAR
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: std::map ===\n";
    map<string, int> nilaiMurid;
    nilaiMurid["Andi"] = 85;
    nilaiMurid["Budi"] = 90;
    nilaiMurid["Citra"] = 78;
    nilaiMurid["Andi"] = 88;         // update (tidak duplikat!)

    cout << "  Data (terurut otomatis):\n";
    for (const auto& [nama, nilai] : nilaiMurid) {
        cout << "    " << nama << " -> " << nilai << "\n";
    }

    cout << "  Nilai Andi : " << nilaiMurid["Andi"] << "\n";
    cout << "  count(Dewi): " << nilaiMurid.count("Dewi") << "\n";
    cout << "  size()     : " << nilaiMurid.size() << "\n";

    // Menghapus
    nilaiMurid.erase("Citra");
    cout << "  Setelah erase('Citra'), size: " << nilaiMurid.size() << "\n";

    // Mengganti seluruh isi
    nilaiMurid.clear();
    cout << "  Setelah clear(), size: " << nilaiMurid.size() << "\n";

    // -------------------------------------------------------------------------
    // 3. MAP DENGAN ITERASI DAN OPERASI PENCARIAN
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Pencarian di map ===\n";
    map<int, string> namaMurid = {
        {101, "Andi"}, {102, "Budi"}, {103, "Citra"}, {104, "Dewi"}
    };

    cout << "  Cari NIM 103:\n";
    auto cari = namaMurid.find(103);
    if (cari != namaMurid.end()) {
        cout << "    Ditemukan: " << cari->second << "\n";
    } else {
        cout << "    Tidak ditemukan\n";
    }

    cout << "  Cari NIM 999: ";
    if (namaMurid.find(999) == namaMurid.end()) {
        cout << "tidak ditemukan\n";
    }

    // lower_bound & upper_bound
    cout << "\n  Semua NIM >= 102:\n";
    for (auto it = namaMurid.lower_bound(102); it != namaMurid.end(); ++it) {
        cout << "    " << it->first << " = " << it->second << "\n";
    }

    // -------------------------------------------------------------------------
    // 4. MAP DENGAN STRUCT SEBAGAI VALUE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Map dengan struct ===\n";
    map<string, Produk> gudang;
    gudang["Baju"] = {"Kemeja Pria", 25, 150000};
    gudang["Sepatu"] = {"Shoes Formal", 10, 350000};
    gudang["Topi"] = {"Baseball Cap", 50, 75000};

    cout << "  Isi gudang:\n";
    for (const auto& [key, produk] : gudang) {
        cout << "  [" << key << "] ";
        produk.tampilkan();
    }

    // Menghapus item yang stoknya habis
    for (auto it = gudang.begin(); it != gudang.end();) {
        if (it->second.stok == 0) {
            it = gudang.erase(it);
        } else {
            ++it;
        }
    }

    // -------------------------------------------------------------------------
    // 5. MAP DENGAN KEY INT (COUNTER)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Map sebagai counter ===\n";
    vector<string> kata = {"apel", "jeruk", "apel", "mangga", "jeruk", "apel"};
    map<string, int> frekuensi;

    for (const auto& k : kata) {
        frekuensi[k]++;                 // otomatis incremented
    }

    cout << "  Frekuensi kata:\n";
    for (const auto& [k, f] : frekuensi) {
        cout << "    " << k << " : " << f << "\n";
    }

    // -------------------------------------------------------------------------
    // 6. STD::SET
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: std::set ===\n";
    set<int> himpunan = {5, 3, 8, 1, 5, 3, 9};
    cout << "  Set (otomatis unik & terurut): ";
    for (int x : himpunan) cout << x << " ";

    cout << "\n  count(5)    : " << himpunan.count(5) << "\n";
    cout << "  count(100)  : " << himpunan.count(100) << "\n";
    cout << "  size()      : " << himpunan.size() << "\n";

    himpunan.insert(7);
    himpunan.erase(3);
    cout << "  Setelah insert(7) & erase(3): ";
    for (int x : himpunan) cout << x << " ";

    // Operasi himpunan
    set<int> setA = {1, 2, 3, 4, 5};
    set<int> setB = {4, 5, 6, 7};

    cout << "\n\n  Gabungan (A ∪ B) : ";
    set<int> union_ = setA;
    union_.insert(setB.begin(), setB.end());
    for (int x : union_) cout << x << " ";

    cout << "\n  Irisan (A ∩ B)   : ";
    set<int> irisan;
    set_intersection(setA.begin(), setA.end(), setB.begin(), setB.end(),
                          inserter(irisan, irisan.begin()));
    for (int x : irisan) cout << x << " ";

    cout << "\n  Selisih (A - B)   : ";
    set<int> selisih;
    set_difference(setA.begin(), setA.end(), setB.begin(), setB.end(),
                        inserter(selisih, selisih.begin()));
    for (int x : selisih) cout << x << " ";
    cout << "\n";

    // -------------------------------------------------------------------------
    // 7. STD::MULTISET & MULTIMAP
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: multiset & multimap ===\n";
    multiset<int> multi = {1, 2, 2, 3, 3, 3};
    cout << "  Multiset (bisa duplikat): ";
    for (int x : multi) cout << x << " ";
    cout << "\n  count(3) : " << multi.count(3) << "\n";

    multimap<string, int> multiMap;
    multiMap.emplace("Andi", 85);
    multiMap.emplace("Andi", 90);
    multiMap.emplace("Budi", 75);

    cout << "  Multimap:\n";
    for (const auto& [nama, nilai] : multiMap) {
        cout << "    " << nama << " -> " << nilai << "\n";
    }
    auto range = multiMap.equal_range("Andi");
    cout << "  Semua nilai Andi: ";
    for (auto it = range.first; it != range.second; ++it) cout << it->second << " ";
    cout << "\n";

    // -------------------------------------------------------------------------
    // 8. UNORDER_MAP & UNORDER_SET
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: unordered_map & unordered_set ===\n";
    unordered_map<string, int> hashNilai;
    hashNilai["Andi"] = 85;
    hashNilai["Budi"] = 90;
    hashNilai["Citra"] = 78;

    cout << "  unordered_map (urutan acak):\n";
    for (const auto& [nama, nilai] : hashNilai) {
        cout << "    " << nama << " -> " << nilai << "\n";
    }

    unordered_set<int> hashSet = {5, 3, 8, 1, 5};
    cout << "  unordered_set: ";
    for (int x : hashSet) cout << x << " ";
    cout << "\n  size (duplikat hilang): " << hashSet.size() << "\n";

    // -------------------------------------------------------------------------
    // 9. MAP DENGAN NILAI DEFAULT & PENGAMBILAN AMAN
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 9: Nilai default & akses aman ===\n";
    map<string, int> nilaiDefault;

    // operator [] membuat entry dengan nilai 0 jika belum ada
    cout << "  Sebelum: size=" << nilaiDefault.size() << "\n";
    int& ref = nilaiDefault["TidakAda"];
    cout << "  Nilai 'TidakAda' : " << ref << " (default 0)\n";
    cout << "  Setelah: size=" << nilaiDefault.size() << "\n";

    ref = 100;      // mengubah lewat referensi
    cout << "  Setelah ref=100 : " << nilaiDefault["TidakAda"] << "\n";

    // .at() melempar exception jika tidak ada
    try {
        int x = nilaiDefault.at("PastiTidakAda");
        cout << x << "\n";
    } catch (const out_of_range& e) {
        cout << "  .at() error: " << e.what() << "\n";
    }

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Buat "Sistem Nilai Mahasiswa" dengan map<string, double> -
//      input, update, hapus, cari nilai tertinggi & terendah.
//   2. Buat map<string, vector<string>> untuk menyimpan grup & anggota.
//   3. Gunakan set untuk menemukan duplikat dari vector.
//   4. Implementasikan autocomplete sederhana dengan map<string, vector<string>>.
//   5. Bandingkan performa map vs unordered_map untuk 100.000 lookup.
//   6. Buat nested map: map<string, map<string, double>> untuk nilai per
//      kelas per mata pelajaran.
// =============================================================================
