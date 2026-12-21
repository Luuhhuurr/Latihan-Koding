# =============================================================================
# MATERI 14 - TUPLE & SET
# =============================================================================
#
# PRASYARAT : materi 10 (list & tuple)
# ESTIMASI  : 35 menit
# FILE      : 02_struktur_data/14_tuple_set.py
#
# PETA BAGIAN:
#   1. Tuple immutable
#   2. Unpacking dengan *
#   3. collections.namedtuple
#   4. Operasi set
#   5. frozenset
#   6. Iterasi set tidak berurutan dan sorted()
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 02_struktur_data/14_tuple_set.py
#
# CATATAN:
#   Tuple tidak bisa diubah, tetapi bisa jadi key dict bila isinya hashable.
#   Set tidak punya urutan, jadi selalu gunakan sorted() saat mencetak.
# =============================================================================

from collections import namedtuple

# -----------------------------------------------------------------------------
# 1. Tuple immutable
# -----------------------------------------------------------------------------
print("=== 1. Tuple immutable ===")

t = (1, 2, 3)
print("t           :", t)
print("t[0], t[-1] :", t[0], t[-1])
print("t[1:]       :", t[1:])
print("t + (4,)    :", t + (4,))
print("t * 2       :", t * 2)
print("kosong      :", (), "| satu elemen:", (5,))

# PERINGATAN: t[0] = 9 akan menaikkan TypeError.
peta = {t: "OK"}
print("sebagai key :", peta[t])

# -----------------------------------------------------------------------------
# 2. Unpacking dengan *
# -----------------------------------------------------------------------------
print("\n=== 2. Unpacking dengan * ===")

pertama, *sisa, terakhir = [1, 2, 3, 4, 5]
print("pertama     :", pertama)
print("sisa        :", sisa)
print("terakhir    :", terakhir)

awal, *akhir = [1]
print("awal, akhir :", awal, akhir)

*depan, belakang = (7, 8, 9)
print("depan       :", depan)
print("belakang    :", belakang)

# -----------------------------------------------------------------------------
# 3. collections.namedtuple
# -----------------------------------------------------------------------------
print("\n=== 3. collections.namedtuple ===")

Titik = namedtuple("Titik", ["x", "y"])
p = Titik(3, 4)
q = Titik(x=1, y=2)
print("p           :", p)
print("p.x, p.y    :", p.x, p.y)
print("p[0]        :", p[0])
print("tuple(p)    :", tuple(p))
print("q           :", q, "| fields:", q._fields)
# CATATAN: namedtuple tetap tuple, jadi tetap immutable.

# -----------------------------------------------------------------------------
# 4. Operasi set
# -----------------------------------------------------------------------------
print("\n=== 4. Operasi set ===")

a = {1, 2, 3, 4}
b = {3, 4, 5, 6}
print("a           :", sorted(a))
print("b           :", sorted(b))
print("union       :", sorted(a | b))
print("intersection:", sorted(a & b))
print("difference  :", sorted(a - b))
print("sym_diff    :", sorted(a ^ b))
print("via method  :", sorted(a.union(b)))

# -----------------------------------------------------------------------------
# 5. frozenset
# -----------------------------------------------------------------------------
print("\n=== 5. frozenset ===")

fs = frozenset([3, 1, 2])
print("frozenset   :", sorted(fs))
print("sebagai key :", {fs: "OK"}[fs])
print("union       :", sorted(fs | {4, 5}))
print("subset?     :", fs.issubset({1, 2, 3, 4}))
# TIPS: frozenset berguna sebagai key dict atau anggota set lain.

# -----------------------------------------------------------------------------
# 6. Iterasi set tidak berurutan dan sorted()
# -----------------------------------------------------------------------------
print("\n=== 6. Iterasi set dan sorted() ===")

kata = {"apel", "jeruk", "mangga", "pisang"}
print("sorted()    :", sorted(kata))
print("loop terurut:")
for k in sorted(kata):
    print("  -", k)
# PERINGATAN: urutan set bergantung pada hash dan bisa berbeda antar proses.

# =============================================================================
# LATIHAN:
#   1. Buat tuple tiga elemen, unpack ke tiga variabel, lalu coba ubah salah
#      elemen dan catat pesan error yang muncul.
#   2. Gunakan unpacking dengan * untuk memisahkan nilai pertama, dua nilai
#      tengah, dan nilai terakhir dari list(range(6)).
#   3. Definisikan namedtuple "Buku" dengan field judul, penulis, tahun,
#      lalu buat dua objek dan akses field-nya lewat nama dan indeks.
#   4. Dua set berisi nama buah, tampilkan union, irisan, selisih, dan
#      selisih simetris dalam urutan terurut.
#   5. Buat frozenset dari daftar angka, jadikan key dict, lalu ambil
#      nilainya kembali untuk membuktikan bahwa hal itu memungkinkan.
# =============================================================================
