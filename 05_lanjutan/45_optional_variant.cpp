// =============================================================================
// MATERI 45 - STD::OPTIONAL, STD::VARIANT, STD::ANY, DAN FITUR C++17/20
// =============================================================================
//
// C++17 MEMPERKENALKAN TIGA TIPE BARU UNTUK MENYIMPAN "NILAI YANG BISA
// TIDAK ADA":
//
//   1. std::optional<T>  : menyimpan SATU nilai ATAU "tidak ada nilai"
//
//   2. std::variant<Ts...> : menyimpan SATU dari BEBERAPA tipe berbeda
//                            (seperti union tapi TIPE-SAFE)
//
//   3. std::any           : menyimpan nilai dari TIPE APAPUN (type-erased)
//
//   4. std::string_view   : "string" yang TIDAK memiliki memory sendiri
//                            (hanya view ke string lain)
//
//   5. std::any / std::variant_addressof
//
// FITUR C++20 LAINNYA:
//   - std::span                 : view ke array/kontainer
//   - concepts                   : constrain template
//   - designated initializers   : Point p{.x = 1, .y = 2}
//   - consteval / constinit
//   - modules
//   - three-way comparison operator <=> (spaceship)
//
// =============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <optional>
#include <variant>
#include <any>
#include <string_view>
#include <map>
#include <memory>
#include <typeinfo>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// ---------------------------------------------------------------------------
// 1. STD::OPTIONAL - nilai yang boleh kosong
// ---------------------------------------------------------------------------
struct Pegawai {
    string nama;
    int usia;

    Pegawai(const string& n, int u) : nama(n), usia(u) {}

    string toString() const {
        return nama + " (" + to_string(usia) + ")";
    }
};

// ---------------------------------------------------------------------------
// 2. STD::VARIANT - beberapa tipe alternatif
// ---------------------------------------------------------------------------
using NilaiMahasiswa = variant<int, double, string, bool>;

// Fungsi helper untuk membaca variant (C++17: std::visit)
string deskripsiNilai(const NilaiMahasiswa& nilai) {
    return visit([](const auto& v) -> string {
        using T = decay_t<decltype(v)>;
        if constexpr (is_same_v<T, int>) {
            return "Integer: " + to_string(v);
        } else if constexpr (is_same_v<T, double>) {
            return "Double: " + to_string(v);
        } else if constexpr (is_same_v<T, string>) {
            return "String: " + v;
        } else {
            return "Boolean: " + string(v ? "true" : "false");
        }
    }, nilai);
}

// ---------------------------------------------------------------------------
// Deklarasi fungsi di depan main
// ---------------------------------------------------------------------------
optional<Pegawai> cariPegawai(const string& nama);
int cariUsia(const vector<Pegawai>& data, const string& nama);
NilaiMahasiswa hitung(const string& operasi, int a, int b);

// ---------------------------------------------------------------------------
// 3. STD::ANY - nilai dari tipe apa pun
// ---------------------------------------------------------------------------
void tampilkanAny(const any& nilai) {
    if (nilai.has_value()) {
        if (nilai.type() == typeid(int)) {
            cout << "    any berisi int: " << any_cast<int>(nilai) << "\n";
        } else if (nilai.type() == typeid(double)) {
            cout << "    any berisi double: " << any_cast<double>(nilai) << "\n";
        } else if (nilai.type() == typeid(string)) {
            cout << "    any berisi string: " << any_cast<string>(nilai) << "\n";
        } else {
            cout << "    any berisi tipe lain\n";
        }
    } else {
        cout << "    any kosong\n";
    }
}

int main() {
    // -------------------------------------------------------------------------
    // 1. STD::OPTIONAL
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: std::optional ===\n";

    optional<int> nilai;                    // kosong
    cout << "  optional kosong -> has_value: " << nilai.has_value() << "\n";

    nilai = 42;
    cout << "  setelah diisi   -> has_value: " << nilai.has_value()
              << ", nilai: " << nilai.value() << "\n";

    nilai.reset();
    cout << "  setelah reset   -> has_value: " << nilai.has_value() << "\n";

    // Mengambil nilai dengan aman
    if (nilai) {
        cout << "  nilai: " << *nilai << "\n";
    } else {
        cout << "  Tidak ada nilai (aman, tidak crash)\n";
    }

    // value_or() - nilai cadangan
    cout << "  value_or(0): " << nilai.value_or(0) << "\n";

    // Fungsi yang mengembalikan optional
    auto budi = cariPegawai("Budi");
    if (budi.has_value()) {
        cout << "  cariPegawai(\"Budi\") -> " << budi->toString() << "\n";
    }

    auto zaki = cariPegawai("Zaki");
    cout << "  cariPegawai(\"Zaki\") -> "
              << (zaki.has_value() ? zaki->toString() : "TIDAK DITEMUKAN") << "\n";

    // -------------------------------------------------------------------------
    // 2. OPTIONAL UNTUK HASIL PENCARIAN (POLA YANG UMUM)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Optional untuk pencarian ===\n";
    vector<Pegawai> daftar = {
        Pegawai("Andi", 25),
        Pegawai("Budi", 30),
        Pegawai("Citra", 22)
    };

    // Versi lama: pakai sentinel value (-1 atau nullptr)
    int cariUsia(const vector<Pegawai>& data, const string& nama);
    cout << "  Usia Budi : " << cariUsia(daftar, "Budi") << "\n";
    cout << "  Usia Zaki : " << cariUsia(daftar, "Zaki") << " (-1 = tidak ada)\n";

    // -------------------------------------------------------------------------
    // 3. STD::VARIANT
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: std::variant ===\n";
    NilaiMahasiswa n1 = 85;
    NilaiMahasiswa n2 = 92.5;
    NilaiMahasiswa n3 = string("A");
    NilaiMahasiswa n4 = true;

    cout << "  " << deskripsiNilai(n1) << "\n";
    cout << "  " << deskripsiNilai(n2) << "\n";
    cout << "  " << deskripsiNilai(n3) << "\n";
    cout << "  " << deskripsiNilai(n4) << "\n";

    // Mengecek indeks tipe aktif
    cout << "  n1 index: " << n1.index() << " (0=int)\n";
    cout << "  n2 index: " << n2.index() << " (1=double)\n";

    // Mengambil dengan std::get (hati-hati: salah tipe = throw)
    cout << "  std::get<int>(n1) = " << get<int>(n1) << "\n";
    cout << "  std::get<double>(n2) = " << get<double>(n2) << "\n";

    // std::get_if (aman, mengembalikan nullptr kalau salah tipe)
    if (auto* p = get_if<string>(&n3)) {
        cout << "  n3 sebagai string: " << *p << "\n";
    }

    // Mengubah tipe
    n1 = string("Sekarang string");
    cout << "  n1 setelah diubah: " << deskripsiNilai(n1) << "\n";

    // -------------------------------------------------------------------------
    // 4. STD::ANY
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: std::any ===\n";
    any a1 = 42;
    any a2 = 3.14;
    any a3 = string("Halo");
    any a4;                       // kosong

    tampilkanAny(a1);
    tampilkanAny(a2);
    tampilkanAny(a3);
    tampilkanAny(a4);

    // any_cast ke tipe yang salah akan throw
    try {
        any a5 = 100;
        string s = any_cast<string>(a5);
        cout << s << "\n";
    } catch (const bad_any_cast& e) {
        cout << "    [bad_any_cast] " << e.what() << "\n";
    }

    // -------------------------------------------------------------------------
    // 5. STD::STRING_VIEW
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: std::string_view ===\n";
    string asli = "Bahasa Indonesia";
    string_view view(asli);

    cout << "  asli  : " << asli << "\n";
    cout << "  view  : " << view << "\n";
    cout << "  Panjang view (tanpa copy): " << view.size() << "\n";

    // Potongan (subview) - TANPA menyalin data
    string_view potongan = view.substr(7, 9);
    cout << "  potongan: " << potongan << "\n";

    // HATI-HATI: string_view tidak memiliki memory sendiri
    cout << "  (hati-hati: view akan invalid jika string aslinya dihapus)\n";

    // -------------------------------------------------------------------------
    // 6. VARIANT DALAM STRUKTUR DATA (POLA DISPATCH)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Variant untuk dispatch ===\n";
    map<string, NilaiMahasiswa> nilaiMahasiswa = {
        {"Andi", 85},
        {"Budi", 92.5},
        {"Citra", string("A")},
        {"Dewi", true}
    };

    for (const auto& [nama, nilai] : nilaiMahasiswa) {
        cout << "  " << nama << " -> " << deskripsiNilai(nilai) << "\n";
    }

    // -------------------------------------------------------------------------
    // 7. FEATURES C++20 (PERLU COMPILER C++20)
// -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Fitur C++20 ===\n";
    cout << "  - concepts: constrain template dengan cara yang lebih rapi\n";
    cout << "  - std::span: view ke array tanpa owning\n";
    cout << "  - designated initializers: Point p{.x = 1, .y = 2}\n";
    cout << "  - spaceship operator: a <=> b (perbandingan 3 arah)\n";
    cout << "  - consteval / constinit\n";
    cout << "  - modules (import header;)\n";

    // -------------------------------------------------------------------------
    // 8. VARIANT SEBAGAI RETURN TYPE
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: Variant sebagai return type ===\n";
    auto hasil = hitung("+", 10, 5);
    cout << "  hitung('+', 10, 5) = " << deskripsiNilai(hasil) << "\n";

    auto hasil2 = hitung("tidak dikenal", 10, 5);
    cout << "  hitung('tidak dikenal', ...) = "
              << deskripsiNilai(hasil2) << "\n";

    return 0;
}

// ---------------------------------------------------------------------------
// Fungsi yang mengembalikan optional
// ---------------------------------------------------------------------------
optional<Pegawai> cariPegawai(const string& nama) {
    static const vector<Pegawai> data = {
        Pegawai("Andi", 25), Pegawai("Budi", 30), Pegawai("Citra", 22)
    };

    for (const auto& p : data) {
        if (p.nama == nama) {
            return p;                 // ada nilai -> dikembalikan sebagai optional
        }
    }
    return nullopt;              // tidak ada nilai
}

// Fungsi dengan sentinel value (cara lama)
int cariUsia(const vector<Pegawai>& data, const string& nama) {
    for (const auto& p : data) {
        if (p.nama == nama) {
            return p.usia;
        }
    }
    return -1;                       // nilai penanda "tidak ditemukan"
}

// Fungsi yang mengembalikan variant
NilaiMahasiswa hitung(const string& operasi, int a, int b) {
    if (operasi == "+") return a + b;
    if (operasi == "-") return a - b;
    if (operasi == "*") return static_cast<double>(a * b);
    if (operasi == "/") return b == 0 ? NilaiMahasiswa(0.0) : NilaiMahasiswa(static_cast<double>(a) / b);
    return string("Operasi tidak dikenal: " + operasi);
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ganti fungsi cariUsia (sentinel -1) dengan versi std::optional - bandingkan
//      mana yang lebih aman & jelas.
//   2. Buat variant "Bentuk" yang bisa berisi Lingkaran, Persegi, atau Segitiga
//      dan tulis fungsi visitor untuk menghitung luas.
//   3. Gunakan std::any untuk membuat "message bus" sederhana yang menerima
//      berbagai tipe pesan.
//   4. Gunakan std::optional<Pegawai> sebagai return type di seluruh program.
//   5. Compile file ini dengan -std=c++20 dan tambahkan contoh designated
//      initializer dan spaceship operator.
// =============================================================================
