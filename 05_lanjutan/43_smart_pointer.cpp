// =============================================================================
// MATERI 43 - SMART POINTER (unique_ptr, shared_ptr, weak_ptr)
// =============================================================================
//
// MASALAH RAW POINTER:
//
//   int* p = new int(10);
//   delete p;      <-- kalau lupa delete -> MEMORY LEAK
//   p = nullptr;   <-- kalau lupa nullptr -> DANGLING POINTER
//
// SMART POINTER = class yang otomatis mengelola memori (RAII).
//
//   | Smart Pointer | Kepemilikan         | Copy? | Use Case               |
//   |---------------|---------------------|-------|------------------------|
//   | unique_ptr<T> | EKSLUSIF (1x)       | tidak | Default pilihan        |
//   | shared_ptr<T> | BERSAMA (banyak)     | ya    | Data di-share antar obj|
//   | weak_ptr<T>   | Observer (tidak ADA) | ya    | Menghindari cycle      |
//
// CARA MEMBUAT:
//
//   std::unique_ptr<int> p1 = std::make_unique<int>(10);   // C++14+ (REKOMENDASI)
//   std::unique_ptr<int> p2(new int(10));                  // C++11
//
//   std::shared_ptr<int> s1 = std::make_shared<int>(10);   // REKOMENDASI
//   std::shared_ptr<int> s2 = s1;                          // copy = shared
//
// CATATAN PENTING:
//
//   1. PREFERENSIKAN unique_ptr. Pakai shared_ptr HANYA jika benar-benar
//      perlu kepemilikan bersama.
//
//   2. SHARED OWNERSHIP CYCLE:
//
//        struct A { std::shared_ptr<B> b; };
//        struct B { std::shared_ptr<A> a; };
//        -> a->b->a->... tak berujung, objek TIDAK PERNAH dihapus!
//
//      SOLUSI: gunakan weak_ptr untuk salah satu sisi.
//
//   3. std::make_unique / make_shared LEBIH EFEKTIFEN karena hanya 1
//      alokasi memori (objek + control block untuk shared_ptr).
//
//   4. Ingat aturan Rule of Zero: kalau tidak managing memory manual,
//      compiler akan generate destructor & copy dengan benar.
//
// =============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <memory>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// ---------------------------------------------------------------------------
// CLASS SEDERHANA UNTUK DEMONSTRASI
// ---------------------------------------------------------------------------
class Sumber {
private:
    string nama;
    int* data;         // resource dinamis (meng necessitates destructor manual)

public:
    explicit Sumber(const string& n) : nama(n), data(new int[100]) {
        cout << "  [Ctor] Sumber '" << nama << "' dibuat\n";
    }

    ~Sumber() {
        cout << "  [Dtor] Sumber '" << nama << "' dihapus\n";
        delete[] data;
    }

    // Copy constructor (deep copy) - dibutuhkan karena ada raw pointer
    Sumber(const Sumber& other) : nama(other.nama + " (copy)"), data(new int[100]) {
        cout << "  [Copy Ctor] Sumber '" << nama << "' dibuat\n";
    }

    const string& getNama() const { return nama; }
};

// ---------------------------------------------------------------------------
// DEMONSTRASI SHARED OWNERSHIP CYCLE
// ---------------------------------------------------------------------------
class NodeA;

class NodeB {
public:
    shared_ptr<NodeA> ptrA;    // shared -> menyebabkan cycle!
    ~NodeB() {
        cout << "  [Dtor] NodeB dihapus\n";
    }
};

class NodeA {
public:
    shared_ptr<NodeB> ptrB;    // shared -> cycle dengan NodeB
    ~NodeA() {
        cout << "  [Dtor] NodeA dihapus\n";
    }
};

// Versi yang benar (menggunakan weak_ptr)
class NodeBAman;

class NodeAman {
public:
    shared_ptr<NodeBAman> ptrB;
    ~NodeAman() {
        cout << "  [Dtor] NodeAman dihapus\n";
    }
};

class NodeBAman {
public:
    weak_ptr<NodeAman> ptrA;   // weak -> tidak menyebabkan cycle
    ~NodeBAman() {
        cout << "  [Dtor] NodeBAman dihapus\n";
    }
};

// ---------------------------------------------------------------------------
// CUSTOM DELETER
// ---------------------------------------------------------------------------
struct DeleterArray {
    void operator()(int* p) const {
        cout << "  [Deleter] Melepas array\n";
        delete[] p;
    }
};

// Deklarasi fungsi di depan main
void pakaiResource(unique_ptr<Sumber> ptr);

int main() {
    // -------------------------------------------------------------------------
    // 1. UNIQUE_PTR - PEMILIKAN EKSLUSIF
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: unique_ptr ===\n";
    {
        unique_ptr<int> p1 = make_unique<int>(42);
        cout << "  Nilai      : " << *p1 << "\n";
        cout << "  Alamat mem : " << p1.get() << "\n";

        *p1 = 100;
        cout << "  Setelah diubah: " << *p1 << "\n";

        // Memindahkan kepemilikan ke pointer lain
        unique_ptr<int> p2 = move(p1);
        cout << "  Setelah move: p2 = " << *p2
                  << ", p1 = " << (p1 == nullptr ? "nullptr" : "masih ada")
                  << "\n";

        // p1.reset();                  // hapus objek (opsional)
        cout << "  Tidak perlu delete - destructor dipanggil otomatis\n";
    }
    cout << "  (objek dihapus otomatis saat keluar scope)\n";

    // unique_ptr TIDAK bisa di-copy
    // std::unique_ptr<int> p3 = p2;    // ERROR: tidak bisa di-copy

    // -------------------------------------------------------------------------
    // 2. UNIQUE_PTR DENGAN CLASS
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: unique_ptr dengan class ===\n";
    {
        auto ptrSumber = make_unique<Sumber>("Database");
        cout << "  Nama: " << ptrSumber->getNama() << "\n";

        // Memindahkan ke fungsi lain (ownership berpindah)
        void pakaiResource(unique_ptr<Sumber> ptr);
        pakaiResource(move(ptrSumber));

        cout << "  Setelah dipindah, ptrSumber = "
                  << (ptrSumber == nullptr ? "nullptr" : "masih ada") << "\n";
    }

    // -------------------------------------------------------------------------
    // 3. SHARED_PTR - PEMILIKAN BERSAMA
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: shared_ptr ===\n";
    {
        auto s1 = make_shared<string>("Data Bersama");
        cout << "  use_count awal  : " << s1.use_count() << "\n";

        {
            auto s2 = s1;                        // copy = shared ownership
            cout << "  use_count setelah copy: " << s1.use_count() << "\n";

            auto s3 = s1;
            cout << "  use_count setelah copy lagi: " << s1.use_count() << "\n";

            *s2 = "Diubah oleh s2";
            cout << "  Nilai (terlihat di semua): " << *s1 << "\n";
        }

        cout << "  use_count setelah scope keluar: " << s1.use_count() << "\n";
    }

    // -------------------------------------------------------------------------
    // 4. SHARED_PTR DENGAN CLASS
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: shared_ptr dengan class ===\n";
    {
        shared_ptr<Sumber> sp1 = make_shared<Sumber>("Konfigurasi");
        shared_ptr<Sumber> sp2 = sp1;

        cout << "  use_count : " << sp1.use_count() << "\n";
        cout << "  Nama sp1  : " << sp1->getNama() << "\n";
        cout << "  Nama sp2  : " << sp2->getNama() << "\n";
    }
    cout << "  (objek dihapus saat semua shared_ptr keluar scope)\n";

    // -------------------------------------------------------------------------
    // 5. WEAK_PTR - MENCEGAH CYCLE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: weak_ptr & shared ownership cycle ===\n";
    {
        cout << "  -- Case 1: shared_ptr cycle (MEMORY LEAK) --\n";
        auto a = make_shared<NodeA>();
        auto b = make_shared<NodeB>();
        a->ptrB = b;
        b->ptrA = a;
        cout << "  use_count NodeA : " << a.use_count() << "\n";
        cout << "  use_count NodeB : " << b.use_count() << "\n";
        // saat keluar scope: a dan b saling memegang -> TIDAK dihapus!
    }
    cout << "  (NodeA & NodeB TIDAK terhapus - memory leak!)\n";

    {
        cout << "\n  -- Case 2: weak_ptr (MASALAH TERATASI) --\n";
        auto a = make_shared<NodeAman>();
        auto b = make_shared<NodeBAman>();
        a->ptrB = b;
        b->ptrA = a;                    // weak_ptr bisa menerima shared_ptr
        cout << "  use_count NodeAman : " << a.use_count() << "\n";
        cout << "  use_count NodeBaman : " << b.use_count() << "\n";

        // Mengakses weak_ptr harus dicek (lock() bisa gagal)
        if (auto ptrA = b->ptrA.lock()) {
            cout << "  NodeAman masih hidup\n";
        }
    }
    cout << "  (keduanya BERHASIL dihapus)\n";

    // -------------------------------------------------------------------------
    // 6. CUSTOM DELETER
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Custom deleter ===\n";
    {
        unique_ptr<int, DeleterArray> ptr(new int[50]);
        cout << "  Array dibuat dengan custom deleter\n";
    }
    cout << "  (deleter dipanggil otomatis)\n";

    // -------------------------------------------------------------------------
    // 7. SMART POINTER DI KONTAINER
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Smart pointer di container ===\n";
    vector<unique_ptr<Sumber>> daftar;
    daftar.push_back(make_unique<Sumber>("Item 1"));
    daftar.push_back(make_unique<Sumber>("Item 2"));
    daftar.push_back(make_unique<Sumber>("Item 3"));

    for (const auto& item : daftar) {
        cout << "  - " << item->getNama() << "\n";
    }
    cout << "  (semua dihapus otomatis saat vector keluar scope)\n";

    // -------------------------------------------------------------------------
    // 8. KEMBALI KE RAWA POINTER (untuk interoperabilitas dengan C API)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: release & reset ===\n";
    unique_ptr<int> p = make_unique<int>(99);
    cout << "  Nilai awal : " << *p << "\n";

    int* mentah = p.release();          // lepas kepemilikan, KEMBALI pointer mentah
    cout << "  Setelah release, p == nullptr : " << (p == nullptr) << "\n";
    cout << "  Pointer mentah masih valid     : " << *mentah << "\n";

    delete mentah;                      // sekarang kita yang responsible
    cout << "  Pointer mentah dihapus manual\n";

    unique_ptr<int> p2 = make_unique<int>(1);
    p2.reset();                         // hapus objek & jadi nullptr
    cout << "  Setelah reset, p2 == nullptr : " << (p2 == nullptr) << "\n";

    return 0;
}

// ---------------------------------------------------------------------------
// Fungsi yang menerima unique_ptr (ownership berpindah ke fungsi)
// ---------------------------------------------------------------------------
void pakaiResource(unique_ptr<Sumber> ptr) {
    cout << "  [Fungsi] Memakai sumber: " << ptr->getNama() << "\n";
    // ptr dihapus otomatis saat fungsi selesai (ownership-nya di sini)
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ubah class Sumber agar memakai std::vector<int> alih-alih int* ->
//      Rule of Zero, tidak perlu destructor manual sama sekali.
//   2. Buat fungsi yang mengembalikan std::unique_ptr<Sumber> (factory function).
//   3. Demonstrasikan use_count() pada shared_ptr di berbagai skenario.
//   4. Buat cache global dengan shared_ptr + weak_ptr (LRU cache sederhana).
//   5. Tulis fungsi yang menerima std::vector<std::unique_ptr<T>>& dan
//      memproses semua elemen secara generik (template).
//   6. Bandingkan ukuran (sizeof) unique_ptr, shared_ptr, dan raw pointer.
// =============================================================================
