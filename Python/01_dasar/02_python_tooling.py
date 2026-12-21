# =============================================================================
# MATERI 02 - PYTHON TOOLING, VENV, DAN REPL
# =============================================================================
#
# PRASYARAT : materi 01 (hello world)
# ESTIMASI  : 30 menit
# FILE      : 01_dasar/02_python_tooling.py
#
# PETA BAGIAN:
#   1. Perintah python dan pip
#   2. Virtual environment (venv)
#   3. Interpreter, file .py vs .pyc, dan REPL
#   4. PEP 8 dan struktur folder
#   5. Cara menjalankan dan info lingkungan lewat sys
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 01_dasar/02_python_tooling.py
#
# CATATAN:
#   venv mengisolasi paket per proyek agar tidak bentrok dengan paket global.
#   File .py adalah teks sumber; .pyc adalah hasil compile yang dibuat Python
#   otomatis di folder __pycache__ dan tidak perlu disunting manual.
# =============================================================================

import sys

# -----------------------------------------------------------------------------
# 1. Perintah python dan pip
# -----------------------------------------------------------------------------
print("=== 1. Perintah python dan pip ===")
perintah = [
    ("python file.py", "menjalankan file skrip Python"),
    ("python -m modul", "menjalankan modul dari standard library"),
    ("python -m py_compile file.py", "kompilasi tanpa menjalankan program"),
    ("python -m pip install pkg", "memasang paket dari PyPI"),
    ("python -m pip list", "menampilkan paket yang terpasang"),
    ("python -m venv .venv", "membuat virtual environment baru"),
]
for i, (cmd, fungsi) in enumerate(perintah, start=1):
    print(f"{i:2d}. {cmd:<30} -> {fungsi}")

# -----------------------------------------------------------------------------
# 2. Virtual environment (venv)
# -----------------------------------------------------------------------------
print("\n=== 2. Virtual environment ===")
print("Alur kerja yang disarankan:")
print("  1. python -m venv .venv")
print("  2. aktifkan: .venv\\Scripts\\activate (Windows)")
print("     atau     source .venv/bin/activate (Linux/macOS)")
print("  3. python -m pip install paket-yang-dibutuhkan")
print("  4. python 01_dasar/02_python_tooling.py")
# CATATAN: kurikulum ini hanya memakai standard library, jadi venv opsional.

# -----------------------------------------------------------------------------
# 3. Interpreter, file .py vs .pyc, dan REPL
# -----------------------------------------------------------------------------
print("\n=== 3. Interpreter dan REPL ===")
print("Interpreter menerjemahkan kode Python baris demi baris saat dijalankan.")
print("Ketik `python` tanpa argumen untuk masuk REPL (interactive shell).")
print("Di REPL, ketik exit() untuk keluar.")
print(".py  = source code yang kita tulis.")
print(".pyc = bytecode hasil compile, disimpan di __pycache__ agar lebih cepat.")

# -----------------------------------------------------------------------------
# 4. PEP 8 dan struktur folder
# -----------------------------------------------------------------------------
print("\n=== 4. PEP 8 dan struktur folder ===")
print("Aturan PEP 8 yang paling sering dipakai:")
print("  - Indentasi 4 spasi, bukan tab.")
print("  - Nama fungsi/variabel: snake_case.")
print("  - Nama kelas: CapWords.")
print("  - Maksimal sekitar 79 karakter per baris.")
print("Struktur kurikulum ini:")
print("  Python/")
print("    01_dasar/   <- materi yang sedang kamu baca")
print("    02_struktur_data/")
print("    03_lanjutan/")
print("    04_proyek/")

# -----------------------------------------------------------------------------
# 5. Cara menjalankan dan info lingkungan lewat sys
# -----------------------------------------------------------------------------
print("\n=== 5. Informasi lingkungan (modul sys) ===")
print("Versi major Python :", sys.version_info[0])
print("Versi minimal yang disyaratkan: 3.10")
if sys.version_info >= (3, 10):
    print("Status: Python 3.10+ terdeteksi, semua materi ini kompatibel.")
else:
    print("Status: versi terlalu lama, sebaiknya upgrade ke 3.10+.")
# PERINGATAN: jangan mencetak sys.executable atau sys.path di materi ini;
# keduanya berisi path absolut yang berbeda di setiap komputer.
print("Menjalankan dari root repo: python Python/01_dasar/02_python_tooling.py")

# =============================================================================
# LATIHAN:
#   1. Jalankan `python --version` lalu bandingkan dengan angka major di atas.
#   2. Buat folder latihan, jalankan `python -m venv .venv`, lalu aktifkan.
#   3. Masuk REPL dan hitung 7 * 6, lalu keluar dengan exit().
#   4. Jalankan `python -m py_compile 01_dasar/02_python_tooling.py` dari folder
#      Python, lalu cek folder __pycache__ yang muncul.
#   5. Cari satu aturan PEP 8 tambahan lalu tuliskan dengan kalimatmu sendiri.
# =============================================================================
