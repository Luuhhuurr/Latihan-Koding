# =============================================================================
# MATERI 15 - FILE I/O
# =============================================================================
#
# PRASYARAT : materi 13 (dictionary lanjutan)
# ESTIMASI  : 40 menit
# FILE      : 02_struktur_data/15_file_io.py
#
# PETA BAGIAN:
#   1. pathlib.Path
#   2. open() mode r/w/a dan with statement
#   3. encoding utf-8 dan membaca baris per baris
#   4. Modul csv: reader
#   5. Modul csv: writer
#   6. Demo aman dengan tempfile.TemporaryDirectory
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 02_struktur_data/15_file_io.py
#
# CATATAN:
#   Selalu pakai with agar file ditutup otomatis, dan tentukan encoding.
#   Semua demo memakai folder sementara sehingga repo tetap bersih.
# =============================================================================

import csv
import tempfile
from pathlib import Path

# -----------------------------------------------------------------------------
# 1. pathlib.Path
# -----------------------------------------------------------------------------
print("=== 1. pathlib.Path ===")

p = Path("data") / "catatan.txt"
print("path       :", p)
print("name       :", p.name)
print("suffix     :", p.suffix)
print("parent     :", p.parent)
print("parts      :", p.parts)
print("absolute?  :", p.is_absolute())

# -----------------------------------------------------------------------------
# 2. open() mode r/w/a dan with statement
# -----------------------------------------------------------------------------
print("\n=== 2. open() mode r/w/a + with ===")

with tempfile.TemporaryDirectory() as tmp:
    path = Path(tmp) / "demo.txt"
    with open(path, "w", encoding="utf-8") as f:
        f.write("baris satu\nbaris dua\n")
    print("ditulis (w):", path.name)

    with open(path, "a", encoding="utf-8") as f:
        f.write("baris tiga\n")
    print("ditambah(a):", path.name)

    with open(path, "r", encoding="utf-8") as f:
        isi = f.read()
    print("isi (r)    :", repr(isi))

print("folder sementara sudah dihapus otomatis")

# -----------------------------------------------------------------------------
# 3. encoding utf-8 dan membaca baris per baris
# -----------------------------------------------------------------------------
print("\n=== 3. encoding utf-8, baca per baris ===")

with tempfile.TemporaryDirectory() as tmp:
    path = Path(tmp) / "budaya.txt"
    path.write_text("apel\njeruk\nmangga\n", encoding="utf-8")
    with open(path, "r", encoding="utf-8") as f:
        for i, baris in enumerate(f, start=1):
            print(f"  baris {i}: {baris.strip()}")
# PERINGATAN: gunakan encoding="utf-8" agar teks non-ASCII tidak rusak.

# -----------------------------------------------------------------------------
# 4. Modul csv: reader
# -----------------------------------------------------------------------------
print("\n=== 4. csv.reader ===")

with tempfile.TemporaryDirectory() as tmp:
    path = Path(tmp) / "data.csv"
    path.write_text("nama,nilai\nRina,85\nBudi,78\n", encoding="utf-8")
    with open(path, "r", encoding="utf-8", newline="") as f:
        reader = csv.reader(f)
        for baris in reader:
            print("  baris:", baris)

# -----------------------------------------------------------------------------
# 5. Modul csv: writer
# -----------------------------------------------------------------------------
print("\n=== 5. csv.writer ===")

with tempfile.TemporaryDirectory() as tmp:
    path = Path(tmp) / "hasil.csv"
    with open(path, "w", encoding="utf-8", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(["nama", "nilai"])
        writer.writerows([["Rina", 85], ["Budi", 78]])
    print("isi hasil.csv:")
    print(path.read_text(encoding="utf-8"), end="")

# -----------------------------------------------------------------------------
# 6. Demo aman dengan tempfile.TemporaryDirectory
# -----------------------------------------------------------------------------
print("\n=== 6. tempfile.TemporaryDirectory ===")

with tempfile.TemporaryDirectory() as tmp:
    folder = Path(tmp)
    file = folder / "sesi.txt"
    file.write_text("data sementara\n", encoding="utf-8")
    print("nama file :", file.name)  # path absolut sengaja tidak dicetak
    print("ada       :", file.exists())
    print("isi       :", file.read_text(encoding="utf-8").strip())
print("setelah keluar dari blok with, folder masih ada?", folder.exists())

# CATATAN: mode "w" menimpa, "a" menambah di akhir, "r" hanya membaca.

# =============================================================================
# LATIHAN:
#   1. Buat Path("arsip/2026/laporan.txt"), cetak name, suffix, dan parent.
#   2. Tulis tiga baris teks ke file sementara dengan mode "w", lalu tambah
#      satu baris dengan mode "a", dan baca seluruh isinya dengan "r".
#   3. Baca file CSV sementara berisi "nama,nilai" dan hitung rata-rata
#      nilai tanpa mencetak path absolut.
#   4. Tulis daftar dict [{"nama": "Rina", "nilai": 85}] ke CSV dengan
#      csv.DictWriter, lalu baca kembali dengan csv.DictReader.
#   5. Buat dua folder sementara berbeda dan buktikan keduanya otomatis
#      hilang setelah blok with selesai, tanpa menyisakan file di repo.
# =============================================================================
