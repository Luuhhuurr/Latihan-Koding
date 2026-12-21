-- =============================================================================
-- MATERI 23 - NULL HANDLING
-- =============================================================================
--
-- PRASYARAT : materi 05 (WHERE) & 08 (agregasi)
-- ESTIMASI  : 35 menit
-- FILE      : 03_lanjutan/23_null_handling.sql
--
-- PETA BAGIAN:
--   1. NULL bukan string kosong dan bukan nol
--   2. IS NULL / IS NOT NULL
--   3. COALESCE sebagai nilai pengganti
--   4. NULLIF untuk mencegah pembagian nol
--   5. NULL dalam agregasi & ORDER BY
--   +  Latihan
--
-- CARA MENJALANKAN:
--   PowerShell: sqlite3 :memory: ".read 03_lanjutan/23_null_handling.sql"
--   bash      : sqlite3 :memory: < 03_lanjutan/23_null_handling.sql
--
-- CATATAN:
--   Perbandingan `= NULL` selalu menghasilkan NULL (bukan benar). Gunakan
--   `IS NULL`. Semua SELECT multi-baris diakhiri ORDER BY agar deterministik.
-- =============================================================================

.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. NULL
-- -----------------------------------------------------------------------------
SELECT '=== 1. NULL itu bukan nilai ===' AS label;
SELECT
  NULL = NULL          AS sama_dengan_null,
  NULL IS NULL         AS is_null,
  '' = NULL            AS string_vs_null,
  0 = NULL             AS nol_vs_null;

-- -----------------------------------------------------------------------------
-- Data contoh
-- -----------------------------------------------------------------------------
CREATE TABLE siswa (
  id INTEGER PRIMARY KEY,
  nama TEXT NOT NULL,
  nilai INTEGER,
  kota TEXT
);
INSERT INTO siswa (id, nama, nilai, kota) VALUES
  (1, 'Budi', 80, 'Bandung'),
  (2, 'Sari', NULL, 'Jakarta'),
  (3, 'Andi', 90, NULL),
  (4, 'Dewi', 0, 'Bandung');

-- -----------------------------------------------------------------------------
-- 2. IS NULL
-- -----------------------------------------------------------------------------
SELECT '=== 2. IS NULL ===' AS label;
SELECT id, nama, nilai, kota FROM siswa WHERE nilai IS NULL ORDER BY id;
SELECT id, nama, kota FROM siswa WHERE kota IS NOT NULL ORDER BY id;

-- -----------------------------------------------------------------------------
-- 3. COALESCE
-- -----------------------------------------------------------------------------
SELECT '=== 3. COALESCE ===' AS label;
SELECT
  id,
  nama,
  COALESCE(nilai, -1) AS nilai_aman,
  COALESCE(kota, 'tanpa kota') AS kota_aman
FROM siswa
ORDER BY id;

-- -----------------------------------------------------------------------------
-- 4. NULLIF
-- -----------------------------------------------------------------------------
SELECT '=== 4. NULLIF ===' AS label;
SELECT
  id,
  nama,
  nilai,
  100 * 1.0 / NULLIF(nilai, 0) AS pembagian_aman
FROM siswa
ORDER BY id;

-- -----------------------------------------------------------------------------
-- 5. Agregasi & urutan
-- -----------------------------------------------------------------------------
SELECT '=== 5. Agregasi & ORDER BY ===' AS label;
SELECT
  COUNT(*) AS total_baris,
  COUNT(nilai) AS nilai_terisi,
  AVG(nilai) AS rata_rata,
  SUM(nilai) AS total_nilai
FROM siswa;

SELECT id, nama, nilai FROM siswa ORDER BY nilai DESC, id ASC;
-- NULL muncul terakhir pada DESC di SQLite; urutan dijamin oleh id sebagai tie-break.
