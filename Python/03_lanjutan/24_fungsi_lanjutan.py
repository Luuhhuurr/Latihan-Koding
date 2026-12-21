# =============================================================================
# MATERI 24 - FUNGSI LANJUTAN
# =============================================================================
#
# PRASYARAT : materi 09 (fungsi), materi 10 (closure)
# ESTIMASI  : 40 menit
# FILE      : 03_lanjutan/24_fungsi_lanjutan.py
#
# PETA BAGIAN:
#   1. lambda: fungsi anonim
#   2. map() dan filter()
#   3. functools.reduce()
#   4. sorted(key=...) dan reverse=True
#   5. functools.partial()
#   6. Closure & jebakan late binding
#   7. Type hint: list[str], Callable, fungsi callable
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 03_lanjutan/24_fungsi_lanjutan.py
#
# CATATAN:
#   Lambda menangkap variabel loop by reference -> jebakan late binding.
# =============================================================================

from functools import partial, reduce
from typing import Callable


# -----------------------------------------------------------------------------
# 1. lambda: fungsi anonim
# -----------------------------------------------------------------------------
def demo_lambda() -> None:
    kuadrat = lambda x: x * x
    print("  kuadrat(7):", kuadrat(7))
    print("  langsung:", (lambda a, b: a + b)(3, 4))
    # TIPS: pakai lambda untuk fungsi pendek; logika panjang lebih baik def.


# -----------------------------------------------------------------------------
# 2. map() dan filter()
# -----------------------------------------------------------------------------
def demo_map_filter() -> None:
    kata = ["python", "go", "rust"]
    print("  map upper:", list(map(str.upper, kata)))
    print("  filter genap:", list(filter(lambda n: n % 2 == 0, range(10))))


# -----------------------------------------------------------------------------
# 3. functools.reduce()
# -----------------------------------------------------------------------------
def demo_reduce() -> None:
    print("  jumlah:", reduce(lambda a, b: a + b, range(1, 5)))
    print("  dengan awal 10:", reduce(lambda a, b: a + b, [1, 2, 3], 10))


# -----------------------------------------------------------------------------
# 4. sorted(key=...) dan reverse=True
# -----------------------------------------------------------------------------
def demo_sorted() -> None:
    data = [
        {"nama": "Budi", "umur": 30},
        {"nama": "Ani", "umur": 25},
        {"nama": "Rina", "umur": 35},
    ]
    urut = sorted(data, key=lambda d: d["nama"])
    turun = sorted(data, key=lambda d: d["umur"], reverse=True)
    print("  urut nama:", [d["nama"] for d in urut])
    print("  umur turun:", [d["umur"] for d in turun])
    print("  terpendek:", sorted(["bb", "a", "ccc"], key=len))


# -----------------------------------------------------------------------------
# 5. functools.partial()
# -----------------------------------------------------------------------------
def sapa(sapaan: str, nama: str) -> str:
    return f"{sapaan}, {nama}"


# -----------------------------------------------------------------------------
# 6. Closure & jebakan late binding
# -----------------------------------------------------------------------------
def demo_late_binding() -> None:
    lambat = [lambda: i for i in range(3)]
    cepat = [lambda i=i: i for i in range(3)]
    print("  late binding:", [f() for f in lambat])
    print("  default arg :", [f() for f in cepat])
    # PERINGATAN: lambda menangkap variabel i, bukan nilainya saat dibuat.


# -----------------------------------------------------------------------------
# 7. Type hint: list[str], Callable, fungsi callable
# -----------------------------------------------------------------------------
def terapkan(fungsi: Callable[[int], int], angka: list[int]) -> list[int]:
    return [fungsi(n) for n in angka]


def main() -> None:
    print("=== 1. lambda ===")
    demo_lambda()

    print("\n=== 2. map & filter ===")
    demo_map_filter()

    print("\n=== 3. functools.reduce ===")
    demo_reduce()

    print("\n=== 4. sorted(key=...) ===")
    demo_sorted()

    print("\n=== 5. functools.partial ===")
    sapa_halo = partial(sapa, "Halo")
    pangkat_dua = partial(pow, 2)
    print("  sapa_halo('Budi'):", sapa_halo("Budi"))
    print("  pangkat_dua(5):", pangkat_dua(5))

    print("\n=== 6. Jebakan late binding ===")
    demo_late_binding()

    print("\n=== 7. Type hint & callable ===")
    daftar_nama: list[str] = ["Budi", "Ani"]
    print("  hasil:", terapkan(lambda n: n * 3, [1, 2, 3]))
    print("  annotations:", terapkan.__annotations__)
    print("  callable(terapkan):", callable(terapkan))
    print("  callable(42):", callable(42))
    print("  daftar_nama:", daftar_nama)


if __name__ == "__main__":
    main()

# =============================================================================
# LATIHAN:
#   1. Tulis lambda untuk menghitung luas persegi, lalu pakai dalam `map()`.
#   2. Pakai `filter()` untuk mengambil kata dengan panjang lebih dari 3.
#   3. Hitung factorial dengan `reduce()` (tanpa rekursi).
#   4. Urutkan daftar dict berdasarkan dua kunci: umur lalu nama.
#   5. Buat `partial` dari fungsi `sapa` dengan sapaan "Selamat pagi".
#   6. Perbaiki jebakan late binding pada `[lambda: i for i in range(4)]`.
# =============================================================================
