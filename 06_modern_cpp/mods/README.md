# mods/ - Contoh C++20 Modules yang Nyata

Folder ini berisi contoh module **asli** (bukan simulasi) yang dirujuk oleh
`56_modules.cpp` di BAGIAN 4.

| File | Peran |
|------|-------|
| `matematika.cppm` | Interface unit utama: `export module matematika;` |
| `statistik.cppm` | Interface partition: `export module matematika:statistik;` |
| `main_mod.cpp` | Program pemakai: `import matematika;` |

## Status Kompiler

| Toolchain | Dukungan | Perintah kunci |
|-----------|----------|----------------|
| MSVC 2022 17.8+ | penuh | `/std:c++latest /interface` |
| Clang 16+ | cukup | `-std=c++20 -fmodules-ts` |
| GCC 14+ | parsial/berkembang | `-std=c++20 -fmodules-ts` |
| GCC 13.2 (materi 01-06) | **tidak bisa** | — |

Kalau build gagal dengan pesan "module not found" atau "unknown module",
berarti toolchain belum mendukung modules. Itu bukan kesalahan kode; baca
`56_modules.cpp` sebagai simulasi yang bisa dijalankan.

## Build dengan GCC (14+)

Jalankan dari folder `06_modern_cpp`. **Urutannya penting:** partisi harus
dibangun sebelum interface utama yang meng-import-nya.

```bash
g++ -std=c++20 -fmodules-ts -c mods/statistik.cppm  -o mods/statistik.o
g++ -std=c++20 -fmodules-ts -c mods/matematika.cppm -o mods/matematika.o
g++ -std=c++20 -fmodules-ts -c mods/main_mod.cpp    -o mods/main_mod.o
g++ mods/statistik.o mods/matematika.o mods/main_mod.o -o mods/main_mod
./mods/main_mod
```

Contoh di atas **sudah diuji berhasil** dengan GCC 16.1 (MSYS2 UCRT64,
`-std=c++23` juga boleh). GCC menyimpan BMI (Binary Module Interface) di
folder `gcm.cache/`. Hapus folder itu kalau ingin build bersih dari awal.

## Build dengan Clang

```bash
clang++ -std=c++20 -fmodules-ts -c mods/matematika.cppm -o mods/matematika.o
clang++ -std=c++20 -fmodules-ts -c mods/main_mod.cpp   -o mods/main_mod.o
clang++ mods/matematika.o mods/main_mod.o -o mods/main_mod
```

## Build dengan MSVC (Developer Command Prompt)

```bat
cl /std:c++latest /interface /c mods\matematika.cppm mods\statistik.cppm
cl /std:c++latest /EHsc mods\main_mod.cpp /Fe:mods\main_mod.exe
mods\main_mod.exe
```

## Yang Perlu Diperhatikan

1. `#include` harus berada di **global module fragment** (`module;` ...
   `export module ...;`), bukan setelah deklarasi module.
2. Partisi memakai nama `matematika:statistik`; file utamanya melakukan
   `export import :statistik;`.
3. Simbol tanpa `export` tetap privat bagi pemakai module. Coba panggil
   `matematika::internal::deskripsiInternal()` di `main_mod.cpp` dan lihat
   error compiler-nya.
4. Module menggantikan header untuk kode baru, tetapi header tetap dipakai
   oleh pustaka lama dan kode C. Keduanya bisa hidup berdampingan.
5. `using namespace std;` di dalam interface unit **tidak diekspor**, jadi
   pemakai `import matematika;` tidak ikut mendapat namespace `std`. Ini
   berbeda dari header, di mana `using namespace std;` akan bocor ke file
   lain yang meng-include-nya.
