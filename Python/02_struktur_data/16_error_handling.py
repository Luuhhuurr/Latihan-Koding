# =============================================================================
# MATERI 16 - ERROR HANDLING
# =============================================================================
#
# PRASYARAT : materi 15 (file I/O)
# ESTIMASI  : 35 menit
# FILE      : 02_struktur_data/16_error_handling.py
#
# PETA BAGIAN:
#   1. try/except/else/finally
#   2. Exception umum
#   3. raise
#   4. Custom exception
#   5. Exception chaining dengan from
#   6. try/except di dalam loop
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 02_struktur_data/16_error_handling.py
#
# CATATAN:
#   Tangkap exception sedekat mungkin dengan sumbernya, jangan except semua.
#   finally selalu jalan, cocok untuk membersihkan resource.
# =============================================================================

# -----------------------------------------------------------------------------
# 1. try/except/else/finally
# -----------------------------------------------------------------------------
print("=== 1. try/except/else/finally ===")

try:
    hasil = 10 / 2
except ZeroDivisionError:
    print("  except  : pembagi nol")
else:
    print("  else    : hasil =", hasil)
finally:
    print("  finally : selalu dijalankan")

# -----------------------------------------------------------------------------
# 2. Exception umum
# -----------------------------------------------------------------------------
print("\n=== 2. Exception umum ===")

for teks in ["12", "abc"]:
    try:
        print("  int('" + teks + "') ->", int(teks))
    except ValueError:
        print("  ValueError: teks bukan angka desimal")

try:
    1 + "a"
except TypeError:
    print("  TypeError: tipe tidak sesuai untuk operasi +")

try:
    1 / 0
except ZeroDivisionError:
    print("  ZeroDivisionError: pembagi tidak boleh nol")

try:
    with open("file_yang_pasti_tidak_ada.txt", "r", encoding="utf-8") as f:
        f.read()
except FileNotFoundError:
    print("  FileNotFoundError: file tidak ditemukan")

# -----------------------------------------------------------------------------
# 3. raise
# -----------------------------------------------------------------------------
print("\n=== 3. raise ===")


def bagi(a, b):
    if b == 0:
        raise ValueError("pembagi tidak boleh nol")
    return a / b


try:
    bagi(10, 0)
except ValueError as e:
    print("  tertangkap:", e)
print("  bagi(10, 2):", bagi(10, 2))

# -----------------------------------------------------------------------------
# 4. Custom exception
# -----------------------------------------------------------------------------
print("\n=== 4. Custom exception ===")


class SaldoTidakCukup(Exception):
    """Dilempar ketika penarikan melebihi saldo."""
    pass


def tarik(saldo, jumlah):
    if jumlah > saldo:
        raise SaldoTidakCukup(f"butuh {jumlah}, saldo hanya {saldo}")
    return saldo - jumlah


try:
    tarik(50, 80)
except SaldoTidakCukup as e:
    print("  SaldoTidakCukup:", e)
print("  tarik(50, 20):", tarik(50, 20))

# -----------------------------------------------------------------------------
# 5. Exception chaining dengan from
# -----------------------------------------------------------------------------
print("\n=== 5. Exception chaining (from) ===")


def baca_angka(teks):
    try:
        return int(teks)
    except ValueError as e:
        raise ValueError("input bukan angka") from e


try:
    baca_angka("abc")
except ValueError as e:
    print("  pesan    :", e)
    print("  penyebab :", type(e.__cause__).__name__)

# TIPS: `from e` menyimpan exception asli sebagai __cause__.

# -----------------------------------------------------------------------------
# 6. try/except di dalam loop
# -----------------------------------------------------------------------------
print("\n=== 6. try/except di dalam loop ===")

data = ["10", "abc", "20", None, "30"]
total = 0
for item in data:
    try:
        total += int(item)
    except (ValueError, TypeError):
        print("  lewati   :", repr(item))
print("total valid:", total)
print("loop tetap lanjut:", True)

# PERINGATAN: jangan menulis `except:` tanpa tipe; itu menelan semua error.

# =============================================================================
# LATIHAN:
#   1. Buat fungsi `bagi(a, b)` yang menangkap ZeroDivisionError dan
#      mengembalikan None, lalu gunakan else untuk mencetak hasil sukses.
#   2. Buat custom exception `UmurTidakValid` dan validasi umur 1..120.
#   3. Parsing list ["1", "2", "x", "4"] di dalam loop dengan try/except,
#      jumlahkan hanya nilai valid, dan cetak item yang dilewati.
#   4. Tulis fungsi `baca_file(path)` yang menaikkan FileNotFoundError
#      dengan pesan sendiri, lalu chain dengan `from` dari error aslinya.
#   5. Tambahkan finally pada fungsi yang membuka file sementara untuk
#      mencetak "pembersihan selesai", sukses atau gagal.
# =============================================================================
