-- =============================================================================
-- MATERI 08 - AGREGASI
-- =============================================================================
--
-- PRASYARAT : materi 05 (WHERE & operator)
-- ESTIMASI  : 30 menit
-- FILE      : 01_dasar/08_agregasi.sql
--
-- PETA BAGIAN:
--   1. COUNT menghitung baris
--   2. SUM menjumlahkan nilai
--   3. AVG rata-rata
--   4. MIN dan MAX
--   5. Agregasi bersama WHERE
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 01_dasar/08_agregasi.sql"
--   bash      : sqlite3 :memory: < 01_dasar/08_agregasi.sql
--
-- CATATAN:
--   Fungsi agregat merangkum BANYAK baris menjadi SATU nilai, jadi hasilnya
--   biasanya hanya satu baris dan tidak perlu ORDER BY.
--   COUNT(*) menghitung baris termasuk NULL, sedangkan COUNT(kolom) mengabaikan
--   NULL pada kolom tersebut.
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
-- 1. COUNT
-- -----------------------------------------------------------------------------
-- COUNT(*) menghitung jumlah baris. Alias dipakai supaya kolom hasil mudah dibaca.
SELECT '=== 1. COUNT ===' AS label;
SELECT count(*) AS jumlah_transaksi FROM transaksi;
SELECT count(DISTINCT kota) AS jumlah_kota FROM transaksi;

-- -----------------------------------------------------------------------------
-- 2. SUM
-- -----------------------------------------------------------------------------
-- SUM menambahkan semua nilai pada kolom numerik. Kolom teks tidak bisa dijumlah.
SELECT '=== 2. SUM ===' AS label;
SELECT
  sum(total) AS total_pendapatan,
  sum(jumlah) AS total_unit
FROM transaksi;

-- -----------------------------------------------------------------------------
-- 3. AVG
-- -----------------------------------------------------------------------------
-- AVG membagi jumlah nilai dengan banyaknya baris. `round()` membatasi desimal.
SELECT '=== 3. AVG ===' AS label;
SELECT
  avg(total) AS rata_rata_mentah,
  round(avg(total), 2) AS rata_rata_bulatan
FROM transaksi;

-- -----------------------------------------------------------------------------
-- 4. MIN dan MAX
-- -----------------------------------------------------------------------------
-- MIN mengambil nilai terkecil, MAX nilai terbesar. Berlaku untuk angka dan teks.
-- Untuk tanggal ISO, MIN adalah tanggal paling awal dan MAX paling akhir.
SELECT '=== 4. MIN & MAX ===' AS label;
SELECT
  min(total) AS transaksi_terkecil,
  max(total) AS transaksi_terbesar,
  min(tanggal) AS tanggal_pertama,
  max(tanggal) AS tanggal_terakhir
FROM transaksi;

-- -----------------------------------------------------------------------------
-- 5. Agregasi dengan WHERE
-- -----------------------------------------------------------------------------
-- WHERE menyaring baris lebih dulu, baru agregat dihitung dari baris yang lolos.
SELECT '=== 5. Agregasi + WHERE ===' AS label;
SELECT
  count(*) AS jumlah_transaksi,
  sum(total) AS pendapatan
FROM transaksi
WHERE kota = 'Jakarta';

SELECT '=== 5b. Rentang tanggal ===' AS label;
SELECT
  count(*) AS jumlah_transaksi,
  sum(jumlah) AS unit_terjual,
  round(avg(total), 2) AS rata_rata
FROM transaksi
WHERE tanggal BETWEEN '2024-01-05' AND '2024-01-08';

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Hitung jumlah seluruh transaksi dengan alias `total_baris`.
-- 2. [Mudah]    Tampilkan pendapatan tertinggi dan terendah dalam satu query.
-- 3. [Sedang]   Hitung total pendapatan hanya untuk produk 'Buku', lalu bulatkan
--               rata-ratanya menjadi 2 desimal.
-- 4. [Sedang]   Hitung jumlah transaksi dan total unit untuk tanggal setelah
--               '2024-01-07'.
-- 5. [Tantangan] Bandingkan `count(*)` dan `count(kolom)` pada tabel yang punya
--               satu baris dengan nilai NULL. Jelaskan kenapa hasilnya beda.
-- =============================================================================
