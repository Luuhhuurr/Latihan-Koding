-- =============================================================================
-- MATERI 25 - RECURSIVE CTE
-- =============================================================================
--
-- PRASYARAT : materi 14 (CTE)
-- ESTIMASI  : 40 menit
-- FILE      : 03_lanjutan/25_recursive_cte.sql
--
-- PETA BAGIAN:
--   1. Struktur WITH RECURSIVE
--   2. Membuat deret angka
--   3. Hierarki pohon (self-join)
--   4. Menjaga agar rekursi berhenti
--   5. Tanggal berurutan
--   +  Latihan
--
-- CARA MENJALANKAN:
--   PowerShell: sqlite3 :memory: ".read 03_lanjutan/25_recursive_cte.sql"
--   bash      : sqlite3 :memory: < 03_lanjutan/25_recursive_cte.sql
--
-- CATATAN:
--   Recursive CTE punya dua bagian: anchor (baris awal) dan recursive
--   (baris berikutnya), digabung UNION ALL. Tanpa kondisi berhenti, query
--   akan berjalan tanpa batas.
-- =============================================================================

.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1 & 2. Deret angka
-- -----------------------------------------------------------------------------
SELECT '=== 1. Deret 1 sampai 10 ===' AS label;
WITH RECURSIVE deret(n) AS (
  SELECT 1
  UNION ALL
  SELECT n + 1 FROM deret WHERE n < 10
)
SELECT n FROM deret ORDER BY n;

-- -----------------------------------------------------------------------------
-- 3. Hierarki
-- -----------------------------------------------------------------------------
CREATE TABLE karyawan (
  id INTEGER PRIMARY KEY,
  nama TEXT NOT NULL,
  atasan_id INTEGER
);
INSERT INTO karyawan (id, nama, atasan_id) VALUES
  (1, 'Direktur', NULL),
  (2, 'Manajer A', 1),
  (3, 'Manajer B', 1),
  (4, 'Staf A1', 2),
  (5, 'Staf A2', 2),
  (6, 'Staf B1', 3);

SELECT '=== 2. Hierarki dengan level ===' AS label;
WITH RECURSIVE pohon(id, nama, atasan_id, level) AS (
  SELECT id, nama, atasan_id, 0 FROM karyawan WHERE atasan_id IS NULL
  UNION ALL
  SELECT k.id, k.nama, k.atasan_id, p.level + 1
  FROM karyawan k JOIN pohon p ON k.atasan_id = p.id
)
SELECT
  printf('%*s%s', level * 2, '', nama) AS indentasi,
  level,
  id
FROM pohon
ORDER BY level, id;

-- -----------------------------------------------------------------------------
-- 4. Jalur atasan
-- -----------------------------------------------------------------------------
SELECT '=== 3. Jalur dari staf ke direktur ===' AS label;
WITH RECURSIVE jalur(id, nama, atasan_id) AS (
  SELECT id, nama, atasan_id FROM karyawan WHERE id = 5
  UNION ALL
  SELECT k.id, k.nama, k.atasan_id
  FROM karyawan k JOIN jalur j ON k.id = j.atasan_id
)
SELECT id, nama FROM jalur ORDER BY id DESC;

-- -----------------------------------------------------------------------------
-- 5. Tanggal berurutan
-- -----------------------------------------------------------------------------
SELECT '=== 4. Lima hari pertama bulan ===' AS label;
WITH RECURSIVE tanggal(d) AS (
  SELECT date('2026-12-01')
  UNION ALL
  SELECT date(d, '+1 day') FROM tanggal WHERE d < date('2026-12-05')
)
SELECT d, strftime('%w', d) AS hari_ke FROM tanggal ORDER BY d;
