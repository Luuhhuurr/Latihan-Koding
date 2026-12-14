// =============================================================================
// MATERI 57 - STD::EXPECTED (ERROR HANDLING TANPA EXCEPTION)  *** MATERI INTI ***
// =============================================================================
//
// APA ITU std::expected?
//   Wadah yang membawa SALAH SATU dari dua hal:
//     - nilai sukses bertipe T, ATAU
//     - alasan gagal bertipe E
//   Mirip std::optional, tetapi versi ini MENYIMPAN ALASAN kegagalan.
//
//   std::expected<int, KodeError> hasil = bagi(10, 0);
//   if (hasil)  pakai *hasil            // sukses
//   else        baca  hasil.error()     // gagal + alasannya
//
// KENAPA REPOT-REPOT PAKAI INI? Bandingkan 3 gaya penanganan error:
//
//   GAYA 1 - return code + out parameter (gaya C):
//       bool bagi(int a, int b, int& hasil);   // return false kalau gagal
//       -> aman, tapi PEMANGGIL SERING LUPA mengecek return-nya.
//       -> alasan gagal tidak ikut; cuma "false".
//
//   GAYA 2 - exception:
//       int bagi(int a, int b);                 // throw kalau b == 0
//       -> kode pemanggil bersih, alasan lengkap.
//       -> tapi biaya runtime & ukuran binary lebih besar, dan di
//          environment tertentu (embedded, game engine, -fno-exceptions)
//          exception DIMATIKAN.
//
//   GAYA 3 - std::expected:
//       std::expected<int, KodeError> bagi(int a, int b);
//       -> error DIPAKSA dicek oleh tipe (tidak bisa diabaikan diam-diam).
//       -> alasan gagal ikut dibawa.
//       -> tanpa biaya exception.
//
// KAPAN DIPAKAI?
//   - Lapisan parsing, config, I/O, network: gagal itu NORMAL, bukan
//     "kejadian luar biasa".
//   - Kode yang dikompilasi dengan -fno-exceptions.
//   - API library yang tidak mau memaksa pemakai memakai try/catch.
// KAPAN TIDAK DIPAKAI?
//   - Kesalahan programmer (index out of range, invariant rusak) ->
//     lebih tepat assert / exception / std::abort.
//   - Rantai pemanggilan panjang yang sukses hampir selalu ->
//     exception bisa lebih ringkas (tapi ini selera tim).
//
// STATUS STANDAR: std::expected resmi masuk C++23. GCC mendukungnya sejak
//   GCC 12, jadi toolchain modern aman. File ini memakai -std=c++23.
//
// PETA FILE:
//   BAGIAN 1 masalah error code & optional
//   BAGIAN 2 anatomi std::expected
//   BAGIAN 3 std::unexpected & desain tipe error
//   BAGIAN 4 operasi monadic: and_then / transform / or_else
//   BAGIAN 5 expected<void, E>
//   BAGIAN 6 jebakan yang sering kena
//   BAGIAN 7 tabel perbandingan
//   BAGIAN 8 demo: parser konfigurasi
// =============================================================================

#include <charconv>     // from_chars
#include <cstddef>
#include <expected>
#include <iomanip>
#include <iostream>
#include <optional>
#include <string>
#include <string_view>
#include <system_error> // errc
#include <utility>
#include <vector>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// BAGIAN 1 - MASALAHNYA: KENAPA ERROR CODE & OPTIONAL KURANG
// =============================================================================

// --- Gaya 1: error code + out parameter -------------------------------------
// Kelemahan: pemanggil bisa lupa cek. Kalau lupa, `hasil` berisi sampah.
bool bagiGayaLama(int a, int b, int& hasil) {
    if (b == 0) return false;
    hasil = a / b;
    return true;
}

// --- Gaya 2: optional --------------------------------------------------------
// Kelemahan: kalau kosong, kita TIDAK TAHU kenapa.
// Apakah pembaginya nol? Input bukan angka? Overflow?
optional<int> bagiOptional(int a, int b) {
    if (b == 0) return nullopt;   // alasan hilang di sini
    return a / b;
}

// --- Gaya 3: expected --------------------------------------------------------
// Tipe error kita definisikan sendiri. Di sini cukup enum.
enum class KodeError {
    PembagiNol,
    BukanAngka,
    Negatif,
    Overflow,
    FormatSalah,
    DiLuarRentang
};

// Terjemahan kode error -> teks. Dipakai untuk mencetak & untuk or_else.
string_view pesan(KodeError k) {
    switch (k) {
        case KodeError::PembagiNol:    return "pembagi tidak boleh nol";
        case KodeError::BukanAngka:    return "teks bukan angka";
        case KodeError::Negatif:       return "nilai negatif tidak boleh";
        case KodeError::Overflow:      return "hasil melebihi batas int";
        case KodeError::FormatSalah:   return "format konfigurasi salah";
        case KodeError::DiLuarRentang: return "nilai di luar rentang";
    }
    return "error tidak dikenal";
}

// Perhatikan tanda tangan: hasil + alasan dalam SATU nilai.
expected<int, KodeError> bagi(int a, int b) {
    if (b == 0) {
        return unexpected(KodeError::PembagiNol);
    }
    // Cek overflow pembagian INT_MIN / -1 (tidak terdefinisi di C++)
    if (a == -2147483647 - 1 && b == -1) {
        return unexpected(KodeError::Overflow);
    }
    return a / b;   // implicit conversion int -> expected<int, KodeError>
}

// =============================================================================
// BAGIAN 2 - ANATOMI std::expected
// =============================================================================
//
//   std::expected<T, E>  punya DUA "state" yang saling eksklusif:
//
//        +---------------------+        +---------------------+
//        |      SUKSES         |        |       GAGAL         |
//        |  menyimpan T        |        |  menyimpan E        |
//        +---------------------+        +---------------------+
//                  |                              |
//        has_value() == true             has_value() == false
//        operator bool  == true          operator bool  == false
//        *hasil / hasil.value()          hasil.error()
//        hasil.value_or(x)               hasil.error_or(x)?
//
// CATATAN: tidak ada error_or(). Untuk nilai default saat GAGAL, pakai
//          hasil.value_or(default). Untuk error default, pakai
//          hasil.error_or(E{...})  (C++23).
//
// OPERASI PENTING:
//   hasil.has_value()      -> bool
//   (bool)hasil            -> sama dengan has_value()
//   *hasil                 -> T& (TANPA cek; UB kalau gagal!)
//   hasil.value()          -> T& (THROW bad_expected_access kalau gagal)
//   hasil.value_or(def)    -> T (def kalau gagal)
//   hasil.error()          -> E& (PRASYARAT: sedang gagal; kalau tidak, UB)
//   hasil.error_or(def)    -> E (def kalau sukses)
//   hasil.emplace(...)     -> bangun T di tempat
//   hasil == nilai         -> perbandingan dengan nilai/expected lain

void demoAnatomi() {
    cout << "=== BAGIAN 2: anatomi expected ===\n";

    // a = sukses (berisi 42), b = gagal (berisi kode error).
    // Hanya salah satu state yang aktif.
    expected<int, KodeError> a = 42;          // sukses
    expected<int, KodeError> b =
        unexpected(KodeError::PembagiNol);    // gagal

    cout << "  a.has_value() = " << a.has_value() << "\n";
    cout << "  *a            = " << *a << "\n";
    cout << "  a.value()     = " << a.value() << "\n";
    cout << "  a.value_or(0) = " << a.value_or(0) << "\n";

    cout << "  b.has_value() = " << b.has_value() << "\n";
    cout << "  b.value_or(0) = " << b.value_or(0) << "\n";
    cout << "  pesan(b.error()) = " << pesan(b.error()) << "\n";

    // JANGAN akses *b atau b.value() tanpa cek!
    // b.value();  -> melempar std::bad_expected_access<KodeError>

    // Perbandingan: expected bisa dibandingkan langsung dengan nilai.
    if (a == 42) {
        cout << "  a == 42       : true\n";
    }

    // Bisa juga menyimpan tipe non-trivial, misalnya std::string.
    expected<string, KodeError> s = string("halo");
    cout << "  expected<string> : " << *s << "\n";
}

// =============================================================================
// BAGIAN 3 - std::unexpected & DESAIN TIPE ERROR
// =============================================================================
//
// std::unexpected<E> adalah PEMBUNGKUS kecil yang menandai "ini error".
// Tanpa pembungkus ini, `return 0;` ambigu: 0 itu nilai sukses atau kode error?
//
//   std::unexpected(KodeError::PembagiNol)   // jelas: ini error
//
// TIPE ERROR YANG BAIK:
//   1. Kecil & murah disalin -> enum class.
//   2. Kalau butuh konteks, pakai struct { KodeError kode; std::string detail; }.
//   3. Jangan pakai std::string mentah untuk semua error kalau bisa dihindari:
//      mahal, dan sulit dibandingkan/di-program.
//   4. E harus TIPE OBJEK (bukan reference, bukan void).
//
// Kenapa enum lebih baik daripada kode angka?
//   - type-safe: tidak bisa ketuker dengan int lain.
//   - switch bisa dicek compiler (warning kalau ada case kurang).
//   - bisa diberi nama jelas.

// Contoh error berkonteks: kode + detail manusiawi.
struct ErrorDetail {
    KodeError kode;
    string detail;
};

expected<int, ErrorDetail> parseInteger(string_view teks) {
    if (teks.empty()) {
        return unexpected(ErrorDetail{
            KodeError::BukanAngka, "teks kosong"});
    }

    int nilai = 0;
    const char* awal = teks.data();
    const char* akhir = teks.data() + teks.size();
    auto [ptr, ec] = from_chars(awal, akhir, nilai);

    if (ec == errc::result_out_of_range) {
        return unexpected(ErrorDetail{
            KodeError::DiLuarRentang,
            "angka di luar jangkauan int: " + string(teks)});
    }
    if (ec != errc{} || ptr != akhir) {
        return unexpected(ErrorDetail{
            KodeError::BukanAngka,
            "karakter tidak valid: " + string(teks)});
    }
    return nilai;
}

void demoUnexpected() {
    cout << "\n=== BAGIAN 3: unexpected & error berkonteks ===\n";

    for (string_view input : {"123", "", "12abc", "99999999999999999999"}) {
        auto hasil = parseInteger(input);
        if (hasil) {
            cout << "  \"" << input << "\" -> sukses: " << *hasil << "\n";
        } else {
            cout << "  \"" << input << "\" -> gagal : "
                      << pesan(hasil.error().kode) << " ("
                      << hasil.error().detail << ")\n";
        }
    }

    // expected<ErrorDetail> juga bisa dipindah isinya:
    auto e = parseInteger("abc");
    ErrorDetail detail = move(e).error();   // error() pada rvalue
    cout << "  detail dipindah: " << detail.detail << "\n";

    // error_or: nilai error pengganti bila ternyata SUKSES.
    auto sukses = bagi(10, 2);
    KodeError kode = sukses.error_or(KodeError::FormatSalah);
    cout << "  error_or saat sukses: " << pesan(kode) << "\n";
}

// =============================================================================
// BAGIAN 4 - OPERASI MONADIC (RANTAI TANPA IF BERSARANG)
// =============================================================================
//
// Masalah: validasi berlapis biasanya jadi "pyramid of doom":
//
//   if (!parse) return ...;
//   if (!validasi1) return ...;
//   if (!validasi2) return ...;
//   return hitung;
//
// expected menyediakan 4 operasi untuk merangkai:
//
//   .and_then(f)  f: T -> expected<U, E>   "lanjut kalau sukses";
//                 kalau gagal, error diteruskan TANPA memanggil f.
//   .transform(f) f: T -> U                "ubah nilai sukses";
//                 f tidak boleh gagal (tidak mengembalikan expected).
//   .or_else(f)   f: E -> expected<T, F>   "pulihkan / ganti error";
//                 hanya dipanggil kalau GAGAL.
//   .transform_error(f) f: E -> F          "ubah tipe error saja".
//
// Semua bersifat SHORT-CIRCUIT: begitu gagal, langkah berikutnya dilewati.
//
// Beda and_then vs transform (sering tertukar):
//   and_then: f mengembalikan expected -> bisa MENAMBAH kegagalan.
//   transform: f mengembalikan nilai biasa -> tidak bisa gagal.

// Langkah 1: parse string -> int
expected<int, KodeError> langkahParse(string_view s) {
    auto r = parseInteger(s);
    if (!r) {
        // petakan ErrorDetail -> KodeError agar rantai bertipe sama
        return unexpected(r.error().kode);
    }
    return *r;
}

// Langkah 2: validasi positif
expected<int, KodeError> langkahValidasi(int v) {
    if (v < 0) return unexpected(KodeError::Negatif);
    if (v > 1000) return unexpected(KodeError::DiLuarRentang);
    return v;
}

void demoMonadic() {
    cout << "\n=== BAGIAN 4: rantai monadic ===\n";

    // Rantai: parse -> validasi -> kuadrat -> cek batas.
    // Kalau satu langkah gagal, langkah berikutnya DILEWATI (short-circuit).
    auto proses = [](string_view s) {
        return langkahParse(s)
            .and_then(langkahValidasi)                 // bisa gagal
            .transform([](int v) { return v * v; })    // tidak bisa gagal
            .and_then([](int v) -> expected<int, KodeError> {
                if (v > 500) return unexpected(KodeError::Overflow);
                return v;
            });
    };

    for (string_view input : {"12", "-5", "2000", "abc"}) {
        auto hasil = proses(input);
        cout << "  proses(\"" << input << "\") -> ";
        if (hasil) {
            cout << "sukses " << *hasil << "\n";
        } else {
            cout << "gagal: " << pesan(hasil.error()) << "\n";
        }
    }

    // or_else: pulihkan error menjadi nilai default, atau ganti tipe error.
    auto pulih = langkahParse("bukan angka")
        .or_else([](KodeError) -> expected<int, KodeError> {
            return 0;   // anggap 0 sebagai nilai cadangan
        });
    cout << "  or_else -> " << *pulih << " (dipulihkan)\n";

    // transform_error: ubah error jadi teks, tanpa mengubah nilai sukses.
    auto denganTeks = langkahParse("xyz")
        .transform_error([](KodeError k) {
            return string("GAGAL: ") + string(pesan(k));
        });
    cout << "  transform_error -> " << denganTeks.error() << "\n";

    // Rantai panjang tanpa satu pun `if`, tapi tetap aman.
    auto total = langkahParse("3")
        .and_then(langkahValidasi)
        .transform([](int v) { return v + 10; })
        .transform([](int v) { return v * 2; });
    cout << "  (3 + 10) * 2 = " << total.value_or(-1) << "\n";

    // CATATAN: semua operasi monadic MENGEMBALIKAN expected baru.
    // Nilai asli tidak diubah (immutable chaining).
}

// =============================================================================
// BAGIAN 5 - std::expected<void, E>
// =============================================================================
//
// Banyak fungsi hanya perlu "berhasil / gagal" tanpa nilai hasil.
// Jangan akali dengan expected<int, E> yang selalu 0.
// Pakai spesialisasi void:
//
//   std::expected<void, E> validasi(...);
//   return {};                        // sukses
//   return std::unexpected(Error{...}); // gagal
//
// Cek: if (hasil) ... ; hasil.has_value().

expected<void, KodeError> validasiKonfigurasi(string_view teks) {
    if (teks.empty()) return unexpected(KodeError::FormatSalah);
    if (teks.find('=') == string_view::npos) {
        return unexpected(KodeError::FormatSalah);
    }
    if (teks.find(';', teks.find('=')) == string_view::npos) {
        return unexpected(KodeError::FormatSalah);
    }
    return {};
}

void demoVoid() {
    cout << "\n=== BAGIAN 5: expected<void, E> ===\n";

    for (string_view t : {"host=localhost;port=8080", "host=localhost", ""}) {
        auto r = validasiKonfigurasi(t);
        cout << "  \"" << t << "\" -> "
                  << (r ? "valid" : "tidak valid") << "\n";
    }

    // and_then pada expected<void> bisa dipakai untuk urutan aksi:
    auto alur = validasiKonfigurasi("a=1;b=2")
        .and_then([]() -> expected<void, KodeError> {
            cout << "  langkah 1 lolos\n";
            return {};
        })
        .and_then([]() -> expected<void, KodeError> {
            cout << "  langkah 2 lolos\n";
            return {};
        });
    cout << "  seluruh alur: " << (alur ? "sukses" : "gagal") << "\n";
}

// =============================================================================
// BAGIAN 6 - JEBAKAN YANG SERING KENA
// =============================================================================
//
// 1. MENGAKSES NILAI TANPA CEK
//      auto r = bagi(1, 0);
//      std::cout << *r;          // UB (undefined behavior), crash mungkin
//    Aturan: *r hanya setelah if (r). Kalau ragu, pakai r.value_or(def).
//
// 2. MEMANGGIL error() SAAT SUKSES
//      auto r = bagi(10, 2);
//      r.error();                // PRASYARAT dilanggar -> UB
//    Implementasi libstdc++ akan memicu assertion "!_M_has_value" lalu
//    abort (bukan exception). Selalu cek !r dulu.
//    Beda dengan value(): value() pada expected yang gagal MEMANG melempar
//    std::bad_expected_access<E>.
//
// 3. E TAKE REFERENCE / void
//      std::expected<int, int&>   // TIDAK BOLEH
//    E harus tipe objek. Kalau butuh referensi, pakai std::reference_wrapper.
//
// 4. MENGABAIKAN RETURN VALUE
//      bagi(1, 0);               // hasil dibuang -> error hilang
//    Tipe expected TIDAK memaksa cek (beda dengan [[nodiscard]]).
//    Solusi: tandai fungsi `[[nodiscard]]`.
//
// 5. TERLALU SERING MEMBUNGKUS
//      expected<expected<int, E>, E> -> membingungkan & mahal.
//    Rantai dengan and_then, atau naikkan error ke tipe yang sama.
//
// 6. ANGGAP EXPECTED SELALU LEBIH CEPAT DARI EXCEPTION
//    Pada jalur SUKSES, expected hampir gratis. Pada jalur GAGAL yang
//    sangat sering, expected bisa lebih murah. Tapi ukuran objek bertambah
//    (menyimpan bool + union T/E). Ukur, jangan tebak.
//
// 7. value() DI HOT LOOP
//    value() melakukan cek + bisa throw, jadi ada biaya kecil.
//    Kalau sudah yakin sukses (misal setelah if), pakai operator*.
//
// 8. EXCEPTION DARI DALAM T/E
//    expected tidak "menangkap" exception. Kalau konstruktor T melempar,
//    exception tetap keluar. expected hanya membungkus hasil normal.

void demoJebakan() {
    cout << "\n=== BAGIAN 6: jebakan (ditangani dengan benar) ===\n";

    // value() pada error -> exception. Kita tangkap untuk demonstrasi.
    auto gagal = bagi(1, 0);
    try {
        cout << "  nilai: " << gagal.value() << "\n";
    } catch (const bad_expected_access<KodeError>& ex) {
        cout << "  bad_expected_access: " << pesan(ex.error()) << "\n";
    }

    // error() pada sukses adalah pelanggaran prasyarat (UB), bukan exception.
    // Di libstdc++ mode debug ia memicu assertion lalu abort. Jadi JANGAN
    // dipanggil; sebagai gantinya selalu cek dengan if (hasil).
    auto sukses = bagi(10, 2);
    if (sukses) {
        cout << "  sukses; error() tidak dipanggil (prasyarat)\n";
    }

    // Cara aman: cek dulu.
    cout << "  aman: " << (sukses ? "sukses" : "gagal") << "\n";
}

// =============================================================================
// BAGIAN 7 - TABEL PERBANDINGAN
// =============================================================================
//
//   +------------------+---------+---------+---------+-------------------+
//   |                  | bool    | optional| expected| exception         |
//   +------------------+---------+---------+---------+-------------------+
//   | bawa nilai?      | via out | ya      | ya      | ya (return)       |
//   | bawa alasan?     | tidak   | TIDAK   | YA      | ya (tipe exception)|
//   | dipaksa dicek?   | tidak   | tidak   | tidak*  | tidak             |
//   | biaya saat sukses| ~0      | kecil   | kecil   | ~0 (zero-cost)    |
//   | biaya saat gagal | ~0      | ~0      | kecil   | besar (unwind)    |
//   | butuh RTTI?      | tidak   | tidak   | tidak   | tidak wajib       |
//   | jalan -fno-exc?  | ya      | ya      | ya**    | TIDAK             |
//   +------------------+---------+---------+---------+-------------------+
//   *  bisa dipaksa dengan [[nodiscard]].
//   ** value()/error() yang throw tidak bisa dipakai; pakai operator*.
//
// KESIMPULAN PRAKTIS:
//   - Gagal yang wajar & sering  -> expected (atau optional kalau alasan
//     memang tidak penting).
//   - Bug programmer             -> assert / exception.
//   - API lama / C              -> return code.
//   - Jangan campur 3 gaya dalam satu modul tanpa alasan jelas.

// =============================================================================
// BAGIAN 8 - DEMO: PARSER KONFIGURASI "key=value;key=value"
// =============================================================================
//
// Studi kasus nyata: membaca string konfigurasi. Setiap langkah bisa gagal
// dengan alasan berbeda, dan kita ingin melaporkan error yang SPESIFIK.
//
// Format: "host=localhost;port=8080;mode=debug"
// Aturan:
//   - tidak boleh kosong
//   - tiap pasangan harus punya tepat satu '='
//   - key tidak boleh kosong
//   - port harus angka 1..65535
//   - key tidak boleh duplikat

struct Konfigurasi {
    string host = "127.0.0.1";
    int port = 8080;
    string mode = "release";
};

expected<string, KodeError> ambilNilai(string_view pasangan) {
    auto pos = pasangan.find('=');   // cari pemisah key & value
    if (pos == string_view::npos || pos == 0) {
        return unexpected(KodeError::FormatSalah);
    }
    if (pasangan.find('=', pos + 1) != string_view::npos) {
        return unexpected(KodeError::FormatSalah);   // '=' lebih dari satu
    }
    return string(pasangan.substr(pos + 1));
}

expected<Konfigurasi, KodeError> parseKonfigurasi(string_view teks) {
    if (teks.empty()) return unexpected(KodeError::FormatSalah);

    Konfigurasi cfg;
    size_t awal = 0;

    while (awal <= teks.size()) {   // proses satu potongan "key=value"
        size_t akhir = teks.find(';', awal);
        if (akhir == string_view::npos) akhir = teks.size();

        string_view pasangan = teks.substr(awal, akhir - awal);
        if (pasangan.empty()) return unexpected(KodeError::FormatSalah);

        size_t pos = pasangan.find('=');
        if (pos == string_view::npos || pos == 0) {
            return unexpected(KodeError::FormatSalah);
        }
        string_view key = pasangan.substr(0, pos);

        auto nilai = ambilNilai(pasangan);
        if (!nilai) return unexpected(nilai.error());
        if (nilai->empty()) return unexpected(KodeError::FormatSalah);

        if (key == "host") {
            cfg.host = *nilai;
        } else if (key == "port") {
            auto angka = langkahParse(*nilai);
            if (!angka) return unexpected(angka.error());
            if (*angka < 1 || *angka > 65535) {
                return unexpected(KodeError::DiLuarRentang);
            }
            cfg.port = *angka;
        } else if (key == "mode") {
            if (*nilai != "debug" && *nilai != "release") {
                return unexpected(KodeError::DiLuarRentang);
            }
            cfg.mode = *nilai;
        } else {
            return unexpected(KodeError::FormatSalah);   // key asing
        }

        if (akhir == teks.size()) break;
        awal = akhir + 1;
    }

    return cfg;
}

void demoParser() {
    cout << "\n=== BAGIAN 8: demo parser konfigurasi ===\n";

    vector<string_view> contoh{
        "host=localhost;port=8080;mode=debug",
        "host=192.168.1.10;port=65536",
        "host=;port=80",
        "host=a=b;port=80",
        "port=abc",
        "host=localhost;port=80;extra=1",
    };

    for (auto teks : contoh) {
        auto hasil = parseKonfigurasi(teks);
        cout << "  \"" << teks << "\"\n";
        if (hasil) {
            cout << "    -> host=" << hasil->host
                      << " port=" << hasil->port
                      << " mode=" << hasil->mode << "\n";
        } else {
            cout << "    -> ERROR: " << pesan(hasil.error()) << "\n";
        }
    }
}

// =============================================================================
// MAIN
// =============================================================================
int main() {
    cout << "=============================================\n";
    cout << " MATERI 57 - STUDI KASUS std::expected\n";
    cout << "=============================================\n\n";

    demoAnatomi();
    demoUnexpected();
    demoMonadic();
    demoVoid();
    demoJebakan();
    demoParser();

    cout << "\n=============================================\n";
    cout << " SELESAI. Baca blok LATIHAN di bawah file ini.\n";
    cout << "=============================================\n";
    return 0;
}

// =============================================================================
// LATIHAN
// =============================================================================
//  1. Buat `expected<int, KodeError> faktorial(int n)` yang menolak n < 0
//     dan n > 12 (overflow int). Uji dengan n = -1, 0, 5, 13.
//  2. Tambahkan fungsi `bagiBerantai(int a, int b, int c)` yang menghitung
//     a / b / c memakai expected dan and_then. Pastikan pesan error tepat.
//  3. Ganti `ambilNilai` agar mengembalikan `expected<std::string_view, ...>`
//     tanpa alokasi string. Jelaskan kenapa aman (petunjuk: siapa pemilik
//     buffer aslinya?).
//  4. Buat tipe error `struct AppError { KodeError kode; int baris; }` lalu
//     tulis parser yang melaporkan nomor baris kesalahan.
//  5. Implementasikan `expected<double, KodeError> akar(double x)` yang
//     menolak nilai negatif, lalu rantai dengan `transform` untuk membulatkan.
//  6. Tulis `expected<void, KodeError> simpanKeFile(...)` (boleh palsu, tanpa
//     I/O nyata) dan panggil berurutan dengan and_then. Bandingkan bentuk
//     kodenya dengan versi if-else bertingkat.
//  7. Diskusi: kapan kamu memilih expected, kapan exception? Tulis 3 contoh
//     dari pengalamanmu (atau dari materi 42).
// =============================================================================
