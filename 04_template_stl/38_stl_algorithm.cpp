// =============================================================================
// MATERI 38 - STL ALGORITHM (ALGORITMA PUSTAKA STANDARD)
// =============================================================================
//
// ALGORITMA STL bekerja pada ITERATOR, bukan pada container secara langsung.
// Karena itu algoritma yang sama bisa dipakai untuk vector, array, list, dll.
//
// KELOMPOK ALGORITMA UTAMA:
//
//   1. PENCARIAN   : find, find_if, search, count, count_if
//   2. PENGURUTAN  : sort, stable_sort, partial_sort, nth_element
//   3. PERUBAHAN   : copy, move, transform, replace, fill, generate
//   4. REMOVAL     : remove, remove_if, unique
//   5. MERGING     : merge, inplace_merge
//   6. NUMERIK     : accumulate, reduce, partial_sum, iota
//   7. OPERASI SET : set_union, set_intersection, set_difference
//
// CATATAN PENTING:
//
//   - remove() TIDAK menghapus elemen! Dia hanya memindahkan elemen yang
//     memenuhi kriteria ke bagian akhir, lalu mengembalikan iterator baru.
//     HARUS dikombinasikan dengan erase() (erase-remove idiom).
//
//   - Algorithms TIDAK bisa mengubah UKURAN container.
//   - sort() butuh random access iterator (vector, array, deque) - tidak
//     bisa untuk std::list.
//   - Lambda adalah cara paling umum untuk menulis predicate.
//
// =============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <numeric>
#include <functional>   // untuk std::greater, std::plus
#include <map>          // untuk std::map
#include <random>       // untuk std::shuffle

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// ---------------------------------------------------------------------------
// STRUKTUR UNTUK CONTOH
// ---------------------------------------------------------------------------
struct Pegawai {
    string nama;
    int usia;
    double gaji;
    string departemen;

    void tampilkan() const {
        cout << "  " << nama << " (" << usia << " th) "
                  << departemen << " - Rp " << gaji << "\n";
    }
};

int main() {
    // -------------------------------------------------------------------------
    // 1. ALGORITMA PENCARIAN
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Pencarian ===\n";
    vector<int> angka = {10, 25, 30, 45, 50, 60, 75};

    auto found = find(angka.begin(), angka.end(), 45);
    if (found != angka.end()) {
        cout << "  find(45) -> indeks " << distance(angka.begin(), found)
                  << "\n";
    }

    // find_if dengan lambda
    auto foundIf = find_if(angka.begin(), angka.end(),
                                [](int x) { return x > 50; });
    cout << "  find_if(x > 50) -> ";
    if (foundIf != angka.end()) cout << *foundIf << "\n";

    // count & count_if
    cout << "  count(30)        : " << count(angka.begin(), angka.end(), 30) << "\n";
    cout << "  count_if(>40)    : "
              << count_if(angka.begin(), angka.end(),
                               [](int x) { return x > 40; }) << "\n";

    // -------------------------------------------------------------------------
    // 2. ALGORITMA PENGURUTAN
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Pengurutan ===\n";
    vector<int> urut = {5, 2, 9, 1, 7, 3, 8};

    sort(urut.begin(), urut.end());
    cout << "  sort ascend  : ";
    for (int x : urut) cout << x << " ";

    sort(urut.begin(), urut.end(), greater<int>());
    cout << "\n  sort descend : ";
    for (int x : urut) cout << x << " ";

    // sort dengan lambda (kriteria khusus)
    sort(urut.begin(), urut.end(), [](int a, int b) { return a % 2 < b % 2; });
    cout << "\n  sort by genap : ";
    for (int x : urut) cout << x << " ";

    // stable_sort dengan comparator struct
    vector<Pegawai> tim = {
        {"Andi", 25, 5000000, "IT"},
        {"Budi", 30, 7000000, "IT"},
        {"Citra", 22, 4500000, "HR"},
        {"Dewi", 28, 6500000, "Finance"}
    };

    sort(tim.begin(), tim.end(),
              [](const Pegawai& a, const Pegawai& b) { return a.usia < b.usia; });
    cout << "\n  Tim urut usia:\n";
    for (const auto& p : tim) p.tampilkan();

    // partial_sort - hanya 3 teratas yang diurutkan
    vector<int> partially(urut);
    partial_sort(partially.begin(), partially.begin() + 3, partially.end());
    cout << "  partial_sort 3 teratas: ";
    for (int i = 0; i < 3; i++) cout << partially[i] << " ";
    cout << "\n";

    // -------------------------------------------------------------------------
    // 3. ALGORITMA PERUBAHAN
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Perubahan ===\n";
    vector<int> ubah = {1, 2, 3, 4, 5, 6};

    fill(ubah.begin(), ubah.end(), 0);
    cout << "  fill(0)       : ";
    for (int x : ubah) cout << x << " ";

    generate(ubah.begin(), ubah.end(), []() {
        static int counter = 0;
        return (counter += 10);
    });
    cout << "\n  generate      : ";
    for (int x : ubah) cout << x << " ";

    // transform: ubah setiap elemen
    vector<int> hasil(ubah.size());
    transform(ubah.begin(), ubah.end(), hasil.begin(),
                   [](int x) { return x * 2; });
    cout << "\n  transform(*2) : ";
    for (int x : hasil) cout << x << " ";

    // replace_if
    replace_if(hasil.begin(), hasil.end(),
                    [](int x) { return x > 50; }, -1);
    cout << "\n  replace_if(>50 -> -1): ";
    for (int x : hasil) cout << x << " ";

    // -------------------------------------------------------------------------
    // 4. ALGORITMA REMOVAL (ERASE-REMOVE IDIOM)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Removal ===\n";
    vector<int> hapus = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // BENAR: remove_if + erase
    vector<int> benar = hapus;
    benar.erase(remove_if(benar.begin(), benar.end(),
                                [](int x) { return x % 3 == 0; }),
                benar.end());
    cout << "  remove_if(kali 3) + erase : ";
    for (int x : benar) cout << x << " ";

    // SALAH: remove_if saja (tidak menghapus, hanya memindahkan)
    vector<int> salah = hapus;
    remove_if(salah.begin(), salah.end(),
                   [](int x) { return x % 3 == 0; });
    cout << "\n  remove_if saja (SALAH)   : ";
    for (int x : salah) cout << x << " ";
    cout << " (masih " << salah.size() << " elemen!)\n";

    // unique (setelah sort)
    vector<int> duplikat = {1, 1, 2, 2, 3, 3, 3, 4};
    duplikat.erase(unique(duplikat.begin(), duplikat.end()), duplikat.end());
    cout << "  unique + erase          : ";
    for (int x : duplikat) cout << x << " ";
    cout << "\n";

    // -------------------------------------------------------------------------
    // 5. ALGORITMA NUMERIK
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Algoritma numerik ===\n";
    vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    cout << "  accumulate (sum)   : " << accumulate(nums.begin(), nums.end(), 0) << "\n";
    cout << "  accumulate (prod)  : "
              << accumulate(nums.begin(), nums.end(), 1, multiplies<int>()) << "\n";

    vector<int> kumulatif(nums.size());
    partial_sum(nums.begin(), nums.end(), kumulatif.begin());
    cout << "  partial_sum        : ";
    for (int x : kumulatif) cout << x << " ";

    // Variabel lokal bernama iota MENUTUPI std::iota. Karena itu panggilan
    // algoritmanya tetap ditulis std::iota agar tidak dianggap memanggil vector.
    vector<int> iota(10);
    std::iota(iota.begin(), iota.end(), 1);
    cout << "\n  iota (1..10)        : ";
    for (int x : iota) cout << x << " ";
    cout << "\n";

    // -------------------------------------------------------------------------
    // 6. MERGING & COPYING
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Merge & copy ===\n";
    vector<int> a = {1, 3, 5, 7};
    vector<int> b = {2, 4, 6, 8};
    vector<int> hasilMerge(a.size() + b.size());

    merge(a.begin(), a.end(), b.begin(), b.end(), hasilMerge.begin());
    cout << "  merge : ";
    for (int x : hasilMerge) cout << x << " ";

    // copy_if
    vector<int> genap;
    copy_if(nums.begin(), nums.end(), back_inserter(genap),
                 [](int x) { return x % 2 == 0; });
    cout << "\n  copy_if (genap) : ";
    for (int x : genap) cout << x << " ";
    cout << "\n";

    // -------------------------------------------------------------------------
    // 7. SHUFFLE (menggunakan random engine)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Shuffle ===\n";
    vector<int> acak = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    random_device rd;
    mt19937 gen(rd());          // seed dari random_device
    shuffle(acak.begin(), acak.end(), gen);
    cout << "  Setelah shuffle : ";
    for (int x : acak) cout << x << " ";
    cout << "\n";

    // -------------------------------------------------------------------------
    // 8. APLIKASI: ANALISIS DATA PEGAWAI
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: Analisis data pegawai ===\n";
    vector<Pegawai> pegawai = {
        {"Andi", 25, 5000000, "IT"},
        {"Budi", 30, 7000000, "IT"},
        {"Citra", 22, 4500000, "HR"},
        {"Dewi", 28, 6500000, "Finance"},
        {"Eko", 35, 9000000, "IT"},
        {"Fajar", 26, 5500000, "HR"}
    };

    // Gaji rata-rata
    double totalGaji = accumulate(
        pegawai.begin(), pegawai.end(), 0.0,
        [](double total, const Pegawai& p) { return total + p.gaji; });
    cout << "  Rata-rata gaji : Rp " << totalGaji / pegawai.size() << "\n";

    // Pegawai dengan gaji di atas rata-rata
    cout << "  Di atas rata-rata:\n";
    for_each(pegawai.begin(), pegawai.end(), [&](const Pegawai& p) {
        if (p.gaji > totalGaji / pegawai.size()) {
            p.tampilkan();
        }
    });

    // Jumlah per departemen
    map<string, int> perDept;
    for (const auto& p : pegawai) {
        perDept[p.departemen]++;
    }
    cout << "  Jumlah per departemen:\n";
    for (const auto& [dept, jumlah] : perDept) {
        cout << "    " << dept << " : " << jumlah << " orang\n";
    }

    // Urutkan berdasarkan gaji descend
    sort(pegawai.begin(), pegawai.end(),
              [](const Pegawai& a, const Pegawai& b) { return a.gaji > b.gaji; });
    cout << "  Ranking gaji:\n";
    int peringkat = 1;
    for (const auto& p : pegawai) {
        cout << "    " << peringkat++ << ". ";
        p.tampilkan();
    }

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Terapkan erase-remove idiom pada vector<Mahasiswa> untuk menghapus
//      mahasiswa dengan IPK di bawah 2.5.
//   2. Gunakan std::sort dengan comparator untuk mengurutkan struct berdasarkan
//      2 kriteria (misal departemen, lalu gaji).
//   3. Gunakan std::partition untuk memisahkan nilai >= 70 dan < 70.
//   4. Gunakan std::any_of, std::all_of, std::none_of dengan lambda.
//   5. Hitung frekuensi huruf pada string dengan std::map + for_each.
//   6. Gunakan std::set_intersection untuk menemukan mahasiswa yang ada di
//      dua kelas.
// =============================================================================
