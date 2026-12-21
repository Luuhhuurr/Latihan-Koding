# =============================================================================
# MATERI 10 - LIST DAN TUPLE
# =============================================================================
#
# PRASYARAT : materi 09 (fungsi)
# ESTIMASI  : 40 menit
# FILE      : 01_dasar/10_list_tuple.py
#
# PETA BAGIAN:
#   1. List, indexing, dan slicing
#   2. Method list
#   3. sorted() dan perbedaan list vs tuple
#   4. Unpacking dan nested list
#   5. Aliasing vs copy
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 01_dasar/10_list_tuple.py
#
# CATATAN:
#   List mutable (bisa diubah), tuple immutable (tidak bisa diubah setelah
#   dibuat). Pakai tuple untuk data yang tidak boleh berubah seperti koordinat.
#   Slicing selalu menghasilkan list (atau tuple) baru, bukan objek asli.
# =============================================================================

# -----------------------------------------------------------------------------
# 1. List, indexing, dan slicing
# -----------------------------------------------------------------------------
print("=== 1. List, indexing, dan slicing ===")
buah = ["Apel", "Jeruk", "Anggur", "Pisang"]
print("buah        ->", buah)
print("buah[0]     ->", buah[0])
print("buah[-1]    ->", buah[-1])
print("buah[1:3]   ->", buah[1:3])
print("buah[::2]   ->", buah[::2])
print("buah[::-1]  ->", buah[::-1])
print("len(buah)   ->", len(buah))
print("'Jeruk' in buah ->", "Jeruk" in buah)

# -----------------------------------------------------------------------------
# 2. Method list
# -----------------------------------------------------------------------------
print("\n=== 2. Method list ===")
nilai = [40, 10, 30]
nilai.append(20)
print("append(20)  ->", nilai)
nilai.insert(1, 15)
print("insert(1,15)->", nilai)
terakhir = nilai.pop()
print(f"pop() -> {terakhir}, sisa {nilai}")
nilai.remove(15)
print("remove(15)  ->", nilai)
nilai.sort()
print("sort()      ->", nilai)
nilai.reverse()
print("reverse()   ->", nilai)
print("index(30)   ->", nilai.index(30))
print("count(30)   ->", nilai.count(30))
nilai.clear()
print("clear()     ->", nilai)
# CATATAN: sort() dan reverse() mengubah list asli; sorted() tidak.

# -----------------------------------------------------------------------------
# 3. sorted() dan perbedaan list vs tuple
# -----------------------------------------------------------------------------
print("\n=== 3. sorted() dan tuple ===")
data = [3, 1, 2]
print("sorted(data) ->", sorted(data), "| data tetap", data)
print("sorted(desc) ->", sorted(data, reverse=True))
titik = (10, 20)
print("tuple titik  ->", titik, "| tipe", type(titik).__name__)
print("tuple[0]     ->", titik[0])
print("tuple + (30,) ->", titik + (30,))
try:
    titik[0] = 99
except TypeError:
    print("Mengubah elemen tuple memicu TypeError (tuple immutable).")

# -----------------------------------------------------------------------------
# 4. Unpacking dan nested list
# -----------------------------------------------------------------------------
print("\n=== 4. Unpacking dan nested list ===")
koordinat = (3, 4)
x, y = koordinat
print(f"x = {x}, y = {y}")
pertama, *sisanya = [1, 2, 3, 4]
print("pertama:", pertama, "| sisanya:", sisanya)
matriks = [[1, 2], [3, 4]]
print("matriks       ->", matriks)
print("matriks[1][0] ->", matriks[1][0])
for baris in matriks:
    print("Baris:", baris)
# TIPS: tanda * saat unpacking menampung sisa elemen ke dalam list.

# -----------------------------------------------------------------------------
# 5. Aliasing vs copy
# -----------------------------------------------------------------------------
print("\n=== 5. Aliasing vs copy ===")
asal = [1, 2]
alias = asal
alias.append(3)
print("alias = asal -> asal:", asal, "| alias:", alias)
print("asal is alias ->", asal is alias)

salinan = asal.copy()
salinan.append(4)
print("setelah salinan.append(4) -> asal:", asal, "| salinan:", salinan)
print("asal is salinan ->", asal is salinan)
print("asal == salinan ->", asal == salinan)
# PERINGATAN: asal[:] dan list(asal) juga membuat shallow copy, bukan deep copy.

# =============================================================================
# LATIHAN:
#   1. Buat list lima kota, lalu cetak elemen pertama dan terakhir.
#   2. Tambahkan satu kota dengan append dan satu lagi dengan insert.
#   3. Urutkan list angka dengan sort(), lalu buat versi terurut memakai
#      sorted() tanpa mengubah list asli.
#   4. Unpack tuple (nama, umur, kota) menjadi tiga variabel.
#   5. Buktikan perbedaan alias dan copy dengan menambah elemen ke masing-masing.
# =============================================================================
