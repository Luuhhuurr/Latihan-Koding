# =============================================================================
# MATERI 20 - DATACLASS
# =============================================================================
#
# PRASYARAT : materi 18 (OOP dasar), materi 19 (OOP lanjutan)
# ESTIMASI  : 40 menit
# FILE      : 03_lanjutan/20_dataclass.py
#
# PETA BAGIAN:
#   1. @dataclass dasar dan type hint
#   2. field(default_factory=...) untuk nilai mutable
#   3. asdict() dan astuple()
#   4. order=True: perbandingan otomatis
#   5. frozen=True: objek immutable
#   6. slots=True (Python 3.10+)
#   7. Perbandingan dengan class manual
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 03_lanjutan/20_dataclass.py
#
# CATATAN:
#   Jangan pakai `tag: list[str] = []` sebagai default; pakai default_factory.
# =============================================================================

from dataclasses import FrozenInstanceError, asdict, astuple, dataclass, field


# -----------------------------------------------------------------------------
# 1. @dataclass dasar dan type hint
# -----------------------------------------------------------------------------
@dataclass
class Titik:
    x: int
    y: int


# -----------------------------------------------------------------------------
# 2. field(default_factory=...) untuk nilai mutable
# -----------------------------------------------------------------------------
@dataclass
class Produk:
    nama: str
    harga: int
    stok: int = 0
    tag: list[str] = field(default_factory=list)


@dataclass
class Pesanan:
    nomor: str
    items: list[Produk] = field(default_factory=list)
    log: list[str] = field(default_factory=list)


# -----------------------------------------------------------------------------
# 3. asdict() dan astuple()
# -----------------------------------------------------------------------------
# asdict/astuple bekerja rekursif pada dataclass di dalamnya (lihat demo).


# -----------------------------------------------------------------------------
# 4. order=True: perbandingan otomatis
# -----------------------------------------------------------------------------
@dataclass(order=True)
class Skor:
    nama: str
    nilai: int


# -----------------------------------------------------------------------------
# 5. frozen=True: objek immutable
# -----------------------------------------------------------------------------
@dataclass(frozen=True)
class Konfigurasi:
    host: str
    port: int


# -----------------------------------------------------------------------------
# 6. slots=True (Python 3.10+)
# -----------------------------------------------------------------------------
@dataclass(slots=True)
class TitikSlot:
    x: int
    y: int


# -----------------------------------------------------------------------------
# 7. Perbandingan dengan class manual
# -----------------------------------------------------------------------------
class TitikManual:
    def __init__(self, x: int, y: int) -> None:
        self.x = x
        self.y = y

    def __repr__(self) -> str:
        return f"TitikManual(x={self.x}, y={self.y})"

    def __eq__(self, other: object) -> bool:
        if not isinstance(other, TitikManual):
            return NotImplemented
        return (self.x, self.y) == (other.x, other.y)


def main() -> None:
    print("=== 1. @dataclass dasar & type hint ===")
    a = Titik(1, 2)
    b = Titik(1, 2)
    print("  repr:", a)
    print("  a == b:", a == b)
    print("  anotasi:", Titik.__annotations__)

    print("\n=== 2. field(default_factory=...) ===")
    p1 = Produk("Kopi", 45000)
    p2 = Produk("Roti", 15000)
    p1.tag.append("kopi")
    print("  p1.tag:", p1.tag, "| p2.tag:", p2.tag)
    pesan1 = Pesanan("P-001")
    pesan2 = Pesanan("P-002")
    print("  item list berbeda objek?", pesan1.items is not pesan2.items)

    print("\n=== 3. asdict() & astuple() ===")
    pesanan = Pesanan("P-001", [p1, p2], ["dibuat"])
    print("  asdict :", asdict(pesanan))
    print("  astuple:", astuple(pesanan))

    print("\n=== 4. order=True ===")
    daftar = [Skor("Budi", 80), Skor("Ani", 95), Skor("Rina", 70)]
    print("  terurut:", sorted(daftar))
    print("  nama urut:", [s.nama for s in sorted(daftar)])

    print("\n=== 5. frozen=True ===")
    conf = Konfigurasi("localhost", 8080)
    print("  repr:", conf, "| hash tersedia:", isinstance(hash(conf), int))
    print("  bisa jadi key dict:", {conf: "nilai"}[conf])
    try:
        conf.port = 9090
    except FrozenInstanceError:
        print("  FrozenInstanceError: True (assignment ditolak)")

    print("\n=== 6. slots=True ===")
    titik_slot = TitikSlot(3, 4)
    print("  __slots__:", TitikSlot.__slots__)
    print("  punya __dict__?", hasattr(titik_slot, "__dict__"))

    print("\n=== 7. Class manual vs dataclass ===")
    manual = TitikManual(1, 2)
    print("  manual:", manual, "| sama?", manual == TitikManual(1, 2))
    print("  dataclass:", Titik(1, 2), "| sama?", Titik(1, 2) == Titik(1, 2))
    print("  TIPS: dataclass menghemat boilerplate __init__/__repr__/__eq__.")


if __name__ == "__main__":
    main()

# =============================================================================
# LATIHAN:
#   1. Buat dataclass `Buku` (judul, penulis, tahun) dengan
#      `field(default_factory=list)` untuk menyimpan `tag`.
#   2. Tambahkan `order=True` dan urutkan 3 buku berdasarkan tahun.
#   3. Buat dataclass `frozen=True` bernama `Kurs` dan tunjukkan
#      ia bisa dipakai sebagai key dict.
#   4. Pakai `asdict()` dan `astuple()` pada dataclass yang bertingkat.
#   5. Tulis class manual setara `Buku`, lalu bandingkan jumlah baris kodenya.
# =============================================================================
