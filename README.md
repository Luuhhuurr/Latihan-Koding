# Belajar & Latihan C++

Folder ini adalah kurikulum belajar C++ dari nol sampai C++23, disusun
sebagai file materi mandiri. Setiap file berisi penjelasan, kode demo yang
bisa dijalankan, dan latihan di bagian akhir.

Total: **64 materi** dalam 7 section, plus 2 project akhir
(`46_project_akhir.cpp` dan `64_project_analisis.cpp`).

## Struktur

| Folder | Materi | Fokus |
|--------|--------|-------|
| `01_dasar` | 01-12 | Hello world, variabel & tipe data, input/output, operator, if/else, switch, for, while, do-while, break/continue, nested loop, range-for |
| `02_struktur_data` | 13-21 | Array, string, pointer, reference, fungsi, rekursi, struct, enum/union, scope & lifetime |
| `03_oop` | 22-33 | Class, encapsulation, inheritance, polymorphism, abstract class, constructor/destructor, operator overloading, static/const, friend, virtual destructor, composition |
| `04_template_stl` | 34-39 | Template fungsi & kelas, `vector`, `map`/`set`, algoritma STL, lambda |
| `05_lanjutan` | 40-46 | Namespace, file I/O, exception, smart pointer, move semantics, `optional`/`variant`, **project akhir 1** |
| `06_modern_cpp` | 47-56 | CRTP, variadic template, SFINAE/traits, concepts, type erasure, ranges C++20, `constexpr`, coroutine, concurrency, modules (C++20) |
| `07_cpp23` | 57-64 | `expected`, `print`/`format`, ranges C++23, deducing this, upgrade pustaka, `mdspan`, `generator`, **project akhir 2** (C++23) |

Peta materi lengkap tiap section ada di README masing-masing (baru section
06 dan 07 yang punya README; lihat banner komentar tiap file untuk yang lain).

## Kompiler

Ada dua toolchain di mesin ini:

| Section | Standar | Compiler | Perintah |
|---------|---------|----------|----------|
| 01-06 | C++17 / C++20 | GCC 13.2 (`g++` di PATH) | `g++ -std=c++20 ...` |
| 07 | C++23 | GCC 16.1 (`C:\msys64\ucrt64\bin\g++.exe`) | `g++ -std=c++23 ... -lstdc++exp` |

Section 06 butuh `-pthread` untuk materi concurrency (55). Section 07 butuh
`-lstdc++exp` karena `std::print`, `std::stacktrace`, dan `std::generator`.

## Cara Build Satu File

GCC 13.2 (materi 01-06):

```powershell
g++ -std=c++20 -Wall -Wextra -o materi01 "01_dasar\01_hello_world.cpp"
.\materi01.exe
```

GCC 16.1 (materi 57-64):

```powershell
$g = "C:\msys64\ucrt64\bin\g++.exe"
& $g -std=c++23 -Wall -Wextra -pedantic -o materi57 "07_cpp23\57_expected.cpp" -lstdc++exp
.\materi57.exe
```

## Cara Build Satu Folder

PowerShell, semua file `.cpp` di satu folder:

```powershell
$g = "C:\msys64\ucrt64\bin\g++.exe"   # atau "g++" untuk section 01-06
Get-ChildItem "07_cpp23\*.cpp" | ForEach-Object {
    & $g -std=c++23 -Wall -Wextra -pedantic `
        -o (Join-Path $env:TEMP $_.BaseName) $_.FullName -lstdc++exp
    if ($LASTEXITCODE -eq 0) { "OK   $($_.Name)" } else { "GAGAL $($_.Name)" }
}
```

Bash (MSYS2) untuk section lama:

```bash
cd 05_lanjutan
for f in *.cpp; do
  g++ -std=c++20 -Wall -Wextra -pthread -o "${f%.cpp}" "$f" || echo "GAGAL: $f"
done
```

## Konvensi Setiap File

1. **Banner komentar** di atas: masalah yang dipecahkan, konsep inti,
   prasyarat, status compiler, dan peta bagian.
2. **BAGIAN 1..N**: satu konsep per bagian, dijelaskan sebelum kode.
3. **Kode demo** di dalam fungsi `demo...()` agar `main()` tetap ringkas.
4. **Output berlabel** supaya mudah dicocokkan dengan kode.
5. **Blok LATIHAN** di akhir file: tugas bertingkat, tanpa jawaban.
6. File mandiri: satu file = satu program yang bisa di-compile sendiri.
7. **`using namespace std;`** di awal file supaya kode ringkas dan mudah
   dibaca (`cout`, `vector`, `string` tanpa `std::`). Di komentar, nama
   lengkapnya tetap ditulis (`std::vector`) agar kamu tahu asal-usulnya.
   Catatan: di proyek nyata, hindari `using namespace std;` di file header
   (`.h`/`.hpp`) karena bisa menimbulkan konflik nama di file lain.

## Cara Belajar yang Disarankan

1. Baca banner, lalu compile & jalankan **tanpa mengubah** apa pun.
2. Baca per bagian sambil mencocokkan output dengan kode.
3. Ubah satu hal (tipe, kondisi, urutan loop) dan amati efeknya.
4. Sengaja buat error: hapus `;`, salah tipe, akses di luar batas. Baca
   pesan compiler — itu keterampilan tersendiri.
5. Kerjakan `LATIHAN`. Simpan jawaban di file baru, jangan menimpa materi.
6. Jangan lanjut sebelum bisa menjelaskan "kenapa", bukan cuma "bagaimana".

Urutan cepat bila ingin fokus:

- **Ingin cepat bisa coding:** 01 → 02 → 03 → 04 → 05
- **Ingin siap interview:** tambah 06 (47-50) dan 07 (57, 59, 61)
- **Ingin menulis library:** 04 → 06 (47-51) → 07 (60, 63)
- **Ingin membuat aplikasi:** 05 (41-46) → 07 (57, 58, 64)

## Progress

Centang setelah materi dibaca, dijalankan, dan latihannya dikerjakan.

- [ ] `01_dasar` (12 materi)
- [ ] `02_struktur_data` (9 materi)
- [ ] `03_oop` (12 materi)
- [ ] `04_template_stl` (6 materi)
- [ ] `05_lanjutan` (7 materi + project)
- [ ] `06_modern_cpp` (10 materi)
- [ ] `07_cpp23` (8 materi + project)

## File Data

Dua file di root adalah artefak contoh materi file I/O, bukan bagian
kurikulum:

- `data_produk.txt` — contoh data toko (dipakai materi 41)
- `perpustakaan.txt` — contoh data perpustakaan

Aman dihapus; materi akan membuat ulang filenya saat dijalankan (periksa
materi 41 sebelum menghapus).

## Catatan

- File `.exe` hasil build sebaiknya ditaruh di folder terpisah atau
  `$env:TEMP`, jangan mencampur dengan source.
- Materi 56 (modules) sengaja berupa program biasa karena GCC 13.2 belum
  mendukung build module. Folder `06_modern_cpp/mods/` berisi contoh module
  asli yang **sudah diuji build dengan GCC 16.1** (`-fmodules-ts`); lihat
  `mods/README.md` untuk urutan build.
- Materi 54 (coroutine) punya catatan penting soal bug closure lambda di
  GCC 13; baca `06_modern_cpp/README.md` sebelum mengubahnya.
- Semua kode ditulis untuk kejelasan belajar, bukan micro-optimization.
  Untuk kode produksi, tambahkan testing, sanitizer, dan code review.
