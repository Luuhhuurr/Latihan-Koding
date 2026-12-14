// =============================================================================
// MATERI 01 - HELLO WORLD & STRUKTUR DASAR PROGRAM
// =============================================================================
//
// STRUKTUR DASAR PROGRAM C++:
//   1. #include <...>  -> menyertakan pustaka (library)
//   2. using namespace std;  -> memakai nama-nama standar (std::cout, dll)
//   3. int main()    -> fungsi utama, WAJIB ada, di sinilah program dimulai
//   4. return 0;    -> mengembalikan nilai ke sistem operasi
//
// CATATAN PENTING:
//   - Setiap statement diakhiri titik koma (;)
//   - Tanda kurung kurawal { } menandai blok kode
//   - Kode di dalam // hanya komentar, tidak dieksekusi
//   - Program C++ SELALU dijalankan mulai dari main()
//
// CARA MENJALANKAN:
//   g++ -std=c++17 01_hello_world.cpp -o hello_world
//   ./hello_world        (Linux/Mac)
//   ./hello_world.exe    (Windows)
//
// =============================================================================

#include <iostream>   // untuk std::cout dan std::cin

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// Fungsi hello() mengembalikan string (const char* / std::string)
void hello() {
    cout << "\n[Halo dari fungsi hello()]\n";
}

int main() {
    // 1. Mencetak teks sederhana ke layar
    cout << "Halo, Dunia! Selamat datang di belajar C++.\n";

    // 2. Menampilkan baris kosong (newline)
    cout << "\n";

    // 3. Mencetak teks tanpa baris baru di akhir (endl vs "\n")
    cout << "Nama saya ";
    cout << "Mahasiswa IT\n";

    cout << "Jurusan: Teknik Informatika\n";

    // 4. std::endl = newline + flush (membayar paksa isi buffer ke layar)
    cout << "Kota: Jakarta" << endl;

    // 5. Menggabungkan beberapa output dengan operator << (chaining)
    cout << "\nTotal price: " << 10000 + 5000
              << " (tambah PPN 10%)\n";

    // 6. Memanggil fungsi buatan sendiri
    hello();

    // 7. Urutan escape sequence pada string
    cout << "\nEscape sequence:\n";
    cout << "  \\  -> backslash\n";
    cout << "  \n  -> baris baru\n";
    cout << "  \t  -> tab\n";
    cout << "  \"  -> tanda kutip\n";

    // 8. Menampilkan karakter ASCII
    cout << "\nKode ASCII 'A' = " << static_cast<int>('A') << "\n";

    // return 0 -> artinya program berakhir dengan sukses (tidak ada error)
    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Ubah teks sapaan menjadi nama Anda sendiri, lalu compile ulang.
//   2. Hapus baris "using" (kalau ada) dan buktikan program error ->
//      menjelaskan kenapa std:: perlu ditulis sebelum cout.
//   3. Tambahkan output karakter ASCII untuk huruf 'Z'.
// =============================================================================
