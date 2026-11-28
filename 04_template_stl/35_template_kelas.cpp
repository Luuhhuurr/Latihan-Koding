// =============================================================================
// MATERI 35 - TEMPLATE CLASS (GENERIC CLASS)
// =============================================================================
//
// TEMPLATE CLASS = class yang bekerja dengan beberapa tipe data. Contoh paling
//                  umum: std::vector<T>, std::map<K,V>, std::stack<T>.
//
// BENTUK DASAR:
//
//   template <typename T>
//   class NamaKelas {
//   private:
//       T data;
//   public:
//       NamaKelas();
//       void setData(const T& d);
//       T getData() const;
//   };
//
// PENGGUNAAN:
//
//   Stack<int> s1;
//   Stack<string> s2;
//   Stack<Mahasiswa> s3;
//
// CATATAN PENTING:
//
//   - Method di dalam template class di-deklarasi SEPENUHNYA di dalam class
//     (tidak bisa dipecah ke file .cpp dengan mudah - harus pakai explicit
//     instantiation, lihat bagian bawah)
//
//   - Semua methodANGATtemplate di dalam class akan di-generate untuk setiap
//     tipe yang dipakai (bisa membengkak jika implementasinya besar)
//
//   - Specialization: template<> class NamaKelas<TipeKhusus> { ... }
//
//   - Explicit instantiation: template class Stack<int>;  (mempercepat compile)
//
// CONTOH CLASS YANG AKAN DIBUAT:
//   1. Stack<T>    - struktur data LIFO
//   2. Pair<T,U>   - pasangan nilai
//   3. Array<T,N>  - array dengan ukuran compile-time
//
// =============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <utility>      // untuk std::swap

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// 1. TEMPLATE CLASS STACK (LIFO)
// =============================================================================
template <typename T>
class Stack {
private:
    vector<T> data;

public:
    // Push: menambah elemen ke atas
    void push(const T& nilai) {
        data.push_back(nilai);
    }

    // Pop: mengambil elemen teratas
    T pop() {
        if (data.empty()) {
            throw out_of_range("Stack kosong! Tidak bisa pop.");
        }
        T nilai = data.back();
        data.pop_back();
        return nilai;
    }

    // Melihat elemen teratas tanpa menghapus
    const T& top() const {
        if (data.empty()) {
            throw out_of_range("Stack kosong! Tidak ada top.");
        }
        return data.back();
    }

    bool kosong() const {
        return data.empty();
    }

    size_t ukuran() const {
        return data.size();
    }

    void tampilkan() const {
        cout << "  Stack (atas -> bawah): ";
        for (auto it = data.rbegin(); it != data.rend(); ++it) {
            cout << *it << " ";
        }
        cout << "\n";
    }

    // Clear semua isi
    void bersihkan() {
        data.clear();
    }
};

// =============================================================================
// 2. TEMPLATE CLASS DENGAN DUA PARAMETER (PAIR)
// =============================================================================
template <typename T, typename U>
class Pair {
private:
    T first;
    U second;

public:
    Pair(const T& f, const U& s) : first(f), second(s) {}

    T getFirst() const { return first; }
    U getSecond() const { return second; }

    void setFirst(const T& f) { first = f; }
    void setSecond(const U& s) { second = s; }

    void tampilkan() const {
        cout << "  (" << first << ", " << second << ")\n";
    }

    // Tukar isi kedua elemen
    void tukar() {
        swap(first, second);
    }
};

// =============================================================================
// 3. TEMPLATE CLASS DENGAN PARAMETER NON-TYPE (UKURAN FIXED)
// =============================================================================
template <typename T, int UKURAN>
class ArrayFixed {
private:
    T data[UKURAN];
    int jumlah = 0;

public:
    void tambah(const T& nilai) {
        if (jumlah >= UKURAN) {
            cout << "  [Penuh] Array sudah penuh (" << UKURAN << ")\n";
            return;
        }
        data[jumlah++] = nilai;
    }

    T ambil(int indeks) const {
        if (indeks < 0 || indeks >= jumlah) {
            throw out_of_range("Indeks di luar jangkauan!");
        }
        return data[indeks];
    }

    int ukuran() const { return jumlah; }
    int kapasitas() const { return UKURAN; }

    void tampilkan() const {
        cout << "  Array [";
        for (int i = 0; i < jumlah; i++) {
            cout << data[i] << " ";
        }
        cout << "]\n";
    }
};

// =============================================================================
// 4. TEMPLATE CLASS DENGAN MULTIPLE PARAMETER + DEFAULT
// =============================================================================
template <typename T, typename U = int>
class Pasangan {
private:
    T nilai1;
    U nilai2;

public:
    Pasangan(const T& a, const U& b = U{}) : nilai1(a), nilai2(b) {}

    void tampilkan() const {
        cout << "  [" << nilai1 << " | " << nilai2 << "]\n";
    }
};

// =============================================================================
// 5. TEMPLATE CLASS DENGAN METHOD TEMPLATE (nested template)
// =============================================================================
template <typename T>
class Gudang {
private:
    vector<T> items;

public:
    void tambah(const T& item) {
        items.push_back(item);
    }

    // Method template: punya tipe parameter sendiri
    template <typename U>
    bool ada(const U& cari) const {
        for (const auto& item : items) {
            if (item == cari) {
                return true;
            }
        }
        return false;
    }

    template <typename U>
    int hitung(const U& cari) const {
        int jml = 0;
        for (const auto& item : items) {
            if (item == cari) jml++;
        }
        return jml;
    }

    size_t ukuran() const { return items.size(); }

    void tampilkan() const {
        cout << "  Gudang: ";
        for (const auto& i : items) cout << i << " ";
        cout << "\n";
    }
};

// =============================================================================
// 6. SPECIALIZATION TEMPLATE
//    Untuk tipe tertentu, gunakan implementasi yang KHUSUS
// =============================================================================
template <typename T>
class Printer {
public:
    static void cetak(const T& nilai) {
        cout << "  [Umum] " << nilai << "\n";
    }
};

// Specialization untuk bool
template <>
class Printer<bool> {
public:
    static void cetak(const bool& nilai) {
        cout << "  [Khusus bool] " << (nilai ? "BENAR" : "SALAH") << "\n";
    }
};

// Specialization untuk string
template <>
class Printer<string> {
public:
    static void cetak(const string& nilai) {
        cout << "  [Khusus string] \"" << nilai << "\" (panjang "
                  << nilai.length() << ")\n";
    }
};

// =============================================================================
// 7. TEMPLATE CLASS UNTUK OPERASI MATEMATIKA
// =============================================================================
template <typename T>
class Kalkulator {
private:
    T nilai;

public:
    explicit Kalkulator(T n = T{}) : nilai(n) {}

    T tambah(T lain) const { return nilai + lain; }
    T kurang(T lain) const { return nilai - lain; }
    T kali(T lain) const { return nilai * lain; }
    T bagi(T lain) const {
        if (lain == T{}) {
            throw domain_error("Pembagian dengan nol tidak diperbolehkan!");
        }
        return nilai / lain;
    }

    T getNilai() const { return nilai; }
    void setNilai(T n) { nilai = n; }
};

// =============================================================================
// 8. EXPLICIT INSTANTIATION (untuk mempercepat kompilasi)
// =============================================================================
template <typename T>
void cetakUmum(const T& nilai) {
    cout << "  [Instantiate] " << nilai << "\n";
}

// Paksa compiler membuat versi untuk int dan string di tempat ini
template void cetakUmum<int>(const int&);
template void cetakUmum<string>(const string&);

int main() {
    // -------------------------------------------------------------------------
    // 1. TEMPLATE CLASS STACK
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Stack<T> ===\n";

    Stack<int> stackInt;
    stackInt.push(10);
    stackInt.push(20);
    stackInt.push(30);
    stackInt.tampilkan();
    cout << "  Ukuran : " << stackInt.ukuran() << "\n";
    cout << "  Top    : " << stackInt.top() << "\n";
    cout << "  Pop    : " << stackInt.pop() << "\n";
    cout << "  Ukuran setelah pop : " << stackInt.ukuran() << "\n";

    // Stack dengan tipe berbeda
    Stack<string> stackStr;
    stackStr.push("halo");
    stackStr.push("dunia");
    stackStr.tampilkan();
    cout << "  Pop    : " << stackStr.pop() << "\n";

    // -------------------------------------------------------------------------
    // 2. STACK DENGAN EXCEPTION
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Exception pada stack kosong ===\n";
    Stack<int> stackKosong;
    try {
        stackKosong.pop();
    } catch (const out_of_range& e) {
        cout <<  "  Tertangkap: " << e.what() << "\n";
    }

    // -------------------------------------------------------------------------
    // 3. TEMPLATE CLASS PAIR
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Pair<T,U> ===\n";
    Pair<string, int> pasangan("Nilai", 85);
    pasangan.tampilkan();

    pasangan.setFirst("IPK");
    pasangan.setSecond(3.75);
    pasangan.tampilkan();

    // Pair<int,int> untuk yang-homogen
    Pair<int, int> koordinat(10, 20);
    koordinat.tampilkan();

    // -------------------------------------------------------------------------
    // 4. TEMPLATE CLASS DENGAN UKURAN FIXED
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: ArrayFixed<T,N> ===\n";
    ArrayFixed<int, 5> arrayAngka;
    arrayAngka.tambah(1);
    arrayAngka.tambah(2);
    arrayAngka.tambah(3);
    arrayAngka.tampilkan();
    cout << "  Ukuran/kapasitas : " << arrayAngka.ukuran() << "/"
              << arrayAngka.kapasitas() << "\n";

    // Bukti ukuran benar-benar compile-time
    ArrayFixed<char, 4> arrayHuruf;
    arrayHuruf.tambah('a');
    arrayHuruf.tambah('b');
    arrayHuruf.tampilkan();

    // -------------------------------------------------------------------------
    // 5. MULTIPLE PARAMETER + DEFAULT
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Pasangan<T,U=int> ===\n";
    Pasangan<string> pasanganDefault("Tanpa tipe kedua");
    pasanganDefault.tampilkan();

    Pasangan<string, double> pasanganLengkap("IPK", 3.75);
    pasanganLengkap.tampilkan();

    // -------------------------------------------------------------------------
    // 6. NESTED TEMPLATE (method template)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Method template di dalam class ===\n";
    Gudang<string> gudang;
    gudang.tambah("Buku");
    gudang.tambah("Pensil");
    gudang.tambah("Buku");
    gudang.tampilkan();
    cout << "  Ada 'Buku'?    : " << (gudang.ada("Buku") ? "ya" : "tidak") << "\n";
    cout << "  Jumlah 'Buku' : " << gudang.hitung("Buku") << "\n";
    cout << "  Ada 'Papan'?   : " << (gudang.ada("Papan") ? "ya" : "tidak") << "\n";

    // -------------------------------------------------------------------------
    // 7. SPECIALIZATION
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Template specialization ===\n";
    Printer<int>::cetak(42);
    Printer<double>::cetak(3.14);
    Printer<bool>::cetak(true);
    Printer<string>::cetak("Halo dunia");

    // -------------------------------------------------------------------------
    // 8. KALKULATOR TEMPLATE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: Kalkulator<T> ===\n";
    Kalkulator<double> kalk(10.0);
    cout << "  10.0 + 5 = " << kalk.tambah(5.0) << "\n";
    cout << "  10.0 - 5 = " << kalk.kurang(5.0) << "\n";
    cout << "  10.0 * 5 = " << kalk.kali(5.0) << "\n";
    cout << "  10.0 / 5 = " << kalk.bagi(5.0) << "\n";

    try {
        kalk.bagi(0.0);
    } catch (const domain_error& e) {
        cout << "  Error: " << e.what() << "\n";
    }

    Kalkulator<int> kalkInt(20);
    cout << "  20 / 4 = " << kalkInt.bagi(4) << "\n";

    // -------------------------------------------------------------------------
    // 9. EXPLICIT INSTANTIATION
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 9: Explicit instantiation ===\n";
    cetakUmum(123);
    cetakUmum(string("otomatis di-instantiate"));

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Buat template class "Queue<T>" (FIFO) dengan operasi enqueue/dequeue.
//   2. Buat template class "Vector2D<T>" yang menyimpan 2 komponen generik.
//   3. Buat template class "Matrix<T, R, C>" dengan operasi +, -, dan *.
//   4. Buat template class "SmartPtr<T>" sederhana dengan reference counting.
//   5. Buat template class "Singleton<T>" (hanya 1 instance, pakai static).
//   6. Pisahkan template class ke file .hpp + .cpp dan gunakan explicit
//      instantiation di file .cpp (pola yang dipakai library besar).
// =============================================================================
