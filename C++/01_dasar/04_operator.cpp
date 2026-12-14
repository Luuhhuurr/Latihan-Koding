// =============================================================================
// MATERI 04 - OPERATOR (ARITMATIKA, PERBANDINGAN, LOGIKA, BITWISE, PENUGASAN)
// =============================================================================
//
// OPERATOR ARITMATIKA:
//   + (tambah), - (kurang), * (kali), / (bagi), % (modulo/sisa)
//
// PERHATIAN DIVISI BULAT:
//   7 / 2  -> 3   (int / int = int, bagian desimal DIBUANG)
//   7.0/2  -> 3.5 (salah satu operand double -> hasil double)
//   7 % 2  -> 1   (sisa pembagian)
//
// OPERATOR PERBANDINGAN -> menghasilkan bool (true/false):
//   == (sama dengan), != (tidak sama), > , < , >= , <=
//
// OPERATOR LOGIKA:
//   && (AND), || (OR), ! (NOT)
//
// OPERATOR PENUGASAN GABUNGAN: += , -= , *= , /= , %=
//
// OPERATOR BITWISE: & , | , ^ , ~ , << , >>
//
// OPERATOR TERNARY (kondisional): kondisi ? nilaiJikaTrue : nilaiJikaFalse
//
// SHORT-CIRCUIT EVALUATION:
//   A && B  -> B hanya dievaluasi jika A true
//   A || B  -> B hanya dievaluasi jika A false
//
// =============================================================================

#include <iostream>
#include <iomanip>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

int main() {
    int a = 17, b = 5;

    // -------------------------------------------------------------------------
    // 1. OPERATOR ARITMATIKA
    // -------------------------------------------------------------------------
    cout << "=== OPERATOR ARITMETIKA ===\n";
    cout << "a = " << a << ", b = " << b << "\n\n";
    cout << "a + b = " << (a + b) << "\n";
    cout << "a - b = " << (a - b) << "\n";
    cout << "a * b = " << (a * b) << "\n";
    cout << "a / b = " << (a / b) << "   (pembagian bulat, 17/5 = 3)\n";
    cout << "a %% b = " << (a % b) << "  (sisa pembagian, 17%%5 = 2)\n";

    // Tanda kurung dibutuhkan agar hasil tidak ambigu!
    cout << "(a + b) * 2 = " << ((a + b) * 2) << "\n";
    cout << "a + b * 2   = " << (a + b * 2) << " (perkalian didahulukan)\n";

    // Konversi ke double agar hasil tidak terpotong
    cout << "a / b (double) = " << (static_cast<double>(a) / b) << "\n";

    // Increment & Decrement
    int counter = 0;
    cout << "\ncounter   = " << counter << "\n";
    cout << "counter++ = " << counter++ << " (nilai lama, lalu nambah)\n";
    cout << "counter   = " << counter << "\n";
    cout << "++counter = " << ++counter << " (tambah dulu, lalu cetak)\n";
    cout << "counter   = " << counter << "\n";
    cout << "counter-- = " << counter-- << "\n";
    cout << "--counter = " << --counter << "\n";

    // -------------------------------------------------------------------------
    // 2. OPERATOR PENUGASAN GABUNGAN
    // -------------------------------------------------------------------------
    cout << "\n=== OPERATOR PENUGASAN GABUNGAN ===\n";
    int nilai = 100;
    cout << "nilai awal    : " << nilai << "\n";
    nilai += 50;   cout << "nilai += 50   : " << nilai << "\n";
    nilai -= 30;   cout << "nilai -= 30   : " << nilai << "\n";
    nilai *= 2;    cout << "nilai *= 2    : " << nilai << "\n";
    nilai /= 4;    cout << "nilai /= 4    : " << nilai << "\n";
    nilai %= 7;    cout << "nilai %= 7    : " << nilai << "\n";

    // -------------------------------------------------------------------------
    // 3. OPERATOR PERBANDINGAN (menghasilkan true=1 / false=0)
    // -------------------------------------------------------------------------
    cout << "\n=== OPERATOR PERBANDINGAN ===\n";
    cout << "a == b : " << (a == b) << "\n";
    cout << "a != b : " << (a != b) << "\n";
    cout << "a >  b : " << (a >  b) << "\n";
    cout << "a <  b : " << (a <  b) << "\n";
    cout << "a >= b : " << (a >= b) << "\n";
    cout << "a <= b : " << (a <= b) << "\n";

    // Perbandingan string (menggunakan operator == pada std::string)
    string x = "apel", y = "jeruk";
    cout << "x == y : " << (x == y) << " (perbandingan string)\n";

    // -------------------------------------------------------------------------
    // 4. OPERATOR LOGIKA
    // -------------------------------------------------------------------------
    cout << "\n=== OPERATOR LOGIKA ===\n";
    bool benar = true, salah = false;
    cout << "benar && salah : " << (benar && salah) << "\n";
    cout << "benar || salah : " << (benar || salah) << "\n";
    cout << "!benar         : " << (!benar) << "\n";
    cout << "!salah         : " << (!salah) << "\n";

    // Tabel kebenaran
    cout << "\n--- Tabel Kebenaran ---\n";
    cout << "A     B     A && B   A || B\n";
    for (bool A : {true, false}) {
        for (bool B : {true, false}) {
            cout << boolalpha;
            cout << setw(6) << A << setw(6) << B
                      << setw(8) << (A && B)
                      << setw(8) << (A || B) << "\n";
        }
    }
    cout << noboolalpha;

    // Short-circuit: operand kanan TIDAK dievaluasi jika operand kiri sudah menentukan
    int efekSamping = 0;
    bool p = false && (++efekSamping > 0);
    cout << "\nShort-circuit: p = " << boolalpha << p
              << ", efekSamping = " << efekSamping
              << " (tidak bertambah karena && short-circuit)\n";
    cout << noboolalpha;

    // -------------------------------------------------------------------------
    // 5. OPERATOR TERNARY (kondisional satu baris)
    // -------------------------------------------------------------------------
    cout << "\n=== OPERATOR TERNARY ===\n";
    int angka = 75;
    string status = (angka >= 70) ? "LULUS" : "TIDAK LULUS";
    cout << "Nilai " << angka << " -> " << status << "\n";

    // Contoh ternary bersarang (mini nilai mutlak)
    int nilaiX = -10, nilaiY = 5;
    int maks = (nilaiX > nilaiY) ? ((nilaiX > 0) ? nilaiX : nilaiY)
                                  : ((nilaiY > 0) ? nilaiY : nilaiX);
    cout << "Nilai terbesar dari " << nilaiX << " dan " << nilaiY
              << " = " << maks << "\n";

    // -------------------------------------------------------------------------
    // 6. OPERATOR BITWISE (untuk bilangan bulat)
    // -------------------------------------------------------------------------
    cout << "\n=== OPERATOR BITWISE ===\n";
    unsigned int bitP = 12;   // 1100
    unsigned int bitQ = 10;   // 1010
    cout << "p     = " << bitP << " (1100)\n";
    cout << "q     = " << bitQ << " (1010)\n";
    cout << "p & q  = " << (bitP & bitQ) << " (AND  -> 1000)\n";
    cout << "p | q  = " << (bitP | bitQ) << " (OR   -> 1110)\n";
    cout << "p ^ q  = " << (bitP ^ bitQ) << " (XOR  -> 0110)\n";
    cout << "~p     = " << (~bitP) << " (NOT)\n";
    cout << "p << 1 = " << (bitP << 1) << " (geser kiri = kali 2)\n";
    cout << "p >> 1 = " << (bitP >> 1) << " (geser kanan = bagi 2)\n";

    // -------------------------------------------------------------------------
    // 7. PRIORITAS OPERATOR
    // -------------------------------------------------------------------------
    cout << "\n=== PRIORITAS OPERATOR ===\n";
    cout << "2 + 3 * 4       = " << 2 + 3 * 4 << " (kali dulu)\n";
    cout << "(2 + 3) * 4     = " << (2 + 3) * 4 << "\n";
    cout << "10 - 4 - 3      = " << 10 - 4 - 3 << " (kiri ke kanan)\n";
    cout << "2 + 3 == 5      = " << (2 + 3 == 5) << " (perbandingan terakhir)\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Buat program kalkulator sederhana dari 2 angka input + operator
//      (+, -, *, /, %) memakai switch.
//   2. Tampilkan tabel perkalian 1-10 untuk angka yang diinput user.
//   3. Ubah operator ternary menjadi if-else biasa, bandingkan panjang kode.
//   4. Cetak hasil dari 5 << 3 dan 5 >> 1 dalam representasi biner.
// =============================================================================
