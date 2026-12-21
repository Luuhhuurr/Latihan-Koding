# =============================================================================
# MATERI 08 - PERULANGAN
# =============================================================================
#
# PRASYARAT : materi 07 (percabangan)
# ESTIMASI  : 35 menit
# FILE      : 01_dasar/08_perulangan.py
#
# PETA BAGIAN:
#   1. Perulangan for
#   2. Perulangan while dan range()
#   3. break, continue, dan else pada loop
#   4. Nested loop dan pass
#   5. enumerate() dan zip()
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 01_dasar/08_perulangan.py
#
# CATATAN:
#   for dipakai bila jumlah iterasi sudah diketahui, while bila iterasi
#   bergantung pada kondisi yang berubah di dalam loop.
#   Pastikan while memiliki kondisi yang berubah agar tidak infinite loop.
# =============================================================================

# -----------------------------------------------------------------------------
# 1. Perulangan for
# -----------------------------------------------------------------------------
print("=== 1. Perulangan for ===")
for warna in ["Merah", "Hijau", "Biru"]:
    print("Warna:", warna)
for huruf in "Py":
    print("Huruf:", huruf)

# -----------------------------------------------------------------------------
# 2. Perulangan while dan range()
# -----------------------------------------------------------------------------
print("\n=== 2. while dan range() ===")
print("range(5)       ->", list(range(5)))
print("range(2, 8)    ->", list(range(2, 8)))
print("range(1, 10, 3)->", list(range(1, 10, 3)))
print("range(10, 0, -2) ->", list(range(10, 0, -2)))
hitung = 1
while hitung <= 3:
    print("Hitungan:", hitung)
    hitung += 1

# -----------------------------------------------------------------------------
# 3. break, continue, dan else pada loop
# -----------------------------------------------------------------------------
print("\n=== 3. break, continue, else ===")
for angka in range(1, 7):
    if angka == 3:
        continue
    if angka == 6:
        break
    print("Diproses:", angka)
else:
    print("Ini TIDAK tampil karena loop dihentikan break.")

for angka in range(1, 4):
    print("Loop selesai normal:", angka)
else:
    print("Blok else tampil karena loop selesai tanpa break.")
# CATATAN: else pada loop hanya dijalankan bila loop tidak terkena break.

# -----------------------------------------------------------------------------
# 4. Nested loop dan pass
# -----------------------------------------------------------------------------
print("\n=== 4. Nested loop dan pass ===")
for baris in range(1, 4):
    for kolom in range(1, 4):
        print(f"{baris * kolom:2d}", end=" ")
    print()
for kosong in range(2):
    pass
print("pass dipakai sebagai placeholder blok yang belum diisi.")
# TIPS: hindari nested loop lebih dari tiga level agar kode tetap mudah dibaca.

# -----------------------------------------------------------------------------
# 5. enumerate() dan zip()
# -----------------------------------------------------------------------------
print("\n=== 5. enumerate() dan zip() ===")
daftar = ["Apel", "Jeruk", "Anggur"]
for indeks, buah in enumerate(daftar):
    print(f"{indeks + 1}. {buah}")
nama = ["Rina", "Budi"]
nilai = [88, 92]
for orang, skor in zip(nama, nilai):
    print(f"{orang}: {skor}")

# =============================================================================
# LATIHAN:
#   1. Cetak bilangan genap 2 sampai 10 memakai range(start, stop, step).
#   2. Tulis while yang menghitung mundur dari 5 sampai 1.
#   3. Pakai continue untuk melewati angka 4 dalam range(1, 8).
#   4. Buat tabel perkalian 2 x 3 memakai nested loop.
#   5. Gabungkan dua list memakai zip lalu cetak tiap pasangannya.
# =============================================================================
