// =============================================================================
// MATERI 28 - CONSTRUCTOR, DESTRUCTOR, DAN ATURAN LIFECYCLE OBJEK
// =============================================================================
//
// LIFECYCLE OBJEK C++:
//
//   1. ALokasi memori       : new (atau di stack)
//   2. Constructor         : inisialisasi member (urutan: base -> member -> body)
//   3. OBJEK DIPAKAI       : program berjalan normal
//   4. Destructor          : pembersihan (urutan: body derived -> member -> base)
//   5. Dealokasi memori    : delete (atau otomatis jika di stack)
//
// JENIS CONSTRUCTOR:
//
//   1. Default constructor        : Player() {}
//   2. Parameterized constructor  : Player(int hp, int mp)
//   3. Copy constructor           : Player(const Player& other)
//   4. Move constructor (C++11)   : Player(Player&& other)
//   5. Delegating constructor    : Player() : Player(100, 50) {}
//   6. Destructor                 : ~Player()
//
// INITIALIZER LIST (init list) - WAJIB dipakai untuk member yang punya
// constructor sendiri atau member reference/const:
//
//   Player::Player(int hp) : health(hp), mana(50) { ... }
//   ^^^^^^^^^^^^^^^^^^  ^^^^^^^^^^^^^^  <- init list
//
// ATURAN PENTING:
//
//   - Member SELALU diinisialisasi SEBELUM body constructor berjalan
//   - Inisialisasi member mengikuti URUTAN DEKLARASI, bukan urutan di init list
//   - Copy constructor & copy assignment DIJADIKAN OTOMATIS oleh compiler
//     (mendapat shallow copy - masalah untuk pointer!)
//   - Destructor dipanggil OTOMATIS saat objek dihapus (stack) atau delete (heap)
//
// RULE OF THREE / FIVE (penting untuk class yang mengelola resource):
//
//   - Rule of Three: destructor + copy ctor + copy assignment
//   - Rule of Five  : + move ctor + move assignment
//
// =============================================================================

#include <iostream>
#include <string>
#include <memory>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// 1. CLASS DENGAN SELURUH JENIS CONSTRUCTOR
// =============================================================================
class Player {
private:
    string nama;
    int health;
    int mana;
    int* exp;                 // pointer ke resource dinamis (butuh aturan 3/5)
    static int jumlahPemain;

public:
    // --- DEFAULT CONSTRUCTOR ---
    Player() : nama("Tanpa Nama"), health(100), mana(50), exp(new int(0)) {
        jumlahPemain++;
        cout << "  [Ctor Default] " << nama << " dibuat\n";
    }

    // --- PARAMETERIZED CONSTRUCTOR ---
    Player(const string& n, int h, int m)
        : nama(n), health(h), mana(m), exp(new int(0)) {
        jumlahPemain++;
        cout << "  [Ctor Param] " << nama << " dibuat (HP:" << health
                  << " MP:" << mana << ")\n";
    }

    // --- DELEGATING CONSTRUCTOR (C++11) ---
    Player(const string& n) : Player(n, 100, 50) {
        cout << "  [Ctor Delegasi] untuk " << nama << "\n";
    }

    // --- COPY CONSTRUCTOR ---
    Player(const Player& other)
        : nama(other.nama + " (salinan)"),
          health(other.health),
          mana(other.mana),
          exp(new int(*other.exp)) {      // DEEP COPY (penting!)
        jumlahPemain++;
        cout << "  [Copy Ctor] " << nama << " dibuat\n";
    }

    // --- MOVE CONSTRUCTOR (C++11) ---
    Player(Player&& other) noexcept
        : nama(move(other.nama)),
          health(other.health),
          mana(other.mana),
          exp(other.exp) {
        other.exp = nullptr;              // Transfer ownership
        jumlahPemain++;
        cout << "  [Move Ctor] " << nama << " dipindahkan\n";
    }

    // --- DESTRUCTOR ---
    ~Player() {
        cout << "  [Dtor] " << nama << " dihapus\n";
        delete exp;      // WAJIB: lepas memori dinamis
        exp = nullptr;
        jumlahPemain--;
    }

    // --- COPY ASSIGNMENT OPERATOR ---
    Player& operator=(const Player& other) {
        if (this != &other) {             // cek diri sendiri!
            nama = other.nama;
            health = other.health;
            mana = other.mana;
            delete exp;
            exp = new int(*other.exp);
            cout << "  [Copy Assign] data disalin ke " << nama << "\n";
        }
        return *this;                     // return *this agar bisa dirantai
    }

    // --- GETTER ---
    const string& getNama() const { return nama; }
    int getHealth() const { return health; }
    int getMana() const { return mana; }
    int getExp() const { return *exp; }

    // --- SETTER ---
    void setNama(const string& n) { nama = n; }
    void tambahExp(int jumlah) { *exp += jumlah; }
    void heal(int jumlah) {
        health = (health + jumlah > 100) ? 100 : health + jumlah;
    }

    void tampilkan() const {
        cout << "  " << nama << " | HP: " << health
                  << " | MP: " << mana << " | EXP: " << *exp << "\n";
    }

    static int getJumlahPemain() {
        return jumlahPemain;
    }
};

int Player::jumlahPemain = 0;

// =============================================================================
// 2. URUTAN INISIALISASI (base -> member -> body constructor)
// =============================================================================
class IndukUrutan {
public:
    IndukUrutan() {
        cout << "    [Body] Constructor Induk\n";
    }
};

// CATATAN: compiler issuing warning -Wreorder untuk class ini. Itu MEMANG
// bagian dari materi ini (kita sengaja menulis init list-nya terbalik agar
// terlihat efeknya). Supaya file ini tetap kompilasi tanpa warning, kita redam
// warning-nya HANYA di sekitar class ini - di tempat lain warning tetap
// muncul kalau ada.
//
// Pragmanya harus membungkus SELURUH class, karena GCC melaporkan warning
// di baris deklarasi member, bukan di baris konstruktor.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreorder"

class TurunanUrutan : public IndukUrutan {
private:
    int member1;
    int member2;

public:
    // Perhatikan: member2 didahulukan di init list, tapi member1 yang
    // diinisialisasi DULUAN karena urutan deklarasinya lebih awal
    TurunanUrutan() : member2(200), member1(100) {
        cout << "    [Body] Constructor Turunan (member1=" << member1
                  << ", member2=" << member2 << ")\n";
    }
};

#pragma GCC diagnostic pop

// =============================================================================
// 3. RAII - RESOURCE ACQUISITION IS INITIALIZATION
//    (konsep paling penting di C++ modern)
// =============================================================================
class FileHandle {
private:
    string namaFile;
    bool terbuka;

public:
    explicit FileHandle(const string& n) : namaFile(n), terbuka(true) {
        cout << "  [RAII] Membuka file: " << namaFile << "\n";
    }

    ~FileHandle() {
        if (terbuka) {
            cout << "  [RAII] Menutup file: " << namaFile << "\n";
        }
    }

    void baca() const {
        cout << "  [RAII] Membaca file " << namaFile << "\n";
    }
};

// =============================================================================
// 4. SMART POINTER SEBAGAI CONTOH RAII OTOMATIS
// =============================================================================
class Resource {
private:
    string id;

public:
    explicit Resource(const string& i) : id(i) {
        cout << "  [SmartPtr] Resource " << id << " dibuat\n";
    }
    ~Resource() {
        cout << "  [SmartPtr] Resource " << id << " dihapus\n";
    }
};

int main() {
    // -------------------------------------------------------------------------
    // 1. JENIS CONSTRUCTOR
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Jenis constructor ===\n";

    Player p1;                                  // default constructor
    Player p2("Andi", 80, 30);                  // parameterized constructor
    Player p3("Budi");                          // delegating constructor

    cout << "\nStatus awal:\n";
    p1.tampilkan();
    p2.tampilkan();
    p3.tampilkan();

    // -------------------------------------------------------------------------
    // 2. COPY CONSTRUCTOR (deep copy)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Copy constructor ===\n";
    Player asli("Citra", 100, 50);
    asli.tambahExp(250);
    asli.tampilkan();

    Player salinan = asli;          // memanggil copy constructor
    salinan.tambahExp(100);
    cout << "  Setelah salinan dapat EXP 100:\n";
    asli.tampilkan();
    salinan.tampilkan();
    cout << "  (EXP asli TIDAK berubah -> deep copy berhasil)\n";

    // -------------------------------------------------------------------------
    // 3. COPY ASSIGNMENT
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Copy assignment ===\n";
    Player tujuan("Temp", 50, 10);
    tujuan = asli;                   // copy assignment
    tujuan.tampilkan();

    // -------------------------------------------------------------------------
    // 4. MOVE CONSTRUCTOR (C++11)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Move constructor ===\n";
    Player sumber("Eko", 90, 40);
    sumber.tambahExp(500);
    sumber.tampilkan();

    Player hasil = move(sumber);   // memindahkan, bukan menyalin
    hasil.tampilkan();
    cout << "  Move = tidak menggandakan memori, ownership dipindah\n";

    // -------------------------------------------------------------------------
    // 5. URUTAN KONSTRUKTOR & DESTRUKTOR
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Urutan lifecycle ===\n";
    {
        Player dalam("Lokal", 100, 50);
        cout << "  Objek dibuat di dalam blok\n";
    }   // destructor dipanggil OTOMATIS di sini
    cout << "  Objek dihapus saat keluar blok\n";

    cout << "\n  Urutan inisialisasi class dengan inheritance:\n";
    TurunanUrutan turunan;

    // -------------------------------------------------------------------------
    // 6. DESTRUCTOR UNTUK OBJEK DINAMIS (new / delete)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: new & delete ===\n";
    Player* ptrPemain = new Player("Dinamis", 120, 60);
    ptrPemain->tampilkan();
    delete ptrPemain;                    // destructor dipanggil di sini

    // Cara yang lebih aman & modern:
    cout << "\n  Dengan unique_ptr (otomatis):\n";
    unique_ptr<Player> ptrOtomatis = make_unique<Player>("Otomatis", 100, 50);
    ptrOtomatis->tampilkan();
    // tidak perlu delete - dibersihkan otomatis saat keluar scope

    // -------------------------------------------------------------------------
    // 7. RAII
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: RAII ===\n";
    {
        FileHandle file("data.txt");
        file.baca();
        cout << "  Melakukan pekerjaan lain...\n";
        // file ditutup otomatis walau program error / keluar lebih awal
    }

    // -------------------------------------------------------------------------
    // 8. STATIC COUNTER
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: Static counter ===\n";
    cout << "  Jumlah pemain hidup : " << Player::getJumlahPemain() << "\n";

    // -------------------------------------------------------------------------
    // 9. SMART POINTER MEMBATASI SALINAN
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 9: unique_ptr = objek TIDAK bisa disalin ===\n";
    auto ptrResource = make_unique<Resource>("R-001");
    cout << "  Resource aktif\n";
    // auto ptrLain = ptrResource;     // ERROR: unique_ptr tidak bisa disalin

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ubah Player::exp dari int* menjadi std::vector<int> dan hapus
//      copy/move constructor manual (compiler akan generates otomatis).
//   2. Tambahkan move assignment operator pada Player.
//   3. Jelaskan apa yang terjadi jika copy constructor TIDAK diimplementasikan
//      pada class yang punya int* exp (shallow copy -> double free).
//   4. Buat class Resource dengan constructor yang melempar exception, dan
//      pastikan destructor tetap dipanggil untuk objek yang sudah terlanjur
//      dibuat (exception safety).
//   5. Buat class Matrix yang memakai vector, tidak butuh destructor manual.
//   6. Tulis destructor yang mengurutkan pesan: "dibuat" lalu "dihapus" untuk
//      3 objek yang dibuat berurutan.
// =============================================================================
