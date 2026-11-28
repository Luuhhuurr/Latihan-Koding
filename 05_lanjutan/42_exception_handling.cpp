// =============================================================================
// MATERI 42 - EXCEPTION HANDLING (PENANGANAN PENCECAHAN)
// =============================================================================
//
// EXCEPTION adalah mechanism untuk menangani error saat program BERJALAN
// (runtime error), tanpa harus mengecek semua kemungkinan error satu per satu.
//
// 3 KEYWORD:
//
//   try     : blok kode yang mungkin melempar exception
//   catch   : menangkap & menangani exception
//   throw   : melempar exception
//
// BLOK DASAR:
//
//   try {
//       // kode yang mungkin error
//   } catch (const std::exception& e) {
//       // tangani error
//   }
//
// JENIS EXCEPTION STANDAR:
//
//   | Exception              | Kapan dilempar                          |
//   |------------------------|------------------------------------------|
//   | std::runtime_error     | error saat runtime (umum)              |
//   | std::invalid_argument  | argumen tidak valid                     |
//   | std::out_of_range      | indeks di luar jangkauan                |
//   | std::overflow_error    | nilai terlalu besar                    |
//   | std::logic_error       | kesalahan logika program                |
//   | std::bad_alloc         | gagal alokasi memori                   |
//   | std::domain_error      | nilai di luar domain yang valid         |
//   | division by zero       | runtime error bawaan C++               |
//
// URUTAN PENANGANAN: dari YANG KHUSUS ke YANG UMUM
//   (jika catch (std::exception&) diletakkan paling atas, yang khusus
//    tidak akan pernah dieksekusi)
//
// RE-THROW: catch (...) { throw; }  -> melempar ulang exception yang sama
//
// CUSTOM EXCEPTION: buat class turunan dari std::exception
//
// CATATAN PENTING:
//   - Exception propagation: fungsi TIDAK perlu mengecek error,
//     cukup melempar exception dan biarkan yang di atas menanganinya
//   - Jangan melempar exception untuk kondisi normal (pakai return value)
//   - Exception punya biaya (overhead) - hindari di loop yang sangat sering
//   - Di destructor, exception TIDAK boleh dilempar (akan terminate)
//
// =============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cmath>
#include <fstream>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// ---------------------------------------------------------------------------
// 1. CUSTOM EXCEPTION (class turunan std::exception)
// ---------------------------------------------------------------------------
class SaldoTidakCukup : public runtime_error {
public:
    double saldoSekarang;
    double jumlahDiminta;

    SaldoTidakCukup(double saldo, double jumlah)
        : runtime_error("Saldo tidak cukup untuk transaksi"),
          saldoSekarang(saldo), jumlahDiminta(jumlah) {}

    const char* what() const noexcept override {
        return "Saldo tidak cukup untuk transaksi";
    }
};

class UsiaTidakValid : public invalid_argument {
public:
    UsiaTidakValid(int usia)
        : invalid_argument("Usia tidak valid (harus 0-150)") {
        (void)usia;
    }
};

// ---------------------------------------------------------------------------
// 2. FUNGSI YANG MELEMPAR EXCEPTION
// ---------------------------------------------------------------------------
double bagi(double a, double b) {
    if (b == 0.0) {
        throw domain_error("Pembagian dengan nol tidak diperbolehkan!");
    }
    return a / b;
}

void setUmur(int& umur) {
    if (umur < 0 || umur > 150) {
        throw UsiaTidakValid(umur);
    }
}

void tarikTunai(double saldo, double jumlah) {
    if (jumlah > saldo) {
        throw SaldoTidakCukup(saldo, jumlah);
    }
    cout << "  Tarik Rp " << jumlah << " berhasil.\n";
}

int aksesArray(const vector<int>& data, int indeks) {
    if (indeks < 0 || indeks >= static_cast<int>(data.size())) {
        throw out_of_range("Indeks " + to_string(indeks) +
                                " di luar jangkauan (0-" +
                                to_string(data.size() - 1) + ")");
    }
    return data[indeks];
}

// ---------------------------------------------------------------------------
// 3. FUNGSI YANG MENANGANI EXCEPTION DI DALAMNYA
// ---------------------------------------------------------------------------
double bagiAman(double a, double b, bool* berhasil) {
    try {
        *berhasil = true;
        return a / b;
    } catch (const domain_error& e) {
        *berhasil = false;
        cerr << "  [Ditangani internal] " << e.what() << "\n";
        return 0.0;
    }
}

// Deklarasi fungsi di depan main
void prosesPesanan();
double sqrtAman(double x);

int main() {
    // -------------------------------------------------------------------------
    // 1. TRY-CATCH SEDERHANA
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: try-catch sederhana ===\n";
    try {
        cout << "  Menghitung 10.0 / 0.0 (hasilnya inf, bukan error) ...\n";
        double hasil = 10.0 / 0.0;      // floating point:_inf, bukan error
        cout << "  Hasil: " << hasil << "\n";
    } catch (const exception& e) {
        cout << "  Error tertangkap: " << e.what() << "\n";
    }

    try {
        cout << "  Membagi 10 dengan 0 ...\n";
        double hasil = bagi(10.0, 0.0);
        cout << "  Hasil: " << hasil << "\n";
    } catch (const domain_error& e) {
        cout << "  Error tertangkap: " << e.what() << "\n";
    }

    // -------------------------------------------------------------------------
    // 2. MENANGANI BEBERAPA JENIS EXCEPTION
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Beberapa jenis exception ===\n";
    try {
        cout << "  Akses array indeks 10 ...\n";
        vector<int> data = {1, 2, 3};
        int nilai = aksesArray(data, 10);
        cout << "  Nilai: " << nilai << "\n";
    } catch (const out_of_range& e) {
        cout << "  [out_of_range] " << e.what() << "\n";
    } catch (const exception& e) {
        cout << "  [exception umum] " << e.what() << "\n";
    }

    // -------------------------------------------------------------------------
    // 3. URUTAN CATCH (KHUSUS -> UMUM)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Urutan catch (khusus ke umum) ===\n";
    try {
        cout << "  Memanggil setUmur(-5) ...\n";
        int umur = -5;
        setUmur(umur);
    } catch (const UsiaTidakValid& e) {
        cout << "  [UsiaTidakValid] " << e.what() << "\n";
    } catch (const invalid_argument& e) {
        cout << "  [invalid_argument] " << e.what() << "\n";
    } catch (const exception& e) {
        cout << "  [exception] " << e.what() << "\n";
    }

    // -------------------------------------------------------------------------
    // 4. MULTIPLE EXCEPTION DALAM SATU BLOK
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Multiple exception ===\n";
    try {
        try {
            cout << "  Level 1: melempar exception...\n";
            throw runtime_error("Exception dari level 1");
        } catch (const exception& e) {
            cout << "  Level 2: menangkap lalu melempar ulang -> "
                      << e.what() << "\n";
            throw;      // RE-THROW: lempar ulang exception yang sama
        }
    } catch (const runtime_error& e) {
        cout << "  Level 3: menangkap kembali -> " << e.what() << "\n";
    }

    // -------------------------------------------------------------------------
    // 5. CUSTOM EXCEPTION DENGAN DATA TAMBAHAN
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Custom exception ===\n";
    try {
        cout << "  Tarik Rp 1.000.000 dari saldo Rp 500.000 ...\n";
        tarikTunai(500000.0, 1000000.0);
    } catch (const SaldoTidakCukup& e) {
        cout << "  [SaldoTidakCukup] " << e.what() << "\n";
        cout << "    Saldo saat ini : Rp " << e.saldoSekarang << "\n";
        cout << "    Diminta       : Rp " << e.jumlahDiminta << "\n";
        cout << "    Kurang        : Rp "
                  << (e.jumlahDiminta - e.saldoSekarang) << "\n";
    }

    // -------------------------------------------------------------------------
    // 6. EXCEPTION PROPAGATION
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Exception propagation ===\n";
    cout << "  Fungsi yang melempar error tidak perlu mengeceknya,\n";
    cout << "  cukup biarkan exception naik ke level yang bisa menangani.\n";

    try {
        prosesPesanan();
    } catch (const exception& e) {
        cout << "  Ditangani di main: " << e.what() << "\n";
    }

    // -------------------------------------------------------------------------
    // 7. PENANGANAN DI DALAM FUNGSI
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Penanganan internal ===\n";
    bool berhasil = false;
    double hasil = bagiAman(10.0, 2.0, &berhasil);
    cout << "  10 / 2 = " << hasil << " (berhasil: "
              << (berhasil ? "ya" : "tidak") << ")\n";

    hasil = bagiAman(10.0, 0.0, &berhasil);
    cout << "  10 / 0 = " << hasil << " (berhasil: "
              << (berhasil ? "ya" : "tidak") << ")\n";

    // -------------------------------------------------------------------------
    // 8. CATCH (...) - MENANGANI SEMUA EXCEPTION
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: catch(...) ===\n";
    try {
        cout << "  Melempar exception kode 42 ...\n";
        throw 42;      // melompar nilai int (bukan objek exception)
    } catch (const exception& e) {
        cout << "  [std::exception] " << e.what() << "\n";
    } catch (int kode) {
        cout << "  [int] Kode error: " << kode << "\n";
    } catch (...) {
        cout << "  [unknown] Exception tidak dikenal\n";
    }

    // -------------------------------------------------------------------------
    // 9. THROW SEBAGAI FUNGSI (NO-EXCEPTION PATH)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 9: Fungsi dengan jalur throw ===\n";
    try {
        cout << "  sqrt(-1) = " << sqrtAman(-1.0) << "\n";
    } catch (const domain_error& e) {
        cout << "  [domain_error] " << e.what() << "\n";
    }

    try {
        cout << "  sqrt(16)  = " << sqrtAman(16.0) << "\n";
    } catch (const exception& e) {
        cout << "  [error] " << e.what() << "\n";
    }

    // -------------------------------------------------------------------------
    // 10. TRY-CATCH DI DALAM LOOP
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 10: try-catch dalam loop ===\n";
    vector<int> nilaiUji = {10, 0, 5, 0, 8};
    for (int pembagi : nilaiUji) {
        try {
            cout << "  100 / " << pembagi << " = " << bagi(100.0, pembagi)
                      << "\n";
        } catch (const domain_error& e) {
            cout << "  100 / " << pembagi << " -> ERROR: " << e.what() << "\n";
        }
    }

    return 0;
}

// ---------------------------------------------------------------------------
// Fungsi yang melempar exception (propagation)
// ---------------------------------------------------------------------------
void prosesPesanan() {
    cout << "  [prosesPesanan] Memproses...\n";
    throw runtime_error("Gagal memproses pesanan: stok habis");
}

// ---------------------------------------------------------------------------
// Fungsi sqrt yang melempar exception untuk input negatif
// ---------------------------------------------------------------------------
double sqrtAman(double x) {
    if (x < 0) {
        throw domain_error("Akar kuadrat dari bilangan negatif");
    }
    return sqrt(x);
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Buat program kalkulator yang aman: input tidak valid -> exception
//      (bukan crash).
//   2. Buat class_exception hierarchy: Exception -> DatabaseException ->
//      ConnectionException / QueryException.
//   3. Tulis fungsi yang membaca file dan melempar exception jika file tidak
//      ada / tidak bisa dibuka.
//   4. Tulis fungsi validasi form (nama, email, umur) yang melempar exception
//      dengan pesan berbeda untuk setiap jenis kesalahan.
//   5. Demonstrasikan exception safety: objek yang sudah dibuat SEBELUM
//      exception terjadi harus tetap dihancurkan dengan benar (RAII).
//   6. Bandingkan biaya (overhead) try-catch vs pengecekan manual dengan
//      chrono (loop 10 juta kali).
// =============================================================================
