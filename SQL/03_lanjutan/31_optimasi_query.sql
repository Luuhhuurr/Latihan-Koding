-- =============================================================================
-- MATERI 31 - OPTIMASI QUERY
-- =============================================================================
--
-- PRASYARAT : materi 17 (index & EXPLAIN)
-- ESTIMASI  : 40 menit
-- FILE      : 03_lanjutan/31_optimasi_query.sql
--
-- PETA BAGIAN:
--   1. Membaca EXPLAIN QUERY PLAN
--   2. SCAN vs SEARCH
--   3. Covering index
--   4. ANALYZE
--   5. Kapan index tidak dipakai
--   +  Latihan
--
-- CARA MENJALANKAN:
--   PowerShell: sqlite3 :memory: ".read 03_lanjutan/31_optimasi_query.sql"
--   bash      : sqlite3 :memory: < 03_lanjutan/31_optimasi_query.sql
--
-- CATATAN:
--   Output EXPLAIN berupa teks rencana, bukan baris data. Yang perlu dicari
--   adalah kata SEARCH (memakai index) menggantikan SCAN (baca seluruh tabel).
-- =============================================================================

.headers on
.mode list
.separator " | "

CREATE TABLE pelanggan (
  id INTEGER PRIMARY KEY,
  nama TEXT NOT NULL,
  kota TEXT NOT NULL,
  poin INTEGER NOT NULL
);
INSERT INTO pelanggan (id, nama, kota, poin) VALUES
  (1, 'Budi', 'Bandung', 10),
  (2, 'Sari', 'Jakarta', 30),
  (3, 'Andi', 'Bandung', 20),
  (4, 'Dewi', 'Surabaya', 40),
  (5, 'Rudi', 'Jakarta', 15);

-- -----------------------------------------------------------------------------
-- 1 & 2. Sebelum dan sesudah index
-- -----------------------------------------------------------------------------
SELECT '=== 1. Tanpa index: SCAN ===' AS label;
EXPLAIN QUERY PLAN SELECT id, nama FROM pelanggan WHERE kota = 'Bandung' ORDER BY id;

SELECT '=== 2. Dengan index: SEARCH ===' AS label;
CREATE INDEX idx_kota ON pelanggan(kota);
EXPLAIN QUERY PLAN SELECT id, nama FROM pelanggan WHERE kota = 'Bandung' ORDER BY id;
SELECT id, nama FROM pelanggan WHERE kota = 'Bandung' ORDER BY id;

-- -----------------------------------------------------------------------------
-- 3. Covering index
-- -----------------------------------------------------------------------------
SELECT '=== 3. Covering index ===' AS label;
CREATE INDEX idx_kota_poin ON pelanggan(kota, poin);
EXPLAIN QUERY PLAN SELECT kota, poin FROM pelanggan WHERE kota = 'Jakarta' ORDER BY poin;
SELECT kota, poin FROM pelanggan WHERE kota = 'Jakarta' ORDER BY poin;

-- -----------------------------------------------------------------------------
-- 4. ANALYZE
-- -----------------------------------------------------------------------------
SELECT '=== 4. ANALYZE ===' AS label;
ANALYZE;
SELECT tbl, idx FROM sqlite_stat1 ORDER BY tbl, idx;
EXPLAIN QUERY PLAN SELECT * FROM pelanggan WHERE poin > 15 ORDER BY id;

-- -----------------------------------------------------------------------------
-- 5. Kapan index tidak membantu
-- -----------------------------------------------------------------------------
SELECT '=== 5. Index tidak dipakai ===' AS label;
-- Fungsi pada kolom membatalkan index.
EXPLAIN QUERY PLAN SELECT id FROM pelanggan WHERE upper(kota) = 'BANDUNG' ORDER BY id;
-- LIKE dengan wildcard di awal juga biasanya tidak memakai index.
EXPLAIN QUERY PLAN SELECT id FROM pelanggan WHERE kota LIKE '%ung' ORDER BY id;

SELECT '=== Ringkasan ===' AS label;
SELECT 'SCAN = baca semua baris' AS catatan
UNION ALL SELECT 'SEARCH = pakai index'
UNION ALL SELECT 'covering index = index saja, tanpa baca tabel'
ORDER BY catatan;
