# =============================================================================
# MATERI 01 - HELLO WORLD DAN DASAR PROGRAM PYTHON
# =============================================================================
#
# PRASYARAT : tidak ada (titik awal kurikulum Python)
# ESTIMASI  : 25 menit
# FILE      : 01_dasar/01_hello_world.py
#
# PETA BAGIAN:
#   1. Apa itu Python
#   2. Menjalankan script dan print()
#   3. Komentar
#   4. f-string dan escape sequence
#   5. Fungsi pertama buatan sendiri
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 01_dasar/01_hello_world.py
#
# CATATAN:
#   Python adalah bahasa interpretasi: file .py dibaca baris demi baris saat
#   dijalankan. Tidak ada titik koma di akhir baris, dan indentasi menentukan
#   blok kode. Beda dengan Go/Java yang memakai kurung kurawal.
# =============================================================================

# -----------------------------------------------------------------------------
# 1. Apa itu Python
# -----------------------------------------------------------------------------
print("=== 1. Apa itu Python ===")
print("Python: bahasa interpretasi, dinamis, dan mudah dibaca.")
print("Ciri khas: sintaks dekat bahasa Inggris, indentasi = blok kode.")
print("Kurikulum ini memakai Python 3.10 atau lebih baru.")

# -----------------------------------------------------------------------------
# 2. Menjalankan script dan print()
# -----------------------------------------------------------------------------
print("\n=== 2. Menjalankan script dan print() ===")
print("Halo, Dunia! Selamat datang di belajar Python.")
# print() menerima beberapa argumen dan memisahnya dengan spasi.
print("Nama saya:", "Mahasiswa IT")
print("Jurusan", "Teknik Informatika", "Angkatan", 2026)

# -----------------------------------------------------------------------------
# 3. Komentar
# -----------------------------------------------------------------------------
print("\n=== 3. Komentar ===")
print("Komentar diawali tanda # dan diabaikan saat program dijalankan.")
# Baris ini tidak akan tampil di terminal.
print("Baris setelah komentar tetap tampil.")

# -----------------------------------------------------------------------------
# 4. f-string dan escape sequence
# -----------------------------------------------------------------------------
print("\n=== 4. f-string dan escape sequence ===")
nama = "Rina"
umur = 20
print(f"Halo, {nama}! Umurmu {umur} tahun.")
print("Escape: \\ -> backslash, \t -> tab, \" -> tanda kutip")
print("Baris pertama\nBaris kedua setelah \\n")

# -----------------------------------------------------------------------------
# 5. Fungsi pertama buatan sendiri
# -----------------------------------------------------------------------------
print("\n=== 5. Fungsi pertama ===")


def sapaan(nama: str) -> str:
    """Mengembalikan satu kalimat sapaan untuk nama yang diberikan."""
    return f"Halo, {nama}! Selamat belajar Python."


print(sapaan("Budi"))
print(sapaan("Siti"))
# CATATAN: fungsi baru berjalan saat dipanggil, bukan saat didefinisikan.

# =============================================================================
# LATIHAN:
#   1. Ubah isi variabel nama menjadi namamu sendiri, lalu jalankan ulang.
#   2. Buat fungsi perkenalan(nama, umur) yang mengembalikan satu kalimat,
#      lalu panggil untuk dua orang yang berbeda.
#   3. Cetak tiga escape sequence berbeda memakai print().
#   4. Hapus tanda # dari salah satu komentar lalu jelaskan apa yang berubah.
# =============================================================================
