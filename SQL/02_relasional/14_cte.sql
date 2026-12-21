-- =============================================================================
-- MATERI 14 - COMMON TABLE EXPRESSION (CTE)
-- =============================================================================
--
-- PRASYARAT : materi 11 (INNER JOIN), materi 13 (subquery)
-- ESTIMASI  : 45 menit
-- FILE      : 02_relasional/14_cte.sql
--
-- PETA BAGIAN:
--   1. Data contoh: tabel pegawai
--   2. CTE pertama dengan WITH
--   3. CTE dipakai berkali-kali
--   4. Rantai beberapa CTE
--   5. CTE vs subquery di FROM
--   6. Ringkasan & jebakan
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 02_relasional/14_cte.sql"
--   bash      : sqlite3 :memory: < 02_relasional/14_cte.sql
--
-- CATATAN:
--   CTE (Common Table Expression) adalah "named subquery": diberi nama dengan
--   WITH, lalu dipakai dalam SATU perintah SQL berikutnya. CTE tidak disimpan
--   di database dan hilang setelah perintah selesai. Semua SELECT multibar di
--   bawah memakai ORDER BY supaya hasilnya deterministik.
-- =============================================================================

-- Pengaturan tampilan klien sqlite3 (dot-command, bukan perintah SQL).
.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. Data contoh: tabel pegawai
-- -----------------------------------------------------------------------------
-- Setiap file berdiri sendiri dan memakai database :memory:, jadi tabel harus
-- dibuat ulang di sini. Tidak ada file database yang ditulis ke repo.
CREATE TABLE pegawai (
  id      INTEGER PRIMARY KEY,
  nama    TEXT NOT NULL,
  bagian  TEXT NOT NULL,
  gaji    INTEGER NOT NULL,
  kota    TEXT NOT NULL
);

INSERT INTO pegawai (id, nama, bagian, gaji, kota) VALUES
  (1, 'Andi',  'Teknik',     9000000, 'Jakarta'),
  (2, 'Budi',  'Teknik',     7500000, 'Bandung'),
  (3, 'Siti',  'Teknik',    10500000, 'Jakarta'),
  (4, 'Dewi',  'Penjualan',  6800000, 'Surabaya'),
  (5, 'Eko',   'Penjualan',  8200000, 'Jakarta'),
  (6, 'Fajar', 'Penjualan',  7200000, 'Bandung'),
  (7, 'Gita',  'HRD',        6500000, 'Surabaya'),
  (8, 'Hani',  'HRD',        7800000, 'Jakarta');

SELECT '=== 1. Data contoh: tabel pegawai ===' AS label;
SELECT id, nama, bagian, gaji, kota FROM pegawai ORDER BY id;

-- -----------------------------------------------------------------------------
-- 2. CTE pertama dengan WITH
-- -----------------------------------------------------------------------------
-- Bentuk dasar: WITH nama AS (SELECT ...) SELECT ... FROM nama;
-- `gaji_tinggi` hanya berisi baris yang memenuhi syarat, seolah-olah tabel
-- sementara. Perhatikan bahwa CTE diikuti langsung oleh SELECT utama.
SELECT '=== 2. CTE pertama dengan WITH ===' AS label;
WITH gaji_tinggi AS (
  SELECT id, nama, bagian, gaji
  FROM pegawai
  WHERE gaji >= 8000000
)
SELECT id, nama, bagian, gaji
FROM gaji_tinggi
ORDER BY gaji DESC, id;

-- -----------------------------------------------------------------------------
-- 3. CTE dipakai berkali-kali
-- -----------------------------------------------------------------------------
-- Keunggulan utama CTE: bisa dirujuk lebih dari sekali dalam satu perintah.
-- Di sini `ringkasan` dipakai dua kali: sekadar untuk membentuk `rata_semua`,
-- dan sekali lagi di SELECT utama. Tanpa CTE, query harus ditulis berulang.
SELECT '=== 3. CTE dipakai berkali-kali ===' AS label;
WITH ringkasan AS (
  SELECT bagian,
         COUNT(*)  AS jumlah_orang,
         AVG(gaji) AS rata_gaji
  FROM pegawai
  GROUP BY bagian
),
rata_semua AS (
  SELECT AVG(rata_gaji) AS rata_dari_bagian FROM ringkasan
)
SELECT r.bagian, r.jumlah_orang, r.rata_gaji, s.rata_dari_bagian
FROM ringkasan r
CROSS JOIN rata_semua s
ORDER BY r.rata_gaji DESC, r.bagian;

-- -----------------------------------------------------------------------------
-- 4. Rantai beberapa CTE
-- -----------------------------------------------------------------------------
-- Beberapa CTE ditulis dipisah koma. CTE yang ditulis belakangan boleh memakai
-- CTE sebelumnya, tetapi tidak bisa memakai CTE yang ditulis sesudahnya.
SELECT '=== 4. Rantai beberapa CTE ===' AS label;
WITH batas AS (
  SELECT 8000000 AS ambang
),
layak AS (
  SELECT p.id, p.nama, p.bagian, p.gaji
  FROM pegawai p
  CROSS JOIN batas b
  WHERE p.gaji > b.ambang
),
jumlah AS (
  SELECT COUNT(*) AS total_layak FROM layak
)
SELECT l.id, l.nama, l.bagian, l.gaji, j.total_layak
FROM layak l
CROSS JOIN jumlah j
ORDER BY l.gaji DESC, l.id;

-- -----------------------------------------------------------------------------
-- 5. CTE vs subquery di FROM
-- -----------------------------------------------------------------------------
-- Subquery di FROM harus ditulis di dalam kurung dan diberi alias. Hasilnya
-- sama dengan CTE, tetapi CTE lebih mudah dibaca dan bisa dipakai ulang.
SELECT '=== 5. Versi subquery di FROM ===' AS label;
SELECT v.bagian, v.jumlah_orang
FROM (
  SELECT bagian, COUNT(*) AS jumlah_orang
  FROM pegawai
  GROUP BY bagian
) AS v
ORDER BY v.jumlah_orang DESC, v.bagian;

SELECT '=== 5. Versi CTE ===' AS label;
WITH v AS (
  SELECT bagian, COUNT(*) AS jumlah_orang
  FROM pegawai
  GROUP BY bagian
)
SELECT bagian, jumlah_orang
FROM v
ORDER BY jumlah_orang DESC, bagian;

-- -----------------------------------------------------------------------------
-- 6. Ringkasan & jebakan
-- -----------------------------------------------------------------------------
-- CTE hanya berlaku untuk perintah SQL langsung setelahnya. Ingin dipakai di
-- perintah lain? Harus ditulis ulang atau dibuat VIEW (materi 18). Bentuk
-- khusus WITH RECURSIVE dibahas di materi 25.
SELECT '=== 6. Ringkasan ===' AS label;
SELECT 'WITH nama AS (SELECT ...)' AS sintaks,
       'satu perintah SQL'         AS masa_hidup,
       'bisa dirujuk ulang'        AS kelebihan,
       '25_recursive_cte.sql'      AS lanjutan;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Buat CTE bernama `bagian_teknik` yang mengambil pegawai bagian
--               'Teknik', lalu tampilkan `nama` dan `gaji` diurutkan dari gaji
--               terbesar (tambahkan `id` sebagai pengurut kedua).
-- 2. [Mudah]    Tambahkan CTE `rata_teknik` yang menghitung rata-rata gaji dari
--               CTE tersebut, lalu tampilkan bersisian dengan setiap baris.
-- 3. [Sedang]   Tulis ulang query versi subquery di bagian 5 sebagai CTE, lalu
--               tambahkan kolom `rata_gaji` dari CTE lain.
-- 4. [Sedang]   Buat dua CTE: `mahal` (gaji > 8000000) dan `murah` (gaji <=
--               8000000). Gabungkan keduanya dengan UNION ALL dan kolom
--               `kelompok`, lalu urutkan agar outputnya tetap sama.
-- 5. [Tantangan] Rangkai tiga CTE: `per_bagian` (rata-rata gaji per bagian),
--               `selisih` (gaji dikurangi rata-rata bagiannya), dan
--               `terdekat` (urutan berdasarkan ABS(selisih)). Tampilkan `id`,
--               `nama`, `bagian`, `selisih` dengan ORDER BY bagian, selisih DESC,
--               id.
-- =============================================================================
