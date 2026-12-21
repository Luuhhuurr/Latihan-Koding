# =============================================================================
# MATERI 04 - OPERATOR DAN EKSPRESI
# =============================================================================
#
# PRASYARAT : materi 03 (variabel dan tipe data)
# ESTIMASI  : 30 menit
# FILE      : 01_dasar/04_operator.py
#
# PETA BAGIAN:
#   1. Operator aritmetika
#   2. Prioritas dan augmented assignment
#   3. Operator perbandingan
#   4. Operator logika dan bitwise
#   5. is vs == dan operator in
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 01_dasar/04_operator.py
#
# CATATAN:
#   Operator / selalu menghasilkan float, sedangkan // membulatkan ke bawah.
#   Jadi 7 / 2 adalah 3.5 tetapi 7 // 2 adalah 3.
#   Tanda % memberi sisa hasil pembagian, bukan persentase.
# =============================================================================

# -----------------------------------------------------------------------------
# 1. Operator aritmetika
# -----------------------------------------------------------------------------
print("=== 1. Operator aritmetika ===")
print("7 + 3  =", 7 + 3)
print("7 - 3  =", 7 - 3)
print("7 * 3  =", 7 * 3)
print("7 / 2  =", 7 / 2)
print("7 // 2 =", 7 // 2)
print("7 % 2  =", 7 % 2)
print("2 ** 5 =", 2 ** 5)
print("-7 // 2 =", -7 // 2, "| -7 % 2 =", -7 % 2)
print("Teks * 3 =", repr("ha" * 3))

# -----------------------------------------------------------------------------
# 2. Prioritas dan augmented assignment
# -----------------------------------------------------------------------------
print("\n=== 2. Prioritas dan augmented assignment ===")
print("2 + 3 * 4      =", 2 + 3 * 4, "(perkalian lebih dulu)")
print("(2 + 3) * 4    =", (2 + 3) * 4)
print("2 ** 3 ** 2    =", 2 ** 3 ** 2, "(pangkat asosiatif kanan)")
print("10 - 2 + 1     =", 10 - 2 + 1, "(kiri ke kanan)")
nilai = 10
nilai += 5
nilai *= 2
nilai -= 3
print("Setelah += 5, *= 2, -= 3 ->", nilai)

# -----------------------------------------------------------------------------
# 3. Operator perbandingan
# -----------------------------------------------------------------------------
print("\n=== 3. Operator perbandingan ===")
print("5 == 5 ->", 5 == 5)
print("5 != 5 ->", 5 != 5)
print("5 > 3  ->", 5 > 3)
print("5 <= 4 ->", 5 <= 4)
print("3 < 4 < 5 ->", 3 < 4 < 5, "(perbandingan berantai)")
print("'b' < 'a' ->", "b" < "a", "(urutan lexicographic)")

# -----------------------------------------------------------------------------
# 4. Operator logika dan bitwise
# -----------------------------------------------------------------------------
print("\n=== 4. Operator logika dan bitwise ===")
print("True and False ->", True and False)
print("True or False  ->", True or False)
print("not False      ->", not False)
print("5 & 3  =", 5 & 3, "| 5 | 3 =", 5 | 3)
print("5 ^ 3  =", 5 ^ 3, "| 5 << 1 =", 5 << 1)
print("~5     =", ~5)
# TIPS: short-circuit membuat sisi kanan tidak dievaluasi bila sudah pasti.
print("False and (1 / 0) aman ->", False and (1 / 0))

# -----------------------------------------------------------------------------
# 5. is vs == dan operator in
# -----------------------------------------------------------------------------
print("\n=== 5. is vs == dan operator in ===")
x = [1, 2, 3]
y = [1, 2, 3]
print("x == y ->", x == y, "(isi sama)")
print("x is y ->", x is y, "(objek berbeda)")
print("None is None ->", None is None)
print("3 in x  ->", 3 in x)
print("9 not in x ->", 9 not in x)
print("'a' in 'katak' ->", "a" in "katak")
# CATATAN: pakai == untuk membandingkan nilai, is hanya untuk identitas
# objek seperti None, True, False, atau singleton lain.

# =============================================================================
# LATIHAN:
#   1. Hitung 17 // 5 dan 17 % 5, lalu jelaskan hubungan keduanya.
#   2. Tulis ekspresi yang menghasilkan 100 dengan hanya angka 2 dan operator **.
#   3. Coba prediksi hasil 2 + 3 * 4 ** 2, lalu cek dengan python.
#   4. Buat dua list berisi nilai sama, lalu buktikan == True tetapi is False.
#   5. Tulis ekspresi memakai `in` untuk mengecek apakah "ai" ada di "Python".
# =============================================================================
