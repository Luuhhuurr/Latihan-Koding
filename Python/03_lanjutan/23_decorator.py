# =============================================================================
# MATERI 23 - DECORATOR
# =============================================================================
#
# PRASYARAT : materi 09 (fungsi), materi 10 (closure)
# ESTIMASI  : 40 menit
# FILE      : 03_lanjutan/23_decorator.py
#
# PETA BAGIAN:
#   1. Fungsi sebagai first-class value
#   2. Closure menangkap variabel luar
#   3. Decorator dasar
#   4. functools.wraps
#   5. Decorator dengan argumen (factory)
#   6. Decorator pada method
#   7. Urutan dekorasi & jebakan
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 03_lanjutan/23_decorator.py
#
# CATATAN:
#   @decorator dijalankan saat fungsi didefinisikan, bukan saat dipanggil.
# =============================================================================

from functools import wraps


# -----------------------------------------------------------------------------
# 1. Fungsi sebagai first-class value
# -----------------------------------------------------------------------------
def kuadrat(x: int) -> int:
    return x * x


def panggil(fungsi, nilai):
    return fungsi(nilai)


# -----------------------------------------------------------------------------
# 2. Closure menangkap variabel luar
# -----------------------------------------------------------------------------
def buat_penambah(n: int):
    def penambah(x: int) -> int:
        return x + n

    return penambah


# -----------------------------------------------------------------------------
# 3. Decorator dasar
# -----------------------------------------------------------------------------
def logger(func):
    def wrapper(*args, **kwargs):
        print(f"  -> panggil {func.__name__}{args}")
        hasil = func(*args, **kwargs)
        print(f"  <- selesai {func.__name__} = {hasil}")
        return hasil

    return wrapper


@logger
def salam(nama: str) -> str:
    return f"Halo, {nama}"


# -----------------------------------------------------------------------------
# 4. functools.wraps
# -----------------------------------------------------------------------------
def logger_rapi(func):
    @wraps(func)
    def wrapper(*args, **kwargs):
        print(f"  -> {func.__name__} dipanggil")
        return func(*args, **kwargs)

    return wrapper


@logger_rapi
def sapa(nama: str) -> str:
    """Mengucapkan salam dengan nama."""
    return f"Selamat, {nama}"


# -----------------------------------------------------------------------------
# 5. Decorator dengan argumen (factory)
# -----------------------------------------------------------------------------
def ulang(kali: int):
    def decorator(func):
        @wraps(func)
        def wrapper(*args, **kwargs):
            hasil = None
            for _ in range(kali):
                hasil = func(*args, **kwargs)
            return hasil

        return wrapper

    return decorator


@ulang(3)
def denyut() -> str:
    print("    denyut!")
    return "ok"


# -----------------------------------------------------------------------------
# 6. Decorator pada method
# -----------------------------------------------------------------------------
class Layanan:
    @logger_rapi
    def proses(self, nilai: int) -> int:
        return nilai * 2


# -----------------------------------------------------------------------------
# 7. Urutan dekorasi & jebakan
# -----------------------------------------------------------------------------
def tambah_tanda(func):
    @wraps(func)
    def wrapper(*args, **kwargs):
        return f"[{func(*args, **kwargs)}]"

    return wrapper


@tambah_tanda
@logger_rapi
def pesan() -> str:
    return "isi"


def main() -> None:
    print("=== 1. Fungsi sebagai nilai ===")
    alias = kuadrat
    print("  alias is kuadrat:", alias is kuadrat)
    print("  alias(5):", alias(5))
    print("  panggil(kuadrat, 4):", panggil(kuadrat, 4))

    print("\n=== 2. Closure ===")
    tambah10 = buat_penambah(10)
    tambah3 = buat_penambah(3)
    print("  tambah10(5):", tambah10(5), "| tambah3(5):", tambah3(5))

    print("\n=== 3. Decorator dasar ===")
    print("  hasil:", salam("Budi"))
    print("  nama tanpa wraps:", salam.__name__)

    print("\n=== 4. functools.wraps ===")
    print("  hasil:", sapa("Rina"))
    print("  nama:", sapa.__name__, "| doc:", sapa.__doc__)

    print("\n=== 5. Decorator dengan argumen ===")
    print("  hasil akhir:", denyut())
    print("  nama terjaga:", denyut.__name__)

    print("\n=== 6. Decorator pada method ===")
    print("  hasil:", Layanan().proses(6))

    print("\n=== 7. Urutan dekorasi ===")
    print("  pesan():", pesan())
    # TIPS: dekorator terdekat fungsi dipanggil lebih dulu saat eksekusi.


if __name__ == "__main__":
    main()

# =============================================================================
# LATIHAN:
#   1. Buat decorator `pencatat` yang mencetak nama fungsi sebelum dan sesudah
#      pemanggilan, lalu terapkan pada dua fungsi berbeda.
#   2. Tambahkan `@wraps` dan buktikan `__name__` tetap terjaga.
#   3. Buat factory `ulang(kali)` yang memanggil fungsi sebanyak `kali`.
#   4. Terapkan decorator pada method dan amati argumen `self`.
#   5. Tumpuk dua decorator pada satu fungsi dan jelaskan urutan eksekusinya.
# =============================================================================
