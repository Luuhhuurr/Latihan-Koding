-- =============================================================================
-- MATERI 16 - CONSTRAINT (BATASAN TABEL)
-- =============================================================================
--
-- PRASYARAT : materi 03 (CREATE TABLE), materi 11 (kunci asing)
-- ESTIMASI  : 45 menit
-- FILE      : 02_relasional/16_constraint.sql
--
-- PETA BAGIAN:
--   1. Menyiapkan tabel & mengaktifkan foreign key
--   2. PRIMARY KEY dan NOT NULL
--   3. UNIQUE
--   4. CHECK dan DEFAULT
--   5. FOREIGN KEY
--   6. Ringkasan constraint
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 02_relasional/16_constraint.sql"
--   bash      : sqlite3 :memory: < 02_relasional/16_constraint.sql
--
-- CATATAN:
--   Constraint dijaga oleh mesin database, bukan oleh aplikasi. Untuk menunjukkan
--   pelanggaran tanpa membuat skrip berhenti dengan pesan error, demo ini memakai
--   `INSERT OR IGNORE`: baris yang melanggar constraint dibuang diam-diam. Di
--   aplikasi nyata, biarkan INSERT biasa agar kesalahan terlihat dan ditangani.
--   Khusus foreign key, SQLite selalu memakai aturan ABORT (OR IGNORE tidak
--   menolong), jadi demo foreign key memakai transaksi yang di-ROLLBACK.
-- =============================================================================

-- Pengaturan tampilan klien sqlite3 (dot-command, bukan perintah SQL).
.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. Menyiapkan tabel & mengaktifkan foreign key
-- -----------------------------------------------------------------------------
-- SQLite MEMATIKAN pengecekan foreign key secara default. Wajib mengaktifkan
-- `PRAGMA foreign_keys = ON;` pada setiap koneksi sebelum transaksi dimulai.
CREATE TABLE bagian (
  kode TEXT PRIMARY KEY,
  nama TEXT NOT NULL UNIQUE
);

CREATE TABLE pegawai (
  id          INTEGER PRIMARY KEY,
  nama        TEXT NOT NULL,
  email       TEXT UNIQUE,
  gaji        INTEGER NOT NULL DEFAULT 5000000 CHECK (gaji >= 0),
  kode_bagian TEXT REFERENCES bagian(kode)
);

-- Di sini baru diaktifkan, sebelum ada INSERT ke tabel dengan foreign key.
PRAGMA foreign_keys = ON;

INSERT INTO bagian (kode, nama) VALUES
  ('T', 'Teknik'),
  ('P', 'Penjualan'),
  ('H', 'HRD');

INSERT INTO pegawai (id, nama, email, gaji, kode_bagian) VALUES
  (1, 'Andi', 'andi@contoh.test',  9000000, 'T'),
  (2, 'Budi', 'budi@contoh.test',  7500000, 'T'),
  (3, 'Siti', 'siti@contoh.test',  8000000, 'P'),
  (4, 'Dewi', NULL,                6500000, 'H');

SELECT '=== 1. Data awal ===' AS label;
SELECT id, nama, email, gaji, kode_bagian FROM pegawai ORDER BY id;

-- -----------------------------------------------------------------------------
-- 2. PRIMARY KEY dan NOT NULL
-- -----------------------------------------------------------------------------
-- PRIMARY KEY menjamin nilai unik dan tidak NULL. NOT NULL melarang NULL pada
-- kolom biasa. Baris dengan nama NULL di bawah dibuang oleh OR IGNORE, sehingga
-- jumlah baris tetap empat.
INSERT OR IGNORE INTO pegawai (id, nama, email, gaji, kode_bagian)
VALUES (5, NULL, 'kosong@contoh.test', 5000000, 'T');

SELECT '=== 2. Setelah mencoba nama NULL ===' AS label;
SELECT COUNT(*) AS jumlah_baris FROM pegawai;

-- -----------------------------------------------------------------------------
-- 3. UNIQUE
-- -----------------------------------------------------------------------------
-- UNIQUE melarang dua baris memiliki nilai sama. Karena email Andi sudah ada,
-- baris pertama dibuang. ID 1 juga dibuang karena melanggar PRIMARY KEY.
-- Nilai NULL pada UNIQUE diperbolehkan (bukan "duplikat"), seperti baris Dewi.
INSERT OR IGNORE INTO pegawai (id, nama, email, gaji, kode_bagian)
VALUES (6, 'Andi Kedua', 'andi@contoh.test', 6000000, 'T');

INSERT OR IGNORE INTO pegawai (id, nama, email, gaji, kode_bagian)
VALUES (1, 'Id Duplikat', 'duplikat@contoh.test', 6000000, 'T');

SELECT '=== 3. Setelah mencoba duplikat ===' AS label;
SELECT id, nama, email FROM pegawai ORDER BY id;

-- -----------------------------------------------------------------------------
-- 4. CHECK dan DEFAULT
-- -----------------------------------------------------------------------------
-- CHECK (gaji >= 0) menolak nilai negatif. DEFAULT dipakai bila kolom tidak
-- disebut dalam INSERT. Ingat: CHECK tidak menolak NULL, jadi NOT NULL tetap
-- diperlukan agar gaji kosong tidak lolos.
INSERT OR IGNORE INTO pegawai (id, nama, email, gaji, kode_bagian)
VALUES (7, 'Gaji Negatif', 'negatif@contoh.test', -1000, 'T');

INSERT INTO pegawai (id, nama, email, kode_bagian)
VALUES (8, 'Gaji Default', 'default@contoh.test', 'P');

SELECT '=== 4. CHECK dan DEFAULT ===' AS label;
SELECT id, nama, gaji FROM pegawai ORDER BY id;

-- -----------------------------------------------------------------------------
-- 5. FOREIGN KEY
-- -----------------------------------------------------------------------------
-- kode_bagian harus merujuk ke bagian.kode yang sudah ada. Berbeda dari UNIQUE
-- atau CHECK, SQLite TIDAK memakai OR IGNORE untuk foreign key: pelanggarannya
-- selalu bersifat fatal. Untuk mendemonstrasikannya tanpa pesan error, kita
-- tunda pengecekan memakai `defer_foreign_keys`, lalu ROLLBACK sebelum COMMIT.
SELECT '=== 5. Percobaan kode asing di dalam transaksi ===' AS label;
BEGIN;
PRAGMA defer_foreign_keys = ON;
INSERT INTO pegawai (id, nama, email, gaji, kode_bagian)
VALUES (9, 'Bagian Unknown', 'unknown@contoh.test', 7000000, 'X');

SELECT id, nama, kode_bagian FROM pegawai ORDER BY id;

SELECT '=== 5. Baris yang melanggar foreign key ===' AS label;
PRAGMA foreign_key_check;

-- Karena transaksi dibatalkan, baris tersebut tidak pernah tersimpan dan tidak
-- ada pengecekan saat COMMIT. Kembalikan pengaturan ke semula setelah ROLLBACK.
ROLLBACK;
PRAGMA defer_foreign_keys = OFF;

SELECT '=== 5. Setelah ROLLBACK ===' AS label;
SELECT id, nama, kode_bagian FROM pegawai ORDER BY id;
PRAGMA foreign_key_check;

-- -----------------------------------------------------------------------------
-- 6. Ringkasan constraint
-- -----------------------------------------------------------------------------
-- Constraint dapat ditulisinline (seperti di atas) maupun sebagai klausa
-- tabel tersendiri. Semua berlaku otomatis saat INSERT/UPDATE.
SELECT '=== 6. Ringkasan ===' AS label;
SELECT 'PRIMARY KEY'     AS nama_constraint, 'kunci unik + tidak NULL' AS arti
UNION ALL SELECT 'NOT NULL',     'kolom wajib diisi'
UNION ALL SELECT 'UNIQUE',       'nilai tidak boleh sama (NULL boleh)'
UNION ALL SELECT 'CHECK',        'nilai harus memenuhi syarat'
UNION ALL SELECT 'DEFAULT',      'nilai pengganti bila kolom dihilangkan'
UNION ALL SELECT 'FOREIGN KEY',  'nilai harus ada di tabel induk'
ORDER BY nama_constraint;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Buat tabel `kota` dengan `kode` sebagai PRIMARY KEY dan `nama`
--               NOT NULL, lalu isi dengan tiga baris.
-- 2. [Mudah]    Tambahkan kolom `stok INTEGER NOT NULL DEFAULT 0 CHECK (stok >= 0)`
--               ke sebuah tabel baru, lalu INSERT tanpa menyebut `stok`.
-- 3. [Sedang]   Coba INSERT dua baris dengan email sama memakai `INSERT OR IGNORE`,
--               lalu tampilkan isi tabel untuk membuktikan baris kedua dibuang.
-- 4. [Sedang]   Aktifkan foreign key, lalu coba INSERT baris dengan kode induk
--               yang tidak ada di dalam transaksi dan batalkan dengan ROLLBACK.
--               Jelaskan mengapa `PRAGMA foreign_keys = ON` wajib dijalankan.
-- 5. [Tantangan] Ubah constraint CHECK menjadi `gaji BETWEEN 1000000 AND
--               20000000`, lalu uji tiga nilai (terlalu kecil, pas, terlalu
--               besar) dengan `INSERT OR IGNORE` dan tampilkan hasil akhirnya.
-- =============================================================================
