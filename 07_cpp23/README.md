# 07 - C++23 (Modern C++ Lanjutan)

Section ini melanjutkan `06_modern_cpp` (C++20). Fokusnya fitur C++23 yang
benar-benar dipakai sehari-hari: error handling tanpa exception, output
modern, ranges baru, coroutine generator, view multi-dimensi, dan
penyempurnaan pustaka.

> **Penting soal compiler:** section ini butuh **GCC 14+**. Compiler default
> di `PATH` mesin ini adalah GCC 13.2 (dipakai materi 01-06) dan **tidak bisa**
> mengompilasi section ini. Gunakan GCC 16.1 di
> `C:\msys64\ucrt64\bin\g++.exe`.

## Peta Materi

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 57 | `57_expected.cpp` | `std::expected` | Nilai ATAU error dalam satu objek. Monadic `and_then`/`transform`/`or_else`, `expected<void,E>`, desain tipe error. |
| 58 | `58_print.cpp` | `std::print` / `std::println` / `std::format` | Format string type-safe, spesifikasi format, format range & tuple, `vformat`, `format_to`. |
| 59 | `59_ranges_cpp23.cpp` | Ranges C++23 | `zip`, `enumerate`, `chunk`, `chunk_by`, `slide`, `join_with`, `stride`, `cartesian_product`, `adjacent`, `repeat`, `ranges::to`. |
| 60 | `60_deducing_this.cpp` | Deducing this | Explicit object parameter: pengganti CRTP, getter perfect-forwarding, overload value category, lambda rekursif tanpa `std::function`. |
| 61 | `61_upgrade_pustaka.cpp` | Upgrade pustaka | Optional monadic, `move_only_function`, `flat_map`/`flat_set`, `to_underlying`, `byteswap`, `unreachable`, `out_ptr`, `stacktrace`. |
| 62 | `62_mdspan.cpp` | `std::mdspan` | View multi-dimensi non-owning, extents statis/dinamis, `layout_right`/`left`/`stride`, transpose tanpa salin, operasi matriks. |
| 63 | `63_generator.cpp` | `std::generator` | Coroutine range: `co_yield`, deret tak hingga, pipeline ranges, delegasi `elements_of`, generator referensi. |
| 64 | `64_project_analisis.cpp` | Project akhir | Gabungan 57-63: parser CSV dengan `expected`, agregasi `flat_map`, matriks `mdspan`, paginasi `generator`, laporan `println`. |

## Urutan Belajar yang Disarankan

```
57 expected ──> 58 print ──> 59 ranges ──> 60 deducing this
                                                │
61 upgrade pustaka <─────────────────────────────┤
                                                │
62 mdspan ──> 63 generator ──> 64 project <─────┘
```

- **Jalur error & output:** 57 → 58
- **Jalur data & algoritma:** 59 → 62
- **Jalur generic & coroutine:** 60 → 63
- **Wajib sebelum project:** 57, 58, 59, 61

## Cara Build

Semua file section ini memakai C++23. Karena beberapa file memakai
`std::print`, `std::stacktrace`, atau `std::generator`, tambahkan
`-lstdc++exp` (pustaka eksperimental GCC untuk bagian terminal/stacktrace).

PowerShell (satu file):

```powershell
$g = "C:\msys64\ucrt64\bin\g++.exe"
& $g -std=c++23 -Wall -Wextra -pedantic -o 57_expected 57_expected.cpp -lstdc++exp
.\57_expected.exe
```

Semua file sekaligus (PowerShell):

```powershell
$g = "C:\msys64\ucrt64\bin\g++.exe"
Get-ChildItem *.cpp | ForEach-Object {
    & $g -std=c++23 -Wall -Wextra -pedantic -o $_.BaseName $_.FullName -lstdc++exp
    if ($LASTEXITCODE -eq 0) { "OK   $($_.Name)" } else { "GAGAL $($_.Name)" }
}
```

Bash (MSYS2):

```bash
for f in *.cpp; do
  /c/msys64/ucrt64/bin/g++ -std=c++23 -Wall -Wextra -pedantic \
    -o "${f%.cpp}" "$f" -lstdc++exp || echo "GAGAL: $f"
done
```

## Dukungan Fitur

| Fitur | Header | GCC minimum | Catatan |
|-------|--------|-------------|---------|
| `expected` | `<expected>` | 12 | resmi C++23 |
| `print`/`println` | `<print>` | 14 | butuh `-lstdc++exp` + terminal UTF-8 |
| `format` range/tuple | `<format>` | 14 | tanpa flag tambahan |
| `zip`/`enumerate`/`chunk`/`slide` | `<ranges>` | 14 | sebagian ada di 13 |
| deducing this | - | 14 | explicit object parameter |
| `flat_map`/`flat_set` | `<flat_map>`, `<flat_set>` | 15 | |
| `mdspan` | `<mdspan>` | 14 | |
| `generator` | `<generator>` | 14 | |
| `move_only_function` | `<functional>` | 14 | |
| `stacktrace` | `<stacktrace>` | 12 | butuh `-lstdc++exp` |

Kalau compiler-mu lebih tua, materi tetap bisa dibaca sebagai referensi,
tetapi file tidak akan ter-build. Jangan menilai "kode salah" hanya karena
compiler belum mendukung fiturnya.

## Catatan Toolchain Mesin Ini

- `g++` di `PATH` → **GCC 13.2** (MinGW di `B:\APP Folder\MinGW`).
  Dipakai materi 01-06. **Tidak** mendukung `<print>`, `generator`,
  `mdspan`, dan sebagian besar fitur C++23.
- `/c/msys64/ucrt64/bin/g++` → **GCC 16.1** (MSYS2 UCRT64).
  Dipakai materi 57-64.
- Cara cepat memakai GCC 16 untuk sesi PowerShell:

  ```powershell
  $env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
  g++ --version   # pastikan 16.1
  ```

- `std::print` di Windows menulis UTF-8. Kalau karakter non-ASCII tampak
  rusak, jalankan `chcp 65001` di terminal, atau tetap pakai ASCII seperti
  contoh di file.

## Gaya Kode di Section Ini

Semua file memakai `using namespace std;` setelah blok `#include`:

```cpp
#include <iostream>
#include <string>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;
```

Akibatnya kode ditulis singkat (`cout`, `println`, `vector`, `string`,
`expected`), tetapi **komentar tetap memakai nama lengkap** (`std::cout`,
`std::expected`) supaya kamu tetap tahu nama aslinya. Kalau compiler
mengeluh "ambiguous" karena ada nama lokal yang bentrok dengan nama `std`,
tulis `std::` secara eksplisit di tempat itu (contoh ada di
`04_template_stl/38_stl_algorithm.cpp`).

## Cara Belajar Section Ini

1. Baca banner komentar di atas file (masalah, konsep, peta bagian).
2. Compile dan jalankan tanpa mengubah apa pun. Perhatikan output.
3. Baca per `BAGIAN`, cocokkan output dengan kode.
4. Rusak sengaja: ubah tipe, hapus `if`, ganti layout, dan lihat error
   compiler. Pesan error adalah bagian dari materi.
5. Kerjakan blok `LATIHAN` di akhir file tanpa melihat jawaban orang lain.
6. Baru lanjut ke file berikutnya setelah bisa menjelaskan "kenapa", bukan
   hanya "bagaimana".

## Checklist

- [ ] 57 `expected`: bisa menulis rantai `and_then`/`transform`/`or_else`
- [ ] 58 `print`: bisa membuat tabel rapi tanpa `setw`
- [ ] 59 ranges: bisa memakai `zip`, `enumerate`, `slide` tanpa loop indeks
- [ ] 60 deducing this: bisa mengganti satu CRTP dengan mixin baru
- [ ] 61 pustaka: tahu kapan `flat_map` lebih baik dari `map`
- [ ] 62 mdspan: bisa transpose tanpa menyalin data
- [ ] 63 generator: bisa membuat deret tak hingga + `take`
- [ ] 64 project: sudah menambah minimal 2 fitur dari blok latihan

## Setelah Section Ini

C++23 adalah standar terbaru yang stabil saat materi ini ditulis. Beberapa
arah lanjutan yang bisa kamu tempuh:

- **C++26** (belum final di semua compiler): `std::mdarray` (pemilik data
  multi-dimensi), `submdspan`, contracts, reflection, pattern matching,
  dan `std::execution` (senders/receivers).
- **Testing**: Catch2 / GoogleTest, sanitizer (`-fsanitize=address,undefined`),
  dan static analyzer.
- **Build system**: CMake + presets, vcpkg/Conan untuk dependency.
- **Proyek nyata**: HTTP server kecil, parser, game loop, atau CLI tool.
  Ambil satu project, pecah jadi modul, tulis test, lalu ukur performanya.

Kurikulum ini selesai di materi 64, tetapi belajar C++ tidak berhenti di
sini: sebagian besar kemajuan datang dari membaca kode orang lain dan
memperbaiki bug di kode sendiri.
