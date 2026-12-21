# =============================================================================
# MATERI 07 - PERCABANGAN
# =============================================================================
#
# PRASYARAT : materi 06 (input dan output)
# ESTIMASI  : 35 menit
# FILE      : 01_dasar/07_percabangan.py
#
# PETA BAGIAN:
#   1. if, elif, else
#   2. Percabangan bersarang
#   3. Ternary expression
#   4. Truthiness dan short-circuit
#   5. Operator in dan match statement
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 01_dasar/07_percabangan.py
#
# CATATAN:
#   Blok kode di Python ditandai indentasi, bukan kurung kurawal. Jadi baris
#   di dalam if harus lebih ber-indentasi dari baris if itu sendiri.
#   Jangan mencampur tab dan spasi karena akan memicu TabError.
# =============================================================================

# -----------------------------------------------------------------------------
# 1. if, elif, else
# -----------------------------------------------------------------------------
print("=== 1. if, elif, else ===")
nilai = 82
if nilai >= 90:
    predikat = "A"
elif nilai >= 80:
    predikat = "B"
elif nilai >= 70:
    predikat = "C"
else:
    predikat = "D"
print(f"Nilai {nilai} -> predikat {predikat}")

# -----------------------------------------------------------------------------
# 2. Percabangan bersarang
# -----------------------------------------------------------------------------
print("\n=== 2. Percabangan bersarang ===")
lulus = True
nilai = 75
if lulus:
    if nilai >= 70:
        print("Lulus dengan nilai memuaskan.")
    else:
        print("Lulus, tetapi perlu remedial.")
else:
    print("Tidak lulus.")
# CATATAN: nested if terlalu dalam sulit dibaca; pertimbangkan menggabungkan
# syarat dengan and bila memungkinkan.

# -----------------------------------------------------------------------------
# 3. Ternary expression
# -----------------------------------------------------------------------------
print("\n=== 3. Ternary expression ===")
umur = 17
status = "Dewasa" if umur >= 18 else "Belum dewasa"
print(f"Umur {umur} -> {status}")
print("Bilangan genap?", "genap" if 10 % 2 == 0 else "ganjil")
# Bentuknya: nilai_jika_benar if kondisi else nilai_jika_salah

# -----------------------------------------------------------------------------
# 4. Truthiness dan short-circuit
# -----------------------------------------------------------------------------
print("\n=== 4. Truthiness dan short-circuit ===")
for item in [0, 1, "", "teks", [], [1], None]:
    print(f"{item!r:<8} -> bool = {bool(item)}")
print("'teks' and 'x' ->", "teks" and "x")
print("'' or 'cadangan' ->", "" or "cadangan")
print("0 or 5 ->", 0 or 5)
# PERINGATAN: and/or mengembalikan salah satu operand, bukan selalu True/False.

# -----------------------------------------------------------------------------
# 5. Operator in dan match statement
# -----------------------------------------------------------------------------
print("\n=== 5. Operator in dan match ===")
if "Py" in "Python":
    print("'Py' ada di dalam 'Python'.")
if "ai" not in "Python":
    print("'ai' tidak ada di dalam 'Python'.")

status = "sukses"
match status:
    case "sukses":
        print("match: operasi berhasil.")
    case "gagal":
        print("match: operasi gagal.")
    case "menunggu" | "proses":
        print("match: operasi masih berjalan.")
    case _:
        print("match: status tidak dikenal.")
# TIPS: match butuh Python 3.10+; kasus "_" bersifat default seperti else.

# =============================================================================
# LATIHAN:
#   1. Ubah nilai menjadi 95, 73, dan 55 lalu amati predikat yang muncul.
#   2. Tulis ternary expression untuk menentukan "Lulus" jika nilai >= 75.
#   3. Cetak bool() untuk "" , "0", 0, dan None.
#   4. Tambahkan satu case baru pada match untuk status "batal".
#   5. Gabungkan dua if bersarang di bagian 2 menjadi satu if memakai and.
# =============================================================================
