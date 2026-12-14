// =============================================================================
// MATERI 18 - FUNGSI REKURSIF
// =============================================================================
//
// REKURSI = fungsi yang memanggil DIRINYA SENDIRI.
// Setiap pemanggilan harus mendekati "base case" (kondisi berhenti).
//
// ANATOMI:
//   int fungsi(int n) {
//       if (kondisiBerhenti) return nilai;   // BASE CASE
//       return fungsi(n - 1) + ...;           // RECURSIVE CASE
//   }
//
// CONTOH: faktorial(n) = n * (n-1) * ... * 1
//   faktorial(5) = 5 * faktorial(4)
//                = 5 * 4 * faktorial(3)
//                = ...
//                = 5 * 4 * 3 * 2 * faktorial(1) = 120
//
// STACK OVERFLOW: rekursi yang tidak pernah berhenti akan menumpuk frame
// sampai kehabisan memori stack -> crash.
//
// REKURSI VS ITERASI:
//   - Rekursif : lebih mudah dibaca untuk masalah yang secara alami terpecah
//                (trees, traversal, divide & conquer)
//   - Iteratif : lebih hemat memori & biasanya lebih cepat
//
// =============================================================================

#include <iostream>
#include <string>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// Deklarasi fungsi di depan main
int hitungTanpaBaseCase(int n);

// ---------------------------------------------------------------------------
// 1. FAKTORIAL - REKURSI
// ---------------------------------------------------------------------------
int faktorial(int n) {
    if (n <= 1) return 1;                      // base case
    return n * faktorial(n - 1);               // recursive case
}

// ---------------------------------------------------------------------------
// 2. FAKTORIAL - ITERASI (untuk perbandingan)
// ---------------------------------------------------------------------------
int faktorialIterasi(int n) {
    int hasil = 1;
    for (int i = 2; i <= n; i++) hasil *= i;
    return hasil;
}

// ---------------------------------------------------------------------------
// 3. FIBONACCI - REKURSI (naive)
//   0, 1, 1, 2, 3, 5, 8, 13, 21, ...
// ---------------------------------------------------------------------------
int fibonacci(int n) {
    if (n <= 1) return n;                      // base case
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// ---------------------------------------------------------------------------
// 4. FIBONACCI - REKURSI DENGAN MEMOIZATION (menghindari hitung ulang)
// ---------------------------------------------------------------------------
long fibonacciMemo(long n, long& langkah) {
    if (n <= 1) return n;
    langkah++;
    return fibonacciMemo(n - 1, langkah) + fibonacciMemo(n - 2, langkah);
}

// ---------------------------------------------------------------------------
// 5. FIBONACCI - ITERASI (O(n), paling cepat)
// ---------------------------------------------------------------------------
long fibonacciIterasi(int n) {
    if (n <= 1) return n;
    long a = 0, b = 1, c = 0;
    for (int i = 2; i <= n; i++) {
        c = a + b;
        a = b;
        b = c;
    }
    return c;
}

// ---------------------------------------------------------------------------
// 6. PANGGILAN REKURSI BERTINGKAT (menggambar pohon)
// ---------------------------------------------------------------------------
void cetakPohon(int level, const string& prefix) {
    if (level == 0) {
        cout << "daun\n";
        return;
    }
    cout << prefix << "-> Level " << level << "\n";
    cetakPohon(level - 1, prefix + "  [kiri] ");
    cetakPohon(level - 1, prefix + "  [kanan] ");
}

// ---------------------------------------------------------------------------
// 7. REKURSI UNTUK MENGHITUNG PANGKAT & PEMBALIKAN STRING
// ---------------------------------------------------------------------------
int pangkat(int basis, int eksponen) {
    if (eksponen == 0) return 1;
    return basis * pangkat(basis, eksponen - 1);
}

string balikkan(const string& s) {
    if (s.size() <= 1) return s;
    return balikkan(s.substr(1)) + s[0];
}

// ---------------------------------------------------------------------------
// 8. FAKTORIAL TAIL RECURSION (optimasi stack)
// ---------------------------------------------------------------------------
long faktorialTail(int n, long accumulator = 1) {
    if (n <= 1) return accumulator;
    return faktorialTail(n - 1, accumulator * n);
}

int main() {
    // -------------------------------------------------------------------------
    // 1. FAKTORIAL
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Faktorial ===\n";
    cout << "faktorial(5) rekursif  = " << faktorial(5) << "\n";
    cout << "faktorial(5) iterasi   = " << faktorialIterasi(5) << "\n";
    cout << "faktorial(10) rekursif = " << faktorial(10) << "\n";
    cout << "faktorial(10) iterasi  = " << faktorialIterasi(10) << "\n";
    cout << "faktorial(20) rekursif = " << faktorial(20) << "\n";

    // Tail recursion
    cout << "faktorial(20) tail     = " << faktorialTail(20) << "\n";

    // -------------------------------------------------------------------------
    // 2. FIBONACCI
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Fibonacci ===\n";
    cout << "Deret: ";
    for (int i = 0; i < 10; i++) {
        cout << fibonacci(i) << " ";
    }
    cout << "\n";

    long langkah = 0;
    long hasilMemo = fibonacciMemo(25, langkah);
    cout << "fibonacci(25) memo     = " << hasilMemo
              << " (" << langkah << " pemanggilan rekursif)\n";

    langkah = 0;
    long hasilNaive = fibonacci(25);
    cout << "fibonacci(25) naive    = " << hasilNaive << " (lebih lambat)\n";
    cout << "fibonacci(25) iterasi  = " << fibonacciIterasi(25) << "\n";

    // -------------------------------------------------------------------------
    // 3. MELACAK JEJAK REKURSI (memahami alur pemanggilan)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Melacak alur rekursi ===\n";
    cout << "faktorial(4) dipanggil sebagai:\n";
    cout << "  4 * faktorial(3)\n";
    cout << "  4 * 3 * faktorial(2)\n";
    cout << "  4 * 3 * 2 * faktorial(1)\n";
    cout << "  = 4 * 3 * 2 * 1 = " << faktorial(4) << "\n";

    // -------------------------------------------------------------------------
    // 4. PANGKAT
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Pangkat ===\n";
    cout << "pangkat(2, 10) = " << pangkat(2, 10) << "\n";
    cout << "pangkat(3, 5)  = " << pangkat(3, 5) << "\n";
    cout << "pangkat(5, 0)  = " << pangkat(5, 0) << " (base case)\n";

    // -------------------------------------------------------------------------
    // 5. MEMBALIKKAN STRING
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Membalik string rekursif ===\n";
    string teks = "C++";
    cout << " balikkan(\"" << teks << "\") = " << balikkan(teks) << "\n";
    cout << " balikkan(\"Indonesia\") = " << balikkan("Indonesia") << "\n";

    // -------------------------------------------------------------------------
    // 6. PANGGILAN REKURSI BERTINGKAT (pohon biner)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Pohon rekursif ===\n";
    cetakPohon(3, "");

    // -------------------------------------------------------------------------
    // 7. PERINGATAN: STACK OVERFLOW
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Peringatan stack overflow ===\n";
    cout << "Fungsi hitungTanpaBaseCase() memanggil dirinya tanpa kondisi\n";
    cout << "berhenti -> stack akan penuh -> program crash (stack overflow).\n";
    cout << "JANGAN dijalankan (komentari baris pemanggilnya bila perlu).\n";
    // std::cout << hitungTanpaBaseCase(999999) << "\n";   // <-- JANGAN diaktifkan

    // Referensi ke fungsi berbahaya di atas (supaya compiler tidak mengeluh)
    (void)hitungTanpaBaseCase;

    return 0;
}

// ---------------------------------------------------------------------------
// Fungsi berbahaya tanpa base case (hanya untuk demonstrasi)
//
// PERINGATAN: fungsi ini BENAR-BENAR tidak pernah berhenti (stack overflow).
// Compiler memberi warning -Winfinite-recursion. Itu memang INTENDED
// di sini - materi ini menjelaskan apa yang SALAH kalau base case lupa ditulis.
// Karena itu warning-nya kita redam HANYA di fungsi ini, dan fungsi ini
// pun tidak pernah dipanggil (lihat (void)hitungTanpaBaseCase di main).
// ---------------------------------------------------------------------------
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winfinite-recursion"
int hitungTanpaBaseCase(int n) {
    return n + hitungTanpaBaseCase(n + 1);   // tidak pernah berhenti
}
#pragma GCC diagnostic pop

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Tulis rekursi untuk: sum of digits, power, gcd (FPB), reverse number.
//   2. Tulis fungsi yang mengecek apakah sebuah array terurut (sorted).
//   3. Tulis rekursi untuk binomial coefficient / Pascal's triangle.
//   4. Hitung berapa kali fungsi dipanggil saat menghitung fibonacci(10),
//      bandingkan dengan versi memoization.
//   5. Tulis rekursi untuk "tower of hanoi" (pindah 3 cakram dengan 2 tiang).
//   6. Konversi rekursif ke iteratif untuk faktorial, fibonacci, dan reverse.
// =============================================================================
