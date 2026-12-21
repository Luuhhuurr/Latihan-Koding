# =============================================================================
# MATERI 25 - JSON
# =============================================================================
#
# PRASYARAT : materi 03 (dict & list), materi 17 (exception handling)
# ESTIMASI  : 35 menit
# FILE      : 03_lanjutan/25_json.py
#
# PETA BAGIAN:
#   1. json.dumps: Python ke string JSON
#   2. json.loads: string JSON ke Python
#   3. indent=2, sort_keys=True, ensure_ascii=False
#   4. dump()/load() dengan file sementara
#   5. Struktur JSON bertingkat
#   6. JSONDecodeError & penanganan error
#   7. Pemetaan tipe & contoh konfigurasi
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 03_lanjutan/25_json.py
#
# CATATAN:
#   JSON tidak punya tuple: tuple berubah jadi list setelah load().
# =============================================================================

import json
import tempfile


# -----------------------------------------------------------------------------
# 1. json.dumps: Python ke string JSON
# -----------------------------------------------------------------------------
def demo_dumps() -> None:
    produk = {
        "nama": "Kopi Arabika",
        "harga": 45000,
        "tersedia": True,
        "tag": ["kopi", "arabika"],
        "diskon": None,
    }
    print("  ", json.dumps(produk))


# -----------------------------------------------------------------------------
# 2. json.loads: string JSON ke Python
# -----------------------------------------------------------------------------
def demo_loads() -> None:
    teks = '{"nama":"Roti","harga":15000,"lunas":true,"jumlah":2}'
    hasil = json.loads(teks)
    print("  hasil:", hasil)
    print("  tipe harga:", type(hasil["harga"]).__name__)
    print("  tipe lunas:", type(hasil["lunas"]).__name__)


# -----------------------------------------------------------------------------
# 3. indent=2, sort_keys=True, ensure_ascii=False
# -----------------------------------------------------------------------------
def demo_format() -> None:
    kecil = {"kota": "café", "z": 1, "a": 2}
    teks_default = json.dumps(kecil)
    teks_mentah = json.dumps(kecil, ensure_ascii=False)
    print("  default          :", teks_default)
    # Cek keberadaan escape agar output tetap aman di konsol non-UTF-8.
    print("  default punya \\u00e9?", "\\u00e9" in teks_default)
    print("  ensure_ascii=False punya \\u00e9?", "\\u00e9" in teks_mentah)
    produk = {"nama": "Kopi", "harga": 45000, "tag": ["kopi"]}
    print("  rapi:")
    print(json.dumps(produk, indent=2, sort_keys=True, ensure_ascii=False))


# -----------------------------------------------------------------------------
# 4. dump()/load() dengan file sementara
# -----------------------------------------------------------------------------
def demo_dump_load() -> None:
    data = {"nama": "Teh", "harga": 12000, "tersedia": True}
    with tempfile.TemporaryFile(mode="w+", encoding="utf-8") as berkas:
        json.dump(data, berkas, indent=2, sort_keys=True)
        berkas.seek(0)
        kembali = json.load(berkas)
    print("  hasil load:", kembali["nama"], kembali["harga"])


# -----------------------------------------------------------------------------
# 5. Struktur JSON bertingkat
# -----------------------------------------------------------------------------
def demo_bertingkat() -> None:
    config = {
        "app": "Belajar JSON",
        "server": {
            "host": "localhost",
            "port": 8080,
            "fitur": ["auth", "log"],
        },
        "pengguna": [
            {"nama": "Budi", "aktif": True},
            {"nama": "Ani", "aktif": False},
        ],
        "debug": False,
    }
    print("  host:", config["server"]["host"])
    print("  fitur:", config["server"]["fitur"])
    aktif = [u["nama"] for u in config["pengguna"] if u["aktif"]]
    print("  pengguna aktif:", aktif)
    print("  round-trip sama?", json.loads(json.dumps(config)) == config)


# -----------------------------------------------------------------------------
# 6. JSONDecodeError & penanganan error
# -----------------------------------------------------------------------------
def demo_error() -> None:
    try:
        json.loads("{ini bukan json}")
    except json.JSONDecodeError as err:
        print("  error tertangkap:", type(err).__name__)
        print("  program tetap lanjut walau JSON rusak")
    try:
        json.dumps({"data": {1, 2}})
    except TypeError:
        print("  set tidak bisa di-serialize -> TypeError")
    # CATATAN: "JSONError" yang dimaksud adalah json.JSONDecodeError
    #          (subclass dari ValueError).


# -----------------------------------------------------------------------------
# 7. Pemetaan tipe & contoh konfigurasi
# -----------------------------------------------------------------------------
def demo_pemetaan() -> None:
    pasangan = [
        ("dict", "object"),
        ("list/tuple", "array"),
        ("str", "string"),
        ("int/float", "number"),
        ("bool", "true/false"),
        ("None", "null"),
    ]
    for py, js in pasangan:
        print(f"  {py:<12} -> {js}")
    balik = json.loads(json.dumps((1, 2)))
    print("  tuple -> JSON -> list?", type(balik).__name__ == "list")
    config = {"nama": "demo", "opsi": {"debug": True, "level": 2}}
    print("  contoh konfigurasi:")
    print(json.dumps(config, indent=2, sort_keys=True, ensure_ascii=False))


def main() -> None:
    print("=== 1. json.dumps ===")
    demo_dumps()

    print("\n=== 2. json.loads ===")
    demo_loads()

    print("\n=== 3. indent, sort_keys, ensure_ascii ===")
    demo_format()

    print("\n=== 4. dump() & load() ===")
    demo_dump_load()

    print("\n=== 5. JSON bertingkat ===")
    demo_bertingkat()

    print("\n=== 6. Penanganan error ===")
    demo_error()

    print("\n=== 7. Pemetaan tipe & konfigurasi ===")
    demo_pemetaan()


if __name__ == "__main__":
    main()

# =============================================================================
# LATIHAN:
#   1. Buat dict `Buku` (judul, penulis, tahun, tersedia) lalu cetak dengan
#      `json.dumps(..., indent=2, sort_keys=True)`.
#   2. Parse string JSON menjadi dict dan akses field bertingkatnya.
#   3. Tulis dict ke `tempfile.TemporaryFile` dengan `json.dump`,
#      lalu baca lagi dengan `json.load` (tanpa menyisakan file).
#   4. Tangkap `JSONDecodeError` saat string JSON sengaja dibuat rusak.
#   5. Buat konfigurasi bertingkat berisi list of dict, lalu buktikan
#      `loads(dumps(config)) == config`.
# =============================================================================
