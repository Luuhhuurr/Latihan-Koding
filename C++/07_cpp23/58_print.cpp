// =============================================================================
// MATERI 58 - STD::PRINT, STD::PRINTLN & STD::FORMAT (C++23)  *** MATERI INTI ***
// =============================================================================
//
// APA YANG BARU?
//   C++23 akhirnya memberi cara mencetak yang RINGKAS dan TYPE-SAFE:
//
//       std::println("Halo, {}! Umur: {}", nama, umur);
//
//   Bandingkan dengan iostream:
//
//       std::cout << "Halo, " << nama << "! Umur: " << umur << "\n";
//
//   Lebih pendek, tidak perlu << berulang, dan urutan argumen eksplisit.
//
// TIGA FUNGSI UTAMA:
//
//   std::format("...", args...)  -> menghasilkan std::string
//   std::print("...", args...)   -> tulis ke stdout (FILE*), TANPA newline
//   std::println("...", args...) -> tulis ke stdout + newline
//
//   Semua memakai "format string" yang sama dengan Python/Rust:
//       {}        placeholder otomatis
//       {0} {1}   placeholder berdasarkan indeks
//       {:>10}    placeholder + spesifikasi format
//       {{  }}    kurung kurawal literal
//
// KENAPA LEBIH BAIK DARI iostream?
//   1. TYPE-SAFE saat COMPILE: format string dicek compiler. Kalau tipe
//      argumen tidak cocok dengan format, PROGRAM TIDAK AKAN DIKOMPILASI.
//   2. Lebih sedikit state: tidak ada std::hex / std::setprecision yang
//      "nyangkut" dan mengubah cetakan berikutnya.
//   3. Urutan argumen bebas: {1} bisa tampil sebelum {0}.
//   4. Biasanya lebih cepat: implementasi memakai buffer & algoritma
//      konversi angka yang dioptimalkan (bukan virtual operator<<).
//   5. Format range/tuple bawaan (C++23): std::println("{}", vector).
//
// STATUS TOOLCHAIN (penting!):
//   - <print> dan <format> baru lengkap di GCC 14+. GCC 13 BELUM punya
//     <print> dan sebagian fitur <format> belum ada.
//   - Di MinGW MSYS2 UCRT64 GCC 16.1, std::print butuh link `-lstdc++exp`
//     karena bagian terminal/Unicode-nya masih di pustaka eksperimental:
//         g++ -std=c++23 -o prog 58_print.cpp -lstdc++exp
//   - std::format TIDAK butuh -lstdc++exp.
//   - Di Windows, output Unicode butuh terminal yang mendukung UTF-8.
//     Contoh di file ini sengaja memakai ASCII agar aman.
//
// PETA FILE:
//   BAGIAN 1 format dasar & placeholder
//   BAGIAN 2 spesifikasi format (align, width, precision, basis angka)
//   BAGIAN 3 format string dicek saat compile
//   BAGIAN 4 std::format vs print vs println
//   BAGIAN 5 fitur C++23: format range, tuple, string
//   BAGIAN 6 tabel "cara lama vs cara baru"
//   BAGIAN 7 jebakan
//   BAGIAN 8 demo: laporan tabel & hex dump
// =============================================================================

#include <cstdint>
#include <format>
#include <iomanip>      // hanya untuk pembanding "cara lama"
#include <iostream>
#include <map>
#include <print>        // print / println (butuh -lstdc++exp di GCC)
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// BAGIAN 1 - FORMAT DASAR & PLACEHOLDER
// =============================================================================
//
// PLACEHOLDER OTOMATIS ({}): diisi argumen sesuai urutan.
//   std::println("{} + {} = {}", 2, 3, 5);
//
// PLACEHOLDER BERINDEKS ({0}, {1}): boleh diulang / dibalik.
//   std::println("{1} dan {0}", "dunia", "halo");   // "halo dan dunia"
//
// KURUNG KURAWAL LITERAL: {{ dan }}
//   std::println("{{literal}}");                     // "{literal}"
//
// JANGAN CAMPUR {0} DENGAN {} DI FORMAT YANG SAMA (aturan standar: kalau
// sudah pakai indeks, semua placeholder harus pakai indeks).
//
// TIDAK ADA FORMAT NAMED seperti Python "{nama}". Alternatif: pakai indeks.

void demoDasar() {
    cout << "=== BAGIAN 1: format dasar ===\n";

    const string nama = "Budi";
    const int umur = 21;
    const double ipk = 3.75;

    println("  Halo, {}! Umur {} tahun, IPK {}.", nama, umur, ipk);
    println("  urutan dibalik : {1} < {0}", 10, 20);
    println("  indeks diulang : {0}-{0}-{0}", "A");
    println("  kurung literal : {{ }} dan {{{}}}", 42);

    // print tanpa newline, lalu println menutup baris.
    print("  print tanpa newline");
    print(" ... lanjut");
    println(" ... selesai");

    // Cetak ke stderr (stream error). Tetap memakai format yang sama.
    println(stderr, "  [stderr] pesan diagnostik: kode={}", 7);

    // Argumen boleh berupa ekspresi apa pun; dievaluasi sekali.
    int x = 5;
    println("  x++ = {}, x sekarang = {}", x++, x);
    // CATATAN: evaluasi argumen TIDAK diurutkan oleh standar. Jangan
    // mengandalkan urutan efek samping seperti di atas pada kode nyata.
}

// =============================================================================
// BAGIAN 2 - SPESIFIKASI FORMAT
// =============================================================================
//
// Bentuk umum:  {:[[fill]align][sign][#][0][width][.precision][type]}
//
//   align   : '<' kiri | '>' kanan | '^' tengah
//   fill    : karakter pengisi (default spasi), mendahului align
//   sign    : '+' selalu tampil | '-' hanya negatif | ' ' spasi untuk positif
//   '#'     : bentuk alternatif (0x untuk hex, 0b untuk biner)
//   '0'     : padding nol (misal {:05})
//   width   : lebar minimum
//   precision: jumlah digit desimal ({:.2f}) atau panjang string ({:.3})
//   type    : d desimal | x/X hex | b/B biner | o oktal | f fixed |
//             e/E scientific | g/G general | s string | c char | p pointer
//
// CONTOH CEPAT:
//   {:>10}    rata kanan, lebar 10
//   {:<10}    rata kiri
//   {:^10}    rata tengah
//   {:*>10}   rata kanan, pengisi '*'
//   {:08.3f}  lebar 8, nol di depan, 3 desimal
//   {:+d}     selalu tampilkan tanda
//   {:#x}     0xff
//   {:#010x}  0x000000ff
//   {:.3}     string dipotong 3 karakter
//   {:c}      char
//
// PERHATIAN: format spec yang salah TERTANGKAP SAAT COMPILE, bukan runtime.

struct BarisLaporan {
    string nama;
    int jumlah;
    double harga;
};

void demoSpesifikasi() {
    cout << "\n=== BAGIAN 2: spesifikasi format ===\n";

    cout << "  --- rata & lebar ---\n";
    // {:>10} rata kanan, {:<10} rata kiri, {:^10} rata tengah.
    println("  |{:>10}|{:<10}|{:^10}|", "kanan", "kiri", "tengah");
    // Karakter '*' sebelum tanda rata = pengisi, bukan spasi.
    println("  |{:*>10}|{:*<10}|{:*^10}|", "kanan", "kiri", "tengah");

    cout << "  --- angka ---\n";
    println("  desimal    : {:d}", 255);
    // {:x} hex huruf kecil, {:X} hex huruf besar, {:#x} + awalan 0x.
    println("  hex        : {:x} / {:X} / {:#x}", 255, 255, 255);
    println("  biner      : {:#b}", 10);
    println("  oktal      : {:#o}", 64);
    // {:06} = lebar minimum 6, kosongnya diisi angka 0.
    println("  padding    : [{:06}] [{:<6}] [{:^6}]", 42, 42, 42);
    println("  tanda      : {:+d} {:+d} {: d}", 5, -5, 5);

    cout << "  --- pecahan ---\n";
    println("  default    : {}", 3.14159265);
    // {:.2f} = tampilkan 2 digit di belakang koma.
    println("  fixed 2    : {:.2f}", 3.14159265);
    println("  scientific : {:.3e}", 31415.9265);
    println("  general    : {:.4g}", 31415.9265);
    println("  persen     : {:.1f}%", 87.456);

    cout << "  --- teks & karakter ---\n";
    println("  potong     : [{:.5}]", "pemrograman");
    println("  char       : [{}] [{}], int 66 as char: [{:c}]", 'A', 'B', 66);
    println("  bool       : {} / {}", true, false);

    // Lebar dinamis: kurung kurawal bersarang mengambil nilai dari argumen.
    int lebar = 15;
    println("  lebar dinamis: [{:{}}]", "dinamis", lebar);

    // Tabel rapi: format dipakai berulang.
    vector<BarisLaporan> data{
        {"Buku Tulis", 12, 5500.0},
        {"Pulpen", 3, 12500.0},
        {"Tas", 120, 175000.0},
    };

    cout << "\n  --- tabel ---\n";
    println("  {:<12} {:>6} {:>12}", "NAMA", "QTY", "HARGA");
    println("  {:-<12} {:->6} {:->12}", "", "", "");
    double total = 0.0;
    for (const auto& b : data) {
        println("  {:<12} {:>6} {:>12.2f}", b.nama, b.jumlah, b.harga);
        total += b.jumlah * b.harga;
    }
    println("  {:<12} {:>6} {:>12.2f}", "TOTAL", "", total);
}

// =============================================================================
// BAGIAN 3 - FORMAT STRING DICEK SAAT COMPILE
// =============================================================================
//
// std::format / std::print / std::println menerima `std::format_string<Args...>`
// yang dikonversi lewat consteval. Artinya kesalahan format = ERROR KOMPILASI.
//
// Contoh yang GAGAL DIKOMPILASI (jangan diaktifkan, ini hanya catatan):
//
//     std::println("{:d}", "teks");     // string diberi format integer
//     std::println("{} {}");            // argumen kurang
//     std::println("{}", 1, 2);         // argumen kelebihan? (compile error)
//     std::println("{:q}", 1);          // type 'q' tidak dikenal
//
// Keuntungan: bug cetak ditemukan sebelum program dijalankan.
// Konsekuensi: format string harus LITERAL (bisa dicek compiler). Kalau
// formatnya baru diketahui saat runtime (misal dari file konfigurasi),
// pakai std::vformat / std::vprint_unicode dengan std::make_format_args.
//
// PEMBANDING: printf TIDAK mengecek tipe. "%d" dengan double = UB diam-diam.

void demoCompileCheck() {
    cout << "\n=== BAGIAN 3: keamanan tipe ===\n";

    // Semua baris ini aman dan lolos compile.
    println("  int    : {}", 42);
    println("  double : {:.2f}", 42.0);
    println("  string : {}", string("ok"));

    // Kalau salah tipe, compiler menolak. Buktikan dengan mengomentari
    // salah satu baris di bawah lalu compile ulang:
    //
    //   std::println("{:d}", "bukan angka");     // error: invalid format
    //   std::println("{} {}", 1);                 // error: argumen kurang
    //
    // Inilah nilai jual terbesar <format> dibanding printf.
    cout << "  (contoh salah tipe ada di komentar; coba aktifkan)\n";
}

// =============================================================================
// BAGIAN 4 - format vs print vs println vs vformat
// =============================================================================
//
//   +-------------------+---------------------------+----------------------+
//   | Fungsi            | Hasil                     | Kapan dipakai        |
//   +-------------------+---------------------------+----------------------+
//   | std::format       | std::string               | simpan/gabung teks   |
//   | std::print        | tulis ke FILE*, no \n     | output cepat         |
//   | std::println      | tulis ke FILE*, + \n      | output baris         |
//   | std::vformat      | std::string, runtime fmt  | format dari variabel |
//   | std::format_to    | tulis ke iterator         | buffer sendiri       |
//   | std::formatted_size| panjang hasil (tanpa alok)| pra-alokasi buffer   |
//   +-------------------+---------------------------+----------------------+
//
// FILE* mana? std::print/println default stdout; bisa diberi FILE*:
//   std::println(stderr, "...");
//
// APAKAH println FLUSH? Standar tidak mewajibkan flush setelah newline.
// Kalau butuh pasti tampil (misal sebelum crash / prompt), pakai
// std::fflush(stdout) atau std::cout.flush() setelahnya.
//
// std::format_to: menulis ke output iterator, misal ke std::string,
// menghindari alokasi string perantara.
//
// std::formatted_size: hitung panjang dulu, lalu alokasi sekali.

void demoVarian() {
    cout << "\n=== BAGIAN 4: varian fungsi ===\n";

    // format -> string
    string s = format("  nilai = {:.3f}", 2.71828);
    cout << s << "\n";

    // format_to -> iterator (di sini: append ke string yang sudah ada)
    string buffer = "  awal";
    format_to(back_inserter(buffer), " | {} + {} = {}", 2, 3, 5);
    cout << buffer << "\n";

    // formatted_size -> ukuran hasil tanpa membangun string
    size_t n = formatted_size("  {:08.2f}", 3.5);
    cout << "  formatted_size = " << n << "\n";

    // vformat -> format string runtime (tidak dicek compile)
    auto formatRuntime = [](string_view fmt, int nilai) {
        return vformat(fmt, make_format_args(nilai));
    };
    cout << "  " << formatRuntime("runtime: {:>5}", 7) << "\n";

    // format ke std::print: hasilnya sama, tanpa string perantara.
    println("  print langsung: {:>5}", 7);
}

// =============================================================================
// BAGIAN 5 - FITUR C++23: FORMAT RANGE, TUPLE, STRING
// =============================================================================
//
// C++23 menambahkan formatter untuk RANGE dan TUPLE/PAIR. Ini sangat
// menyederhanakan debugging:
//
//   std::println("{}", std::vector{1, 2, 3});        // [1, 2, 3]
//   std::println("{}", std::map<std::string,int>{...}); // {"a": 1, "b": 2}
//   std::println("{}", std::pair{1, "satu"});        // (1, "satu")
//   std::println("{}", std::vector<std::vector<int>>{{1},{2,3}});
//                                                    // [[1], [2, 3]]
//
// String di dalam range diberi tanda kutip agar spasi terlihat:
//   std::vector<std::string>{"a b", "c"} -> ["a b", "c"]
//
// KITA TIDAK PERLU LAGI menulis loop cetak untuk debugging container.

void demoRangeFormat() {
    cout << "\n=== BAGIAN 5: format range & tuple ===\n";

    vector<int> angka{1, 2, 3, 4, 5};
    vector<string> kata{"satu", "dua kata"};
    vector<vector<int>> matriks{{1, 2}, {3, 4, 5}};

    // println bisa mencetak container langsung: [1, 2, 3, 4, 5].
    println("  vector<int>    : {}", angka);
    // String di dalam range diberi tanda kutip agar spasinya terlihat.
    println("  vector<string> : {}", kata);
    // Range bertingkat juga didukung: [[1, 2], [3, 4, 5]].
    println("  nested         : {}", matriks);
    println("  pair           : {}", pair{1, string("satu")});
    println("  tuple          : {}", tuple{1, 2.5, "tiga"});

    // Map tampil sebagai pasangan key: value.
    map<string, int> stok{{"apel", 4}, {"jeruk", 7}};
    println("  map            : {}", stok);

    // Spesifikasi format berlaku untuk elemen range:
    println("  elemen 2 desimal: {::.2f}", vector{1.0, 2.5, 3.14159});
    // (perhatikan dua titik dua: {: <spec> } dengan spec diawali ':')
}

// =============================================================================
// BAGIAN 6 - TABEL "CARA LAMA vs CARA BARU"
// =============================================================================
//
//   +---------------------------+----------------------------------------+
//   | iostream                  | <format>                               |
//   +---------------------------+----------------------------------------+
//   | cout << "x=" << x << "\n" | println("x={}", x)                     |
//   | setw(10) << left          | "{:<10}"                               |
//   | setprecision(2) << fixed  | "{:.2f}"                               |
//   | hex << x                  | "{:x}" / "{:#x}"                       |
//   | setfill('0') << setw(5)   | "{:05}"                                |
//   | boolalpha << b            | "{}" dengan bool -> true/false         |
//   | (tidak ada)               | format vector otomatis                 |
//   | salah tipe = UB           | salah tipe = compile error             |
//   | state nyangkut            | tidak ada state                        |
//   +---------------------------+----------------------------------------+
//
// CATATAN: iostream TETAP dipakai untuk input (std::cin) dan untuk kode
// lama. Materi ini bukan "wajib buang cout", tapi untuk OUTPUT BARU
// <format> hampir selalu lebih nyaman.

// =============================================================================
// BAGIAN 7 - JEBAKAN
// =============================================================================
//
// 1. GCC TERLALU TUA
//    <print> tidak ada di GCC 13. Pakai GCC 14+ (di mesin ini: GCC 16.1
//    di C:\msys64\ucrt64\bin). Tanpa itu: "fatal error: print: No such file".
//
// 2. LINK ERROR DI WINDOWS/GCC
//    undefined reference to `std::__open_terminal` -> tambahkan -lstdc++exp.
//    Ini hanya untuk std::print/println, bukan std::format.
//
// 3. newline vs flush
//    std::println menambah '\n', BUKAN flush. Jangan mengandalkannya untuk
//    output yang harus langsung terlihat (misal sebelum crash). Flush manual.
//
// 4. FORMAT RUNTIME
//    std::format(fmtDariUser, ...) tidak bisa karena butuh format_string
//    compile-time. Gunakan std::vformat + std::make_format_args. Tapi ingat:
//    format runtime TIDAK dicek; risiko exception std::format_error.
//
// 5. KURUNG KURAWAL
//    "{" harus ditulis "{{" dan "}" jadi "}}". Lupa = compile error.
//
// 6. CAMPUR INDEKS
//    "{} {1}" tidak valid. Pilih salah satu gaya.
//
// 7. ENUM
//    Belum ada formatter bawaan untuk enum class. Cetak dengan
//    std::to_underlying(e) atau static_cast<int>(e), atau buat formatter
//    sendiri (lihat LATIHAN 6).
//
// 8. LEBAR & UNICODE
//    Lebar dihitung dalam "code unit", bukan lebar visual. Emoji/aksara
//    gabungan bisa membuat kolom tidak rata. Untuk ASCII aman.
//
// 9. PREFERENSI LOKAL
//    Format angka memakai '.' desimal sesuai standar; belum mengikuti
//    locale secara default. Butuh std::locale untuk pemisah ribuan.
//
// 10. JANGAN PAKAI std::endl BERSAMA println
//     std::println sudah menambah newline; std::endl hanya untuk ostream.

// =============================================================================
// BAGIAN 8 - DEMO: LAPORAN & HEX DUMP
// =============================================================================

struct Produk {
    string nama;
    int stok;
    double harga;
};

void demoLaporan() {
    cout << "\n=== BAGIAN 8: laporan stok ===\n";

    vector<Produk> produk{
        {"Kopi Arabika", 7, 85000.0},
        {"Teh Melati", 0, 32000.0},
        {"Gula Aren", 25, 45000.0},
        {"Susu UHT", 3, 21000.0},
    };

    println("{:<15} {:>6} {:>12} {:>10}", "PRODUK", "STOK", "HARGA", "STATUS");
    println("{:=<15} {:=<6} {:=<12} {:=<10}", "", "", "", "");
    for (const auto& p : produk) {
        string status = p.stok == 0 ? "HABIS"
                           : p.stok < 5   ? "SEGERA"
                                          : "AMAN";
        println("{:<15} {:>6} {:>12.2f} {:>10}", p.nama, p.stok, p.harga, status);
    }

    // Hex dump sederhana: 8 byte per baris.
    cout << "\n  --- hex dump ---\n";
    const string teks = "C++23!";
    for (size_t i = 0; i < teks.size(); i += 8) {
        print("  {:04x}  ", i);
        for (size_t j = 0; j < 8; ++j) {
            if (i + j < teks.size()) {
                print("{:02x} ", static_cast<unsigned char>(teks[i + j]));
            } else {
                print("   ");
            }
        }
        print(" |");
        for (size_t j = 0; j < 8 && i + j < teks.size(); ++j) {
            unsigned char c = static_cast<unsigned char>(teks[i + j]);
            print("{}", (c >= 32 && c < 127) ? static_cast<char>(c) : '.');
        }
        println("|");
    }

    // Perbandingan langsung dengan iostream untuk hal yang sama.
    cout << "\n  --- versi iostream (pembanding) ---\n";
    cout << left << setw(15) << "PRODUK"
              << right << setw(6) << "STOK"
              << setw(12) << "HARGA" << "\n";
    for (const auto& p : produk) {
        cout << left << setw(15) << p.nama
                  << right << setw(6) << p.stok
                  << setw(12) << fixed << setprecision(2) << p.harga
                  << "\n";
    }
}

// =============================================================================
// MAIN
// =============================================================================
int main() {
    cout << "=============================================\n";
    cout << " MATERI 58 - std::print / println / format\n";
    cout << "=============================================\n\n";

    demoDasar();
    demoSpesifikasi();
    demoCompileCheck();
    demoVarian();
    demoRangeFormat();
    demoLaporan();

    cout << "\n=============================================\n";
    cout << " SELESAI. Kerjakan blok LATIHAN di bawah.\n";
    cout << "=============================================\n";
    return 0;
}

// =============================================================================
// LATIHAN
// =============================================================================
//  1. Buat tabel nilai mahasiswa (nama, tugas, uts, uas, akhir) memakai
//     std::println dengan kolom rata kanan dan 2 desimal. Hitung nilai akhir
//     = 0.3*tugas + 0.3*uts + 0.4*uas.
//  2. Cetak angka 1..20 dalam tabel 4 kolom memakai lebar dinamis dari
//     variabel (contoh: {:{}}).
//  3. Buat "progress bar" teks: lebar 30 karakter, isi '#' sesuai persen,
//     lalu cetak "{:>3}%" dengan 1 desimal.
//  4. Format tanggal dari struct {int hari, bulan, tahun;} menjadi
//     "2026-11-28" memakai padding nol. Lalu buat versi "28 Nov 2026".
//  5. Cetak std::map<std::string, std::vector<int>> langsung dengan println.
//     Lalu cetak hanya nilai terbesar per key.
//  6. Buat custom formatter untuk `enum class Level { Info, Warn, Error };`
//     sehingga `std::println("{}", Level::Warn)` menghasilkan "WARN".
//     Petunjuk: spesialisasi std::formatter<Level> dan parse().
//  7. Ganti minimal 3 bagian dari materi 46 (project akhir) yang memakai
//     cout << ... menjadi std::println, lalu bandingkan keterbacaannya.
//  8. Ukur: bandingkan waktu mencetak 100.000 baris dengan cout vs println
//     (gunakan std::chrono). Catat hasilnya di komentar file latihanmu.
// =============================================================================
