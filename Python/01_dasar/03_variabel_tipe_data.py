# =============================================================================
# MATERI 03 - VARIABEL DAN TIPE DATA BAWAAN
# =============================================================================
#
# PRASYARAT : materi 01 (hello world)
# ESTIMASI  : 30 menit
# FILE      : 01_dasar/03_variabel_tipe_data.py
#
# PETA BAGIAN:
#   1. Variabel dan assignment
#   2. Tipe bawaan: int, float, str, bool, NoneType
#   3. type() dan isinstance()
#   4. Konversi: int(), float(), str(), bool()
#   5. Mutable vs immutable dan shadowing
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 01_dasar/03_variabel_tipe_data.py
#
# CATATAN:
#   Python bersifat dinamis: variabel tidak perlu dideklarasikan dengan tipe,
#   dan satu variabel boleh berganti tipe saat menerima nilai baru.
#   Nama variabel sebaiknya deskriptif dan memakai snake_case.
# =============================================================================

# -----------------------------------------------------------------------------
# 1. Variabel dan assignment
# -----------------------------------------------------------------------------
print("=== 1. Variabel dan assignment ===")
nama = "Mahasiswa"
umur = 20
tinggi = 170.5
print("nama  =", nama)
print("umur  =", umur)
print("tinggi =", tinggi)
# Assignment chained: semua menerima nilai yang sama.
a = b = 7
print("a =", a, ", b =", b)

# -----------------------------------------------------------------------------
# 2. Tipe bawaan
# -----------------------------------------------------------------------------
print("\n=== 2. Tipe bawaan ===")
contoh = [
    ("int", 42),
    ("float", 3.14),
    ("str", "Python"),
    ("bool", True),
    ("NoneType", None),
]
for label, nilai in contoh:
    print(f"{label:<10} -> {nilai!r} bertipe {type(nilai).__name__}")
# bool sebenarnya turunan int: True == 1 dan False == 0.
print("True == 1 ->", True == 1)

# -----------------------------------------------------------------------------
# 3. type() dan isinstance()
# -----------------------------------------------------------------------------
print("\n=== 3. type() dan isinstance() ===")
print("type(10) ->", type(10).__name__)
print("isinstance(10, int) ->", isinstance(10, int))
print("isinstance(10, float) ->", isinstance(10, float))
print("isinstance(True, int) ->", isinstance(True, int))
# CATATAN: untuk pengecekan tipe di kondisi, isinstance() lebih fleksibel
# daripada type(x) == int karena ikut menerima subclasses.

# -----------------------------------------------------------------------------
# 4. Konversi tipe
# -----------------------------------------------------------------------------
print("\n=== 4. Konversi tipe ===")
print('int("42")   ->', int("42"))
print('float("3.5") ->', float("3.5"))
print("str(100)    ->", repr(str(100)))
print("bool(0)     ->", bool(0))
print("bool(7)     ->", bool(7))
print('bool("")    ->', bool(""))
print('bool("x")   ->', bool("x"))
print("int(3.9)    ->", int(3.9), "(dibuluh ke bawah, bukan dibulatkan)")

# -----------------------------------------------------------------------------
# 5. Mutable vs immutable dan shadowing
# -----------------------------------------------------------------------------
print("\n=== 5. Mutable vs immutable dan shadowing ===")
teks = "halo"
angka_list = [1, 2, 3]
print("str immutable ->", teks.replace("h", "H"), "| aslinya tetap", teks)
angka_list.append(4)
print("list mutable  ->", angka_list)
try:
    teks[0] = "H"
except TypeError:
    print("Mengubah char di str memicu TypeError (str itu immutable).")

# Shadowing: nama variabel yang sama dipakai untuk nilai bertipe lain.
nilai = 5
print("nilai awal      ->", nilai, type(nilai).__name__)
nilai = "lima"
print("nilai setelah  ->", nilai, type(nilai).__name__)
# PERINGATAN: shadowing nama built-in seperti list atau str sangat menyesatkan.

# =============================================================================
# LATIHAN:
#   1. Buat variabel untuk nama, umur, tinggi badan, dan status aktif (bool).
#   2. Cetak tipe masing-masing memakai type() dan isinstance().
#   3. Konversi string "25000" jadi int, lalu tambahkan 5000 dan cetak hasilnya.
#   4. Buat list, tambahkan dua elemen, lalu buktikan str tidak bisa diubah
#      indeksnya dengan try/except TypeError.
#   5. Coba shadowing nama variabel `print` dengan angka, jelaskan apa yang
#      terjadi saat memanggil print() setelahnya (pikirkan, jangan jalankan).
# =============================================================================
