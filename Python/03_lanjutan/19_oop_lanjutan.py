# =============================================================================
# MATERI 19 - OOP LANJUTAN
# =============================================================================
#
# PRASYARAT : materi 18 (OOP dasar)
# ESTIMASI  : 40 menit
# FILE      : 03_lanjutan/19_oop_lanjutan.py
#
# PETA BAGIAN:
#   1. Inheritance dan override method
#   2. super() dan Method Resolution Order (MRO)
#   3. isinstance() dan issubclass()
#   4. property: @property dan setter
#   5. @classmethod dan @staticmethod
#   6. Abstract base class (abc.ABC + @abstractmethod)
#   7. Polimorfisme lewat abstract base class
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 03_lanjutan/19_oop_lanjutan.py
#
# CATATAN:
#   super() mencari method berikutnya di MRO, bukan sekadar "memanggil induk".
# =============================================================================

from abc import ABC, abstractmethod
import math


# -----------------------------------------------------------------------------
# 1. Inheritance dan override method
# -----------------------------------------------------------------------------
class Hewan:
    def __init__(self, nama: str) -> None:
        self.nama = nama

    def suara(self) -> str:
        return "..."

    def deskripsi(self) -> str:
        return f"{self.nama} bersuara '{self.suara()}'"


class Kucing(Hewan):
    def suara(self) -> str:
        # Override: method subclass menggantikan method induk.
        return "meong"


class Anjing(Hewan):
    def suara(self) -> str:
        return "guk"


# -----------------------------------------------------------------------------
# 2. super() dan Method Resolution Order (MRO)
# -----------------------------------------------------------------------------
class A:
    def siapa(self) -> str:
        return "A"


class B(A):
    def siapa(self) -> str:
        return "B -> " + super().siapa()


class C(A):
    def siapa(self) -> str:
        return "C -> " + super().siapa()


class D(B, C):
    def siapa(self) -> str:
        return "D -> " + super().siapa()


class AnjingPemburu(Anjing):
    def __init__(self, nama: str, pemilik: str) -> None:
        # CATATAN: panggil __init__ induk dulu, baru tambahkan atribut sendiri.
        super().__init__(nama)
        self.pemilik = pemilik


# -----------------------------------------------------------------------------
# 3. isinstance() dan issubclass()
# -----------------------------------------------------------------------------
# Pemeriksaan tipe dilakukan saat runtime (lihat bagian demo).


# -----------------------------------------------------------------------------
# 4. property: @property dan setter
# -----------------------------------------------------------------------------
class Suhu:
    def __init__(self, celsius: float) -> None:
        self._celsius = celsius  # satu underscore = konvensi "privat"

    @property
    def celsius(self) -> float:
        return self._celsius

    @celsius.setter
    def celsius(self, nilai: float) -> None:
        if nilai < -273.15:
            raise ValueError("suhu tidak boleh di bawah nol mutlak")
        self._celsius = nilai

    @property
    def fahrenheit(self) -> float:
        return self._celsius * 9 / 5 + 32


# -----------------------------------------------------------------------------
# 5. @classmethod dan @staticmethod
# -----------------------------------------------------------------------------
class Mobil:
    def __init__(self, nama: str) -> None:
        self.nama = nama

    @classmethod
    def dari_pabrik(cls, nama: str) -> "Mobil":
        # cls = kelas yang memanggil, jadi subclass tetap bekerja.
        return cls(nama)

    def info(self) -> str:
        return f"Mobil: {self.nama}"


class MobilListrik(Mobil):
    pass


class Kalkulator:
    @staticmethod
    def tambah(a: float, b: float) -> float:
        # Tidak memakai self maupun cls: murni fungsi utilitas.
        return a + b


# -----------------------------------------------------------------------------
# 6. Abstract base class (abc.ABC + @abstractmethod)
# -----------------------------------------------------------------------------
class Bentuk(ABC):
    @abstractmethod
    def luas(self) -> float:
        """Wajib diimplementasi oleh subclass."""

    @abstractmethod
    def nama(self) -> str:
        """Wajib diimplementasi oleh subclass."""


class Persegi(Bentuk):
    def __init__(self, sisi: float) -> None:
        self.sisi = sisi

    def luas(self) -> float:
        return self.sisi ** 2

    def nama(self) -> str:
        return "persegi"


class Lingkaran(Bentuk):
    def __init__(self, jari: float) -> None:
        self.jari = jari

    def luas(self) -> float:
        return math.pi * self.jari ** 2

    def nama(self) -> str:
        return "lingkaran"


# -----------------------------------------------------------------------------
# 7. Polimorfisme lewat abstract base class
# -----------------------------------------------------------------------------
def total_luas(semua: list[Bentuk]) -> float:
    return sum(b.luas() for b in semua)


def main() -> None:
    print("=== 1. Inheritance & override method ===")
    kucing = Kucing("Mimi")
    anjing = Anjing("Doggy")
    print("  " + kucing.deskripsi())
    print("  " + anjing.deskripsi())

    print("\n=== 2. super() & MRO ===")
    print("  MRO D:", " -> ".join(k.__name__ for k in D.__mro__))
    print("  D().siapa():", D().siapa())
    rex = AnjingPemburu("Rex", "Budi")
    print("  atribut:", rex.nama, rex.pemilik, rex.suara())

    print("\n=== 3. isinstance & issubclass ===")
    print("  isinstance(kucing, Kucing):", isinstance(kucing, Kucing))
    print("  isinstance(kucing, Hewan) :", isinstance(kucing, Hewan))
    print("  isinstance(kucing, Anjing):", isinstance(kucing, Anjing))
    print("  issubclass(Kucing, Hewan) :", issubclass(Kucing, Hewan))
    print("  issubclass(Hewan, object) :", issubclass(Hewan, object))

    print("\n=== 4. property @property & setter ===")
    suhu = Suhu(25.0)
    print("  celsius:", suhu.celsius, "| fahrenheit:", suhu.fahrenheit)
    suhu.celsius = 100.0
    print("  setelah diubah:", suhu.celsius, "| fahrenheit:", suhu.fahrenheit)
    try:
        suhu.celsius = -300.0
    except ValueError as err:
        print("  ValueError:", err)
    # TIPS: setter menjaga akses lewat s.celsius, bukan langsung _celsius.

    print("\n=== 5. @classmethod & @staticmethod ===")
    mobil = Mobil.dari_pabrik("Avanza")
    print(" ", mobil.info())
    listrik = MobilListrik.dari_pabrik("Ioniq")
    print(" ", type(listrik).__name__, "->", listrik.info())
    print("  Kalkulator.tambah(2, 3):", Kalkulator.tambah(2, 3))
    print("  lewat instance:", MobilListrik("X").dari_pabrik("Model 3").info())

    print("\n=== 6. Abstract base class ===")
    try:
        Bentuk()
    except TypeError:
        print("  Bentuk() ditolak: True (ABC tidak bisa di-instantiate)")
    print("  Persegi(4).luas():", Persegi(4).luas())
    print("  Lingkaran(1).luas():", round(Lingkaran(1).luas(), 4))

    print("\n=== 7. Polimorfisme lewat ABC ===")
    semua: list[Bentuk] = [Persegi(3), Lingkaran(2), Persegi(5)]
    for bentuk in semua:
        print(f"  {bentuk.nama():<10} luas={bentuk.luas():8.2f}")
    print(f"  total luas: {total_luas(semua):.2f}")


if __name__ == "__main__":
    main()

# =============================================================================
# LATIHAN:
#   1. Buat class `Kendaraan` dengan method `nama()` dan `roda()`,
#      lalu turunkan `Mobil`, `Motor`, dan `Sepeda` dengan
#      meng-override keduanya.
#   2. Tambahkan `@property` `kecepatan` dengan setter yang
#      menolak nilai negatif.
#   3. Buat `@classmethod` `dari_string(cls, teks)` yang
#      mem-parsing "nama:roda".
#   4. Buat ABC `Pembayaran` dengan `@abstractmethod bayar(self, jumlah)`, lalu
#      implementasikan `Tunai` dan `Transfer`.
#   5. Buat diamond A -> (B, C) -> D dan cetak `D.__mro__` serta `D().siapa()`.
# =============================================================================
