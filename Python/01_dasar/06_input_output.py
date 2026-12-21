# =============================================================================
# MATERI 06 - INPUT DAN OUTPUT
# =============================================================================
#
# PRASYARAT : materi 05 (string dan formatting)
# ESTIMASI  : 30 menit
# FILE      : 01_dasar/06_input_output.py
#
# PETA BAGIAN:
#   1. print() dengan sep dan end
#   2. Formatting output
#   3. input() yang aman di mode non-interaktif
#   4. Konversi hasil input
#   5. Menyusun output yang rapi
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 01_dasar/06_input_output.py
#
# CATATAN:
#   input() selalu mengembalikan str. Jika ingin angka, konversi dengan int()
#   atau float(). Bungkus input() dengan try/except EOFError agar skrip tetap
#   selesai saat dijalankan tanpa terminal interaktif.
# =============================================================================

# -----------------------------------------------------------------------------
# 1. print() dengan sep dan end
# -----------------------------------------------------------------------------
print("=== 1. print() dengan sep dan end ===")
print(" Eric", "John", "Michael", sep=" ->")
print("Tanpa baris baru: ", end="")
print("lanjut di sini")
print("Pemisah khusus:", 1, 2, 3, sep=" | ")
print("Akhir khusus:", end=" <SELESAI>\n")

# -----------------------------------------------------------------------------
# 2. Formatting output
# -----------------------------------------------------------------------------
print("\n=== 2. Formatting output ===")
nama = "Budi"
umur = 20
nilai = 88.5
print("Nama: %s, Umur: %d" % (nama, umur))
print("Nama: {}, Nilai: {}".format(nama, nilai))
print(f"{nama:<8} | {umur:>3} tahun | {nilai:5.1f}")
print(f"Teks rata tengah: {'PYTHON':^13}")

# -----------------------------------------------------------------------------
# 3. input() yang aman di mode non-interaktif
# -----------------------------------------------------------------------------
print("\n=== 3. input() yang aman ===")
try:
    nama_input = input("Masukkan nama Anda: ")
except EOFError:
    nama_input = "Mahasiswa (mode non-interaktif)"
print("Nama yang terbaca:", nama_input)
# PERINGATAN: tanpa try/except EOFError, skrip akan berhenti dengan error saat
# stdin tertutup (misalnya dijalankan dari editor atau pipeline).

# -----------------------------------------------------------------------------
# 4. Konversi hasil input
# -----------------------------------------------------------------------------
print("\n=== 4. Konversi hasil input ===")
teks_angka = "42"
print("Hasil input bertipe:", type(teks_angka).__name__)
print('int("42") + 8     =', int(teks_angka) + 8)
print('float("3.5") * 2  =', float("3.5") * 2)
print('bool("")          =', bool(""))
print('bool("0")         =', bool("0"), "(string bukan kosong = True)")

# -----------------------------------------------------------------------------
# 5. Menyusun output yang rapi
# -----------------------------------------------------------------------------
print("\n=== 5. Output rapi ===")
print(f"{'Nama':<10}{'Umur':>6}{'Nilai':>8}")
print("-" * 24)
print(f"{'Rina':<10}{20:>6}{88.5:>8}")
print(f"{'Budi':<10}{21:>6}{92.0:>8}")
print(f"{'Siti':<10}{19:>6}{79.5:>8}")
# TIPS: tentukan lebar kolom sekali di awal agar tabel tetap sejajar.

# =============================================================================
# LATIHAN:
#   1. Cetak tiga kata dalam satu baris dengan pemisah " / ".
#   2. Cetak "Memuat..." diikuti titik-titik tanpa pindah baris memakai end="".
#   3. Ubah try/except di atas agar meminta umur juga, tetap aman di mode
#      non-interaktif, lalu konversi ke int.
#   4. Buat tabel tiga kolom untuk tiga mahasiswa dengan nilai rata-rata.
#   5. Jelaskan kenapa bool("0") bernilai True sedangkan bool(0) False.
# =============================================================================
