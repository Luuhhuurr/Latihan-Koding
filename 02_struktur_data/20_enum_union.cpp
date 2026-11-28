// =============================================================================
// MATERI 20 - ENUM, ENUM CLASS, UNION, DAN TYPEDEF
// =============================================================================
//
// ENUM = daftar konstanta bernama (bilangan bulat) dengan tipe data sendiri.
//
//   enum Warna { Merah, Hijau, Biru };          // enum unscoped (biasa)
//   enum class Status { Aktif, Nonaktif };      // enum scoped (REKOMENDASI)
//
// PERBEDAAN ENUM vs ENUM CLASS:
//
//   | Aspek            | enum biasa        | enum class          |
//   |------------------|-------------------|---------------------|
//   | Sifat konstanta  | implisit int     | tipe sendiri        |
//   | Konversi ke int  | boleh (otomatis) | TIDAK boleh          |
//   | Scope            |_global (bocor)   | di dalam enum class |
//   | Nama konstanta   | bisa bentrok     | aman                |
//   | Underlying type  | default int       | bisa dipilih        |
//
// UNION = dipakai untuk HEMAT MEMORI: satu blok memori dipakai bergantian oleh
//         beberapa tipe data (hanya satu yang aktif pada satu waktu).
//         Berisiko - gunakan struct biasanya.
//
// TYPEDEF / using = memberi nama lain untuk sebuah tipe data.
//
// =============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <utility>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// ---------------------------------------------------------------------------
// ENUM BIASA (unscoped) - konstantanya langsung jadi anggota scope global
// ---------------------------------------------------------------------------
enum StatusPesanan {
    PESANAN_BARU,
    PESANAN_DIPROSES,
    PESANAN_DIKIRIM,
    PESANAN_SELESAI
};

enum Prioritas {
    RENDAH = 1,
    SEDANG = 5,
    TINGGI = 10
};

// ---------------------------------------------------------------------------
// ENUM CLASS (scoped) - lebih aman & modern
// ---------------------------------------------------------------------------
enum class Warna {
    Merah,
    Hijau,
    Biru,
    Kuning
};

enum class Arah : int {            // explicit underlying type
    Utara = 0,
    Timur = 1,
    Selatan = 2,
    Barat = 3
};

enum class LevelError {
    Info,
    Peringatan,
    Error
};

// Deklarasi fungsi di depan main
string pesan(LevelError level);

// ---------------------------------------------------------------------------
// UNION - semua member berbagi satu alamat memori
// ---------------------------------------------------------------------------
union DataNilai {
    int    i;
    float  f;
    char   c[4];
};

// ---------------------------------------------------------------------------
// TYPEDEF dan using
// ---------------------------------------------------------------------------
typedef int             Bilangan;          // typedef (gaya C)
using   Teks              = string;       // using (gaya C++ modern, lebih baik)
using   Point           = pair<int, int>;

struct Titik {
    int x, y;
};

int main() {
    // -------------------------------------------------------------------------
    // 1. ENUM BIASA
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Enum biasa ===\n";
    StatusPesanan status = PESANAN_BARU;
    cout << "Status pesanan : " << status << " (nilai " << static_cast<int>(status) << ")\n";

    // Enum biasa bisa langsung dibandingkan dengan int
    if (status == PESANAN_BARU) {
        cout << "Pesanan masih baru.\n";
    }

    cout << "\nUrutan nilai enum:\n";
    cout << "  BARU     = " << static_cast<int>(PESANAN_BARU) << "\n";
    cout << "  DIPROSES = " << static_cast<int>(PESANAN_DIPROSES) << "\n";
    cout << "  DIKIRIM  = " << static_cast<int>(PESANAN_DIKIRIM) << "\n";
    cout << "  SELESAI  = " << static_cast<int>(PESANAN_SELESAI) << "\n";

    // Perulangan enum biasa
    cout << "\nSemua status:\n";
    for (int s = PESANAN_BARU; s <= PESANAN_SELESAI; s++) {
        cout << "  " << s << " ";
    }
    cout << "\n";

    // Nilai enum yang ditentukan manual
    cout << "\nPrioritas: RENDAH=" << RENDAH << ", SEDANG=" << SEDANG
              << ", TINGGI=" << TINGGI << "\n";

    // -------------------------------------------------------------------------
    // 2. ENUM CLASS (scoped) - lebih aman
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Enum class ===\n";
    Warna warna = Warna::Merah;

    // Harus menulis scope-nya
    cout << "Warna : " << static_cast<int>(warna) << "\n";

    if (warna == Warna::Merah) {
        cout << "Warna merah terdeteksi.\n";
    }

    // Tidak bisa langsung jadi int (harus cast)
    // int w = warna;                 // <-- ERROR, harus static_cast
    int nilaiWarna = static_cast<int>(warna);
    cout << "Nilai int : " << nilaiWarna << "\n";

    // Perulangan enum class (dengan cast)
    cout << "Semua warna: ";
    for (int i = 0; i <= static_cast<int>(Warna::Kuning); i++) {
        cout << static_cast<int>(static_cast<Warna>(i)) << " ";
    }
    cout << "\n";

    // -------------------------------------------------------------------------
    // 3. ENUM CLASS DENGAN UNDERLYING TYPE + KONVERSI EKSPLISIT
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Arah (enum class dengan underlying type) ===\n";
    Arah arah = Arah::Timur;
    cout << "Arah : " << static_cast<int>(arah) << "\n";

    // Konversi int -> enum harus eksplisit
    int input = 2;
    Arah dariInput = static_cast<Arah>(input);
    cout << "Input 2 menjadi : " << static_cast<int>(dariInput) << "\n";

    // -------------------------------------------------------------------------
    // 4. ENUM SEBAGAI PARAMETER FUNGSI
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Enum pada fungsi ===\n";
    cout << pesan(LevelError::Error) << "\n";
    cout << pesan(LevelError::Info) << "\n";

    // -------------------------------------------------------------------------
    // 5. UNION
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Union ===\n";
    DataNilai data;
    cout << "sizeof(union) = " << sizeof(data) << " byte (ukuran member terbesar)\n";
    cout << "sizeof(int)   = " << sizeof(int) << " byte\n";

    data.i = 65;                 // tulis sebagai int
    cout << "data.i = " << data.i << "\n";
    cout << "data.c[0] = " << data.c[0]
              << " (huruf dari byte pertama yang sama)\n";

    // PERINGATAN:_union_ hanya bisa menyimpan SATU tipe pada satu waktu

    // -------------------------------------------------------------------------
    // 6. TYPEDEF DAN USING
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: typedef & using ===\n";
    Bilangan angka = 42;
    Teks   kalimat = "Halo, typedef dan using";

    cout << "Bilangan : " << angka << "\n";
    cout << "Teks     : " << kalimat << "\n";

    using Daftar = vector<int>;   // alias untuk std::vector<int>
    Daftar angka2 = {10, 20, 30};
    cout << "Jumlah isi Daftar : " << angka2.size() << "\n";

    return 0;
}

// ---------------------------------------------------------------------------
// Fungsi yang menerima enum class
// ---------------------------------------------------------------------------
string pesan(LevelError level) {
    switch (level) {
        case LevelError::Info:       return "[INFO] Pesan informasi.";
        case LevelError::Peringatan: return "[PERINGATAN] Hati-hati.";
        case LevelError::Error:      return "[ERROR] Terjadi kesalahan.";
    }
    return "[?] Level tidak dikenal.";
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Buat enum class Hari {Senin, Selasa, ...} dan tampilkan jadwal.
//   2. Buat enum class LevelPekerjaan {Junior, Senior, Lead} dengan nilai
//      underlying eksplisit (1, 2, 3) dan fungsi hitung gaji.
//   3. Buat enum untuk jenis transaksi (Debet/Kredit) lalu buat struct
//      rekening yang menyimpan saldo.
//   4. Demonstrasikan bahwa enum class TIDAK bisa di-assign dari int tanpa cast.
//   5. Gunakan enum class sebagai index array (misal harga per level).
//   6. Ubah union menjadi struct dengan anonymous union (pola umum di C).
// =============================================================================
