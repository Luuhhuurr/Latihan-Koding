-- =============================================================================
-- MATERI 19 - CASE EXPRESSION
-- =============================================================================
--
-- PRASYARAT : materi 05 (WHERE), materi 09 (GROUP BY), materi 14 (CTE)
-- ESTIMASI  : 40 menit
-- FILE      : 03_lanjutan/19_case_expression.sql
--
-- PETA BAGIAN:
--   1. Data contoh
--   2. CASE sederhana: cocokkan nilai
--   3. CASE searched: uji kondisi
--   4. CASE di dalam agregasi
--   5. CASE untuk mengurutkan
--   6. Ringkasan & jebakan
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 03_lanjutan/19_case_expression.sql"
--   bash      : sqlite3 :memory: < 03_lanjutan/19_case_expression.sql
--
-- CATATAN:
--   CASE menghasilkan SATU nilai per baris, mirip IF/ELSE berantai. Ada dua
--   bentuk: `CASE kolom WHEN nilai THEN ...` (sederhana) dan
--   `CASE WHEN kondisi THEN ...` (searched, lebih fleksibel). CASE dievaluasi
--   dari atas: cabang pertama yang cocok menang. Semua SELECT multibar diakhiri
--   ORDER BY agar outputnya deterministik.
-- =============================================================================

-- Pengaturan tampilan klien sqlite3 (dot-command, bukan perintah SQL).
.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. Data contoh
-- -----------------------------------------------------------------------------
-- `kode_area` memakai kode pendek supaya CASE sederhana terlihat jelas. `total`
-- memuat rentang nilai supaya CASE searched bisa menguji beberapa kondisi.
CREATE TABLE pesanan (
  id        INTEGER PRIMARY KEY,
  sales     TEXT NOT NULL,
  kode_area TEXT NOT NULL,
  total     INTEGER NOT NULL
);

INSERT INTO pesanan (id, sales, kode_area, total) VALUES
  (1, 'Andi',  'J',  450000),
  (2, 'Budi',  'J', 1200000),
  (3, 'Siti',  'B',  800000),
  (4, 'Dewi',  'S',  250000),
  (5, 'Eko',   'B', 1500000),
  (6, 'Fajar', 'S',  950000),
  (7, 'Gita',  'X',  300000);

SELECT '=== 1. Data contoh ===' AS label;
SELECT id, sales, kode_area, total FROM pesanan ORDER BY id;

-- -----------------------------------------------------------------------------
-- 2. CASE sederhana: cocokkan nilai
-- -----------------------------------------------------------------------------
-- Bentuknya: CASE ekspresi WHEN nilai1 THEN hasil1 ... ELSE hasil_akhir END.
-- Kode 'X' tidak ada di daftar, jadi jatuh ke ELSE -> 'Lainnya'.
SELECT '=== 2. CASE sederhana ===' AS label;
SELECT id,
       sales,
       kode_area,
       CASE kode_area
         WHEN 'J' THEN 'Jakarta'
         WHEN 'B' THEN 'Bandung'
         WHEN 'S' THEN 'Surabaya'
         ELSE 'Lainnya'
       END AS area
FROM pesanan
ORDER BY id;

-- -----------------------------------------------------------------------------
-- 3. CASE searched: uji kondisi
-- -----------------------------------------------------------------------------
-- Bentuknya: CASE WHEN kondisi1 THEN hasil1 ... END. Cocok untuk rentang angka
-- karena kondisi bisa memakai <, >, BETWEEN, AND, atau OR. Urutan pemeriksaan
-- penting: syarat yang lebih spesifik ditaruh lebih dulu.
SELECT '=== 3. CASE searched ===' AS label;
SELECT id,
       sales,
       total,
       CASE
         WHEN total >= 1000000 THEN 'Besar'
         WHEN total >= 500000  THEN 'Sedang'
         ELSE 'Kecil'
       END AS kategori
FROM pesanan
ORDER BY id;

-- -----------------------------------------------------------------------------
-- 4. CASE di dalam agregasi
-- -----------------------------------------------------------------------------
-- CASE sering dipakai di dalam SUM/COUNT untuk "pivot": menjumlahkan baris
-- yang memenuhi kriteria tertentu tanpa mengubah jumlah baris hasil.
SELECT '=== 4. Agregasi bersyarat ===' AS label;
SELECT SUM(CASE WHEN total >= 1000000 THEN total ELSE 0 END) AS total_besar,
       SUM(CASE WHEN total >= 500000 AND total < 1000000
                THEN total ELSE 0 END)                        AS total_sedang,
       SUM(CASE WHEN total < 500000 THEN total ELSE 0 END)    AS total_kecil
FROM pesanan;

-- Untuk GROUP BY, bungkus CASE dengan CTE agar tidak mengulang ekspresi panjang.
SELECT '=== 4. Group by hasil CASE ===' AS label;
WITH ber_area AS (
  SELECT CASE kode_area
           WHEN 'J' THEN 'Jakarta'
           WHEN 'B' THEN 'Bandung'
           WHEN 'S' THEN 'Surabaya'
           ELSE 'Lainnya'
         END AS area,
         total
  FROM pesanan
)
SELECT area,
       COUNT(*)   AS jumlah_pesanan,
       SUM(total) AS total_penjualan
FROM ber_area
GROUP BY area
ORDER BY total_penjualan DESC, area;

-- -----------------------------------------------------------------------------
-- 5. CASE untuk mengurutkan
-- -----------------------------------------------------------------------------
-- ORDER BY juga bisa memakai CASE, berguna bila urutan abjad bukan yang diinginkan.
-- Di sini Jakarta didahulukan, lalu Bandung, Surabaya, baru sisanya.
SELECT '=== 5. Urutan khusus dengan CASE ===' AS label;
SELECT id, sales, kode_area, total
FROM pesanan
ORDER BY CASE kode_area
           WHEN 'J' THEN 1
           WHEN 'B' THEN 2
           WHEN 'S' THEN 3
           ELSE 4
         END,
         total DESC,
         id;

-- -----------------------------------------------------------------------------
-- 6. Ringkasan & jebakan
-- -----------------------------------------------------------------------------
-- ELSE bersifat opsional; tanpa ELSE, hasilnya NULL. Alias yang dibuat di SELECT
-- belum bisa dipakai di SELECT yang sama, jadi gunakan CTE bila ingin
-- memakai hasil CASE lagi.
SELECT '=== 6. Ringkasan ===' AS label;
SELECT 'CASE nilai WHEN ...' AS bentuk_1, 'cocokkan nilai pasti' AS kegunaan_1,
       'CASE WHEN kondisi ...' AS bentuk_2, 'uji rentang/syarat' AS kegunaan_2;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Tampilkan `id`, `sales`, dan kolom `area` dari kode_area dengan
--               CASE sederhana, diurutkan berdasarkan id.
-- 2. [Mudah]    Buat kolom `kriteria` memakai CASE searched: 'Mahal' bila total
--               >= 1000000, 'Murah' jika tidak. Urutkan berdasarkan id.
-- 3. [Sedang]   Hitung jumlah pesanan per kategori besar/sedang/kecil memakai
--               CTE + CASE, lalu GROUP BY dan ORDER BY kategori.
-- 4. [Sedang]   Urutkan pesanan dengan urutan area Surabaya, Jakarta, Bandung,
--               lainnya, lalu total terkecil lebih dulu.
-- 5. [Tantangan] Buat laporan per area yang menampilkan total penjualan, jumlah
--               pesanan, dan label 'Ramai' bila jumlah pesanan lebih dari satu.
--               Gunakan CTE untuk CASE, lalu ORDER BY total penjualan menurun
--               dengan area sebagai pengurut kedua.
-- =============================================================================
