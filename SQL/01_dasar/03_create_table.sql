-- =============================================================================
-- MATERI 03 - CREATE TABLE
-- =============================================================================
--
-- PRASYARAT : materi 02 (tooling sqlite3)
-- ESTIMASI  : 30 menit
-- FILE      : 01_dasar/03_create_table.sql
--
-- PETA BAGIAN:
--   1. CREATE TABLE dasar
--   2. Tipe INTEGER, TEXT, REAL
--   3. PRIMARY KEY
--   4. Constraint sederhana: NOT NULL dan DEFAULT
--   5. .schema dan DROP TABLE
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 01_dasar/03_create_table.sql"
--   bash      : sqlite3 :memory: < 01_dasar/03_create_table.sql
--
-- CATATAN:
--   SQLite memakai "type affinity": tipe kolom adalah preferensi penyimpanan,
--   bukan aturan kaku seperti di MySQL/PostgreSQL. Tetap gunakan tipe yang tepat
--   supaya niat desain tabel jelas bagi pembaca.
--   `IF NOT EXISTS` membuat CREATE TABLE aman dijalankan ulang.
-- =============================================================================

.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. CREATE TABLE dasar
-- -----------------------------------------------------------------------------
-- Bentuk umum: CREATE TABLE nama (kolom1 TIPE, kolom2 TIPE, ...);
-- `IF NOT EXISTS` mencegah error jika tabel dengan nama sama sudah ada.
SELECT '=== 1. Membuat tabel ===' AS label;
CREATE TABLE IF NOT EXISTS siswa (
  id INTEGER PRIMARY KEY,
  nama TEXT,
  umur INTEGER,
  ipk REAL
);
SELECT 'tabel siswa berhasil dibuat' AS status;

-- -----------------------------------------------------------------------------
-- 2. Tipe INTEGER, TEXT, REAL
-- -----------------------------------------------------------------------------
-- INTEGER -> bilangan bulat (umur, jumlah, id)
-- TEXT    -> teks, ditulis dengan tanda kutip satu (nama, kota, tanggal ISO)
-- REAL    -> bilangan desimal (ipk, harga, suhu)
-- BLOB    -> data biner (tidak dipakai di materi dasar ini)
SELECT '=== 2. Tipe data ===' AS label;
SELECT
  'Andi' AS contoh_text,
  20 AS contoh_integer,
  3.75 AS contoh_real;

-- -----------------------------------------------------------------------------
-- 3. PRIMARY KEY
-- -----------------------------------------------------------------------------
-- PRIMARY KEY menandai kolom yang unik dan tidak boleh NULL, jadi bisa dipakai
-- sebagai identitas baris. Di SQLite, `INTEGER PRIMARY KEY` otomatis menjadi
-- alias ROWID dan naik sendiri jika nilai tidak diberikan saat INSERT.
SELECT '=== 3. Primary key ===' AS label;
INSERT INTO siswa (id, nama, umur, ipk) VALUES
  (1, 'Andi', 20, 3.75),
  (2, 'Budi', 21, 3.20),
  (3, 'Siti', 19, 3.90);
SELECT id, nama, umur, ipk FROM siswa ORDER BY id;

-- -----------------------------------------------------------------------------
-- 4. Constraint sederhana
-- -----------------------------------------------------------------------------
-- NOT NULL -> kolom wajib diisi saat INSERT.
-- DEFAULT  -> nilai dipakai otomatis jika kolom tidak disebut dalam INSERT.
-- Constraint lanjutan (UNIQUE, CHECK, FOREIGN KEY) dibahas di materi 16.
SELECT '=== 4. NOT NULL dan DEFAULT ===' AS label;
CREATE TABLE IF NOT EXISTS catatan (
  id INTEGER PRIMARY KEY,
  isi TEXT NOT NULL,
  dibuat TEXT DEFAULT '2024-01-01'
);
INSERT INTO catatan (id, isi) VALUES (1, 'Belajar CREATE TABLE');
SELECT id, isi, dibuat FROM catatan ORDER BY id;

-- -----------------------------------------------------------------------------
-- 5. .schema dan DROP TABLE
-- -----------------------------------------------------------------------------
-- `.schema siswa` menampilkan definisi tabel yang tersimpan di database.
-- DROP TABLE menghapus tabel beserta seluruh isinya; tambahkan IF EXISTS agar
-- perintah tetap aman jika tabel ternyata sudah tidak ada.
SELECT '=== 5. Schema dan hapus tabel ===' AS label;
.schema siswa
CREATE TABLE contoh_sementara (x INTEGER);
DROP TABLE IF EXISTS contoh_sementara;
.tables

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Buat tabel `kota` dengan kolom `id INTEGER PRIMARY KEY` dan
--               `nama TEXT`, lalu verifikasi dengan `.schema kota`.
-- 2. [Mudah]    Tambahkan kolom `kota TEXT` ke tabel `siswa` lewat CREATE TABLE
--               baru bernama `siswa2`, lalu isi dua baris.
-- 3. [Sedang]   Buat tabel `produk` dengan kolom `harga REAL NOT NULL DEFAULT 0`,
--               insert satu baris tanpa menyebut `harga`, lalu amati nilainya.
-- 4. [Sedang]   Buat dua tabel bernama sama dengan dan tanpa `IF NOT EXISTS`,
--               jalankan dua kali, lalu bandingkan pesan yang muncul.
-- 5. [Tantangan] Rancang tabel `nilai` yang menyimpan id siswa, nama mata kuliah,
--               dan skor INTEGER. Jelaskan kolom mana yang sebaiknya PRIMARY KEY
--               dan mengapa tipe skor bukan TEXT.
-- =============================================================================
