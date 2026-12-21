-- =============================================================================
-- PROYEK 33 - SCHEMA & CRUD TO-DO
-- =============================================================================
--
-- PRASYARAT : materi 03, 04, 07, 08
-- ESTIMASI  : 45 menit
-- FILE      : 04_proyek/33_proyek_todo.sql
--
-- PETA BAGIAN:
--   1. Schema & constraint
--   2. INSERT (create)
--   3. SELECT (read)
--   4. UPDATE & DELETE
--   5. Verifikasi akhir
--   +  Latihan
--
-- CARA MENJALANKAN:
--   PowerShell: sqlite3 :memory: ".read 04_proyek/33_proyek_todo.sql"
--   bash      : sqlite3 :memory: < 04_proyek/33_proyek_todo.sql
--
-- CATATAN:
--   Semua tabel dibuat di :memory:. Tidak ada berkas database yang dibuat.
-- =============================================================================

.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. Schema
-- -----------------------------------------------------------------------------
SELECT '=== 1. Schema ===' AS label;
CREATE TABLE todo (
  id INTEGER PRIMARY KEY,
  judul TEXT NOT NULL CHECK (length(trim(judul)) > 0),
  selesai INTEGER NOT NULL DEFAULT 0 CHECK (selesai IN (0, 1)),
  dibuat TEXT NOT NULL DEFAULT '2026-12-21'
);
SELECT name FROM sqlite_master WHERE type = 'table' ORDER BY name;

-- -----------------------------------------------------------------------------
-- 2. Create
-- -----------------------------------------------------------------------------
SELECT '=== 2. INSERT ===' AS label;
INSERT INTO todo (judul) VALUES
  ('Belajar SQL'),
  ('Buat laporan'),
  ('Uji transaksi');
SELECT changes() AS baris_ditambah;

-- -----------------------------------------------------------------------------
-- 3. Read
-- -----------------------------------------------------------------------------
SELECT '=== 3. SELECT semua ===' AS label;
SELECT id, judul, CASE selesai WHEN 1 THEN 'x' ELSE ' ' END AS status
FROM todo ORDER BY id;

SELECT '=== 3b. Yang belum selesai ===' AS label;
SELECT id, judul FROM todo WHERE selesai = 0 ORDER BY id;

-- -----------------------------------------------------------------------------
-- 4. Update & delete
-- -----------------------------------------------------------------------------
SELECT '=== 4. UPDATE ===' AS label;
UPDATE todo SET selesai = 1 WHERE id = 1;
SELECT changes() AS baris_diubah;

SELECT '=== 4b. DELETE ===' AS label;
DELETE FROM todo WHERE id = 3;
SELECT changes() AS baris_dihapus;

SELECT '=== 4c. Constraint menolak judul kosong ===' AS label;
INSERT OR IGNORE INTO todo (judul) VALUES ('   ');
SELECT COUNT(*) AS jumlah_setelah_validasi FROM todo;

-- -----------------------------------------------------------------------------
-- 5. Verifikasi
-- -----------------------------------------------------------------------------
SELECT '=== 5. Verifikasi akhir ===' AS label;
SELECT
  COUNT(*) AS total,
  SUM(selesai) AS selesai,
  COUNT(*) - SUM(selesai) AS belum
FROM todo;
SELECT id, judul, selesai FROM todo ORDER BY id;

-- =============================================================================
-- LATIHAN
-- =============================================================================
-- 1. [Mudah]    Tambah prioritas ('rendah'/'tinggi') pada schema.
-- 2. [Mudah]    Tampilkan tugas yang selesai saja.
-- 3. [Sedang]   Tambah kolom `tenggat` dengan CHECK tanggal ISO.
-- 4. [Sedang]   Buat view `todo_aktif` yang menyembunyikan tugas selesai.
-- 5. [Tantangan] Buat trigger yang menolak DELETE pada tugas selesai.
-- =============================================================================
