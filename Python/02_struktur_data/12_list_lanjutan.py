# =============================================================================
# MATERI 12 - LIST LANJUTAN
# =============================================================================
#
# PRASYARAT : materi 10 (list & tuple), materi 11 (komprehension)
# ESTIMASI  : 35 menit
# FILE      : 02_struktur_data/12_list_lanjutan.py
#
# PETA BAGIAN:
#   1. Slicing lanjutan [start:stop:step]
#   2. Reverse list
#   3. Aliasing vs shallow copy vs deep copy
#   4. sort dengan key dan sorted()
#   5. min/max/sum dan list bertingkat
#   6. Pitfall: list sebagai argumen default
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 02_struktur_data/12_list_lanjutan.py
#
# CATATAN:
#   Slicing selalu membuat list baru; aliasing tidak menyalin apa pun.
#   shallow.copy() hanya menyalin lapisan terluar, deepcopy menyalin semua.
# =============================================================================

import copy

# -----------------------------------------------------------------------------
# 1. Slicing lanjutan [start:stop:step]
# -----------------------------------------------------------------------------
print("=== 1. Slicing lanjutan ===")

data = list(range(10))
print("data       :", data)
print("[2:8:2]    :", data[2:8:2])
print("[::3]      :", data[::3])
print("[8:2:-2]   :", data[8:2:-2])
print("[-3:]      :", data[-3:])
print("[:]        :", data[:])
print("[:0]       :", data[:0])

# -----------------------------------------------------------------------------
# 2. Reverse list
# -----------------------------------------------------------------------------
print("\n=== 2. Reverse list ===")

kata = ["a", "b", "c", "d"]
print("kata[::-1] :", kata[::-1])  # salinan baru
print("kata tetap :", kata)
kata.reverse()
print("reverse()  :", kata)       # diubah di tempat
print("reversed() :", list(reversed(kata)))

# -----------------------------------------------------------------------------
# 3. Aliasing vs shallow copy vs deep copy
# -----------------------------------------------------------------------------
print("\n=== 3. Aliasing vs shallow copy vs deep copy ===")

bersarang = [[1, 2], [3, 4]]
alias = bersarang
shallow = bersarang.copy()
deep = copy.deepcopy(bersarang)

alias[0].append(99)
print("setelah alias[0].append(99):")
print("  asli   :", bersarang)
print("  alias  :", alias)
print("  shallow:", shallow)  # ikut berubah
print("  deep   :", deep)     # tetap aman

shallow[1].append(88)
print("setelah shallow[1].append(88):")
print("  asli   :", bersarang)  # ikut berubah
print("  deep   :", deep)       # tetap

# CATATAN: .copy(), list(x), dan x[:] semuanya shallow copy.

# -----------------------------------------------------------------------------
# 4. sort dengan key dan sorted()
# -----------------------------------------------------------------------------
print("\n=== 4. sort(key=...) dan sorted() ===")

siswa = [("Rina", 85), ("Budi", 78), ("Sari", 92)]
print("by nilai   :", sorted(siswa, key=lambda s: s[1]))
print("siswa tetap:", siswa)
siswa.sort(key=lambda s: s[0])
print("by nama    :", siswa)

angka = [3, 1, 4, 1, 5]
print("sorted     :", sorted(angka))
print("descending :", sorted(angka, reverse=True))

# -----------------------------------------------------------------------------
# 5. min/max/sum dan list bertingkat
# -----------------------------------------------------------------------------
print("\n=== 5. min/max/sum & list bertingkat ===")

nilai = [4, 1, 9, 2]
print("min/max/sum:", min(nilai), max(nilai), sum(nilai))

matriks = [[1, 2], [3, 4], [5, 6]]
print("matriks    :", matriks)
print("rata-rata  :", [sum(b) / len(b) for b in matriks])
print("diratakan  :", [x for baris in matriks for x in baris])
print("min nested :", min(min(b) for b in matriks))

# -----------------------------------------------------------------------------
# 6. Pitfall: list sebagai argumen default
# -----------------------------------------------------------------------------
print("\n=== 6. Pitfall: list sebagai argumen default ===")


def tambah_salah(item, daftar=[]):  # PERINGATAN: jangan seperti ini
    daftar.append(item)
    return daftar


print("salah 1    :", tambah_salah("a"))
print("salah 2    :", tambah_salah("b"))  # "a" masih ada


def tambah_benar(item, daftar=None):
    if daftar is None:
        daftar = []
    daftar.append(item)
    return daftar


print("benar 1    :", tambah_benar("a"))
print("benar 2    :", tambah_benar("b"))

# =============================================================================
# LATIHAN:
#   1. Dari list(range(20)), ambil elemen indeks ganjil saja dengan slicing.
#   2. Buat list bersarang, lalu buktikan beda hasil shallow copy dan
#      copy.deepcopy() setelah mengubah elemen dalam lapisan kedua.
#   3. Urutkan daftar dict [{"nama": ..., "umur": ...}] berdasarkan umur
#      dengan sorted(key=...), tanpa mengubah daftar asli.
#   4. Hitung total semua elemen matriks 3x3 dan tampilkan baris dengan
#      jumlah terbesar.
#   5. Tulis fungsi `kumpulkan(item, hasil=[])` yang salah, lalu perbaiki
#      menggunakan pola `None` dan jelaskan apa yang berubah.
# =============================================================================
