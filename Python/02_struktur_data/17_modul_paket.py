# =============================================================================
# MATERI 17 - MODUL & PAKET
# =============================================================================
#
# PRASYARAT : materi 16 (error handling)
# ESTIMASI  : 35 menit
# FILE      : 02_struktur_data/17_modul_paket.py
#
# PETA BAGIAN:
#   1. import, from-import, dan alias
#   2. sys.path singkat
#   3. __name__ == "__main__"
#   4. Standard library: math dan statistics
#   5. random dengan seed dan sys
#   6. Package, __init__.py, venv, dan pip
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 02_struktur_data/17_modul_paket.py
#
# CATATAN:
#   Modul diimpor sekali dan di-cache; from-import mengikat nama langsung.
#   Gunakan random.seed() jika ingin hasil yang sama setiap dijalankan.
# =============================================================================

import importlib.util
import math
import random
import statistics
import sys
from math import pi, sqrt as akar
from pathlib import Path

# -----------------------------------------------------------------------------
# 1. import, from-import, dan alias
# -----------------------------------------------------------------------------
print("=== 1. import, from-import, alias ===")

print("math.pi     :", math.pi)
print("pi (from)   :", pi)
print("akar(16)    :", akar(16))
print("math.ceil   :", math.ceil(2.3))
print("tipe math   :", type(math).__name__)
# CATATAN: `sqrt as akar` mengganti nama lokal tanpa mengubah modul math.

# -----------------------------------------------------------------------------
# 2. sys.path singkat
# -----------------------------------------------------------------------------
print("\n=== 2. sys.path singkat ===")

print("sys.path list?:", isinstance(sys.path, list))
print("jumlah entri  :", len(sys.path))
print("entri pertama :", Path(sys.path[0]).name or "(kosong)")
# PERINGATAN: sys.path berisi path absolut; jangan dicetak mentah-mentah.

# -----------------------------------------------------------------------------
# 3. __name__ == "__main__"
# -----------------------------------------------------------------------------
print("\n=== 3. __name__ == '__main__' ===")

print("__name__     :", __name__)


def sapa():
    print("  sapa() dipanggil dari modul utama")


if __name__ == "__main__":
    sapa()

# -----------------------------------------------------------------------------
# 4. Standard library: math dan statistics
# -----------------------------------------------------------------------------
print("\n=== 4. math & statistics ===")

nilai = [2, 4, 4, 4, 5, 5, 7, 9]
print("sqrt(16)    :", math.sqrt(16))
print("factorial(5):", math.factorial(5))
print("mean        :", statistics.mean(nilai))
print("median      :", statistics.median(nilai))
print("mode        :", statistics.mode(nilai))
print("stdev       :", round(statistics.stdev(nilai), 3))

# -----------------------------------------------------------------------------
# 5. random dengan seed dan sys
# -----------------------------------------------------------------------------
print("\n=== 5. random(seed) & sys ===")

random.seed(42)
print("random()    :", round(random.random(), 4))
random.seed(42)
print("random ulang:", round(random.random(), 4))
random.seed(1)
print("sample      :", random.sample([1, 2, 3, 4, 5], 3))
print("sys.platform:", sys.platform)
print("sys.argv[0] :", sys.argv[0].replace("\\", "/"))

# -----------------------------------------------------------------------------
# 6. Package, __init__.py, venv, dan pip
# -----------------------------------------------------------------------------
print("\n=== 6. Package & __init__.py ===")

print("package     : folder berisi modul dan berkas __init__.py")
print("contoh      : from paket import modul")
print("collections :", importlib.util.find_spec("collections") is not None)
print("venv        : python -m venv .venv")
print("pip         : python -m pip install nama_paket")

# TIPS: __init__.py boleh kosong; keberadaannya menandai folder sebagai paket.

# =============================================================================
# LATIHAN:
#   1. Impor math dengan tiga gaya: import math, from math import floor,
#      dan import math sebagai m. Cetak satu hasil dari masing-masing gaya.
#   2. Buat fungsi yang hanya berjalan saat file dijalankan langsung
#      (bukan saat diimpor), lalu buktikan dengan menjalankan file ini.
#   3. Hitung mean, median, mode, dan stdev dari [3, 3, 5, 7, 10]
#      menggunakan statistics.
#   4. Gunakan random.seed(7), lalu ambil 3 sampel dari "abcde" dan
#      tunjukkan hasilnya sama saat seed diulang.
#   5. Jelaskan dengan kalimat sendiri beda modul dan paket, serta
#      kegunaan file __init__.py dan folder .venv.
# =============================================================================
