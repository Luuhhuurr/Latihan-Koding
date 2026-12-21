-- =============================================================================
-- MATERI 09 - GROUP BY & HAVING
-- =============================================================================
--
-- PRASYARAT : materi 08 (Agregasi)
-- ESTIMASI  : 40 menit
-- FILE      : 01_dasar/09_group_having.sql
--
-- PETA BAGIAN:
--   1. GROUP BY mengelompokkan baris
--   2. HAVING menyaring hasil kelompok
--   3. Urutan eksekusi WHERE vs HAVING
--   4. GROUP BY beberapa kolom
--   5. ORDER BY pada hasil agregat
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 01_dasar/09_group_having.sql"
--   bash      : sqlite3 :memory: < 01_dasar/09_group_having.sql
--
-- CATATAN:
--   WHERE menyaring BARIS sebelum dikelompokkan; HAVING menyaring KELOMPOK
--   sesudah agregat dihitung. Karena itu HAVING bisa memakai fungsi agregat,
--   sedangkan WHERE tidak bisa.
--   Urutan logis: FROM -> WHERE -> GROUP BY -> HAVING -> SELECT -> ORDER BY.
-- =============================================================================

.headers on
.mode list
.separator " | "

CREATE TABLE transaksi (
  id INTEGER PRIMARY KEY,
  kota TEXT,
  produk TEXT,
  jumlah INTEGER,
  total REAL,
  tanggal TEXT
);
INSERT INTO transaksi (id, kota, produk, jumlah, total, tanggal) VALUES
  (1, 'Jakarta',  'Pensil',    10,  25000, '2024-01-05'),
  (2, 'Bandung', 'Buku',       4,  60000, '2024-01-06'),
  (3, 'Jakarta',  'Buku',       7, 105000, '2024-01-07'),
  (4, 'Surabaya', 'Pensil',    15,  37500, '2024-01-08'),
  (5, 'Bandung', 'Pensil',     8,  20000, '2024-01-09'),
  (6, 'Jakarta',  'Penggaris', 20, 100000, '2024-01-10');

-- -----------------------------------------------------------------------------
-- 1. GROUP BY
-- -----------------------------------------------------------------------------
-- GROUP BY menggabungkan baris yang memiliki nilai sama pada kolom kunci.
-- Fungsi agregat lalu dihitung sekali per kelompok, bukan untuk seluruh tabel.
SELECT '=== 1. GROUP BY kota ===' AS label;
SELECT
  kota,
  count(*) AS jumlah_transaksi,
  sum(total) AS pendapatan
FROM transaksi
GROUP BY kota
ORDER BY kota;

-- -----------------------------------------------------------------------------
-- 2. HAVING
-- -----------------------------------------------------------------------------
-- HAVING berlaku setelah GROUP BY, jadi bisa memakai `sum()`, `count()`, dll.
-- Di sini hanya kota dengan pendapatan minimal 60000 yang ditampilkan.
SELECT '=== 2. HAVING ===' AS label;
SELECT
  kota,
  sum(total) AS pendapatan
FROM transaksi
GROUP BY kota
HAVING sum(total) >= 60000
ORDER BY kota;

-- -----------------------------------------------------------------------------
-- 3. Urutan eksekusi
-- -----------------------------------------------------------------------------
-- WHERE membuang baris lebih dulu; baris yang lolos baru dikelompokkan.
-- Lalu HAVING membuang kelompok yang tidak memenuhi syarat.
SELECT '=== 3. WHERE lalu HAVING ===' AS label;
SELECT
  kota,
  count(*) AS jumlah_transaksi,
  sum(total) AS pendapatan
FROM transaksi
WHERE total >= 30000
GROUP BY kota
HAVING count(*) >= 1
ORDER BY pendapatan DESC;

-- -----------------------------------------------------------------------------
-- 4. GROUP BY beberapa kolom
-- -----------------------------------------------------------------------------
-- Beberapa kolom kunci dipisah koma. Kelompok terbentuk dari kombinasi nilainya.
SELECT '=== 4. GROUP BY dua kolom ===' AS label;
SELECT
  kota,
  produk,
  count(*) AS jumlah_transaksi,
  sum(jumlah) AS total_unit
FROM transaksi
GROUP BY kota, produk
ORDER BY kota, produk;

-- -----------------------------------------------------------------------------
-- 5. ORDER BY hasil agregat
-- -----------------------------------------------------------------------------
-- ORDER BY dijalankan paling akhir, jadi boleh memakai alias dari SELECT.
-- Ini cara standar membuat laporan "terbesar ke terkecil".
SELECT '=== 5. Urut menurut agregat ===' AS label;
SELECT
  produk,
  count(*) AS jumlah_transaksi,
  sum(total) AS pendapatan
FROM transaksi
GROUP BY produk
ORDER BY pendapatan DESC, produk;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Kelompokkan transaksi menurut produk dan hitung jumlah
--               transaksinya, urut menurut produk.
-- 2. [Mudah]    Kelompokkan menurut kota, lalu hitung total unit terjual per kota.
-- 3. [Sedang]   Tampilkan kota yang jumlah transaksinya minimal 2, urut menurut
--               kota.
-- 4. [Sedang]   Tampilkan produk dengan total pendapatan di atas 50000, urut
--               menurut pendapatan menurun.
-- 5. [Tantangan] Gabungkan WHERE tanggal >= '2024-01-07', GROUP BY kota, dan
--               HAVING sum(total) > 50000. Jelaskan apa yang berubah jika syarat
--               pindah dari WHERE ke HAVING.
-- =============================================================================
