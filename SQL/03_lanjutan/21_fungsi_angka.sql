-- =============================================================================
-- MATERI 21 - FUNGSI ANGKA
-- =============================================================================
--
-- PRASYARAT : materi 04 (SELECT kolom & alias), materi 08 (agregasi)
-- ESTIMASI  : 35 menit
-- FILE      : 03_lanjutan/21_fungsi_angka.sql
--
-- PETA BAGIAN:
--   1. Data contoh
--   2. round: pembulatan
--   3. abs: nilai mutlak
--   4. max/min skalar vs agregat
--   5. modulo & pembagian integer
--   6. Ringkasan
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 03_lanjutan/21_fungsi_angka.sql"
--   bash      : sqlite3 :memory: < 03_lanjutan/21_fungsi_angka.sql
--
-- CATATAN:
--   `max(a, b)` dengan DUA argumen adalah fungsi skalar (membandingkan dua nilai
--   per baris). `max(kolom)` dengan SATU argumen adalah fungsi agregat (satu nilai
--   untuk banyak baris). SQLite memotong hasil pembagian integer; pakai `1.0`
--   bila ingin hasil desimal. Semua SELECT multibar memakai ORDER BY.
-- =============================================================================

-- Pengaturan tampilan klien sqlite3 (dot-command, bukan perintah SQL).
.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. Data contoh
-- -----------------------------------------------------------------------------
-- `nilai` memuat desimal dan bilangan negatif, `harga`/`qty` dipakai untuk
-- pembagian dan modulo.
CREATE TABLE angka (
  id    INTEGER PRIMARY KEY,
  nilai REAL NOT NULL,
  harga INTEGER NOT NULL,
  qty   INTEGER NOT NULL
);

INSERT INTO angka (id, nilai, harga, qty) VALUES
  (1,   4.56789, 19999, 3),
  (2,   2.5,     12500, 4),
  (3,  -7.25,     8000, 2),
  (4,  10.0,       999, 1),
  (5,   0.005,   15000, 5);

SELECT '=== 1. Data contoh ===' AS label;
SELECT id, nilai, harga, qty FROM angka ORDER BY id;

-- -----------------------------------------------------------------------------
-- 2. round: pembulatan
-- -----------------------------------------------------------------------------
-- `round(x)` membulatkan ke bilangan bulat. `round(x, n)` membulatkan ke n
-- angka di belakang koma. n negatif membulatkan ke puluhan, ratusan, dst.
SELECT '=== 2. round ===' AS label;
SELECT id,
       nilai,
       round(nilai)    AS bulat,
       round(nilai, 2) AS dua_desimal,
       round(nilai, -1) AS ke_puluhan
FROM angka
ORDER BY id;

SELECT '=== 2. round dengan n negatif ===' AS label;
SELECT round(1234.56, -2) AS ke_ratusan,
       round(1250.0,  -2) AS ke_ratusan_lain;

-- -----------------------------------------------------------------------------
-- 3. abs: nilai mutlak
-- -----------------------------------------------------------------------------
-- `abs(x)` membuang tanda minus. Berguna untuk menghitung selisih tanpa
-- memperdulikan arahnya.
SELECT '=== 3. abs ===' AS label;
SELECT id, nilai, abs(nilai) AS mutlak FROM angka ORDER BY id;

-- -----------------------------------------------------------------------------
-- 4. max/min skalar vs agregat
-- -----------------------------------------------------------------------------
-- Dua argumen -> skalar, satu argumen -> agregat. Mencampur keduanya dalam satu
-- SELECT adalah hal yang umum dan sah di SQLite.
SELECT '=== 4. max/min skalar ===' AS label;
SELECT id,
       nilai,
       max(nilai, harga) AS lebih_besar,
       min(nilai, harga) AS lebih_kecil
FROM angka
ORDER BY id;

SELECT '=== 4. max/min agregat ===' AS label;
SELECT max(nilai) AS nilai_terbesar,
       min(nilai) AS nilai_terkecil,
       avg(nilai) AS rata_rata
FROM angka;

-- -----------------------------------------------------------------------------
-- 5. modulo & pembagian integer
-- -----------------------------------------------------------------------------
-- `%` memberi sisa pembagian. `/` pada dua bilangan INTEGER menghasilkan
-- bilangan bulang yang dipotong. Kalikan dengan 1.0 agar hasilnya desimal.
SELECT '=== 5. modulo & pembagian ===' AS label;
SELECT id,
       harga,
       qty,
       harga % qty               AS sisa,
       harga / qty               AS bagi_bulat,
       round(harga * 1.0 / qty, 2) AS bagi_desimal
FROM angka
ORDER BY id;

SELECT '=== 5. Contoh modulo ===' AS label;
SELECT 17 % 5 AS sisa_17_5,
       20 % 5 AS sisa_20_5,
       -17 / 5 AS bagi_negatif;

-- -----------------------------------------------------------------------------
-- 6. Ringkasan
-- -----------------------------------------------------------------------------
-- Fungsi angka bekerja per nilai. Untuk ringkasan banyak baris, pakai fungsi
-- agregat (COUNT/SUM/AVG/MIN/MAX) seperti di materi 08.
SELECT '=== 6. Ringkasan ===' AS label;
SELECT 'round(x, n)' AS fungsi, 'bulatkan ke n desimal' AS arti
UNION ALL SELECT 'abs(x)',     'nilai mutlak'
UNION ALL SELECT 'max(a,b)',  'terbesar dari dua nilai (skalar)'
UNION ALL SELECT 'min(a,b)',  'terkecil dari dua nilai (skalar)'
UNION ALL SELECT 'a % b',     'sisa pembagian'
UNION ALL SELECT 'a / b',     'bagi bulat bila keduanya INTEGER'
ORDER BY fungsi;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Tampilkan `id`, `nilai`, dan `round(nilai, 1)`, diurutkan id.
-- 2. [Mudah]    Tampilkan `id` dan `abs(nilai)` untuk semua baris, diurutkan
--               berdasarkan nilai mutlak menurun lalu id.
-- 3. [Sedang]   Hitung `max(nilai, qty)` dan `min(nilai, qty)` per baris, lalu
--              urutkan berdasarkan id.
-- 4. [Sedang]   Hitung harga per unit sebagai `harga * 1.0 / qty` dibulatkan
--               dua desimal, lalu urutkan berdasarkan harga per unit menurun.
-- 5. [Tantangan] Gabungkan agregat dan skalar: tampilkan `nilai_terbesar`,
--               `nilai_terkecil`, serta selisih keduanya dalam satu baris.
--               Lalu tampilkan per baris `id`, `nilai`, dan selisihnya terhadap
--               nilai terbesar (urutkan berdasarkan id).
-- =============================================================================
