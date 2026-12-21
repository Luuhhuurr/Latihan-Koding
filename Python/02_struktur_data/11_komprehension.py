# =============================================================================
# MATERI 11 - KOMPREHENSION
# =============================================================================
#
# PRASYARAT : materi 10 (list & tuple)
# ESTIMASI  : 30 menit
# FILE      : 02_struktur_data/11_komprehension.py
#
# PETA BAGIAN:
#   1. List comprehension dasar
#   2. Comprehension bersyarat
#   3. Dict dan set comprehension
#   4. Generator expression
#   5. Nested comprehension
#   6. Comprehension vs loop biasa
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 02_struktur_data/11_komprehension.py
#
# CATATAN:
#   Comprehension dibaca dari kiri ke kanan: hasil, lalu for, lalu if.
#   Jangan memaksakan comprehension bila loop biasa lebih mudah dibaca.
# =============================================================================

# -----------------------------------------------------------------------------
# 1. List comprehension dasar
# -----------------------------------------------------------------------------
print("=== 1. List comprehension dasar ===")

angka = [1, 2, 3, 4, 5]
kuadrat = [x * x for x in angka]
print("angka       :", angka)
print("kuadrat     :", kuadrat)

# Hasil yang sama dengan loop biasa
kuadrat_loop = []
for x in angka:
    kuadrat_loop.append(x * x)
print("versi loop  :", kuadrat_loop)
print("sama?       :", kuadrat == kuadrat_loop)

# -----------------------------------------------------------------------------
# 2. Comprehension bersyarat
# -----------------------------------------------------------------------------
print("\n=== 2. Comprehension bersyarat ===")

genap = [x for x in angka if x % 2 == 0]
print("genap       :", genap)

# if/else di bagian hasil, bukan di akhir comprehension
label = ["genap" if x % 2 == 0 else "ganjil" for x in angka]
print("label       :", label)

# Dua if di akhir berarti AND
ganjil_tiga = [x for x in angka if x % 2 == 1 if x % 3 == 0]
print("ganjil & /3 :", ganjil_tiga)

# -----------------------------------------------------------------------------
# 3. Dict dan set comprehension
# -----------------------------------------------------------------------------
print("\n=== 3. Dict dan set comprehension ===")

kata = ["apel", "jeruk", "apel", "mangga", "jeruk", "apel"]
unik = {k for k in kata}
print("set unik    :", sorted(unik))  # CATATAN: sorted() agar output deterministik

panjang = {k: len(k) for k in unik}
print("panjang     :", dict(sorted(panjang.items())))

# -----------------------------------------------------------------------------
# 4. Generator expression
# -----------------------------------------------------------------------------
print("\n=== 4. Generator expression ===")

gen = (x * x for x in angka)
print("tipe        :", type(gen).__name__)
print("isinya      :", list(gen))
print("total       :", sum(x * x for x in angka))

# PERINGATAN: generator hanya bisa dikonsumsi sekali, lalu habis.
print("setelah dipakai:", list(gen))

# -----------------------------------------------------------------------------
# 5. Nested comprehension
# -----------------------------------------------------------------------------
print("\n=== 5. Nested comprehension ===")

pasangan = [(a, b) for a in [1, 2] for b in ["a", "b"]]
print("pasangan    :", pasangan)

matriks = [[1, 2, 3], [4, 5, 6]]
ratakan = [nilai for baris in matriks for nilai in baris]
print("matriks     :", matriks)
print("diratakan   :", ratakan)

# for paling kiri = loop paling luar
tabel = [[a * b for b in range(1, 4)] for a in range(1, 4)]
print("tabel       :", tabel)

# -----------------------------------------------------------------------------
# 6. Comprehension vs loop biasa
# -----------------------------------------------------------------------------
print("\n=== 6. Comprehension vs loop biasa ===")

data = [3, 1, 4, 1, 5]
print("sorted      :", sorted(data))

# TIPS: comprehension untuk transformasi/filter; loop untuk langkah banyak.
dari_loop = []
for x in data:
    if x > 2:
        dari_loop.append(x * 10)
print("dari loop   :", dari_loop)
print("dari comp   :", [x * 10 for x in data if x > 2])

# =============================================================================
# LATIHAN:
#   1. Buat list comprehension berisi pangkat tiga dari 1 sampai 8.
#   2. Dari kalimat "saya suka python dan python suka saya", buat dict
#      comprehension yang memetakan setiap kata ke jumlah kemunculannya.
#   3. Buat set comprehension berisi panjang kata unik dari daftar kata
#      ["apa", "saya", "kamu", "dia", "saya"], lalu tampilkan dengan sorted().
#   4. Buat generator expression untuk jumlah kuadrat ganjil 1..20, lalu
#      hitung totalnya dengan sum(). Coba konsumsi dua kali dan jelaskan hasilnya.
#   5. Buat nested comprehension yang menghasilkan semua pasangan (i, j) dengan
#      i dari 1..3 dan j dari 1..3, lalu filter yang i + j genap.
# =============================================================================
