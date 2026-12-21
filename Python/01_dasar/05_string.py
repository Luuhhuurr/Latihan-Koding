# =============================================================================
# MATERI 05 - STRING DAN FORMATTING
# =============================================================================
#
# PRASYARAT : materi 04 (operator dan ekspresi)
# ESTIMASI  : 35 menit
# FILE      : 01_dasar/05_string.py
#
# PETA BAGIAN:
#   1. Literal dan escape sequence
#   2. Raw string, indexing, dan slicing
#   3. f-string dan format angka
#   4. Method string yang sering dipakai
#   5. String dan Unicode
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 01_dasar/05_string.py
#
# CATATAN:
#   String di Python immutable: method seperti replace() mengembalikan string
#   baru dan tidak mengubah string asalnya.
#   Indeks negatif dihitung dari akhir string, misalnya teks[-1].
# =============================================================================

# -----------------------------------------------------------------------------
# 1. Literal dan escape sequence
# -----------------------------------------------------------------------------
print("=== 1. Literal dan escape sequence ===")
print('Tanda kutip tunggal: "Python"')
print("Tanda kutip ganda : 'Python'")
print("Kutip di dalam teks: dia berkata, \"Halo\"")
print("Tab:\tAkhir tab")
print("Baris baru:\nBaris kedua")
print("Backslash: C:\\Users\\Mahasiswa")

# -----------------------------------------------------------------------------
# 2. Raw string, indexing, dan slicing
# -----------------------------------------------------------------------------
print("\n=== 2. Raw string, indexing, dan slicing ===")
path = r"C:\Users\Mahasiswa\file.txt"
print("raw string ->", path)
teks = "Python"
print("teks            ->", teks)
print("teks[0]         ->", teks[0])
print("teks[-1]        ->", teks[-1])
print("teks[1:4]       ->", teks[1:4])
print("teks[:3]        ->", teks[:3])
print("teks[3:]        ->", teks[3:])
print("teks[::-1]      ->", teks[::-1])
# CATATAN: slice [start:stop] tidak memasukkan elemen di indeks stop.

# -----------------------------------------------------------------------------
# 3. f-string dan format angka
# -----------------------------------------------------------------------------
print("\n=== 3. f-string dan format angka ===")
nama = "Rina"
nilai = 87.4567
print(f"Halo {nama}, nilai anda {nilai}.")
print(f"Dua desimal     : {nilai:.2f}")
print(f"Empat digit     : {42:04d}")
print(f"Ribuan          : {1234567:,}")
print(f"Persen          : {0.875:.1%}")
print(f"Rata kanan lebar 8: {'OK':>8}")
print(f"Evaluasi di f-string: {2 + 3}")

# -----------------------------------------------------------------------------
# 4. Method string yang sering dipakai
# -----------------------------------------------------------------------------
print("\n=== 4. Method string ===")
kalimat = "  Python itu menyenangkan  "
print("strip()        ->", repr(kalimat.strip()))
print("upper()        ->", kalimat.strip().upper())
print("lower()        ->", "PYTHon".lower())
print("replace()      ->", "kucing".replace("k", "m"))
print("split()        ->", "a,b,c".split(","))
print("join()         ->", "-".join(["a", "b", "c"]))
print("startswith()   ->", "Python".startswith("Py"))
print("endswith()     ->", "Python".endswith("on"))
print("find()         ->", "Python".find("tho"))
print("count()        ->", "banana".count("a"))
print("isdigit()      ->", "123".isdigit())

# -----------------------------------------------------------------------------
# 5. String dan Unicode
# -----------------------------------------------------------------------------
print("\n=== 5. String dan Unicode ===")
print("ord('A')  ->", ord("A"))
print("chr(233)  ->", chr(233))
print("chr(169)  ->", chr(169))
print("len('héllo') ->", len("héllo"), "(é = satu karakter)")
print("'é' in 'héllo' ->", "é" in "héllo")
# TIPS: file Python default-nya UTF-8, jadi karakter non-ASCII aman ditulis.

# =============================================================================
# LATIHAN:
#   1. Buat raw string untuk path Windows lalu cetak hasilnya.
#   2. Pakai slicing untuk mengambil tiga karakter terakhir dari "Python".
#   3. Format angka 3.14159 menjadi dua desimal dan 7 menjadi tiga digit.
#   4. Gabungkan daftar ["Merah", "Hijau", "Biru"] dengan pemisah " | ".
#   5. Cetak kode Unicode untuk huruf 'Z' dan karakter dari kode 169.
# =============================================================================
