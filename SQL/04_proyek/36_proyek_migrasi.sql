-- =============================================================================
-- PROYEK 36 - MIGRASI SCHEMA & VERIFIKASI
-- =============================================================================
--
-- PRASYARAT : materi 03, 16, 18, 28
-- ESTIMASI  : 50 menit
-- FILE      : 04_proyek/36_proyek_migrasi.sql
--
-- PETA BAGIAN:
--   1. Tabel version
--   2. Migrasi v1
--   3. Migrasi v2 (ALTER TABLE)
--   4. Seed data
--   5. Verifikasi akhir
--   +  Latihan
--
-- CARA MENJALANKAN:
--   PowerShell: sqlite3 :memory: ".read 04_proyek/36_proyek_migrasi.sql"
--   bash      : sqlite3 :memory: < 04_proyek/36_proyek_migrasi.sql
--
-- CATATAN:
--   Pola ini dipakai aplikasi nyata: setiap perubahan schema dicatat versinya,
--   sehingga migrasi bisa dijalankan sekali saja dan dicek kembali.
-- =============================================================================

.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. Version
-- -----------------------------------------------------------------------------
SELECT '=== 1. Tabel schema_version ===' AS label;
CREATE TABLE schema_version (
  versi INTEGER PRIMARY KEY,
  nama TEXT NOT NULL,
  diterapkan TEXT NOT NULL
);
SELECT COUNT(*) AS versi_awal FROM schema_version;

-- -----------------------------------------------------------------------------
-- 2. Migrasi v1
-- -----------------------------------------------------------------------------
SELECT '=== 2. Migrasi v1 ===' AS label;
BEGIN;
CREATE TABLE produk (
  kode TEXT PRIMARY KEY,
  nama TEXT NOT NULL,
  harga INTEGER NOT NULL CHECK (harga > 0)
);
INSERT INTO schema_version VALUES (1, 'tabel produk', '2026-12-21');
COMMIT;
SELECT versi, nama FROM schema_version ORDER BY versi;

-- -----------------------------------------------------------------------------
-- 3. Migrasi v2
-- -----------------------------------------------------------------------------
SELECT '=== 3. Migrasi v2 ===' AS label;
BEGIN;
ALTER TABLE produk ADD COLUMN kategori TEXT NOT NULL DEFAULT 'umum';
ALTER TABLE produk ADD COLUMN stok INTEGER NOT NULL DEFAULT 0;
INSERT INTO schema_version VALUES (2, 'kategori & stok', '2026-12-21');
COMMIT;
SELECT name FROM pragma_table_info('produk') ORDER BY name;

-- -----------------------------------------------------------------------------
-- 4. Seed
-- -----------------------------------------------------------------------------
SELECT '=== 4. Seed ===' AS label;
INSERT INTO produk (kode, nama, harga, kategori, stok) VALUES
  ('P01', 'Oli', 45000, 'otomotif', 12),
  ('A01', 'Aki', 380000, 'otomotif', 3),
  ('K01', 'Kertas', 35000, 'kantor', 20);
SELECT kode, nama, kategori, stok FROM produk ORDER BY kode;

-- -----------------------------------------------------------------------------
-- 5. Verifikasi
-- -----------------------------------------------------------------------------
SELECT '=== 5. Verifikasi ===' AS label;
SELECT MAX(versi) AS versi_terakhir FROM schema_version;
SELECT
  COUNT(*) AS total_produk,
  SUM(stok) AS total_stok,
  SUM(harga * stok) AS total_nilai
FROM produk;
SELECT kategori, COUNT(*) AS jumlah FROM produk GROUP BY kategori ORDER BY kategori;

-- Idempotensi: migrasi yang sudah diterapkan tidak dijalankan lagi.
SELECT '=== 5b. Cek idempoten ===' AS label;
SELECT CASE WHEN EXISTS (SELECT 1 FROM schema_version WHERE versi = 2)
  THEN 'v2 sudah diterapkan, dilewati'
  ELSE 'v2 perlu dijalankan' END AS status;

-- =============================================================================
-- LATIHAN
-- =============================================================================
-- 1. [Mudah]    Tambah versi 3 untuk kolom `berat`.
-- 2. [Mudah]    Tampilkan daftar migrasi yang sudah diterapkan.
-- 3. [Sedang]   Tambah tabel `migrasi_log` untuk mencatat waktu tiap langkah.
-- 4. [Sedang]   Buat query yang menolak duplikat versi.
-- 5. [Tantangan] Tulis migrasi v4 yang memindahkan data ke tabel baru tanpa
--               kehilangan foreign key.
-- =============================================================================
