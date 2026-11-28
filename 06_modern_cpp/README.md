# 06 - Modern C++ (C++17 & C++20)

Section ini advanced: teknik C++ modern yang dipakai di industri dan sering
muncul di interview. Semua materi di sini memakai **C++20**.

## Peta Materi

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 47 | `47_crtp.cpp` | CRTP / Static Polymorphism | Polymorphism compile-time tanpa virtual function. Mixin, fluent API, perbandingan dengan virtual. |
| 48 | `48_variadic_template.cpp` | Variadic Templates & Parameter Packs | Pack expansion, fold expressions, perfect forwarding, pemetaan ke tuple. |
| 49 | `49_sfinae_traits.cpp` | SFINAE, `if constexpr`, Type Traits | Introspeksi tipe saat compile time, deteksi idiom, tag dispatch. |
| 50 | `50_concepts.cpp` | Concepts & Constraints | `concept`, `requires`, subsumption overload, pengganti modern SFINAE. |
| 51 | `51_type_erasure.cpp` | Type Erasure | Polimorfisme runtime tanpa inheritance: `std::function`, `std::any`, `std::variant`. |
| 52 | `52_ranges.cpp` | C++20 Ranges | View lazy dan pipeline (`filter \| transform \| take`). |
| 53 | `53_constexpr.cpp` | `constexpr`, `consteval`, `constinit` | Perhitungan saat compile time, tabel lookup constexpr. |
| 54 | `54_coroutines.cpp` | Coroutines | `co_await`, `co_yield`, `co_return`, `promise_type`, menulis `Generator` sendiri. |
| 55 | `55_concurrency.cpp` | Concurrency | Thread, mutex, atomic, condition_variable, async/future, stop_token. |
| 56 | `56_modules.cpp` | C++20 Modules | Menggantikan header, `export module` / `import`. |

## Urutan Belajar yang Disarankan

```
47 CRTP  ─────────────┐
48 Variadic ──────────┤
49 SFINAE ────────────┼─> 50 Concepts  ──> 51 Type Erasure
                      │
52 Ranges ────────────┐
53 Constexpr ─────────┤
54 Coroutines ────────┼─> 55 Concurrency ──> 56 Modules
                      │
```

Tiga jalur mandiri:
- **Templating**: 47 → 48 → 49 → 50 (semua soal compile-time dispatch)
- **Library**: 51 → 52 → 53 (toolbox C++20)
- **Runtime**: 54 → 55 → 56 (concurrency & arsitektur)

## Cara Build

Compiler yang dipakai: **g++ 13.2** (MinGW). Semua file bisa dikompilasi
dengan perintah yang sama:

```bash
g++ -std=c++20 -Wall -Wextra -pthread -o nama_program 47_crtp.cpp
```

Atau kompilasi semua sekaligus:

```bash
for f in *.cpp; do
  g++ -std=c++20 -Wall -Wextra -pthread -o "${f%.cpp}" "$f" || echo "GAGAL: $f"
done
```

Catatan:
- Materi 55 butuh flag `-pthread`.
- Materi 56 memakai file contoh di `mods/`. Compiler g++ 13.2 yang dipakai
  materi ini **belum** mendukung build module, jadi `56_modules.cpp` sengaja
  dibuat sebagai simulasi yang tetap bisa dijalankan.
- Folder `mods/` berisi module **asli** (interface, partition, pemakai) dan
  **sudah diuji build** dengan GCC 16.1 MSYS2 memakai `-fmodules-ts`.
  Urutan build: partisi dulu, lalu interface utama, lalu pemakai.
  Detail perintah ada di `mods/README.md`.

## Catatan Penting tentang Materi 54

Ada satu pitfall nyata di materi coroutine yang ditemukan lewat pengujian:
**coroutine lambda inline yang menangkap `std::string` panjang (>15 karakter)
menghasilkan data rusak di GCC 13.** Penyebabnya: closure object disalin ke
coroutine frame tanpa deep copy, sehingga pointer ke buffer heap-nya
menggantung setelah closure temporary dihancurkan.

Solusi yang dipakai di materi ini: pakai **fungsi coroutine bernama dengan
parameter by-value**. Parameter di-copy dengan benar oleh compiler, jadi
aman. Bagian LATIHAN 7 di file tersebut menjelaskan detailnya.

## Urutan yang Sudah Dilewati

Kalau merasa materi ini sudah terlalu jauh, urutannya bisa
dipercepat dari `06_modern_cpp` ke section sebelumnya:

- `04_template_stl` (34-39) - template & STL
- `05_lanjutan` (40-46) - namespace, file I/O, exception, smart pointer,
  move semantics, optional/variant, project akhir
