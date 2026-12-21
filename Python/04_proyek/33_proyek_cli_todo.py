# =============================================================================
# MATERI 33 - PROYEK 1: CLI TO-DO LIST
# =============================================================================
#
# PRASYARAT : materi 15 (file I/O), materi 25 (JSON), materi 17 (argparse/modul)
# ESTIMASI  : 60 menit
# FILE      : 04_proyek/33_proyek_cli_todo.py
#
# PETA BAGIAN:
#   1. Model data & penyimpanan JSON
#   2. Fungsi tambah, daftar, selesai, hapus
#   3. Tampilan tabel daftar tugas
#   4. Perintah CLI dengan argparse
#   5. Mode demo memakai tempfile
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 04_proyek/33_proyek_cli_todo.py
#   python 04_proyek/33_proyek_cli_todo.py tambah "Belajar Python"
#
# CATATAN:
#   File JSON yang rusak harus ditangkap, bukan dibiarkan meledak saat dibaca.
#   Demo memakai folder sementara agar repo tetap bersih.
# =============================================================================

# -----------------------------------------------------------------------------
# 1. Model data & penyimpanan JSON
# -----------------------------------------------------------------------------

import argparse
import json
import sys
import tempfile
from pathlib import Path

NAMA_FILE = "todo.json"


def validasi_id(nilai: object) -> int:
    """Ubah nilai menjadi id positif; lempar ValueError bila tidak valid."""
    try:
        task_id = int(str(nilai).strip())
    except (TypeError, ValueError):
        raise ValueError("ID harus berupa bilangan bulat") from None
    if task_id < 1:
        raise ValueError("ID harus lebih besar dari 0")
    return task_id


def muat(path: Path) -> list[dict]:
    """Baca daftar tugas; file belum ada dianggap masih kosong."""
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

    # CATATAN: JSON yang valid belum tentu berisi struktur yang diharapkan.
    if not isinstance(data, list):
        raise ValueError("format JSON harus berupa daftar tugas")
    hasil = []
    for item in data:
        if (
            not isinstance(item, dict)
            or type(item.get("id")) is not int
            or not isinstance(item.get("judul"), str)
            or type(item.get("selesai")) is not bool
        ):
            raise ValueError("format JSON tugas tidak sesuai")
        hasil.append(
            {
                "id": item["id"],
                "judul": item["judul"],
                "selesai": item["selesai"],
            }
        )
    return hasil


def simpan(path: Path, tugas: list[dict]) -> None:
    """Tulis seluruh daftar tugas ke file JSON."""
    try:
        teks = json.dumps(tugas, ensure_ascii=False, indent=2, sort_keys=True)
        path.write_text(teks + "\n", encoding="utf-8")
    except (OSError, TypeError) as exc:
        raise ValueError(f"gagal menyimpan {path.name}: {exc}") from exc


# -----------------------------------------------------------------------------
# 2. Fungsi tambah, daftar, selesai, hapus
# -----------------------------------------------------------------------------

def _cari(tugas: list[dict], task_id: int) -> dict | None:
    """Cari tugas berdasarkan id; kembalikan None bila tidak ada."""
    for item in tugas:
        if item["id"] == task_id:
            return item
    return None


def tambah(path: Path, judul: str) -> dict:
    """Tambah tugas baru lalu simpan. Id berikutnya = id terbesar + 1."""
    judul = judul.strip() if isinstance(judul, str) else ""
    if not judul:
        raise ValueError("judul tidak boleh kosong")
    tugas = muat(path)
    task_id = max((item["id"] for item in tugas), default=0) + 1
    baru = {"id": task_id, "judul": judul, "selesai": False}
    tugas.append(baru)
    simpan(path, tugas)
    return dict(baru)


def daftar(path: Path) -> list[dict]:
    """Kembalikan semua tugas, diurutkan berdasarkan id."""
    return sorted(muat(path), key=lambda item: item["id"])


def selesai(path: Path, task_id: object) -> dict:
    """Tandai satu tugas sebagai selesai."""
    target = validasi_id(task_id)
    tugas = muat(path)
    item = _cari(tugas, target)
    if item is None:
        raise ValueError(f"tugas #{target} tidak ditemukan")
    item["selesai"] = True
    simpan(path, tugas)
    return dict(item)


def hapus(path: Path, task_id: object) -> dict:
    """Hapus satu tugas berdasarkan id."""
    target = validasi_id(task_id)
    tugas = muat(path)
    item = _cari(tugas, target)
    if item is None:
        raise ValueError(f"tugas #{target} tidak ditemukan")
    tugas.remove(item)
    simpan(path, tugas)
    return dict(item)


# -----------------------------------------------------------------------------
# 3. Tampilan tabel daftar tugas
# -----------------------------------------------------------------------------

def tampilkan(tugas: list[dict]) -> None:
    """Cetak tabel sederhana dengan lebar kolom tetap."""
    if not tugas:
        print("  (belum ada tugas)")
        return
    print(f"  {'ID':<4} {'JUDUL':<26} STATUS")
    print("  " + "-" * 40)
    for item in tugas:
        status = "[x]" if item["selesai"] else "[ ]"
        print(f"  {item['id']:<4} {item['judul']:<26} {status}")


# -----------------------------------------------------------------------------
# 4. Perintah CLI dengan argparse
# -----------------------------------------------------------------------------

def main(argv: list[str] | None = None) -> int:
    """Tanpa argumen jalankan demo; sebaliknya proses perintah CLI."""
    argumen = list(sys.argv[1:] if argv is None else argv)
    if not argumen:
        jalankan_demo()
        return 0

    parser = argparse.ArgumentParser(
        description="CLI To-Do List sederhana dengan penyimpanan JSON."
    )
    sub = parser.add_subparsers(dest="perintah", required=True)

    p_tambah = sub.add_parser("tambah", help="tambah tugas baru")
    p_tambah.add_argument("judul", nargs="+", help="judul tugas")
    sub.add_parser("daftar", help="tampilkan semua tugas")
    p_selesai = sub.add_parser("selesai", help="tandai tugas selesai")
    p_selesai.add_argument("id", type=validasi_id, help="id tugas")
    p_hapus = sub.add_parser("hapus", help="hapus tugas")
    p_hapus.add_argument("id", type=validasi_id, help="id tugas")

    args = parser.parse_args(argumen)
    # PERINGATAN: mode CLI selalu menulis todo.json di folder kerja saat ini.
    path = Path.cwd() / NAMA_FILE
    try:
        if args.perintah == "tambah":
            tugas = tambah(path, " ".join(args.judul))
            print(f"Ditambahkan: #{tugas['id']} {tugas['judul']}")
        elif args.perintah == "daftar":
            tampilkan(daftar(path))
        elif args.perintah == "selesai":
            tugas = selesai(path, args.id)
            print(f"Tugas #{tugas['id']} ditandai selesai.")
        else:
            tugas = hapus(path, args.id)
            print(f"Tugas #{tugas['id']} dihapus.")
    except ValueError as exc:
        print(f"Error: {exc}", file=sys.stderr)
        return 1
    return 0


# -----------------------------------------------------------------------------
# 5. Mode demo memakai tempfile
# -----------------------------------------------------------------------------

def jalankan_demo() -> None:
    """Tunjukkan alur lengkap; semua file dibuat di folder sementara."""
    print("=== MODE DEMO: CLI To-Do List + JSON ===")
    with tempfile.TemporaryDirectory(prefix="todo-demo-") as folder:
        path = Path(folder) / NAMA_FILE
        print("  Folder sementara dibuat (path tidak dicetak).")

        for judul in (
            "Belajar Python",
            "Kerjakan latihan 15",
            "Baca modul json",
        ):
            tugas = tambah(path, judul)
            print(f"  tambah  -> #{tugas['id']} {tugas['judul']}")

        print("\n[a] Daftar setelah tambah:")
        tampilkan(daftar(path))

        tugas = selesai(path, 1)
        print(f"\n  selesai -> #{tugas['id']} selesai={tugas['selesai']}")
        tugas = hapus(path, 2)
        print(f"  hapus   -> #{tugas['id']} {tugas['judul']}")

        print("\n[b] Daftar setelah selesai/hapus (dimuat ulang dari JSON):")
        tampilkan(daftar(path))

        print("\n[c] Contoh penanganan error:")
        for fungsi, argumen in ((selesai, 99), (hapus, 0), (selesai, "abc")):
            try:
                fungsi(path, argumen)
            except ValueError as exc:
                print(f"  {fungsi.__name__}({argumen!r}) -> Error: {exc}")
        rusak = Path(folder) / "rusak.json"
        rusak.write_text("{ ini bukan JSON", encoding="utf-8")
        try:
            daftar(rusak)
        except ValueError as exc:
            print(f"  daftar(rusak.json) -> Error: {exc}")

        print("\n[d] Isi todo.json yang tersimpan:")
        print(path.read_text(encoding="utf-8").rstrip())

    print("\nDemo selesai; folder sementara dibersihkan otomatis.")


if __name__ == "__main__":
    raise SystemExit(main())
# =============================================================================
# LATIHAN:
#   1. Tambahkan perintah `batal <id>` untuk mengembalikan tugas menjadi
#      belum selesai.
#   2. Tambahkan perintah `bersihkan` yang menghapus semua tugas yang selesai.
#   3. Dukung filter `daftar --status selesai` dan `daftar --status belum`.
#   4. Tambahkan field `prioritas` (rendah/sedang/tinggi) dan urutkan daftar
#      berdasarkan prioritas kemudian id.
#   5. Pisahkan modul menjadi model.py, penyimpanan.py, dan cli.py, lalu tulis
#      unit test untuk tambah/selesai/hapus memakai unittest.
# =============================================================================
