// =============================================================================
// MATERI 44 - MOVE SEMANTICS & PERFECT FORWARDING (C++11)
// =============================================================================
//
// MASALAH: sebelum C++11, setiap "copy" objek mahal (deep copy semua member).
//
// SOLUSI MOVE SEMANTICS: objek bisa di-"pindahkan" (dipindah kepemilikannya)
//                        tanpa menyalin data. Yang dipindah hanya POINTER/handle.
//
// 3 KATEGORI NILAI:
//
//   | Kategori        | Contoh                   | Birth | Death |
//   |-----------------|--------------------------|-------|-------|
//   | lvalue          | variabel biasa          | copy  | -     |
//   | rvalue          | literal, hasil fungsi    | move  | -     |
//   | prvalue         | (rvalue)                 |       |       |
//
// BENTUK KODE:
//
//   T&      x = obj;              // lvalue reference
//   const T& x = obj;             // const lvalue reference
//   T&&     x = std::move(obj);   // rvalue reference
//
// ATURAN:
//
//   1. std::move(obj) mengubah obj menjadi "rvalue" (HANYA CAST, bukan
//      benar-benar memindahkan). Move terjadi di constructor/assignment.
//
//   2. MOVE CONSTRUCTOR : T(T&& other)
//      MOVE ASSIGNMENT  : T& operator=(T&& other)
//
//   3. RULE OF ZERO / THREE / FIVE
//      - Rule of Zero : tidak manage memory manual (pakai string/vector)
//      - Rule of Three: + destructor, copy ctor, copy assignment
//      - Rule of Five : + move ctor, move assignment
//
//   4. Copy constructor dipanggil untuk LVALUE, move constructor untuk RVALUE.
//
//   5. std::move TIDAK bisa dipakai pada objek const.
//
// PERFECT FORWARDING (std::forward):
//   -(template <typename T> void f(T&& arg)) dengan forwarding reference
//   - meneruskan argumen dengan KATEGORI NILAI yang benar (lvalue tetap
//     lvalue, rvalue tetap rvalue)
//
// =============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <utility>       // untuk std::move, std::forward
#include <type_traits>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// ---------------------------------------------------------------------------
// CLASS YANG MENGGUNAKAN MOVE SEMANTICS
// ---------------------------------------------------------------------------
class Buffer {
private:
    string nama;
    int* data;
    size_t ukuran;

public:
    // Constructor biasa
    explicit Buffer(const string& n, size_t u)
        : nama(n), data(new int[u]), ukuran(u) {
        cout << "    [Ctor]    Buffer '" << nama << "' dibuat ("
                  << ukuran << " elemen)\n";
    }

    // COPY CONSTRUCTOR - menyalin data (mahal)
    Buffer(const Buffer& other)
        : nama(other.nama + " (copy)"), data(new int[other.ukuran]),
          ukuran(other.ukuran) {
        cout << "    [Copy]    Buffer '" << nama << "' disalin\n";
    }

    // MOVE CONSTRUCTOR - pindah pointer, tidak menyalin data (murah)
    Buffer(Buffer&& other) noexcept
        : nama(move(other.nama)), data(other.data), ukuran(other.ukuran) {
        other.data = nullptr;       // sumber jadi tidak punya data lagi
        other.ukuran = 0;
        cout << "    [Move]    Buffer '" << nama << "' dipindahkan\n";
    }

    // COPY ASSIGNMENT
    Buffer& operator=(const Buffer& other) {
        if (this != &other) {
            cout << "    [Copy=]   Buffer disalin\n";
            delete[] data;
            nama = other.nama + " (copy)";
            ukuran = other.ukuran;
            data = new int[ukuran];
        }
        return *this;
    }

    // MOVE ASSIGNMENT
    Buffer& operator=(Buffer&& other) noexcept {
        if (this != &other) {
            cout << "    [Move=]   Buffer dipindahkan\n";
            delete[] data;
            nama = move(other.nama);
            data = other.data;
            ukuran = other.ukuran;
            other.data = nullptr;
            other.ukuran = 0;
        }
        return *this;
    }

    // Destructor
    ~Buffer() {
        cout << "    [Dtor]    Buffer '" << nama << "' dihapus\n";
        delete[] data;
    }

    void tampilkan() const {
        cout << "    Buffer '" << nama << "' ukuran=" << ukuran
                  << " ptr=" << (data ? "valid" : "null") << "\n";
    }

    size_t getUkuran() const { return ukuran; }
    bool valid() const { return data != nullptr; }
};

// ---------------------------------------------------------------------------
// FUNGSI YANG MEMAKE COPY VS MOVE
// ---------------------------------------------------------------------------
Buffer fungsiCopy(Buffer b) {       // parameter di-copy
    cout << "    (dalam fungsiCopy)\n";
    return b;                        // bisa di-copy ATAU move (NRVO/move)
}

Buffer fungsiMove(Buffer&& b) {     // parameter di-move
    cout << "    (dalam fungsiMove)\n";
    return b;
}

// ---------------------------------------------------------------------------
// PERFECT FORWARDING
// ---------------------------------------------------------------------------
void tampilkanNilai(const string& s) {
    cout << "    tampilkanNilai dipanggil dengan: " << s << "\n";
}

// Overload untuk RVALUE. Kalau argumen diteruskan dengan std::forward,
//compiler memilih overload ini. Kalau tidak, yang terpilih adalah versi const&.
void tampilkanNilai(string&& s) {
    cout << "    tampilkanNilai dipanggil sebagai RVALUE: " << s << "\n";
}

// Versi dengan perfect forwarding
// std::forward<T>(arg) meneruskan argumen dengan KATEGORI NILAI yang sama
// seperti aslinya: lvalue tetap lvalue, rvalue tetap rvalue.
template <typename T>
void forwardKe(T&& arg) {
    cout << "    forwardKe: ";
    tampilkanNilai(forward<T>(arg));
}

// Fungsi biasa tanpa perfect forwarding
// Di sini argumen SELALU diperlakukan sebagai lvalue, apa pun aslinya.
// CATATAN: std::forward<T>(arg) harus diteruskan ke fungsi lain, bukan
// dipanggil sendiri - hasilnya harus dipakai.
template <typename T>
void biasaKe(T&& arg) {
    cout << "    biasaKe: ";
    tampilkanNilai(arg);
}

// ---------------------------------------------------------------------------
// DEMONSTRASI MOVE DENGAN STD::VECTOR
// ---------------------------------------------------------------------------
void demoVectorMove() {
    cout << "  Vector dengan push_back vs emplace_back:\n";

    vector<string> v1;
    v1.push_back("hello");
    v1.push_back(string("world"));

    vector<string> v2;
    v2.emplace_back("hello");

    cout << "    v1 size = " << v1.size() << ", v2 size = " << v2.size() << "\n";
}

int main() {
    // -------------------------------------------------------------------------
    // 1. LVALUE vs RVALUE
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: lvalue vs rvalue ===\n";
    Buffer b1("Data1", 100);

    Buffer b2 = b1;                    // LVALUE -> COPY constructor
    cout << "  (setelah copy) b2: "; b2.tampilkan();

    Buffer b3 = move(b1);         // RVALUE -> MOVE constructor
    cout << "  (setelah move) b3: "; b3.tampilkan();
    cout << "  (setelah move) b1: "; b1.tampilkan();
    cout << "  -> b1 kosong, b3 punya data (tidak ada copy)\n";

    // -------------------------------------------------------------------------
    // 2. MOVE ASSIGNMENT
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Move assignment ===\n";
    Buffer b4("Data4", 50);
    Buffer b5("Data5", 200);

    b4 = move(b5);
    cout << "  (setelah b4 = move(b5)) b4: "; b4.tampilkan();
    cout << "  (setelah b4 = move(b5)) b5: "; b5.tampilkan();

    // -------------------------------------------------------------------------
    // 3. FUNGSI DENGAN COPY VS MOVE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Fungsi copy vs move ===\n";
    cout << "  Panggil fungsiCopy:\n";
    Buffer hasilCopy = fungsiCopy(Buffer("Argumen", 1000));
    cout << "  Panggil fungsiMove:\n";
    Buffer hasilMove = fungsiMove(Buffer("Argumen", 1000));

    // -------------------------------------------------------------------------
    // 4. PERFECT FORWARDING
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Perfect forwarding ===\n";
    string lvalue = "Saya lvalue";

    cout << "  --- lvalue ---\n";
    forwardKe(lvalue);
    cout << "  --- rvalue ---\n";
    forwardKe(string("Saya rvalue"));

    // Tanpa perfect forwarding, argumen rvalue SELALU jadi lvalue, jadi
    // overload yang terpilih adalah versi const& (bukan versi rvalue).
    cout << "\n  --- TANPA perfect forwarding (biasaKe) ---\n";
    cout << "  --- lvalue ---\n";
    biasaKe(lvalue);
    cout << "  --- rvalue ---\n";
    biasaKe(string("Saya rvalue"));

    // -------------------------------------------------------------------------
    // 5. std::move PADA STRING (MENGHINDARI COPY)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: std::move pada string ===\n";
    string s1 = "Kalimat yang panjang sekali untuk testing";
    string s2 = move(s1);
    cout << "  s2 = " << s2 << "\n";
    cout << "  s1 setelah move = \"" << s1 << "\" (kosong / tidak dijamin)\n";

    // -------------------------------------------------------------------------
    // 6. VECTOR DAN MOVE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Vector & move ===\n";
    demoVectorMove();

    // -------------------------------------------------------------------------
    // 7. TYPE TRAITS UNTUK MENDETEKSI KATEGORI NILAI
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Type traits ===\n";
    cout << "  is_lvalue_reference<int>     : "
              << is_lvalue_reference<int>::value << "\n";
    cout << "  is_rvalue_reference<int>     : "
              << is_rvalue_reference<int>::value << "\n";
    cout << "  is_move_constructible<Buffer>: "
              << is_move_constructible<Buffer>::value << "\n";
    cout << "  is_copy_constructible<Buffer>: "
              << is_copy_constructible<Buffer>::value << "\n";

    // -------------------------------------------------------------------------
    // 8. std::move TIDAK BOLEH PADA CONST OBJECT
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: std::move pada objek const ===\n";
    const Buffer konstat("Const", 10);
    cout << "  Objek const tidak bisa di-move (compiler menolak)\n";
    // Buffer x = std::move(konstat);    // ERROR: const tidak bisa di-move
    konstat.tampilkan();

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ubah class Buffer agar memakai std::vector<int> -> Rule of Zero, semua
//      move/copy constructor & destructor bisa dihapus.
//   2. Tulis fungsi `void terimaRvalue(Widget&& w)` dan demonstrasikan bedanya
//      dengan `void terimaLvalue(Widget w)`.
//   3. Implementasikan Rule of Five lengkap pada class yang mengelola file
//      (FILE* atau resource pointer).
//   4. Tulis class dengan move constructor yang MANAGGI copy assignment-nya
//      secara eksplisit (delete copy, keep move).
//   5. Gunakan std::forward dalam wrapper function generik.
//   6. Jelaskan kapan std::move SEBAIKNYA dihindari (mis. pada argumen fungsi
//      yang hanya membaca).
// =============================================================================
