# =============================================================================
# MATERI 36 - PROYEK 4: APLIKASI KUIS CLI
# =============================================================================
#
# PRASYARAT : materi 25 (JSON), materi 26 (random), materi 17 (argparse/modul)
# ESTIMASI  : 60 menit
# FILE      : 04_proyek/36_proyek_kuis.py
#
# PETA BAGIAN:
#   1. Soal pilihan ganda dalam JSON
#   2. Pengacakan soal dengan random.Random(seed)
#   3. Fungsi jalankan_kuis(soal, jawaban, seed)
#   4. Cetak skor, pembahasan, daftar hasil
#   5. Mode demo & opsi --interactive
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 04_proyek/36_proyek_kuis.py
#   python 04_proyek/36_proyek_kuis.py --interactive
#
# CATATAN:
#   jalankan_kuis() menerima jawaban lewat parameter, bukan input(), supaya
#   bisa didemo tanpa interaksi dan hasilnya selalu deterministik.
# =============================================================================

# -----------------------------------------------------------------------------
# 1. Soal pilihan ganda dalam JSON
# -----------------------------------------------------------------------------

import argparse
import json
import random
import sys
import tempfile
from pathlib import Path

SEED = 7
NAMA_FILE = "soal.json"

SOAL_JSON = """[
  {
    "id": 1,
    "pertanyaan": "Modul standard library untuk JSON bernama ...",
    "pilihan": {"A": "math", "B": "json", "C": "os", "D": "sys"},
    "jawaban": "B",
    "pembahasan": "Modul json menyediakan dumps() dan loads()."
  },
  {
    "id": 2,
    "pertanyaan": "Hasil dari len([1, 2, 3]) adalah ...",
    "pilihan": {"A": "2", "B": "3", "C": "4", "D": "6"},
    "jawaban": "B",
    "pembahasan": "len() menghitung jumlah elemen, yaitu tiga angka."
  },
  {
    "id": 3,
    "pertanyaan": "Kata kunci untuk fungsi di Python adalah ...",
    "pilihan": {"A": "func", "B": "function", "C": "def", "D": "define"},
    "jawaban": "C",
    "pembahasan": "Fungsi ditulis dengan def, nama, lalu tanda kurung."
  },
  {
    "id": 4,
    "pertanyaan": "Tipe hasil json.loads('{\\"a\\": 1}') adalah ...",
    "pilihan": {"A": "list", "B": "str", "C": "tuple", "D": "dict"},
    "jawaban": "D",
    "pembahasan": "Objek JSON berupa pasangan kunci-nilai menjadi dictionary."
  },
  {
    "id": 5,
    "pertanyaan": "Alasan memakai random.Random(7) adalah ...",
    "pilihan": {
      "A": "menghasilkan angka acak lebih besar",
      "B": "menghapus semua angka duplikat",
      "C": "membuat urutan acak yang dapat direproduksi",
      "D": "mengubah acak menjadi deterministik tanpa seed"
    },
    "jawaban": "C",
    "pembahasan": "Seed yang sama menghasilkan urutan acak yang sama tiap run."
  }
]"""


def muat_soal(path: Path | None = None) -> list[dict]:
    """Baca soal dari file JSON; tanpa path pakai string JSON di atas."""
    teks = path.read_text(encoding="utf-8") if path is not None else SOAL_JSON
    try:
        data = json.loads(teks)
    except json.JSONDecodeError as exc:
        raise ValueError(f"JSON soal rusak (baris {exc.lineno})") from exc
    if not isinstance(data, list) or not data:
        raise ValueError("soal harus berupa daftar yang tidak kosong")

    for item in data:
        pilihan = item.get("pilihan") if isinstance(item, dict) else None
        if (
            not isinstance(item, dict)
            or type(item.get("id")) is not int
            or not isinstance(item.get("pertanyaan"), str)
            or not isinstance(pilihan, dict)
            or set(pilihan) != set("ABCD")
            or item.get("jawaban") not in pilihan
            or not isinstance(item.get("pembahasan"), str)
        ):
            raise ValueError("format soal tidak sesuai")
    # CATATAN: urutan asli dipertahankan; pengacakan dilakukan terpisah.
    return data


# -----------------------------------------------------------------------------
# 2. Pengacakan soal dengan random.Random(seed)
# -----------------------------------------------------------------------------

def urutan_soal(soal: list[dict], seed: int = SEED) -> list[dict]:
    """Kembalikan salinan soal yang diacak secara deterministik."""
    # TIPS: Random(seed) lokal tidak mengganggu state random global.
    return random.Random(seed).sample(soal, len(soal))


# -----------------------------------------------------------------------------
# 3. Fungsi jalankan_kuis(soal, jawaban, seed)
# -----------------------------------------------------------------------------

def jalankan_kuis(
    soal: list[dict], jawaban: list[str], seed: int = SEED
) -> dict:
    """Nilai jawaban yang sudah disediakan; tidak memanggil input()."""
    urutan = urutan_soal(soal, seed)
    if len(jawaban) != len(urutan):
        raise ValueError("jumlah jawaban harus sama dengan jumlah soal")

    detail = []
    for nomor, (item, jawab) in enumerate(zip(urutan, jawaban), start=1):
        pilihan = str(jawab).strip().upper()
        sah = pilihan in item["pilihan"]
        detail.append(
            {
                "nomor": nomor,
                "id": item["id"],
                "pertanyaan": item["pertanyaan"],
                "jawaban": pilihan if sah else "-",
                "kunci": item["jawaban"],
                "benar": sah and pilihan == item["jawaban"],
                "pembahasan": item["pembahasan"],
            }
        )
    skor = sum(1 for item in detail if item["benar"])
    return {
        "skor": skor,
        "total": len(detail),
        "persentase": round(100 * skor / len(detail)) if detail else 0,
        "detail": detail,
    }


# -----------------------------------------------------------------------------
# 4. Cetak skor, pembahasan, daftar hasil
# -----------------------------------------------------------------------------

def cetak_hasil(hasil: dict) -> None:
    """Tampilkan pembahasan per soal, skor akhir, dan tabel ringkas."""
    for item in hasil["detail"]:
        status = "BENAR" if item["benar"] else "SALAH"
        print(f"\n{item['nomor']}. [id {item['id']}] {item['pertanyaan']}")
        ringkas = f"{item['jawaban']} | {item['kunci']} | {status}"
        print(f"   Jawaban: {ringkas}")
        print(f"   Pembahasan: {item['pembahasan']}")

    print("\nRingkasan:")
    print(f"  Skor     : {hasil['skor']}/{hasil['total']}")
    print(f"  Persentase: {hasil['persentase']}%")
    print("\nDaftar hasil:")
    for item in hasil["detail"]:
        status = "BENAR" if item["benar"] else "SALAH"
        ringkas = f"{item['id']:<2} {item['jawaban']:<2} {status}"
        print(f"  {item['nomor']}. id {ringkas}")


def minta_jawaban(item: dict) -> str:
    """Tanya satu soal pada mode interaktif sampai jawaban valid."""
    while True:
        print(f"\n{item['pertanyaan']}")
        for kunci, teks in item["pilihan"].items():
            print(f"  {kunci}. {teks}")
        jawab = input("Pilihan (A/B/C/D): ").strip().upper()
        if jawab in item["pilihan"]:
            return jawab
        print("PERINGATAN: pilihan tidak valid, coba lagi.")


# -----------------------------------------------------------------------------
# 5. Mode demo & opsi --interactive
# -----------------------------------------------------------------------------

def jalankan_demo() -> None:
    """Tulis soal ke tempfile, jawab dengan urutan tetap, lalu bersihkan."""
    print("=== MODE DEMO: Aplikasi Kuis CLI ===")
    with tempfile.TemporaryDirectory(prefix="kuis-demo-") as folder:
        path = Path(folder) / NAMA_FILE
        path.write_text(SOAL_JSON, encoding="utf-8")
        try:
            soal = muat_soal(path)
        except ValueError as exc:
            print(f"Error: {exc}")
            return
        print(f"Soal dimuat dari soal.json ({len(soal)} soal).")
        print(f"Urutan diacak dengan Random({SEED}) agar deterministik.")

        urutan = urutan_soal(soal, SEED)
        print("Urutan id soal:", [item["id"] for item in urutan])
        jawaban = [item["jawaban"] for item in urutan]
        # Demo sengaja satu jawaban salah dan satu di luar pilihan.
        kunci_salah = jawaban[2]
        jawaban[2] = "A" if kunci_salah != "A" else "B"
        jawaban[4] = "Z"
        print("Jawaban demo:", jawaban)

        hasil = jalankan_kuis(soal, jawaban, seed=SEED)
        cetak_hasil(hasil)
    print("\nDemo selesai; folder sementara dibersihkan otomatis.")


def main(argv: list[str] | None = None) -> int:
    """Default demo tanpa interaksi; --interactive memakai input()."""
    argumen = list(sys.argv[1:] if argv is None else argv)
    parser = argparse.ArgumentParser(
        description="Aplikasi kuis pilihan ganda CLI dengan skor otomatis."
    )
    parser.add_argument(
        "--interactive", action="store_true", help="jawab soal lewat input()"
    )
    args = parser.parse_args(argumen)

    try:
        soal = muat_soal()
    except ValueError as exc:
        print(f"Error: {exc}", file=sys.stderr)
        return 1

    if not args.interactive:
        jalankan_demo()
        return 0

    urutan = urutan_soal(soal, SEED)
    jawaban = [minta_jawaban(item) for item in urutan]
    cetak_hasil(jalankan_kuis(soal, jawaban, seed=SEED))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
# =============================================================================
# LATIHAN:
#   1. Tambahkan tingkat kesulitan dan filter soal di mode demo.
#   2. Acak juga urutan pilihan A-D, lalu sesuaikan kunci jawabannya.
#   3. Simpan riwayat percobaan ke JSON di folder sementara dan tampilkan
#      skor terbaik.
#   4. Tambahkan batas waktu per soal pada mode interaktif tanpa dependency
#      eksternal.
#   5. Tulis unit test untuk jalankan_kuis() dengan beberapa seed dan kasus
#      jawaban tidak valid.
# =============================================================================
