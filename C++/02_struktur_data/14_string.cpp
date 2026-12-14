// =============================================================================
// MATERI 14 - STRING (TEKS)
// =============================================================================
//
// C++ memiliki 2 jenis string:
//   1. C-style string : char nama[] = "Budi";  (perlu #include <cstring>)
//   2. std::string    : std::string nama = "Budi";  (REKOMENDASI - modern)
//
// OPERASI PENTING std::string:
//   s.length() / s.size()      -> panjang string (jumlah karakter)
//   s[i]                        -> karakter pada indeks i
//   s.at(i)                     -> sama seperti s[i] tapi aman (cek batas)
//   s.substr(pos, len)          -> potongan string
//   s.find(needle)              -> posisi substring (npos jika tidak ada)
//   s.replace(pos, len, baru)   -> ganti bagian string
//   s.insert(pos, teks)         -> sisipkan teks
//   s.erase(pos, len)           -> hapus bagian string
//   s.append() / s +=           -> gabung string
//   s.compare() / ==            -> perbandingan string
//   s + s                       -> konkatenasi
//   std::stoi(s), std::stod(s)  -> ubah string ke angka
//   std::to_string(angka)       -> ubah angka ke string
//   std::getline(cin, s)         -> baca satu baris penuh
//
// =============================================================================

#include <iostream>
#include <string>
#include <algorithm>    // untuk std::reverse, std::sort
#include <cctype>      // untuk std::toupper, std::tolower
#include <sstream>     // untuk std::stringstream
#include <vector>      // untuk std::vector

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

int main() {
    // -------------------------------------------------------------------------
    // 1. MEMBUAT DAN MENYALIN STRING
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Dasar string ===\n";

    string nama = "Budi Santoso";
    string kosong;
    string salinan = nama;

    cout << "Nama    : " << nama << "\n";
    cout << "Panjang : " << nama.length() << " karakter\n";
    cout << "Kosong? : " << (kosong.empty() ? "ya" : "tidak") << "\n";
    cout << "Salinan : " << salinan << "\n";

    // Mengakses karakter
    cout << "\nKarakter pertama : " << nama[0] << "\n";
    cout << "Karakter ke-5   : " << nama[4] << "\n";
    cout << "Karakter terakhir: " << nama[nama.length() - 1] << "\n";

    // Mengubah karakter (string bisa diubah Unlike const char*)
    string ubah = nama;
    ubah[0] = 'B';
    cout << "setelah ubah[0]='B': " << ubah << "\n";

    // -------------------------------------------------------------------------
    // 2. GABUNG (KONKATENASI) STRING
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Konkatenasi ===\n";
    string depan = "Selamat ";
    string belakang = "Datang";
    string sapaan = depan + belakang + " di kelas!";
    cout << sapaan << "\n";

    // Append
    string pesan = "Halo";
    pesan += " Dunia";
    pesan += '!';
    cout << "Setelah append: " << pesan << "\n";

    // -------------------------------------------------------------------------
    // 3. SUBSTRING & PENCARIAN
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Substring & find ===\n";
    string kalimat = "Belajar C++ itu menyenangkan";

    cout << "Kalimat       : " << kalimat << "\n";
    cout << "substr(0,7)   : " << kalimat.substr(0, 7) << "\n";
    cout << "substr(8)     : " << kalimat.substr(8) << "\n";
    cout << "find(\"C++\")  : " << kalimat.find("C++") << "\n";
    cout << "find(\"Java\") : " << kalimat.find("Java")
              << " (npos = tidak ditemukan)\n";

    if (kalimat.find("C++") != string::npos) {
        cout << "Teks 'C++' ADA di dalam kalimat.\n";
    }

    // -------------------------------------------------------------------------
    // 4. MENGUBAH & MENGHAPUS BAGIAN STRING
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: replace, insert, erase ===\n";
    string teks = "Saya suka kopi";
    cout << "Awal   : " << teks << "\n";

    teks.replace(9, 4, "teh");                 // ganti "kopi" (4 huruf) jadi "teh"
    cout << "Replace: " << teks << "\n";

    teks.insert(4, "sedang ");                // sisipkan di indeks 4
    cout << "Insert : " << teks << "\n";

    teks.erase(4, 7);                         // hapus "sedang "
    cout << "Erase  : " << teks << "\n";

    // -------------------------------------------------------------------------
    // 5. PERBANDINGAN STRING
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Perbandingan string ===\n";
    string a = "apel", b = "banana";
    cout << "a == b : " << (a == b) << "\n";
    cout << "a != b : " << (a != b) << "\n";
    cout << "a < b  : " << (a < b) << " (perbandingan leksikografis)\n";
    cout << "a > b  : " << (a > b) << "\n";

    // -------------------------------------------------------------------------
    // 6. MENGUBAH HURUF BESAR/KECIL
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Uppercase / lowercase ===\n";
    string judul = "belajar cpp advanced";
    string besar, kecil;

    for (char c : judul) {
        besar += static_cast<char>(toupper(c));
        kecil += static_cast<char>(tolower(c));
    }
    cout << "Original: " << judul << "\n";
    cout << "Upper   : " << besar << "\n";
    cout << "Lower   : " << kecil << "\n";

    // -------------------------------------------------------------------------
    // 7. MENGUBAH ANGKA <-> STRING
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Konversi angka <-> string ===\n";
    int angka = 12345;
    string teksAngka = to_string(angka);
    cout << "to_string(12345) : " << teksAngka << "\n";

    string input = "456";
    int hasilKonversi = stoi(input);
    cout << "stoi(\"456\")     : " << hasilKonversi << "\n";

    string inputDesimal = "78.9";
    double hasilDesimal = stod(inputDesimal);
    cout << "stod(\"78.9\")    : " << hasilDesimal << "\n";

    // -------------------------------------------------------------------------
    // 8. MEMBALIKKAN & MENGURUTKAN STRING
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: Reverse & sort string ===\n";
    string kata = "C++";
    reverse(kata.begin(), kata.end());
    cout << "Reverse 'C++' : " << kata << "\n";

    string namaDaftar = "budi adi citra";
    cout << "Kalimat asli  : " << namaDaftar << "\n";

    // Urutkan kata-kata (menggunakan vector + sort)
    vector<string> kataKata = {"budi", "adi", "citra"};
    sort(kataKata.begin(), kataKata.end());
    cout << "Kata urut    : ";
    for (const auto& k : kataKata) cout << k << " ";
    cout << "\n";

    // -------------------------------------------------------------------------
    // 9. MEMISAHKAN KALIMAT MENJADI KATA (stringstream)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 9: Memecah kalimat menjadi kata ===\n";
    string teksKalimat = "Belajar C++ itu menyenangkan dan menantang";
    string kataNow;
    int jumlahKata = 0;
    stringstream ss(teksKalimat);

    while (ss >> kataNow) {
        jumlahKata++;
        cout << "  Kata " << jumlahKata << ": " << kataNow << "\n";
    }
    cout << "Total kata: " << jumlahKata << "\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Program "Cek Palindrom" - kata sama dibaca dari depan/belakang.
//   2. Program "Hitung Frekuensi Huruf" pada sebuah kalimat (pakai map).
//   3. Program "Validasi Email" sederhana (harus ada @ dan . sebelum/ sesudahnya).
//   4. Program "Kapitalisasi Setiap Kata" (title case).
//   5. Program "Hapus Semua Spasi" dan "Ganti Semua Kemunculan" pada string.
//   6. Buat fungsi `bool apakahPalindrom(const std::string& s)`.
//   7. Tulis fungsi yang membalik setiap kata dalam kalimat (balik per kata).
// =============================================================================
