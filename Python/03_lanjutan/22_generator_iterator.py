# =============================================================================
# MATERI 22 - GENERATOR & ITERATOR
# =============================================================================
#
# PRASYARAT : materi 09 (fungsi), materi 13 (perulangan)
# ESTIMASI  : 40 menit
# FILE      : 03_lanjutan/22_generator_iterator.py
#
# PETA BAGIAN:
#   1. iter() / next() dan StopIteration
#   2. Protokol iterator (__iter__ / __next__)
#   3. Generator function dengan yield
#   4. yield from
#   5. Generator expression
#   6. itertools: chain, islice, cycle
#   7. Keuntungan hemat memori
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 03_lanjutan/22_generator_iterator.py
#
# CATATAN:
#   Generator sekali pakai; kalau perlu diulang, buat objek generator baru.
# =============================================================================

import itertools
import sys
from collections.abc import Iterator


# -----------------------------------------------------------------------------
# 1. iter() / next() dan StopIteration
# -----------------------------------------------------------------------------
def demo_iter_next() -> None:
    angka = [10, 20, 30]
    it = iter(angka)
    print("  next:", next(it), next(it), next(it))
    try:
        next(it)
    except StopIteration:
        print("  StopIteration: iterator sudah habis")
    print("  iter string:", "".join(iter("AB")))


# -----------------------------------------------------------------------------
# 2. Protokol iterator (__iter__ / __next__)
# -----------------------------------------------------------------------------
class Hitungmundur:
    def __init__(self, mulai: int) -> None:
        self.sisa = mulai

    def __iter__(self) -> "Hitungmundur":
        return self

    def __next__(self) -> int:
        if self.sisa < 1:
            raise StopIteration
        nilai = self.sisa
        self.sisa -= 1
        return nilai


# -----------------------------------------------------------------------------
# 3. Generator function dengan yield
# -----------------------------------------------------------------------------
def bilangan_genap(batas: int) -> Iterator[int]:
    for n in range(batas):
        if n % 2 == 0:
            yield n


# -----------------------------------------------------------------------------
# 4. yield from
# -----------------------------------------------------------------------------
def gabung(*sumber):
    for item in sumber:
        yield from item


# -----------------------------------------------------------------------------
# 5. Generator expression
# -----------------------------------------------------------------------------
# Sintaks seperti list comprehension, tapi memakai kurung biasa (lihat demo).


# -----------------------------------------------------------------------------
# 6. itertools: chain, islice, cycle
# -----------------------------------------------------------------------------
# CATATAN: cycle() tidak pernah berhenti; selalu batasi dengan islice().


# -----------------------------------------------------------------------------
# 7. Keuntungan hemat memori
# -----------------------------------------------------------------------------
# Generator menghasilkan nilai satu per satu, tanpa menyimpan semuanya.


def main() -> None:
    print("=== 1. iter() & next() ===")
    demo_iter_next()

    print("\n=== 2. Protokol iterator ===")
    print("  list(Hitungmundur(3)):", list(Hitungmundur(3)))
    print("  TIPS: for memanggil iter() lalu next() sampai StopIteration.")

    print("\n=== 3. Generator function & yield ===")
    g = bilangan_genap(7)
    print("  tipe:", type(g).__name__)
    print("  next:", next(g))
    print("  sisa:", list(g))

    print("\n=== 4. yield from ===")
    print("  gabung:", list(gabung([1, 2], (3, 4), range(5, 7))))

    print("\n=== 5. Generator expression ===")
    kuadrat_gen = (x * x for x in range(5))
    print("  tipe:", type(kuadrat_gen).__name__)
    print("  list:", list(x * x for x in range(5)))
    print("  jumlah:", sum(x * x for x in range(5)))

    print("\n=== 6. itertools ===")
    print("  chain:", list(itertools.chain([1, 2], ["a", "b"])))
    print("  islice:", list(itertools.islice(range(10), 2, 6)))
    cycle6 = list(itertools.islice(itertools.cycle("AB"), 6))
    print("  cycle dibatasi:", cycle6)

    print("\n=== 7. Hemat memori ===")
    gen = (x * x for x in range(1000))
    lst = list(range(1000))
    print("  ukuran generator:", sys.getsizeof(gen), "byte")
    print("  ukuran list     :", sys.getsizeof(lst), "byte")
    print("  generator lebih kecil?", sys.getsizeof(gen) < sys.getsizeof(lst))
    print("  jumlah kuadrat:", sum(x * x for x in range(1000)))


if __name__ == "__main__":
    main()

# =============================================================================
# LATIHAN:
#   1. Buat iterator `Deretangka(n)` yang menghasilkan 1 sampai n lewat
#      `__iter__`/`__next__` dan memunculkan StopIteration di akhir.
#   2. Buat generator `fibonacci(n)` dengan `yield` (deterministik).
#   3. Pakai `yield from` untuk menggabungkan tiga iterable yang berbeda tipe.
#   4. Tunjukkan beda `(x for x in range(3))` dengan
#      `[x for x in range(3)]`.
#   5. Pakai `itertools.chain` + `islice` untuk mengambil 5 elemen pertama dari
#      gabungan dua list tanpa membangun list gabungan penuh.
# =============================================================================
