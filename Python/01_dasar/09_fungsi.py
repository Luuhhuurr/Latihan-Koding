# =============================================================================
# MATERI 09 - FUNGSI
# =============================================================================
#
# PRASYARAT : materi 08 (perulangan)
# ESTIMASI  : 40 menit
# FILE      : 01_dasar/09_fungsi.py
#
# PETA BAGIAN:
#   1. def, parameter, dan return
#   2. Argumen default dan keyword argument
#   3. *args dan **kwargs
#   4. Multiple return lewat tuple dan rekursi
#   5. Docstring, type hint, dan scope
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 01_dasar/09_fungsi.py
#
# CATATAN:
#   Fungsi adalah blok kode yang bisa dipakai ulang. Definisi dengan def tidak
#   menjalankan isi fungsi; isi fungsi berjalan saat fungsi dipanggil.
#   Fungsi yang baik melakukan satu hal dan diberi nama yang jelas.
# =============================================================================

# -----------------------------------------------------------------------------
# 1. def, parameter, dan return
# -----------------------------------------------------------------------------
print("=== 1. def, parameter, dan return ===")


def luas_persegi(sisi: float) -> float:
    """Menghitung luas persegi dari panjang sisi."""
    return sisi * sisi


print("luas_persegi(4) ->", luas_persegi(4))
print("luas_persegi(2.5) ->", luas_persegi(2.5))

# -----------------------------------------------------------------------------
# 2. Argumen default dan keyword argument
# -----------------------------------------------------------------------------
print("\n=== 2. Default dan keyword argument ===")


def sapa(nama: str, pembuka: str = "Halo") -> str:
    """Menyusun sapaan dengan pembuka yang bisa diubah."""
    return f"{pembuka}, {nama}!"


print(sapa("Rina"))
print(sapa("Budi", "Selamat pagi"))
print(sapa(nama="Siti", pembuka="Hai"))
print(sapa(pembuka="Assalamu'alaikum", nama="Andi"))
# CATATAN: setelah keyword argument, argumen posisi tidak boleh mengikuti.

# -----------------------------------------------------------------------------
# 3. *args dan **kwargs
# -----------------------------------------------------------------------------
print("\n=== 3. *args dan **kwargs ===")


def jumlahkan(*angka: int) -> int:
    """Menjumlahkan sebarang jumlah argumen posisi."""
    return sum(angka)


def profil(**data: object) -> None:
    """Mencetak pasangan kunci-nilai secara terurut."""
    for kunci in sorted(data):
        print(f"  {kunci}: {data[kunci]}")


print("jumlahkan(1, 2, 3) ->", jumlahkan(1, 2, 3))
print("jumlahkan() ->", jumlahkan())
print("Profil mahasiswa:")
profil(nama="Rina", umur=20, kota="Bandung")

# -----------------------------------------------------------------------------
# 4. Multiple return lewat tuple dan rekursi
# -----------------------------------------------------------------------------
print("\n=== 4. Multiple return dan rekursi ===")


def statistik(angka: list[int]) -> tuple[int, int]:
    """Mengembalikan nilai minimum dan maksimum."""
    return min(angka), max(angka)


terendah, tertinggi = statistik([4, 1, 9, 3])
print("Minimum:", terendah, "| Maksimum:", tertinggi)


def faktorial(n: int) -> int:
    """Menghitung faktorial secara rekursif."""
    if n <= 1:
        return 1
    return n * faktorial(n - 1)


print("faktorial(5) ->", faktorial(5))
# PERINGATAN: rekursi tanpa base case akan menyebabkan RecursionError.

# -----------------------------------------------------------------------------
# 5. Docstring, type hint, dan scope
# -----------------------------------------------------------------------------
print("\n=== 5. Docstring, type hint, dan scope ===")
print("Docstring luas_persegi:", luas_persegi.__doc__)
print("Type hint dilihat dari __annotations__:", luas_persegi.__annotations__)

nilai_global = 10


def lihat_scope() -> int:
    """Menunjukkan perbedaan variabel lokal dan global."""
    nilai_lokal = 5
    return nilai_global + nilai_lokal


print("lihat_scope() ->", lihat_scope())
print("nilai_global tetap ->", nilai_global)
# TIPS: gunakan global hanya jika benar-benar perlu mengubah variabel global.

# =============================================================================
# LATIHAN:
#   1. Buat fungsi luas_segitiga(alas, tinggi) yang mengembalikan luasnya.
#   2. Tambahkan argumen default `pembuka="Halo"` pada fungsi sapamu sendiri.
#   3. Buat fungsi rata_rata(*nilai) memakai *args.
#   4. Ubah statistik() agar juga mengembalikan jumlah elemen (tiga nilai).
#   5. Tulis fungsi rekursif fibonacci(n) untuk n = 1 sampai 6.
# =============================================================================
