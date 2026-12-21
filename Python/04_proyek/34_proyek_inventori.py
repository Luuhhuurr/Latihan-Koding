# =============================================================================
# MATERI 34 - PROYEK 2: SISTEM INVENTORI
# =============================================================================
#
# PRASYARAT : materi 15 (file I/O), 25 (JSON), 19 (dataclass), 31 (sorting)
# ESTIMASI  : 75 menit
# FILE      : 04_proyek/34_proyek_inventori.py
#
# PETA BAGIAN:
#   1. Model Produk dengan @dataclass
#   2. Penyimpanan JSON & validasi input
#   3. Operasi tambah, ubah, hapus, cari
#   4. Laporan, sorting, ringkasan nilai stok
#   5. Mode demo & argparse opsional
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 04_proyek/34_proyek_inventori.py
#   python 04_proyek/34_proyek_inventori.py laporan --urut harga
#
# CATATAN:
#   Harga dan stok tidak boleh negatif; nama produk tidak boleh kosong.
#   Mode demo memakai tempfile sehingga tidak menyisakan produk.json di repo.
# =============================================================================

# -----------------------------------------------------------------------------
# 1. Model Produk dengan @dataclass
# -----------------------------------------------------------------------------

import argparse
import json
import sys
import tempfile
from dataclasses import asdict, dataclass
from pathlib import Path

NAMA_FILE = "produk.json"
KATEGORI_DEFAULT = "umum"


def validasi_teks(nilai: object, label: str, bawaan: str | None = None) -> str:
    """Bersihkan teks; tolak string kosong bila tidak ada nilai bawaan."""
    teks = nilai.strip() if isinstance(nilai, str) else ""
    if not teks and bawaan is None:
        raise ValueError(f"{label} tidak boleh kosong")
    return teks or (bawaan or "")


def validasi_angka(nilai: object, label: str) -> int:
    """Terima bilangan bulat bukan negatif; tolak bool dan desimal."""
    if type(nilai) is bool:
        raise ValueError(f"{label} harus bilangan bulat")
    try:
        angka = int(str(nilai).strip())
    except (TypeError, ValueError):
        raise ValueError(f"{label} harus bilangan bulat") from None
    if angka < 0:
        raise ValueError(f"{label} tidak boleh negatif")
    return angka


def validasi_id(nilai: object) -> int:
    """Id produk harus bilangan bulat positif."""
    if type(nilai) is bool:
        raise ValueError("id harus bilangan bulat positif")
    try:
        task_id = int(str(nilai).strip())
    except (TypeError, ValueError):
        raise ValueError("id harus bilangan bulat positif") from None
    if task_id < 1:
        raise ValueError("id harus lebih besar dari 0")
    return task_id


@dataclass
class Produk:
    """Satu baris produk di gudang."""

    id: int
    nama: str
    harga: int
    stok: int
    kategori: str = KATEGORI_DEFAULT

    def __post_init__(self) -> None:
        # TIPS: validasi di __post_init__ berlaku untuk semua jalur pembuatan.
        self.id = validasi_id(self.id)
        self.nama = validasi_teks(self.nama, "nama")
        self.harga = validasi_angka(self.harga, "harga")
        self.stok = validasi_angka(self.stok, "stok")
        self.kategori = validasi_teks(
            self.kategori, "kategori", KATEGORI_DEFAULT
        )

    @property
    def nilai(self) -> int:
        """Nilai stok = harga dikali jumlah unit."""
        return self.harga * self.stok

    def ke_dict(self) -> dict:
        return asdict(self)

    @classmethod
    def dari_dict(cls, data: object) -> "Produk":
        """Bangun Produk dari JSON; divalidasi oleh __post_init__."""
        if not isinstance(data, dict):
            raise ValueError("data produk harus berupa objek JSON")
        return cls(
            id=data.get("id", 0),
            nama=data.get("nama", ""),
            harga=data.get("harga", 0),
            stok=data.get("stok", 0),
            kategori=data.get("kategori", KATEGORI_DEFAULT),
        )


# -----------------------------------------------------------------------------
# 2. Penyimpanan JSON & validasi input
# -----------------------------------------------------------------------------

def muat(path: Path) -> list[Produk]:
    """Baca produk dari JSON; kembalikan daftar kosong bila file belum ada."""
    if not path.exists():
        return []
    try:
        teks = path.read_text(encoding="utf-8")
    except OSError as exc:
        raise ValueError(f"gagal membaca {path.name}: {exc}") from exc
    if not teks.strip():
        return []
    try:
        data = json.loads(teks)
    except json.JSONDecodeError as exc:
        raise ValueError(
            f"JSON {path.name} rusak (baris {exc.lineno}, kolom {exc.colno})"
        ) from exc
    if not isinstance(data, list):
        raise ValueError("format JSON harus berupa daftar produk")
    return [Produk.dari_dict(item) for item in data]


def simpan(path: Path, items: list[Produk]) -> None:
    """Simpan produk terurut berdasarkan id agar file mudah dibaca."""
    data = [item.ke_dict() for item in sorted(items, key=lambda p: p.id)]
    teks = json.dumps(data, ensure_ascii=False, indent=2, sort_keys=True)
    try:
        path.write_text(teks + "\n", encoding="utf-8")
    except OSError as exc:
        raise ValueError(f"gagal menyimpan {path.name}: {exc}") from exc


# -----------------------------------------------------------------------------
# 3. Operasi tambah, ubah, hapus, cari
# -----------------------------------------------------------------------------

def _cari(items: list[Produk], product_id: int) -> Produk | None:
    for item in items:
        if item.id == product_id:
            return item
    return None


def tambah(
    path: Path,
    nama: str,
    harga: object,
    stok: object,
    kategori: str = KATEGORI_DEFAULT,
) -> Produk:
    """Tambah produk baru ke gudang."""
    items = muat(path)
    product_id = max((item.id for item in items), default=0) + 1
    produk = Produk(product_id, nama, harga, stok, kategori)
    items.append(produk)
    simpan(path, items)
    return produk


def ubah(path: Path, product_id: object, **perubahan: object) -> Produk:
    """Ubah field tertentu; field yang tidak disebut tetap dipertahankan."""
    target = validasi_id(product_id)
    if not perubahan:
        raise ValueError("minimal satu field harus diubah")
    diizinkan = {"nama", "harga", "stok", "kategori"}
    kunci_asing = set(perubahan) - diizinkan
    if kunci_asing:
        daftar = ", ".join(sorted(kunci_asing))
        raise ValueError(f"field tidak dikenal: {daftar}")

    items = muat(path)
    lama = _cari(items, target)
    if lama is None:
        raise ValueError(f"produk #{target} tidak ditemukan")
    data = lama.ke_dict()
    data.update(perubahan)
    # CATATAN: bangun ulang Produk agar perubahan tervalidasi sebelum disimpan.
    baru = Produk.dari_dict(data)
    items[items.index(lama)] = baru
    simpan(path, items)
    return baru


def hapus(path: Path, product_id: object) -> Produk:
    """Hapus produk berdasarkan id."""
    target = validasi_id(product_id)
    items = muat(path)
    produk = _cari(items, target)
    if produk is None:
        raise ValueError(f"produk #{target} tidak ditemukan")
    items.remove(produk)
    simpan(path, items)
    return produk


def cari(path: Path, kata: str) -> list[Produk]:
    """Cari kata kunci di nama atau kategori (abai huruf besar/kecil)."""
    kunci = kata.strip().casefold()
    if not kunci:
        raise ValueError("kata kunci pencarian tidak boleh kosong")
    hasil = [
        item
        for item in muat(path)
        if kunci in item.nama.casefold() or kunci in item.kategori.casefold()
    ]
    return sorted(hasil, key=lambda p: p.id)


# -----------------------------------------------------------------------------
# 4. Laporan, sorting, ringkasan nilai stok
# -----------------------------------------------------------------------------

def laporan(path: Path, urut: str = "id") -> list[Produk]:
    """Kembalikan daftar produk yang sudah diurutkan."""
    kunci = {
        "id": lambda p: p.id,
        "nama": lambda p: (p.nama.casefold(), p.id),
        "harga": lambda p: (p.harga, p.id),
        "stok": lambda p: (p.stok, p.id),
    }
    if urut not in kunci:
        raise ValueError("pilihan urut: id | nama | harga | stok")
    return sorted(muat(path), key=kunci[urut])


def ringkasan(items: list[Produk]) -> dict:
    """Hitung total nilai stok dan jumlah unit."""
    return {
        "jumlah_produk": len(items),
        "total_unit": sum(item.stok for item in items),
        "total_nilai_stok": sum(item.nilai for item in items),
    }


def tampilkan(items: list[Produk], judul: str = "Laporan produk:") -> None:
    """Cetak tabel produk beserta total nilai stok."""
    print(judul)
    if not items:
        print("  (gudang kosong)")
        return
    print(
        f"  {'ID':<4} {'NAMA':<16} {'KATEGORI':<10} "
        f"{'HARGA':>8} {'STOK':>6} {'NILAI':>10}"
    )
    print("  " + "-" * 62)
    for item in items:
        print(
            f"  {item.id:<4} {item.nama:<16} {item.kategori:<10} "
            f"{item.harga:>8} {item.stok:>6} {item.nilai:>10}"
        )
    print("  " + "-" * 62)
    total = ringkasan(items)["total_nilai_stok"]
    print(f"  {'TOTAL':<32} {'':>8} {'':>6} {total:>10}")


# -----------------------------------------------------------------------------
# 5. Mode demo & argparse opsional
# -----------------------------------------------------------------------------

def jalankan_demo() -> None:
    """Isi gudang contoh, lalu tunjukkan CRUD, sorting, dan ringkasan."""
    print("=== MODE DEMO: Sistem Inventori ===")
    with tempfile.TemporaryDirectory(prefix="inventori-demo-") as folder:
        path = Path(folder) / NAMA_FILE
        print("  Folder sementara dibuat (path tidak dicetak).")

        awal = (
            ("Kopi Arabika", 45000, 12, "minuman"),
            ("Roti Tawar", 15000, 4, "makanan"),
            ("Teh Hijau", 12000, 20, "minuman"),
            ("Gula Pasir", 14000, 2, "bahan"),
        )
        for nama, harga, stok, kategori in awal:
            produk = tambah(path, nama, harga, stok, kategori)
            print(
                f"  tambah -> #{produk.id} {produk.nama} ({produk.kategori})"
            )

        print()
        tampilkan(laporan(path, "id"), "[a] Laporan urut id:")

        print("\n[b] Urut harga ascending:")
        for item in laporan(path, "harga"):
            print(f"  #{item.id} {item.nama:<16} harga {item.harga}")
        print("[c] Urut stok ascending:")
        for item in laporan(path, "stok"):
            print(f"  #{item.id} {item.nama:<16} stok {item.stok}")

        print("\n[d] Ringkasan:")
        print(json.dumps(ringkasan(muat(path)), sort_keys=True))

        print("\n[e] Cari 'minuman' & 'kopi':")
        for kata in ("minuman", "kopi"):
            hasil = cari(path, kata)
            print(f"  cari({kata!r}) -> {[item.nama for item in hasil]}")

        print("\n[f] Ubah & hapus:")
        produk = ubah(path, 1, stok=10, harga=46000)
        print(f"  ubah #1 -> stok {produk.stok}, harga {produk.harga}")
        produk = hapus(path, 4)
        print(f"  hapus #4 -> {produk.nama}")

        print("\n[g] Validasi input ditolak:")
        for fungsi, argumen in (
            (tambah, (path, "", 1000, 1)),
            (tambah, (path, "Teh", -1, 1)),
            (tambah, (path, "Teh", 1000, -2)),
            (ubah, (path, 99)),
        ):
            try:
                if fungsi is ubah:
                    fungsi(*argumen, nama="Teh")
                else:
                    fungsi(*argumen)
            except ValueError as exc:
                print(f"  Error: {exc}")

        rusak = Path(folder) / "rusak.json"
        rusak.write_text("{ ini bukan JSON", encoding="utf-8")
        try:
            muat(rusak)
        except ValueError as exc:
            print(f"  muat(rusak.json) -> Error: {exc}")

        print()
        tampilkan(laporan(path, "id"), "[h] Laporan akhir:")

    print("\nDemo selesai; folder sementara dibersihkan otomatis.")


def main(argv: list[str] | None = None) -> int:
    """Tanpa argumen jalankan demo; sebaliknya proses perintah CLI."""
    argumen = list(sys.argv[1:] if argv is None else argv)
    if not argumen:
        jalankan_demo()
        return 0

    parser = argparse.ArgumentParser(
        description="Sistem inventori produk dengan penyimpanan JSON."
    )
    sub = parser.add_subparsers(dest="perintah", required=True)

    p_tambah = sub.add_parser("tambah", help="tambah produk")
    p_tambah.add_argument("nama")
    p_tambah.add_argument("harga", type=int)
    p_tambah.add_argument("stok", type=int)
    p_tambah.add_argument("kategori", nargs="?", default=KATEGORI_DEFAULT)

    p_ubah = sub.add_parser("ubah", help="ubah field produk")
    p_ubah.add_argument("id", type=validasi_id)
    p_ubah.add_argument("--nama")
    p_ubah.add_argument("--harga", type=int)
    p_ubah.add_argument("--stok", type=int)
    p_ubah.add_argument("--kategori")

    p_hapus = sub.add_parser("hapus", help="hapus produk")
    p_hapus.add_argument("id", type=validasi_id)
    p_cari = sub.add_parser("cari", help="cari nama/kategori")
    p_cari.add_argument("kata")

    p_laporan = sub.add_parser("laporan", help="tampilkan laporan")
    p_laporan.add_argument(
        "--urut", choices=("id", "nama", "harga", "stok"), default="id"
    )

    args = parser.parse_args(argumen)
    # PERINGATAN: mode CLI selalu memakai produk.json di folder kerja saat ini.
    path = Path.cwd() / NAMA_FILE
    try:
        if args.perintah == "tambah":
            produk = tambah(
                path, args.nama, args.harga, args.stok, args.kategori
            )
            print(f"Ditambahkan #{produk.id} {produk.nama}")
        elif args.perintah == "ubah":
            perubahan = {
                key: value
                for key, value in vars(args).items()
                if (
                    key in {"nama", "harga", "stok", "kategori"}
                    and value is not None
                )
            }
            produk = ubah(path, args.id, **perubahan)
            print(f"Produk #{produk.id} diperbarui.")
        elif args.perintah == "hapus":
            produk = hapus(path, args.id)
            print(f"Produk #{produk.id} ({produk.nama}) dihapus.")
        elif args.perintah == "cari":
            for produk in cari(path, args.kata):
                print(f"  #{produk.id} {produk.nama} ({produk.kategori})")
        else:
            tampilkan(laporan(path, args.urut))
    except ValueError as exc:
        print(f"Error: {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
# =============================================================================
# LATIHAN:
#   1. Tambahkan perintah `stok <id> <delta>` untuk menambah/mengurangi stok
#      dengan penolakan bila hasil menjadi negatif.
#   2. Buat laporan "stok menipis" untuk produk dengan stok di bawah batas
#      tertentu, diurutkan dari yang paling sedikit.
#   3. Tambahkan ringkasan per kategori (jumlah produk dan total nilai stok).
#   4. Terapkan pencarian dengan beberapa kata kunci sekaligus (AND/OR).
#   5. Tulis unit test unittest untuk validasi Produk dan fungsi ubah/hapus.
# =============================================================================
