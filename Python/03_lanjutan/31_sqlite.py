# =============================================================================
# MATERI 31 - SQLITE (DATABASE RELASIONAL TANPA SERVER)
# =============================================================================
#
# PRASYARAT : materi 25 (JSON)
# ESTIMASI  : 40 menit
# FILE      : 03_lanjutan/31_sqlite.py
#
# PETA BAGIAN:
#   1. Koneksi ":memory:" dan CREATE TABLE
#   2. INSERT banyak dengan placeholder ?
#   3. SELECT: fetchone, fetchall, sqlite3.Row
#   4. UPDATE dan DELETE
#   5. COUNT dan agregat sederhana
#   6. commit/rollback dengan with conn + SQL injection
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 03_lanjutan/31_sqlite.py
#
# CATATAN:
#   ":memory:" membuat database di RAM: tidak ada file yang ditulis ke disk.
#   Selalu pakai placeholder ? untuk nilai, jangan menggabungkan string SQL.
# =============================================================================

import sqlite3


# -----------------------------------------------------------------------------
# 1. Koneksi ":memory:" dan CREATE TABLE
# -----------------------------------------------------------------------------
print("=== 1. Koneksi :memory: dan CREATE TABLE ===")
conn = sqlite3.connect(":memory:")
conn.row_factory = sqlite3.Row
with conn:
    conn.execute(
        "CREATE TABLE siswa ("
        "id INTEGER PRIMARY KEY, "
        "nama TEXT NOT NULL, "
        "umur INTEGER NOT NULL)"
    )
print("tabel dibuat; nama tabel:",
      conn.execute("SELECT name FROM sqlite_master WHERE type = ?",
                   ("table",)).fetchone()[0])
# CATATAN: with conn melakukan commit saat blok selesai tanpa exception.


# -----------------------------------------------------------------------------
# 2. INSERT banyak dengan placeholder ?
# -----------------------------------------------------------------------------
print("\n=== 2. INSERT banyak dengan placeholder ? ===")
data_siswa = [(1, "Andi", 15), (2, "Budi", 16), (3, "Siti", 14)]
with conn:
    conn.executemany(
        "INSERT INTO siswa (id, nama, umur) VALUES (?, ?, ?)",
        data_siswa,
    )
print("baris dimasukkan:", conn.execute("SELECT COUNT(*) FROM siswa").fetchone()[0])
# PERINGATAN: ? mengikat nilai dengan aman; jangan pakai f-string untuk SQL.


# -----------------------------------------------------------------------------
# 3. SELECT: fetchone, fetchall, sqlite3.Row
# -----------------------------------------------------------------------------
print("\n=== 3. SELECT, fetchone, fetchall, sqlite3.Row ===")
satu = conn.execute("SELECT * FROM siswa WHERE id = ?", (2,)).fetchone()
print("fetchone :", dict(satu))
print("akses kolom:", satu["nama"], "| umur:", satu["umur"])
semua = conn.execute(
    "SELECT id, nama, umur FROM siswa ORDER BY id"
).fetchall()
print("fetchall :", [dict(baris) for baris in semua])
# TIPS: row_factory=sqlite3.Row membuat hasil bisa diakses seperti dict.


# -----------------------------------------------------------------------------
# 4. UPDATE dan DELETE
# -----------------------------------------------------------------------------
print("\n=== 4. UPDATE dan DELETE ===")
with conn:
    conn.execute("UPDATE siswa SET umur = ? WHERE nama = ?", (17, "Andi"))
    conn.execute("DELETE FROM siswa WHERE id = ?", (3,))
print("setelah UPDATE/DELETE:",
      [dict(baris) for baris in conn.execute(
          "SELECT id, nama, umur FROM siswa ORDER BY id").fetchall()])


# -----------------------------------------------------------------------------
# 5. COUNT dan agregat sederhana
# -----------------------------------------------------------------------------
print("\n=== 5. COUNT dan agregat ===")
print("COUNT(*)   :", conn.execute("SELECT COUNT(*) FROM siswa").fetchone()[0])
print("AVG(umur)  :", conn.execute(
    "SELECT ROUND(AVG(umur), 2) FROM siswa").fetchone()[0])
print("MAX(umur)  :", conn.execute("SELECT MAX(umur) FROM siswa").fetchone()[0])
# CATATAN: agregat selalu mengembalikan satu baris, walau tabel kosong.


# -----------------------------------------------------------------------------
# 6. commit/rollback dengan with conn + SQL injection
# -----------------------------------------------------------------------------
print("\n=== 6. with conn: rollback dan SQL injection ===")
try:
    with conn:
        conn.execute(
            "INSERT INTO siswa (id, nama, umur) VALUES (?, ?, ?)",
            (4, "Dewi", 15),
        )
        raise RuntimeError("simulasi error di tengah transaksi")
except RuntimeError as exc:
    print("error ditangkap:", exc)
print("jumlah setelah rollback:",
      conn.execute("SELECT COUNT(*) FROM siswa").fetchone()[0])

serangan = "X' OR '1'='1"
kueri_tidak_aman = (
    "SELECT COUNT(*) FROM siswa WHERE nama = '" + serangan + "'"
)
print("kueri tidak aman :", kueri_tidak_aman)
print("cocok (tidak aman):",
      conn.execute(kueri_tidak_aman).fetchone()[0])
print("cocok (parameter):",
      conn.execute("SELECT COUNT(*) FROM siswa WHERE nama = ?",
                   (serangan,)).fetchone()[0])
# CATATAN: string gabungan mengubah WHERE menjadi selalu benar -> semua baris.
conn.close()


# =============================================================================
# LATIHAN:
#   1. Buat tabel `buku` (id, judul, tahun) dan isi 4 baris dengan executemany.
#   2. Tampilkan semua buku yang tahun > 2010 memakai fetchall dan Row.
#   3. Buat fungsi `tambah_siswa(conn, id, nama, umur)` memakai placeholder ?,
#      lalu panggil tiga kali di dalam satu `with conn:`.
#   4. Buat transaksi yang sengaja error di baris kedua, lalu buktikan
#      rollback mengembalikan data ke kondisi semula.
#   5. Coba query `SELECT ... WHERE nama LIKE ?` dengan parameter "%i%" dan
#      cetak hasilnya dalam urutan id.
#   6. Jelaskan dalam komentar mengapa `":memory:"` cocok untuk test, tetapi
#      tidak cocok untuk data yang harus bertahan setelah program selesai.
# =============================================================================
