// =============================================================================
// MATERI 62 - STD::MDSPAN (VIEW MULTI-DIMENSI, C++23)  *** MATERI INTI ***
// =============================================================================
//
// MASALAH: C++ tidak punya array 2D/3D bawaan yang aman & fleksibel.
// Pilihan lama:
//
//   1. int arr[3][4];                  // ukuran tetap, cepat, tapi kaku
//   2. vector<vector<int>>            // baris terpisah di memori (jelek
//                                      // untuk cache), alokasi per baris
//   3. vector<int> + index manual      // cepat, tapi rumus i*cols+j rawan
//      data[i * cols + j]
//   4. pointer + stride                // fleksibel, tapi tidak type-safe
//
// C++23 memperkenalkan std::mdspan:
//
//     std::vector<double> data(rows * cols);
//     std::mdspan m(data.data(), rows, cols);   // view 2D di atas data
//     m[i, j] = 1.0;                            // indeks 2 dimensi
//
// KATA KUNCI: SPAN = view (tidak memiliki data) + MULTI-DIMENSI.
//   std::span  -> view 1D di atas memori contiguous.
//   std::mdspan-> view ND di atas memori contiguous + layout (stride).
//
// APA YANG DIDAPAT?
//   - indeks multi-dimensi yang type-safe: m[i, j] bukan data[i*cols+j].
//   - ekstensi (ukuran per dimensi) dinamis ATAU statis (compile time).
//   - layout bisa diganti: row-major, column-major, atau stride custom.
//   - nol overhead: mdspan hanya menyimpan pointer + extents + mapping.
//   - bisa membungkus memori milik siapa pun (vector, C array, buffer GPU).
//
// APA YANG TIDAK DIDAPAT?
//   - BUKAN pemilik data. Tidak ada alokasi, tidak ada free.
//   - TIDAK ada bounds checking. m[100, 100] di luar batas = UB.
//   - Belum ada di C++20. Butuh C++23 + compiler baru (GCC 14+).
//   - std::mdarray (pemilik data, C++26) belum ada di sini.
//
// PETA FILE:
//   BAGIAN 1 mdspan dasar & CTAD
//   BAGIAN 2 extents statis vs dinamis
//   BAGIAN 3 layout_right vs layout_left
//   BAGIAN 4 layout_stride & transpose tanpa salin
//   BAGIAN 5 operasi matriks (tambah, kali, transpose)
//   BAGIAN 6 jebakan & performa
//   BAGIAN 7 demo: citra grayscale
// =============================================================================

#include <array>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <mdspan>
#include <numeric>
#include <print>
#include <string>
#include <vector>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// Alias yang sering dipakai.
using Ext2 = dextents<size_t, 2>;
using Matriks = mdspan<double, Ext2>;   // 2D, ukuran runtime, row-major

// =============================================================================
// BAGIAN 1 - MDSPAN DASAR & CTAD
// =============================================================================
//
// TIPE LENGKAP:
//   std::mdspan<T, Extents, Layout = layout_right, Accessor = default_accessor<T>>
//
//   T        : tipe elemen
//   Extents  : ukuran tiap dimensi (statis dan/atau dinamis)
//   Layout   : cara memetakan indeks ND -> offset linear
//   Accessor : cara mengakses elemen (jarang disentuh)
//
// CTAD (Class Template Argument Deduction) membuat ini ringkas:
//
//     std::mdspan m(data.data(), 3, 4);   // 2D dinamis, T=double
//
// Sama dengan menulis:
//
//     std::mdspan<double, std::dextents<std::size_t, 2>> m(data.data(), 3, 4);
//
// CATATAN: hasil CTAD memakai extents DINAMIS (ukuran runtime), karena
// angka 3 dan 4 adalah nilai runtime, bukan parameter template.

void demoDasar() {
    cout << "=== BAGIAN 1: mdspan dasar ===\n";

    constexpr size_t baris = 2;
    constexpr size_t kolom = 3;

    // Data linear, row-major: [0 1 2 | 3 4 5]
    vector<double> data{
        1.0, 2.0, 3.0,
        4.0, 5.0, 6.0};

    // mdspan hanya "kacamata" 2D: data tetap milik vector.
    mdspan m(data.data(), baris, kolom);

    println("  rank      = {}", m.rank());
    println("  extent(0) = {}", m.extent(0));
    println("  extent(1) = {}", m.extent(1));
    println("  stride(0) = {}", m.stride(0));
    println("  stride(1) = {}", m.stride(1));

    cout << "  isi matriks:\n";
    for (size_t i = 0; i < m.extent(0); ++i) {
        cout << "    ";
        for (size_t j = 0; j < m.extent(1); ++j) {
            print("{:6.1f}", m[i, j]);
        }
        cout << "\n";
    }

    // Mengubah lewat mdspan = mengubah vector aslinya.
    // m[1,2] adalah elemen baris 1 kolom 2.
    m[1, 2] = 60.0;
    cout << "  data[5] setelah m[1,2] = 60: " << data[5] << "\n";

    // data_handle() memberi pointer mentah ke elemen pertama.
    cout << "  data_handle() == data.data(): "
              << (m.data_handle() == data.data()) << "\n";

    // Memetakan indeks ND ke offset linear (berguna untuk debug):
    println("  offset m[1,2] = {}", m.mapping()(1, 2));
}

// =============================================================================
// BAGIAN 2 - EXTENTS STATIS vs DINAMIS
// =============================================================================
//
// extents<IndexType, Ukuran0, Ukuran1, ...>
//   - angka > 0     : ukuran STATIS (diketahui compile time)
//   - std::dynamic_extent : ukuran DINAMIS (diberi saat runtime)
//
// Contoh:
//   std::extents<std::size_t, 3, 4>          // 3x4 statis
//   std::dextents<std::size_t, 2>            // 2D dinamis (3x4 runtime)
//   std::extents<std::size_t, 3, std::dynamic_extent>  // 3 baris, kolom runtime
//
// KENAPA STATIS?
//   - ukuran ikut jadi bagian tipe -> bisa dicek & dioptimasi compiler.
//   - loop dengan batas konstan bisa di-unroll.
//   - cocok untuk matriks kecil tetap (transform 3x3, matriks rotasi).
//
// KENAPA DINAMIS?
//   - ukuran baru diketahui saat runtime (input user, file, network).
//   - lebih fleksibel; biaya penyimpanan sedikit lebih besar.

void demoExtents() {
    cout << "\n=== BAGIAN 2: extents statis vs dinamis ===\n";

    // --- statis penuh ---
    array<int, 6> kecil{1, 2, 3, 4, 5, 6};
    mdspan<int, extents<size_t, 2, 3>> s(kecil.data());
    cout << "  statis 2x3: ";
    for (size_t i = 0; i < s.extent(0); ++i)
        for (size_t j = 0; j < s.extent(1); ++j)
            cout << s[i, j] << " ";
    cout << "\n";

    // Saat extents statis, constructor TIDAK menerima ukuran.
    // Ukuran sudah ada di tipe dan bisa dibaca compile time:
    static_assert(remove_cvref_t<decltype(s)>::extents_type::static_extent(0) == 2);
    static_assert(remove_cvref_t<decltype(s)>::extents_type::static_extent(1) == 3);

    // --- campuran: baris statis 2, kolom dinamis ---
    mdspan<int, extents<size_t, 2, dynamic_extent>>
        campur(kecil.data(), 3);
    println("  campuran: {} x {}", campur.extent(0), campur.extent(1));

    // --- dinamis penuh ---
    vector<int> besar(12);
    iota(besar.begin(), besar.end(), 0);
    mdspan<int, dextents<size_t, 2>> d(besar.data(), 3, 4);
    println("  dinamis : {} x {}", d.extent(0), d.extent(1));

    // Membuat sub-view ukuran lain dari data yang sama:
    mdspan<int, Ext2> sebagian(besar.data(), 2, 6);
    println("  reinterpretasi 2x6 dari data yang sama: {} x {}",
                 sebagian.extent(0), sebagian.extent(1));

    // CATATAN: extents dinamis disimpan di objek mdspan. Ukuran total data
    // harus >= hasil perkalian semua extent.
}

// =============================================================================
// BAGIAN 3 - LAYOUT_RIGHT vs LAYOUT_LEFT
// =============================================================================
//
// LAYOUT menentukan urutan penyimpanan:
//
//   layout_right (default) = row-major, seperti C:
//       offset(i,j) = i * cols + j
//       baris disimpan berurutan. Dipakai C, numpy default.
//
//   layout_left = column-major, seperti Fortran/MATLAB/BLAS:
//       offset(i,j) = i + j * rows
//       kolom disimpan berurutan.
//
// KENAPA PENTING?
//   - library numerik (LAPACK, cuBLAS) sering butuh layout tertentu.
//   - salah layout = hasil transpose/rusak, atau salinan tambahan.
//   - akses yang mengikuti layout = cache friendly.
//
// mdspan TIDAK mengubah data; ia hanya mengubah cara menghitung offset.
// Jadi memilih layout yang salah akan MEMBACA data dengan urutan berbeda.

void demoLayout() {
    cout << "\n=== BAGIAN 3: layout_right vs layout_left ===\n";

    vector<int> data{1, 2, 3, 4, 5, 6};

    // layout_right = row-major (baris dulu), layout_left = column-major.
    mdspan<int, Ext2, layout_right> kanan(data.data(), 2, 3);
    mdspan<int, Ext2, layout_left> kiri(data.data(), 2, 3);

    cout << "  data linear     : ";
    for (int x : data) cout << x << " ";
    cout << "\n";

    cout << "  layout_right 2x3:\n";
    for (size_t i = 0; i < 2; ++i) {
        cout << "    ";
        for (size_t j = 0; j < 3; ++j) cout << kanan[i, j] << " ";
        cout << "\n";
    }

    cout << "  layout_left 2x3:\n";
    for (size_t i = 0; i < 2; ++i) {
        cout << "    ";
        for (size_t j = 0; j < 3; ++j) cout << kiri[i, j] << " ";
        cout << "\n";
    }

    println("  stride right = ({}, {})", kanan.stride(0), kanan.stride(1));
    println("  stride left  = ({}, {})", kiri.stride(0), kiri.stride(1));

    // Verifikasi offset: right(1,2)=5, left(1,2)= ?
    println("  offset right(1,2) = {}", kanan.mapping()(1, 2));
    println("  offset left (1,2) = {}", kiri.mapping()(1, 2));
}

// =============================================================================
// BAGIAN 4 - LAYOUT_STRIDE & TRANSPOSE TANPA SALIN
// =============================================================================
//
// layout_stride memungkinkan stride bebas per dimensi. Ini berguna untuk:
//   - transpose tanpa menyalin data (tukar stride)
//   - mengambil kolom dari matriks besar
//   - membungkus memori dengan padding (misal baris 3 elemen, disimpan
//     dengan stride 4 karena alignment)
//
// Bentuk mapping:
//   std::layout_stride::mapping<Extents>(extents, std::array<stride...>)
//
// SYARAT: setiap offset (i0*s0 + i1*s1 + ...) harus di dalam buffer, dan
// tidak boleh ada dua indeks yang menunjuk offset sama (kalau dipakai untuk
// menulis data yang berbeda).

void demoStride() {
    cout << "\n=== BAGIAN 4: layout_stride & transpose ===\n";

    // Matriks 3x4 row-major.
    vector<int> data{
         1,  2,  3,  4,
         5,  6,  7,  8,
         9, 10, 11, 12};

    mdspan<int, Ext2> asli(data.data(), 3, 4);

    cout << "  asli 3x4:\n";
    for (size_t i = 0; i < 3; ++i) {
        cout << "    ";
        for (size_t j = 0; j < 4; ++j) print("{:4}", asli[i, j]);
        cout << "\n";
    }

    // Transpose VIEW: tukar stride, tanpa menyalin data.
    // transposed[a,b] akan membaca asli[b,a].
    using Mapping = layout_stride::mapping<Ext2>;
    Mapping mappingTranspose{Ext2{4, 3}, array<size_t, 2>{1, 4}};
    mdspan<int, Ext2, layout_stride> transposed(
        data.data(), mappingTranspose);

    cout << "  transposed view 4x3 (tanpa salin):\n";
    for (size_t i = 0; i < transposed.extent(0); ++i) {
        cout << "    ";
        for (size_t j = 0; j < transposed.extent(1); ++j) {
            print("{:4}", transposed[i, j]);
        }
        cout << "\n";
    }

    println("  stride transpose = ({}, {})",
                 transposed.stride(0), transposed.stride(1));

    // Membuktikan view: ubah lewat transposed = ubah asli.
    transposed[0, 2] = 99;   // == asli[2,0] == data[8]
    cout << "  asli[2,0] setelah transposed[0,2]=99: "
              << asli[2, 0] << "\n";

    // CATATAN: transpose view ini READ-WRITE karena datanya sama. Tapi
    // hati-hati menulis lewat dua view sekaligus; urutan akses tetap
    // ditentukan kode kita.

    // Padding: buffer 3x4 tapi tiap baris disimpan dengan stride 5.
    vector<int> padded(3 * 5, -1);
    {
        mdspan<int, Ext2, layout_stride> p(
            padded.data(),
            layout_stride::mapping<Ext2>{
                Ext2{3, 4}, array<size_t, 2>{5, 1}});
        int nilai = 1;
        for (size_t i = 0; i < 3; ++i)
            for (size_t j = 0; j < 4; ++j) p[i, j] = nilai++;
    }
    cout << "  buffer dengan padding (stride 5): ";
    for (int x : padded) cout << x << " ";
    cout << "\n";
}

// =============================================================================
// BAGIAN 5 - OPERASI MATRIKS
// =============================================================================
//
// Semua fungsi menerima mdspan BY VALUE (murah: pointer + extents).
// Perhatikan bahwa parameter sebaiknya `std::mdspan<T, E, L>` dengan
// layout yang eksplisit, atau template agar menerima layout apa pun.

// Tambah: A + B -> C. Semua harus berukuran sama.
void tambahMatriks(mdspan<const double, Ext2> a,
                   mdspan<const double, Ext2> b,
                   mdspan<double, Ext2> c) {
    for (size_t i = 0; i < a.extent(0); ++i)
        for (size_t j = 0; j < a.extent(1); ++j)
            c[i, j] = a[i, j] + b[i, j];
}

// Perkalian: A (n x m) * B (m x p) -> C (n x p).
void kaliMatriks(mdspan<const double, Ext2> a,
                 mdspan<const double, Ext2> b,
                 mdspan<double, Ext2> c) {
    // c[i,j] = jumlah a[i,k] * b[k,j] untuk semua k.
    for (size_t i = 0; i < a.extent(0); ++i) {
        for (size_t j = 0; j < b.extent(1); ++j) {
            double jumlah = 0.0;
            for (size_t k = 0; k < a.extent(1); ++k) {
                jumlah += a[i, k] * b[k, j];
            }
            c[i, j] = jumlah;
        }
    }
}

// Transpose ke buffer baru.
void transposeKe(mdspan<const double, Ext2> src,
                 mdspan<double, Ext2> dst) {
    for (size_t i = 0; i < src.extent(0); ++i)
        for (size_t j = 0; j < src.extent(1); ++j)
            dst[j, i] = src[i, j];
}

template <class M>
void cetakMatriks(string_view nama, const M& m) {
    println("  {} ({}x{}):", nama, m.extent(0), m.extent(1));
    for (size_t i = 0; i < m.extent(0); ++i) {
        cout << "    ";
        for (size_t j = 0; j < m.extent(1); ++j) {
            print("{:8.2f}", m[i, j]);
        }
        cout << "\n";
    }
}

void demoMatriks() {
    cout << "\n=== BAGIAN 5: operasi matriks ===\n";

    // A = 2x3, B = 2x3
    vector<double> da{1, 2, 3, 4, 5, 6};
    vector<double> db{6, 5, 4, 3, 2, 1};
    vector<double> dc(6, 0.0);

    mdspan<double, Ext2> a(da.data(), 2, 3);
    mdspan<double, Ext2> b(db.data(), 2, 3);
    mdspan<double, Ext2> c(dc.data(), 2, 3);

    tambahMatriks(a, b, c);
    cetakMatriks("A + B", mdspan<const double, Ext2>(c));
    // CATATAN: mdspan<double> otomatis dikonversi ke mdspan<const double>
    // saat dipakai sebagai parameter, jadi cast eksplisit di atas opsional.

    // Perkalian: A(2x3) * Bt(3x2) -> 2x2
    vector<double> dbt{6, 3, 5, 2, 4, 1};   // transpose B, 3x2
    mdspan<double, Ext2> bt(dbt.data(), 3, 2);
    vector<double> dk(4, 0.0);
    mdspan<double, Ext2> k(dk.data(), 2, 2);

    kaliMatriks(a, bt, k);
    cetakMatriks("A * B^T", mdspan<const double, Ext2>(k));

    // Transpose A -> 3x2
    vector<double> dt(6, 0.0);
    mdspan<double, Ext2> t(dt.data(), 3, 2);
    transposeKe(a, t);
    cetakMatriks("A^T", mdspan<const double, Ext2>(t));
}

// =============================================================================
// BAGIAN 6 - JEBAKAN & PERFORMA
// =============================================================================
//
// 1. UMUR DATA
//      std::mdspan<double, Ext2> m(std::vector<double>(6).data(), 2, 3);
//      // vector temporary hancur -> m dangling. mdspan TIDAK memiliki data.
//    Pastikan pemilik data hidup lebih lama dari mdspan.
//
// 2. TANPA BOUNDS CHECK
//      m[2, 0] pada matriks 2x3 -> UB (bukan exception).
//    Kalau butuh aman: cek manual sebelum akses, atau pakai at() buatan
//    sendiri. Jangan andalkan mdspan untuk validasi.
//
// 3. UKURAN DATA KURANG
//      vector<double> v(5); std::mdspan m(v.data(), 2, 3);  // butuh 6
//    mdspan tidak tahu ukuran buffer, jadi tidak bisa menolak. Itu tanggung
//    jawab pemanggil.
//
// 4. LAYOUT TIDAK COCOK
//    Mengirim layout_left ke fungsi yang menganggap row-major = data
//    terbaca transposed. Tulis fungsi template atau layout eksplisit.
//
// 5. OPERATOR[] vs OPERATOR()
//    C++23 memakai m[i,j] (operator[] dengan banyak indeks). Sebelum
//    C++23, mdspan memakai m(i,j). Di kode lama/paper kamu mungkin lihat
//    bentuk kurung. Keduanya merujuk konsep yang sama.
//
// 6. STRIDE BUKAN "UKURAN"
//    stride(0) = jarak antar baris dalam elemen, BUKAN jumlah kolom,
//    kecuali layout_right tanpa padding.
//
// 7. PERFORMANCE
//    Urutan loop menentukan cache hit. Untuk layout_right, iterasi kolom
//    di dalam (j) seperti biasa. Untuk layout_left, tukar: i di dalam.
//    Salah urutan bisa 5-10x lebih lambat untuk matriks besar.
//
// 8. BUKAN PENGGANTI vector
//    mdspan tidak mengalokasikan. Untuk memiliki data, tetap pakai vector
//    (atau std::mdarray di C++26). mdspan adalah "kacamata" 2D.
//
// 9. RETURN DARI FUNGSI
//    Mengembalikan mdspan yang menunjuk data lokal fungsi = dangling.
//    Kembalikan container pemiliknya, atau mdspan ke data milik pemanggil.
//
// 10. ALIGNMENT & AKSESOR
//     Untuk SIMD/GPU, accessor khusus bisa dipakai. Untuk pemula, cukup
//     default_accessor.

// =============================================================================
// BAGIAN 7 - DEMO: CITRA GRAYSCALE
// =============================================================================
//
// Citra grayscale = matriks piksel 0..255. Operasi umum:
//   - brighten (tambah nilai, clamp)
//   - threshold (biner)
//   - flip horizontal (transpose + reverse)
//   - blur 3x3 sederhana
//
// Semua tanpa vector<vector>; data tetap 1D contiguous.

using Citra = mdspan<unsigned char, Ext2>;

void demoCitra() {
    cout << "\n=== BAGIAN 7: citra grayscale ===\n";

    constexpr size_t lebar = 6;
    constexpr size_t tinggi = 4;

    // Pola sederhana: gradien + kotak terang.
    vector<unsigned char> piksel(lebar * tinggi);
    Citra img(piksel.data(), tinggi, lebar);

    for (size_t i = 0; i < tinggi; ++i)
        for (size_t j = 0; j < lebar; ++j)
            img[i, j] = static_cast<unsigned char>(30 + i * 20 + j * 10);

    img[1, 1] = 255;
    img[1, 2] = 255;
    img[2, 1] = 255;
    img[2, 2] = 255;

    auto tampil = [](string_view nama, const auto& m) {
        println("  {}:", nama);
        for (size_t i = 0; i < m.extent(0); ++i) {
            cout << "    ";
            for (size_t j = 0; j < m.extent(1); ++j) {
                print("{:4}", static_cast<int>(m[i, j]));
            }
            cout << "\n";
        }
    };

    tampil("asli", img);

    // Brighten +50 dengan clamp.
    vector<unsigned char> terang(piksel.size());
    Citra imgTerang(terang.data(), tinggi, lebar);
    for (size_t i = 0; i < tinggi; ++i)
        for (size_t j = 0; j < lebar; ++j) {
            int v = img[i, j] + 50;
            imgTerang[i, j] = static_cast<unsigned char>(v > 255 ? 255 : v);
        }
    tampil("brighten +50", imgTerang);

    // Threshold 128 -> 0/255.
    vector<unsigned char> biner(piksel.size());
    Citra imgBiner(biner.data(), tinggi, lebar);
    for (size_t i = 0; i < tinggi; ++i)
        for (size_t j = 0; j < lebar; ++j)
            imgBiner[i, j] = img[i, j] >= 128 ? 255 : 0;
    tampil("threshold 128", imgBiner);

    // Flip horizontal: baca dari kanan ke kiri.
    vector<unsigned char> cermin(piksel.size());
    Citra imgCermin(cermin.data(), tinggi, lebar);
    for (size_t i = 0; i < tinggi; ++i)
        for (size_t j = 0; j < lebar; ++j)
            imgCermin[i, j] = img[i, lebar - 1 - j];
    tampil("flip horizontal", imgCermin);

    // Blur 3x3 rata-rata (tanpa tepi).
    vector<unsigned char> blur(piksel.size());
    Citra imgBlur(blur.data(), tinggi, lebar);
    for (size_t i = 0; i < tinggi; ++i) {
        for (size_t j = 0; j < lebar; ++j) {
            if (i == 0 || j == 0 || i + 1 == tinggi || j + 1 == lebar) {
                imgBlur[i, j] = img[i, j];   // tepi: salin
                continue;
            }
            unsigned total = 0;
            for (int di = -1; di <= 1; ++di)
                for (int dj = -1; dj <= 1; ++dj) {
                    total += img[i + static_cast<size_t>(di),
                                 j + static_cast<size_t>(dj)];
                }
            imgBlur[i, j] = static_cast<unsigned char>(total / 9);
        }
    }
    tampil("blur 3x3", imgBlur);
}

// =============================================================================
// MAIN
// =============================================================================
int main() {
    cout << "=============================================\n";
    cout << " MATERI 62 - std::mdspan (C++23)\n";
    cout << "=============================================\n\n";

    demoDasar();
    demoExtents();
    demoLayout();
    demoStride();
    demoMatriks();
    demoCitra();

    cout << "\n=============================================\n";
    cout << " SELESAI. Kerjakan blok LATIHAN di bawah.\n";
    cout << "=============================================\n";
    return 0;
}

// =============================================================================
// LATIHAN
// =============================================================================
//  1. Buat mdspan 3x3 dari vector<int> 9 elemen. Isi dengan tabel perkalian
//     (i+1)*(j+1), lalu cetak rapi.
//  2. Ulangi BAGIAN 4 untuk transpose, tetapi baca saja (jangan menulis).
//     Bandingkan jumlah salinan memori dengan transposeKe().
//  3. Buat fungsi `double rataBaris(std::mdspan<const double, Ext2>, size_t i)`
//     yang menjumlahkan satu baris. Uji pada matriks 4x5.
//  4. Implementasikan perkalian matriks dengan URUTAN LOOP yang berbeda
//     (i-k-j / i-j-k) lalu ukur waktu untuk ukuran 300x300. Jelaskan mana
//     yang paling cache-friendly untuk layout_right.
//  5. Pakai layout_left untuk matriks 3x4, lalu tulis transpose view yang
//     benar (stride ditukar). Pastikan transposed[a,b] == asli[b,a].
//  6. Buat "matriks rotasi 2D" 2x2 statis (extents<size_t,2,2>) dan
//     kalikan dengan vektor posisi (x,y) memakai mdspan 1D.
//  7. Tantangan: buat fungsi template yang menerima mdspan dengan layout
//     apa pun:
//         template <class Layout>
//         void isi(std::mdspan<double, Ext2, Layout> m);
//     lalu panggil dengan layout_right, layout_left, dan layout_stride.
//  8. Jelaskan dengan kata-katamu: kenapa mdspan disebut "view" dan apa
//     konsekuensinya untuk umur data? Tulis 3 aturan praktis.
// =============================================================================
