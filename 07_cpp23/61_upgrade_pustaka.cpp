// =============================================================================
// MATERI 61 - UPGRADE PUSTAKA C++23 (OPTIONAL MONADIC, FLAT_MAP, DLL)
// =============================================================================
//
// C++23 bukan cuma soal ranges & coroutine. Banyak "kecil-kecil berguna"
// di pustaka standar yang menghemat kode boilerplate. File ini merangkum
// yang paling sering dipakai sehari-hari:
//
//   1. std::optional monadic  -> and_then / transform / or_else
//   2. std::move_only_function -> std::function untuk objek move-only
//   3. std::flat_map/flat_set -> map/set dengan penyimpanan kontigu
//   4. std::to_underlying     -> enum class -> tipe dasar
//   5. std::byteswap          -> tukar endian
//   6. std::unreachable       -> tandai cabang yang tak mungkin
//   7. std::out_ptr           -> interop dengan API C yang pakai T**
//   8. std::stacktrace        -> jejak panggilan saat runtime
//
// CATATAN BUILD:
//   - File ini memakai -std=c++23.
//   - std::stacktrace di GCC butuh link `-lstdc++exp` (sama seperti
//     std::print di materi 58):
//         g++ -std=c++23 -o prog 61_upgrade_pustaka.cpp -lstdc++exp
//   - Kalau toolchain-mu belum punya stacktrace, komentari BAGIAN 7.
//
// PETA FILE:
//   BAGIAN 1 optional monadic
//   BAGIAN 2 move_only_function
//   BAGIAN 3 flat_map & flat_set
//   BAGIAN 4 to_underlying & byteswap
//   BAGIAN 5 unreachable
//   BAGIAN 6 out_ptr (interop C)
//   BAGIAN 7 stacktrace
//   BAGIAN 8 demo gabungan: pipeline data kecil
// =============================================================================

#include <bit>            // byteswap
#include <concepts>
#include <cstdint>
#include <cstring>
#include <expected>
#include <functional>     // function (pembanding)
#include <iomanip>
#include <iostream>
#include <memory>
#include <optional>
#include <print>
#include <stacktrace>     // butuh -lstdc++exp di GCC
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// Untuk flat_map/flat_set
#include <flat_map>
#include <flat_set>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// BAGIAN 1 - std::optional MONADIC
// =============================================================================
//
// Di materi 57 kita memakai and_then/transform/or_else pada std::expected.
// C++23 memberi operasi yang sama untuk std::optional:
//
//     std::optional<T>.and_then(f)  f: T -> optional<U>
//     std::optional<T>.transform(f) f: T -> U
//     std::optional<T>.or_else(f)   f: () -> optional<T>
//
// Bedanya dengan expected: optional TIDAK membawa alasan gagal.
// Kalau butuh alasan, pakai expected.
//
// SEBELUM C++23:
//     if (!opt) return std::nullopt;
//     auto nilai = *opt;
//     if (nilai % 2 != 0) return std::nullopt;
//     return nilai / 2;
//
// SESUDAH:
//     return opt.and_then(setengah).transform([](int x){ return x * 10; });

optional<int> setengah(int x) {
    if (x % 2 != 0) return nullopt;   // ganjil tidak bisa dibagi 2
    return x / 2;
}

void demoOptional() {
    cout << "=== BAGIAN 1: optional monadic ===\n";

    // Rantai sukses: 40 -> 20 -> 10 -> *10 = 100
    // Rantai: 40 -> 20 -> 10 -> x10. Semua langkah hanya jalan jika sukses.
    auto hasil = optional<int>(40)
        .and_then(setengah)
        .and_then(setengah)
        .transform([](int x) { return x * 10; });

    cout << "  40 -> setengah -> setengah -> x10 = "
              << hasil.value_or(-1) << "\n";

    // Gagal di tengah: 10 -> 5 (ganjil) -> nullopt, langkah berikut dilewati.
    auto gagal = optional<int>(10)
        .and_then(setengah)
        .and_then(setengah)
        .transform([](int x) { return x * 10; });

    cout << "  10 -> ... = " << (gagal ? to_string(*gagal) : "kosong")
              << "\n";

    // or_else: pulihkan nilai kosong.
    auto pulih = gagal.or_else([]() -> optional<int> {
        return 0;   // nilai cadangan
    });
    cout << "  setelah or_else = " << *pulih << "\n";

    // transform pada optional<string> -> optional<size_t>.
    auto panjang = optional<string>("C++23")
        .transform([](const string& s) { return s.size(); });
    cout << "  panjang = " << panjang.value_or(0) << "\n";

    // Perhatikan: transform BOLEH mengubah tipe (T -> U), tapi tidak boleh
    // menghasilkan optional (untuk itu pakai and_then).
}

// =============================================================================
// BAGIAN 2 - std::move_only_function
// =============================================================================
//
// std::function mensyaratkan callable-nya COPYABLE. Akibatnya tidak bisa
// menyimpan lambda yang menangkap std::unique_ptr, std::mutex, promise, dll.
//
//     auto f = [p = std::make_unique<int>(10)](int x) { ... };  // move-only
//     std::function<int(int)> sf = f;      // ERROR: tidak bisa disalin
//
// C++23: std::move_only_function<Signature> menerima callable move-only.
// Tidak ada salinan; pemanggilan tetap sama.
//
// KAPAN DIPAKAI?
//   - callback yang menangkap resource unik (unique_ptr, file handle).
//   - menghindari salinan state yang mahal.
//   - menyimpan lambda di container / member tanpa shared_ptr akal-akalan.
//
// CATATAN: move_only_function bisa KOSONG. Memanggil yang kosong adalah
// PERILAKU TIDAK TERDEFINISI (bukan exception). libstdc++ memicu assertion
// `*this != nullptr` di mode pemeriksaan. Selalu cek `if (f)` dulu.
// (Beda dengan std::function yang melempar std::bad_function_call.)
//
// APAKAH BISA const? Signature `int(int) const` memaksa operator() const.

void demoMoveOnly() {
    cout << "\n=== BAGIAN 2: move_only_function ===\n";

    // Lambda menangkap unique_ptr -> move-only (tidak bisa disalin).
    auto penghitung = [p = make_unique<int>(100)](int tambah) {
        *p += tambah;
        return *p;
    };

    // Pindahkan lambda ke move_only_function agar bisa disimpan/dipanggil.
    move_only_function<int(int)> f = move(penghitung);
    cout << "  f(1)  = " << f(1) << "\n";
    cout << "  f(10) = " << f(10) << "\n";

    // Bisa dipindah ke vector.
    vector<move_only_function<int(int)>> daftar;
    daftar.push_back(move(f));
    daftar.push_back([kali = 3](int x) { return x * kali; });

    int total = 0;
    for (auto& fn : daftar) total += fn(2);
    cout << "  total dari vector = " << total << "\n";

    // Memanggil yang kosong = UB; cek dulu.
    move_only_function<int()> kosong;
    if (!kosong) {
        cout << "  kosong -> tidak dipanggil (precondition)\n";
    }

    // TIDAK BISA disalin (memang tujuannya):
    //   std::move_only_function<int(int)> salinan = daftar[0];  // error
}

// =============================================================================
// BAGIAN 3 - std::flat_map & std::flat_set
// =============================================================================
//
// std::map menyimpan node terpisah (linked). Iterasi = lompat-lompat memori.
// std::flat_map menyimpan key & value dalam DUA vector yang terurut.
//
// KONSEKUENSI:
//   + iterasi jauh lebih cepat (kontigu, cache-friendly)
//   + ukuran total lebih kecil (tanpa pointer node)
//   + lookup O(log n) tetap (binary search)
//   - insert/erase O(n) karena harus menggeser elemen
//   - SEMUA iterator/referensi invalid setelah modifikasi (seperti vector)
//   - tidak ada node stability
//
// COCOK UNTUK:
//   - data yang dibangun sekali lalu sering dibaca (config, lookup table).
// TIDAK COCOK UNTUK:
//   - insert/erase terus-menerus dalam jumlah besar.

void demoFlat() {
    cout << "\n=== BAGIAN 3: flat_map & flat_set ===\n";

    // Key & value disimpan di dua vector terurut, bukan node terpisah.
    flat_map<string, int> stok{
        {"jeruk", 5}, {"apel", 3}, {"mangga", 7}};

    // Iterasi SELALU terurut berdasarkan key (seperti map).
    cout << "  isi: ";
    for (const auto& [k, v] : stok) cout << k << "=" << v << " ";
    cout << "\n";

    // Lookup & insert.
    stok["pisang"] = 9;
    stok.insert({"anggur", 2});
    cout << "  ukuran = " << stok.size() << "\n";

    if (auto it = stok.find("mangga"); it != stok.end()) {
        cout << "  mangga = " << it->second << "\n";
    }

    // flat_set: unik & terurut, kontigu.
    flat_set<int> unik{5, 3, 9, 3, 5, 1};
    cout << "  flat_set: ";
    for (int x : unik) cout << x << " ";
    cout << "\n";

    // Referensi bisa invalid setelah insert; ambil ulang, jangan simpan.
    // const int& r = stok["apel"]; stok["baru"] = 1; // r bisa dangling

    // Konversi ke vector (sudah terurut) murah & aman.
    vector<pair<string, int>> salinan(stok.begin(), stok.end());
    cout << "  disalin ke vector: " << salinan.size() << " elemen\n";
}

// =============================================================================
// BAGIAN 4 - std::to_underlying & std::byteswap
// =============================================================================
//
// to_underlying (C++23): dapatkan tipe dasar enum class tanpa cast manual.
//
//     enum class Warna : unsigned char { Merah = 1 };
//     std::to_underlying(Warna::Merah)   // unsigned char bernilai 1
//
// Gunanya: serialisasi, switch, array index, bitmask.
//
// byteswap (C++23): tukar urutan byte (endian) untuk tipe integer.
//   network byte order (big-endian) <-> little-endian host.
//
//     std::byteswap(uint32_t{0x12345678}) -> 0x78563412
//
// BUKAN untuk float/double langsung (harus lewat bit_cast).

enum class Level : uint8_t { Info = 1, Warn = 2, Error = 3 };

void demoBit() {
    cout << "\n=== BAGIAN 4: to_underlying & byteswap ===\n";

    Level lv = Level::Warn;
    underlying_type_t<Level> mentah = to_underlying(lv);
    cout << "  to_underlying(Warn) = " << static_cast<int>(mentah) << "\n";

    static_assert(is_same_v<decltype(to_underlying(lv)), uint8_t>);

    // byteswap 32-bit.
    constexpr uint32_t asli = 0x12345678u;
    // 0x12345678 dibaca per byte dari kanan -> 0x78563412.
    uint32_t tukar = byteswap(asli);
    println("  byteswap 0x{:08x} -> 0x{:08x}", asli, tukar);

    // byteswap 16 & 64 bit.
    uint16_t a16 = 0xABCD;
    uint64_t a64 = 0x0102030405060708ull;
    println("  16-bit: 0x{:04x} -> 0x{:04x}", a16, byteswap(a16));
    println("  64-bit: 0x{:016x} -> 0x{:016x}", a64, byteswap(a64));

    // Byteswap float lewat bit_cast (C++20).
    float f = 1.0f;
    uint32_t bits = bit_cast<uint32_t>(f);
    uint32_t dibalik = byteswap(bits);
    float hasil = bit_cast<float>(dibalik);
    println("  float 1.0f -> bits 0x{:08x} -> byteswap -> {:.6g}",
                 bits, hasil);

    // byteswap(byteswap(x)) == x
    static_assert(byteswap(byteswap(asli)) == asli);
}

// =============================================================================
// BAGIAN 5 - std::unreachable
// =============================================================================
//
// Untuk memberi tahu compiler: "cabang ini TIDAK MUNGKIN terjadi".
// Bedanya dengan assert:
//   - assert hanya aktif di debug (NDEBUG menghapusnya).
//   - unreachable adalah pernyataan ke optimizer: kalau tercapai, perilaku
//     TIDAK TERDEFINISI (bisa crash, bisa dioptimasi aneh).
//
// Gunakan HANYA setelah semua kasus valid ditangani, misal default pada
// switch enum yang lengkap. Jangan pakai untuk validasi input user!
//
// Manfaat: menghilangkan warning "control reaches end of non-void
// function" dan membantu optimizer.

enum class Arah { Utara, Timur, Selatan, Barat };

int dx(Arah a) {
    switch (a) {
        case Arah::Utara:   return 0;
        case Arah::Timur:   return 1;
        case Arah::Selatan: return 0;
        case Arah::Barat:   return -1;
    }
    unreachable();   // semua case sudah ditangani
}

void demoUnreachable() {
    cout << "\n=== BAGIAN 5: unreachable ===\n";

    for (Arah a : {Arah::Utara, Arah::Timur, Arah::Selatan, Arah::Barat}) {
        cout << "  dx = " << dx(a) << " ";
    }
    cout << "\n";

    // JANGAN:
    //   if (nilai < 0) std::unreachable();   // input user bisa negatif!
    // Ini bukan pengecekan error, tapi janji ke compiler.
}

// =============================================================================
// BAGIAN 6 - std::out_ptr (INTEROP API C)
// =============================================================================
//
// API C sering berbentuk:
//     int buat_objek(Objek** keluar);   // mengisi pointer
//
// Dengan unique_ptr, kita butuh pointer ke pointer internalnya:
//     Objek* mentah = nullptr;
//     buat_objek(&mentah);
//     std::unique_ptr<Objek> p(mentah);
//
// C++23: std::out_ptr(p) menghasilkan adaptor yang otomatis:
//   - mengosongkan p sebelum panggilan,
//   - memberi alamat untuk diisi C,
//   - membungkus hasilnya kembali ke p.
//
// std::inout_ptr(p) untuk API yang membaca pointer lama lalu menggantinya.

// Simulasi API C: alokasi array int.
extern "C" int buatArray(int** keluar, int n) {
    if (n <= 0) return -1;
    *keluar = new int[static_cast<size_t>(n)];
    for (int i = 0; i < n; ++i) (*keluar)[i] = (i + 1) * 10;
    return n;
}

// Simulasi API C: ganti isi pointer (baca lama, tulis baru).
extern "C" void gantiNilai(int** ptr) {
    int lama = (ptr && *ptr) ? **ptr : 0;
    *ptr = new int(lama + 1);
}

void demoOutPtr() {
    cout << "\n=== BAGIAN 6: out_ptr ===\n";

    unique_ptr<int[]> arr;
    // out_ptr menyerahkan alamat pointer ke API C, lalu mengambil hasilnya.
    int n = buatArray(out_ptr(arr), 5);
    cout << "  buatArray -> n = " << n << ", isi: ";
    for (int i = 0; i < n; ++i) cout << arr[i] << " ";
    cout << "\n";

    // out_ptr juga bekerja untuk unique_ptr<T> (bukan array).
    // Perhatikan: fungsi C di atas memakai new[]; unique_ptr<int[]> benar.
    // Kalau API memakai malloc/free, pakai unique_ptr dengan custom deleter.

    // inout_ptr: C mengganti pointer. unique_ptr melepas kepemilikan
    // sementara, lalu mengambil hasil baru.
    unique_ptr<int> nilai = make_unique<int>(41);
    gantiNilai(inout_ptr(nilai));
    cout << "  inout_ptr -> " << *nilai << "\n";

    // TANPA out_ptr, kode di atas butuh variabel mentah + reset manual.
}

// =============================================================================
// BAGIAN 7 - std::stacktrace (JEJAK PANGGILAN)
// =============================================================================
//
// Saat error, kita sering ingin tahu "siapa yang memanggil siapa".
// std::stacktrace::current() mengambil snapshot call stack.
//
//     auto st = std::stacktrace::current();
//     for (const auto& frame : st) std::println("{}", frame.description());
//
// Kegunaan:
//   - logging error dengan konteks
//   - debug tanpa debugger
//   - mengirim laporan crash
//
// BIAYA: mengambil stacktrace tidak gratis (~mikro sampai milidetik).
// Jangan di dalam loop panas. Ambil hanya saat error.
//
// BUILD: di GCC, stacktrace butuh -lstdc++exp. Nama fungsi mungkin kosong
// kalau binary tidak punya simbol debug (-g) atau di-strip.

void fungsiDalam() {
    // Ambil 2 frame teratas saja agar output tidak terlalu panjang.
    auto st = stacktrace::current(0, 2);   // 2 frame terdalam
    cout << "  jumlah frame diambil = " << st.size() << "\n";
    cout << "  frame[0] = " << st[0].description() << "\n";
}

void fungsiLuar() {
    fungsiDalam();
}

void demoStacktrace() {
    cout << "\n=== BAGIAN 7: stacktrace ===\n";
    fungsiLuar();

    auto penuh = stacktrace::current(0, 4);
    cout << "  ringkas 4 frame:\n";
    for (const auto& f : penuh) {
        cout << "    " << f.description() << " ("
                  << f.source_file() << ":" << f.source_line() << ")\n";
    }
}

// =============================================================================
// BAGIAN 8 - DEMO GABUNGAN: PIPELINE DATA KECIL
// =============================================================================
//
// Studi kasus: daftar transaksi. Kita ingin:
//   - ambil transaksi valid (optional monadic)
//   - kelola resource callback (move_only_function)
//   - lookup tarif pajak dari flat_map
//   - serialisasi kode status (to_underlying)
//   - lapor error dengan stacktrace (stacktrace)

enum class Status : uint8_t { Sukses, Gagal, TidakValid };

struct Transaksi {
    string id;
    int jumlah;       // dalam ribuan rupiah
    bool aktif;
};

optional<Transaksi> parseTransaksi(string_view id, int jumlah,
                                        bool aktif) {
    if (id.empty() || jumlah <= 0) return nullopt;
    return Transaksi{string(id), jumlah, aktif};
}

void demoPipeline() {
    cout << "\n=== BAGIAN 8: pipeline gabungan ===\n";

    vector<pair<string, int>> mentah{
        {"TRX-1", 100}, {"TRX-2", 250}, {"", 75}, {"TRX-4", 0}, {"TRX-5", 400}};

    flat_map<string, int> tarif{
        {"normal", 10}, {"member", 5}, {"vip", 0}};

    // Ambil transaksi valid memakai optional monadic.
    vector<Transaksi> valid;
    for (const auto& [id, jumlah] : mentah) {
        auto t = parseTransaksi(id, jumlah, true)
            .transform([](Transaksi tr) {
                tr.jumlah += 10;   // biaya admin
                return tr;
            });
        if (t) valid.push_back(*t);
    }

    cout << "  transaksi valid = " << valid.size() << "\n";

    // Callback move-only: hitung total dengan tarif.
    auto hitung = [tarif](const vector<Transaksi>& data, int persen) {
        int total = 0;
        for (const auto& t : data) total += t.jumlah;
        return total + (total * persen / 100);
    };

    move_only_function<int(const vector<Transaksi>&, int)>
        proses = move(hitung);

    int tarifNormal = tarif.at("normal");
    cout << "  total + pajak " << tarifNormal << "% = "
              << proses(valid, tarifNormal) << "\n";

    // Kode status diserialisasi.
    Status st = valid.empty() ? Status::TidakValid : Status::Sukses;
    auto kode = to_underlying(st);
    println("  kode status = {} (0x{:02x})", static_cast<int>(kode), kode);

    // Error + stacktrace saat gagal.
    if (valid.empty()) {
        auto jejak = stacktrace::current(0, 2);
        cout << "  jejak error: " << jejak.size() << " frame\n";
    }
}

// =============================================================================
// MAIN
// =============================================================================
int main() {
    cout << "=============================================\n";
    cout << " MATERI 61 - Upgrade Pustaka C++23\n";
    cout << "=============================================\n\n";

    demoOptional();
    demoMoveOnly();
    demoFlat();
    demoBit();
    demoUnreachable();
    demoOutPtr();
    demoStacktrace();
    demoPipeline();

    cout << "\n=============================================\n";
    cout << " SELESAI. Kerjakan blok LATIHAN di bawah.\n";
    cout << "=============================================\n";
    return 0;
}

// =============================================================================
// LATIHAN
// =============================================================================
//  1. Buat rantai optional: parse string -> int -> validasi positif -> kuadrat.
//     Uji dengan "12", "-3", "abc", dan string kosong.
//  2. Buat std::move_only_function<void()> yang menangkap unique_ptr dan
//     menambah nilai di dalamnya. Pindahkan ke vector lalu panggil semua.
//  3. Bandingkan std::map dan std::flat_map untuk 100.000 insert lalu
//     100.000 lookup. Ukur dengan std::chrono. Kapan flat_map menang?
//  4. Buat enum class HttpStatus : int dengan 5 nilai. Cetak semua nilai
//     memakai to_underlying dan switch.
//  5. Implementasikan fungsi yang membaca integer 32-bit dari byte array
//     (little-endian) lalu byteswap bila host big-endian. Gunakan
//     std::endian (C++20) untuk cek.
//  6. Bungkus API C fiktif `int baca_data(char** out, int* len)` memakai
//     out_ptr + unique_ptr, lalu pastikan tidak ada leak (komentar).
//  7. Buat fungsi logError(msg) yang mencetak pesan + 3 frame stacktrace
//     terdalam. Panggil dari 3 level fungsi bersarang.
//  8. Gabungkan: baca daftar kata, gunakan flat_set untuk unik, urutkan,
//     lalu cetak dengan println. Bandingkan hasilnya dengan std::set.
// =============================================================================
