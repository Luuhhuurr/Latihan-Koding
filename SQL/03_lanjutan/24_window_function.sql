-- =============================================================================
-- MATERI 24 - WINDOW FUNCTION
-- =============================================================================
--
-- PRASYARAT : materi 09 (GROUP BY) & 14 (CTE)
-- ESTIMASI  : 45 menit
-- FILE      : 03_lanjutan/24_window_function.sql
--
-- PETA BAGIAN:
--   1. Window vs GROUP BY
--   2. ROW_NUMBER, RANK, DENSE_RANK
--   3. PARTITION BY
--   4. LAG & LEAD
--   5. Frame ROWS
--   +  Latihan
--
-- CARA MENJALANKAN:
--   PowerShell: sqlite3 :memory: ".read 03_lanjutan/24_window_function.sql"
--   bash      : sqlite3 :memory: < 03_lanjutan/24_window_function.sql
--
-- CATATAN:
--   Window function tidak menggabungkan baris seperti GROUP BY. Setiap baris
--   tetap ada, tapi mendapat kolom tambahan dari "jendela" di sekitarnya.
--   Semua output diurutkan secara eksplisit.
-- =============================================================================

.headers on
.mode list
.separator " | "

CREATE TABLE penjualan (
  id INTEGER PRIMARY KEY,
  wilayah TEXT NOT NULL,
  produk TEXT NOT NULL,
  jumlah INTEGER NOT NULL
);
INSERT INTO penjualan (id, wilayah, produk, jumlah) VALUES
  (1, 'Barat', 'Pensil', 10),
  (2, 'Barat', 'Buku', 20),
  (3, 'Barat', 'Penggaris', 10),
  (4, 'Timur', 'Pensil', 15),
  (5, 'Timur', 'Buku', 25),
  (6, 'Timur', 'Penggaris', 15);

-- -----------------------------------------------------------------------------
-- 1. Window vs GROUP BY
-- -----------------------------------------------------------------------------
SELECT '=== 1. GROUP BY menggabungkan baris ===' AS label;
SELECT wilayah, SUM(jumlah) AS total FROM penjualan GROUP BY wilayah ORDER BY wilayah;

SELECT '=== 1b. Window tetap mempertahankan baris ===' AS label;
SELECT
  id, wilayah, produk, jumlah,
  SUM(jumlah) OVER (PARTITION BY wilayah) AS total_wilayah
FROM penjualan
ORDER BY id;

-- -----------------------------------------------------------------------------
-- 2. Peringkat
-- -----------------------------------------------------------------------------
SELECT '=== 2. ROW_NUMBER / RANK / DENSE_RANK ===' AS label;
SELECT
  id, produk, jumlah,
  ROW_NUMBER() OVER (ORDER BY jumlah DESC, id) AS rownum,
  RANK()       OVER (ORDER BY jumlah DESC) AS ranking,
  DENSE_RANK() OVER (ORDER BY jumlah DESC) AS ranking_rapat
FROM penjualan
ORDER BY id;

-- -----------------------------------------------------------------------------
-- 3. PARTITION BY
-- -----------------------------------------------------------------------------
SELECT '=== 3. Peringkat per wilayah ===' AS label;
SELECT
  wilayah, produk, jumlah,
  ROW_NUMBER() OVER (PARTITION BY wilayah ORDER BY jumlah DESC, id) AS urut
FROM penjualan
ORDER BY wilayah, urut;

-- -----------------------------------------------------------------------------
-- 4. LAG & LEAD
-- -----------------------------------------------------------------------------
SELECT '=== 4. LAG / LEAD ===' AS label;
SELECT
  id, wilayah, jumlah,
  LAG(jumlah)  OVER (PARTITION BY wilayah ORDER BY id) AS sebelumnya,
  LEAD(jumlah) OVER (PARTITION BY wilayah ORDER BY id) AS berikutnya
FROM penjualan
ORDER BY id;

-- -----------------------------------------------------------------------------
-- 5. Frame
-- -----------------------------------------------------------------------------
SELECT '=== 5. Running total ===' AS label;
SELECT
  id, wilayah, jumlah,
  SUM(jumlah) OVER (
    PARTITION BY wilayah
    ORDER BY id
    ROWS BETWEEN UNBOUNDED PRECEDING AND CURRENT ROW
  ) AS berjalan
FROM penjualan
ORDER BY id;
