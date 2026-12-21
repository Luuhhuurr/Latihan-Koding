# =============================================================================
# MATERI 21 - KONTEXT MANAGER
# =============================================================================
#
# PRASYARAT : materi 17 (exception handling), materi 19 (OOP lanjutan)
# ESTIMASI  : 40 menit
# FILE      : 03_lanjutan/21_kontext_manager.py
#
# PETA BAGIAN:
#   1. Protokol `with` dan class buatan sendiri
#   2. __enter__/__exit__ dan penanganan exception
#   3. contextlib.contextmanager
#   4. contextlib.closing
#   5. Contoh dengan file sementara (tempfile)
#   6. `with` bertingkat dan urutan eksekusi
#   7. Nilai __enter__ & exception yang ditekan
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 03_lanjutan/21_kontext_manager.py
#
# CATATAN:
#   __exit__ selalu dipanggil; return True di sana akan MENEKAN exception.
# =============================================================================

import contextlib
import os
import tempfile


# -----------------------------------------------------------------------------
# 1. Protokol `with` dan class buatan sendiri
# -----------------------------------------------------------------------------
class Pencatat:
    def __init__(self, label: str) -> None:
        self.label = label

    def __enter__(self) -> "Pencatat":
        print(f"  [masuk ] {self.label}")
        return self

    def __exit__(self, exc_type, exc, tb) -> bool:
        print(f"  [keluar] {self.label}")
        # False = exception diteruskan ke pemanggil (default yang aman).
        return False


# -----------------------------------------------------------------------------
# 2. __enter__/__exit__ dan penanganan exception
# -----------------------------------------------------------------------------
class PencatatException:
    def __init__(self, label: str) -> None:
        self.label = label

    def __enter__(self) -> "PencatatException":
        print(f"  [masuk ] {self.label}")
        return self

    def __exit__(self, exc_type, exc, tb) -> bool:
        nama = exc_type.__name__ if exc_type else "tidak ada"
        print(f"  [keluar] exception={nama}")
        return False  # Diteruskan, lalu ditangkap di luar blok with.


# -----------------------------------------------------------------------------
# 3. contextlib.contextmanager
# -----------------------------------------------------------------------------
@contextlib.contextmanager
def pencatat_gen(label: str):
    print(f"  [masuk ] generator:{label}")
    try:
        yield label
    finally:
        print(f"  [keluar] generator:{label}")


# -----------------------------------------------------------------------------
# 4. contextlib.closing
# -----------------------------------------------------------------------------
class Koneksi:
    def __init__(self, nama: str) -> None:
        self.nama = nama
        self.tertutup = False

    def jalankan(self) -> str:
        return f"{self.nama}: ok"

    def close(self) -> None:
        self.tertutup = True
        print(f"  [close ] {self.nama}")


# -----------------------------------------------------------------------------
# 5. Contoh dengan file sementara (tempfile)
# -----------------------------------------------------------------------------
def demo_file_sementara() -> None:
    with tempfile.NamedTemporaryFile(
        mode="w+", encoding="utf-8", suffix=".txt", delete=True
    ) as berkas:
        path = berkas.name
        berkas.write("baris satu\nbaris dua\n")
        berkas.flush()
        berkas.seek(0)
        print("  isi:", repr(berkas.read()))
    print("  dihapus otomatis:", not os.path.exists(path))


# -----------------------------------------------------------------------------
# 6. `with` bertingkat dan urutan eksekusi
# -----------------------------------------------------------------------------
def demo_bertingkat() -> None:
    with Pencatat("luar"), Pencatat("dalam"):
        print("  di dalam blok")


# -----------------------------------------------------------------------------
# 7. Nilai __enter__ & exception yang ditekan
# -----------------------------------------------------------------------------
class PenampilError:
    def __enter__(self) -> "PenampilError":
        print("  [masuk ] PenampilError")
        return self

    def __exit__(self, exc_type, exc, tb) -> bool:
        print("  [keluar] exception sengaja ditekan")
        return True


def main() -> None:
    print("=== 1. Protokol with & class sendiri ===")
    with Pencatat("sumber A") as p:
        print("  bekerja dengan", p.label)

    print("\n=== 2. __exit__ & penanganan exception ===")
    try:
        with PencatatException("sumber B"):
            raise RuntimeError("boom")
    except RuntimeError as err:
        print("  tertangkap di luar:", err)

    print("\n=== 3. contextlib.contextmanager ===")
    with pencatat_gen("G1"):
        print("  isi generator")
    try:
        with pencatat_gen("G2"):
            raise ValueError("oops")
    except ValueError:
        print("  exception diteruskan ke luar")

    print("\n=== 4. contextlib.closing ===")
    with contextlib.closing(Koneksi("db-1")) as koneksi:
        print(" ", koneksi.jalankan())
    print("  tertutup?", koneksi.tertutup)

    print("\n=== 5. tempfile ===")
    demo_file_sementara()

    print("\n=== 6. with bertingkat ===")
    demo_bertingkat()

    print("\n=== 7. Nilai __enter__ & exception ditekan ===")
    with Pencatat("nilai") as p:
        print("  tipe nilai __enter__:", type(p).__name__)
    with PenampilError():
        raise ValueError("sengaja ditekan")
    print("  tetap lanjut setelah exception ditekan")
    # PERINGATAN: menyembunyikan error seperti ini hanya untuk kasus khusus.


if __name__ == "__main__":
    main()

# =============================================================================
# LATIHAN:
#   1. Buat class `Pintu` dengan `__enter__`/`__exit__` yang mencetak status
#      "dibuka" dan "ditutup" (memakai print, bukan file nyata).
#   2. Ubah `__exit__` menjadi `True` dan buktikan exception tidak keluar blok.
#   3. Buat `@contextmanager` bernama `timer_sederhana` yang mencetak
#      awal/akhir blok (tanpa memakai datetime.now()).
#   4. Pakai `contextlib.closing` pada class buatanmu yang punya
#      method `close()`.
#   5. Tulis fungsi yang membaca dan menulis file pakai
#      `tempfile.TemporaryFile`, lalu pastikan isinya benar tanpa
#      menyisakan file di disk.
# =============================================================================
