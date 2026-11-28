// =============================================================================
// MATERI 36 - STL VECTOR (STD::VECTOR)
// =============================================================================
//
// STD::VECTOR = array dinamis yang ukurannya bisa bertambah/berkurang otomatis.
//                Stored secara BERURUTAN di memori (contiguous).
//
// DEKLARASI:
//   std::vector<int> v;                    // vector kosong
//   std::vector<int> v(5);                 // 5 elemen default (0)
//   std::vector<int> v(5, 100);            // 5 elemen bernilai 100
//   std::vector<int> v{1, 2, 3, 4};        // initializer list
//   std::vector<int> v(l.begin(), l.end());// dari range lain
//
// METHOD PENTING:
//
//   | Kelompok      | Method                                              |
//   |---------------|-----------------------------------------------------|
//   | Kapasitas     | size(), capacity(), resize(), reserve(), shrink_to_fit()|
//   | Akses         | operator[], at(), front(), back(), data()            |
//   | Tambah        | push_back(), emplace_back(), insert()                |
//   | Hapus         | pop_back(), erase(), clear()                         |
//   | Lain-lain     | empty(), swap(), assign(), sort(), reverse(), begin(), end()|
//
// CATATAN PENTING:
//
//   - size() = jumlah elemen SEKARANG
//   - capacity() = jumlah elemen yang bisa ditampung tanpa alokasi baru
//   - push_back() BISA menginvalidasi pointer/iterator (!)
//   - vector<T> adalah NON-COPYABLE kalau T-nya non-copyable
//   - reserve() dipakai saat tahu ukuran akhir -> menghindari realokasi
//
// =============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <numeric>   // untuk std::accumulate
#include <iterator>  // untuk std::distance

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// ---------------------------------------------------------------------------
// STRUKTUR DATA SEDERHANA UNTUK DIISI KE VECTOR
// ---------------------------------------------------------------------------
struct Mahasiswa {
    string nim;
    string nama;
    double ipk;

    void tampilkan() const {
        cout << "  " << nim << " - " << nama << " (IPK: " << ipk << ")\n";
    }
};

int main() {
    // -------------------------------------------------------------------------
    // 1. MEMBUAT VECTOR
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Membuat vector ===\n";

    vector<int> kosong;
    vector<int> limaElemen(5);
    vector<int> limaNilai(5, 100);
    vector<int> initializer{10, 20, 30, 40, 50};
    vector<string> buah = {"Apel", "Jeruk", "Mangga"};

    cout << "  Kosong       : size=" << kosong.size() << "\n";
    cout << "  5 elemen    : ";
    for (int x : limaElemen) cout << x << " ";
    cout << "\n  5 nilai     : ";
    for (int x : limaNilai) cout << x << " ";
    cout << "\n  Initializer : ";
    for (int x : initializer) cout << x << " ";
    cout << "\n  Buah        : ";
    for (const auto& b : buah) cout << b << " ";
    cout << "\n";

    // -------------------------------------------------------------------------
    // 2. MENAMBAHKAN ELEMEN
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Menambah elemen ===\n";
    vector<int> v;

    v.push_back(10);
    v.push_back(20);
    v.emplace_back(30);          // lebih efisien dari push_back
    cout << "  Setelah push: ";
    for (int x : v) cout << x << " ";
    cout << "\n";

    v.insert(v.begin() + 1, 15); // sisipkan di indeks 1
    cout << "  Setelah insert di idx 1: ";
    for (int x : v) cout << x << " ";
    cout << "\n";

    // -------------------------------------------------------------------------
    // 3. UKURAN VS KAPASITAS
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: size vs capacity ===\n";
    vector<int> dyn;
    cout << "  (kosong) size=" << dyn.size()
              << " capacity=" << dyn.capacity() << "\n";
    for (int i = 1; i <= 8; i++) {
        dyn.push_back(i);
        cout << "  push_back(" << i << ") -> size=" << dyn.size()
                  << " capacity=" << dyn.capacity() << "\n";
    }

    // reserve() untuk menghindari realokasi
    cout << "\n  Dengan reserve(100):\n";
    vector<int> direserve;
    direserve.reserve(100);
    cout << "  size=" << direserve.size()
              << " capacity=" << direserve.capacity() << " (tanpa alokasi ulang)\n";

    // resize()
    cout << "\n  Dengan resize:\n";
    vector<int> diresize(3, 7);
    cout << "  awal: "; for (int x : diresize) cout << x << " ";
    diresize.resize(5, 0);
    cout << "\n  setelah resize(5,0): "; for (int x : diresize) cout << x << " ";
    diresize.resize(2);
    cout << "\n  setelah resize(2):   "; for (int x : diresize) cout << x << " ";
    cout << "\n";

    // -------------------------------------------------------------------------
    // 4. AKSES ELEMEN
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Akses elemen ===\n";
    vector<int> data = {10, 20, 30, 40, 50};

    cout << "  data[0]   : " << data[0] << "\n";
    cout << "  front()   : " << data.front() << "\n";
    cout << "  back()    : " << data.back() << "\n";
    cout << "  at(2)     : " << data.at(2) << "\n";

    // data[99]     -> undefined behavior (tidak error, tapi berbahaya)
    // data.at(99)  -> throws std::out_of_range (AMAN)

    // Mengubah elemen
    data[1] = 25;
    cout << "  setelah data[1]=25: ";
    for (int x : data) cout << x << " ";
    cout << "\n";

    // -------------------------------------------------------------------------
    // 5. MENGHAPUS ELEMEN
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Menghapus elemen ===\n";
    vector<int> hapus = {1, 2, 3, 4, 5, 6, 7, 8};

    hapus.pop_back();                       // hapus terakhir
    cout << "  Setelah pop_back    : ";
    for (int x : hapus) cout << x << " ";

    hapus.erase(hapus.begin() + 2);         // hapus indeks 2
    cout << "\n  Setelah erase(idx 2): ";
    for (int x : hapus) cout << x << " ";

    hapus.erase(hapus.begin() + 1, hapus.begin() + 3);  // hapus range
    cout << "\n  Setelah erase(range): ";
    for (int x : hapus) cout << x << " ";

    hapus.clear();
    cout << "\n  Setelah clear       : size=" << hapus.size()
              << " kosong=" << (hapus.empty() ? "ya" : "tidak") << "\n";

    // -------------------------------------------------------------------------
    // 6. ITERASI DENGAN INDEX & ITERATOR
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Iterasi ===\n";
    vector<int> angka = {5, 3, 8, 1, 9, 2};

    cout << "  Dengan index:\n";
    for (size_t i = 0; i < angka.size(); i++) {
        cout << "    [" << i << "] = " << angka[i] << "\n";
    }

    cout << "  Dengan iterator:\n";
    for (auto it = angka.begin(); it != angka.end(); ++it) {
        cout << "    " << *it;
    }
    cout << "\n";

    cout << "  Dengan range-for:\n    ";
    for (int x : angka) cout << x << " ";
    cout << "\n";

    // Menghapus saat iterasi (gunakan erase-remove idiom)
    vector<int> untukHapus = {1, 2, 3, 4, 5, 6};
    untukHapus.erase(remove_if(untukHapus.begin(), untukHapus.end(),
                                    [](int x) { return x % 2 == 0; }),
                     untukHapus.end());
    cout << "  Setelah remove_if(genap): ";
    for (int x : untukHapus) cout << x << " ";
    cout << "\n";

    // -------------------------------------------------------------------------
    // 7. OPERASI PADA VECTOR (fungsi bawaan)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Operasi bawaan vector ===\n";
    vector<int> ops = {5, 3, 8, 1, 9, 2};

    sort(ops.begin(), ops.end());
    cout << "  Setelah sort    : ";
    for (int x : ops) cout << x << " ";

    reverse(ops.begin(), ops.end());
    cout << "\n  Setelah reverse : ";
    for (int x : ops) cout << x << " ";

    cout << "\n  find(8)        : ";
    auto it = find(ops.begin(), ops.end(), 8);
    if (it != ops.end()) {
        cout << "ditemukan di indeks " << distance(ops.begin(), it) << "\n";
    }

    cout << "  count(9)       : " << count(ops.begin(), ops.end(), 9) << "\n";
    cout << "  jumlah         : " << accumulate(ops.begin(), ops.end(), 0) << "\n";
    cout << "  max_element    : " << *max_element(ops.begin(), ops.end()) << "\n";
    cout << "  min_element    : " << *min_element(ops.begin(), ops.end()) << "\n";

    // -------------------------------------------------------------------------
    // 8. VECTOR 2 DIMENSI (VECTOR OF VECTOR)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: Vector 2 dimensi ===\n";
    vector<vector<int>> matriks(3, vector<int>(3, 0));

    for (int baris = 0; baris < 3; baris++) {
        for (int kolom = 0; kolom < 3; kolom++) {
            matriks[baris][kolom] = (baris + 1) * (kolom + 1);
        }
    }

    for (const auto& baris : matriks) {
        cout << "   ";
        for (int x : baris) cout << x << " ";
        cout << "\n";
    }

    // Matriks tidak simetris (3x2)
    vector<vector<int>> takSimetris = {{1, 2}, {3, 4}, {5, 6}};
    cout << "  Matriks 3x2:\n";
    for (const auto& baris : takSimetris) {
        cout << "   ";
        for (int x : baris) cout << x << " ";
        cout << "\n";
    }

    // -------------------------------------------------------------------------
    // 9. VECTOR DENGAN STRUCT
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 9: Vector dengan struct ===\n";
    vector<Mahasiswa> mahasiswa = {
        {"24001", "Andi Pratama", 3.75},
        {"24002", "Budi Santoso", 3.50},
        {"24003", "Citra Lestari", 3.90}
    };

    for (const auto& m : mahasiswa) {
        m.tampilkan();
    }

    // Cari mahasiswa dengan IPK tertinggi
    auto terbaik = max_element(
        mahasiswa.begin(), mahasiswa.end(),
        [](const Mahasiswa& a, const Mahasiswa& b) { return a.ipk < b.ipk; });
    cout << "  IPK tertinggi : " << terbaik->nama << " ("
              << terbaik->ipk << ")\n";

    // -------------------------------------------------------------------------
    // 10. VECTOR OF VECTOR (MENGHINDARI DUPLIKASI DATA)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 10: Copy vector (deep copy manual) ===\n";
    vector<int> asli = {1, 2, 3, 4, 5};
    vector<int> salinan = asli;        // copy (bukan reference)
    salinan[0] = 99;

    cout << "  Asli    : ";
    for (int x : asli) cout << x << " ";
    cout << "\n  Salinan : ";
    for (int x : salinan) cout << x << " ";
    cout << "\n  (asli tidak berubah -> sudah copy, bukan reference)\n";

    // Referensi (bagian dari objek lain)
    vector<int>& referensi = asli;
    referensi[1] = 77;
    cout << "  Setelah referensi[1]=77, asli[1] = " << asli[1] << "\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Buat program "Manajemen Nilai Mahasiswa" dengan vector<Mahasiswa>:
//      - tambahMurid(), hapusMurid(nim), cariMurid(nim), urutkanByNilai()
//   2. Tampilkan perbedaan size() dan capacity() saat push_back berkali-kali.
//   3. Buat matriks 3x3 dan hitung transpose, jumlah diagonal, dan determinant.
//   4. Gunakan vector sebagai stack (push_back/pop_back) dan sebagai queue.
//   5. Bandingkan performa vector dengan array statis untuk 1 juta iterasi.
//   6. Gunakan erase-remove idiom untuk menghapus semua elemen negatif.
// =============================================================================
