-- =============================================================================
-- PROYEK 35 - ANALITIK PENJUALAN
-- =============================================================================
--
-- PRASYARAT : materi 14 (CTE), 24 (window function), 22 (tanggal)
-- ESTIMASI  : 50 menit
-- FILE      : 04_proyek/35_proyek_analitik.sql
--
-- PETA BAGIAN:
--   1. Schema & data tetap
--   2. CTE ringkasan per produk
--   3. Peringkat & kontribusi
--   4. Laporan bulanan
--   5. Verifikasi akhir
--   +  Latihan
--
-- CARA MENJALANKAN:
--   PowerShell: sqlite3 :memory: ".read 04_proyek/35_proyek_analitik.sql"
--   bash      : sqlite3 :memory: < 04_proyek/35_proyek_analitik.sql
--
-- CATATAN:
--   Semua tanggal memakai nilai tetap agar output identik. Setiap SELECT
--   multi-baris diakhiri ORDER BY.
-- =============================================================================

.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. Data
-- -----------------------------------------------------------------------------
SELECT '=== 1. Data penjualan ===' AS label;
CREATE TABLE penjualan (
  id INTEGER PRIMARY KEY,
  tanggal TEXT NOT NULL,
  wilayah TEXT NOT NULL,
  produk TEXT NOT NULL,
  jumlah INTEGER NOT NULL,
  harga INTEGER NOT NULL
);
INSERT INTO penjualan (tanggal, wilayah, produk, jumlah, harga) VALUES
  ('2026-11-03', 'Barat', 'Pensil', 10, 5000),
  ('2026-11-05', 'Timur', 'Buku', 4, 25000),
  ('2026-11-12', 'Barat', 'Buku', 6, 25000),
  ('2026-12-02', 'Timur', 'Pensil', 20, 5000),
  ('2026-12-04', 'Barat', 'Penggaris', 15, 10000),
  ('2026-12-10', 'Timur', 'Buku', 8, 25000);
SELECT id, tanggal, wilayah, produk, jumlah FROM penjualan ORDER BY id;

-- -----------------------------------------------------------------------------
-- 2. CTE ringkasan
-- -----------------------------------------------------------------------------
SELECT '=== 2. Ringkasan per produk ===' AS label;
WITH ringkasan AS (
  SELECT produk, SUM(jumlah) AS unit, SUM(jumlah * harga) AS pendapatan
  FROM penjualan
  GROUP BY produk
)
SELECT produk, unit, pendapatan FROM ringkasan ORDER BY pendapatan DESC, produk;

-- -----------------------------------------------------------------------------
-- 3. Peringkat & kontribusi
-- -----------------------------------------------------------------------------
SELECT '=== 3. Peringkat pendapatan ===' AS label;
WITH ringkasan AS (
  SELECT produk, SUM(jumlah * harga) AS pendapatan
  FROM penjualan GROUP BY produk
),
total AS (
  SELECT SUM(pendapatan) AS seluruh FROM ringkasan
)
SELECT
  r.produk,
  r.pendapatan,
  ROUND(100.0 * r.pendapatan / t.seluruh, 2) AS persentase,
  RANK() OVER (ORDER BY r.pendapatan DESC) AS peringkat
FROM ringkasan r CROSS JOIN total t
ORDER BY peringkat, r.produk;

-- -----------------------------------------------------------------------------
-- 4. Bulanan
-- -----------------------------------------------------------------------------
SELECT '=== 4. Laporan bulanan ===' AS label;
WITH bulanan AS (
  SELECT strftime('%Y-%m', tanggal) AS bulan, SUM(jumlah * harga) AS pendapatan
  FROM penjualan GROUP BY strftime('%Y-%m', tanggal)
)
SELECT
  bulan,
  pendapatan,
  LAG(pendapatan) OVER (ORDER BY bulan) AS bulan_lalu
FROM bulanan
ORDER BY bulan;

-- -----------------------------------------------------------------------------
-- 5. Verifikasi
-- -----------------------------------------------------------------------------
SELECT '=== 5. Verifikasi ===' AS label;
SELECT
  COUNT(*) AS transaksi,
  SUM(jumlah) AS total_unit,
  SUM(jumlah * harga) AS total_pendapatan
FROM penjualan;

-- =============================================================================
-- LATIHAN
-- =============================================================================
-- 1. [Mudah]    Tampilkan penjualan wilayah Timur saja.
-- 2. [Mudah]    Tambah kolom `diskon` dan hitung pendapatan bersih.
-- 3. [Sedang]   Buat laporan per wilayah dengan RANK().
-- 4. [Sedang]   Tambah CTE untuk produk dengan pendapatan di atas rata-rata.
-- 5. [Tantangan] Buat laporan pertumbuhan antar-bulan dengan LAG.
-- =============================================================================
