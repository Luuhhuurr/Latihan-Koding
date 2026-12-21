-- =============================================================================
-- MATERI 13 - SUBQUERY
-- =============================================================================
--
-- PRASYARAT : materi 12 (OUTER JOIN)
-- ESTIMASI  : 40 menit
-- FILE      : 02_relasional/13_subquery.sql
--
-- PETA BAGIAN:
--   1. Subquery scalar
--   2. Subquery dengan IN
--   3. Subquery dengan NOT IN
--   4. Subquery dengan EXISTS
--   5. Correlated subquery
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 02_relasional/13_subquery.sql"
--   bash      : sqlite3 :memory: < 02_relasional/13_subquery.sql
--
-- CATATAN:
--   Subquery adalah SELECT yang bersarang di dalam SELECT lain. Query dalam
--   dijalankan lebih dulu dan hasilnya dipakai oleh query luar.
--   Subquery scalar harus menghasilkan satu nilai. Correlated subquery
--   memakai kolom dari query luar, jadi dijalankan ulang untuk setiap baris.
--   Hati-hati dengan NOT IN jika subquery menghasilkan NULL: hasil bisa kosong.
-- =============================================================================

.headers on
.mode list
.separator " | "

CREATE TABLE siswa (
  id INTEGER PRIMARY KEY,
  nama TEXT,
  kota TEXT,
  umur INTEGER
);
INSERT INTO siswa (id, nama, kota, umur) VALUES
  (1, 'Andi', 'Jakarta',   20),
  (2, 'Budi', 'Bandung',   21),
  (3, 'Siti', 'Jakarta',   19),
  (4, 'Dewi', 'Surabaya',  22),
  (5, 'Rani', 'Bandung',   18);

CREATE TABLE nilai (
  id INTEGER PRIMARY KEY,
  siswa_id INTEGER,
  mata_kuliah TEXT,
  skor INTEGER
);
INSERT INTO nilai (id, siswa_id, mata_kuliah, skor) VALUES
  (1, 1, 'SQL',     90),
  (2, 1, 'Python',  85),
  (3, 2, 'SQL',     70),
  (4, 3, 'SQL',     95),
  (5, 4, 'Python',  60),
  (6, 5, 'SQL',     80);

-- -----------------------------------------------------------------------------
-- 1. Subquery scalar
-- -----------------------------------------------------------------------------
-- Subquery scalar diletakkan di daftar SELECT. Query dalam menghasilkan satu
-- angka (rata-rata umur), lalu angka itu tampil di setiap baris query luar.
SELECT '=== 1. Subquery scalar ===' AS label;
SELECT
  nama,
  umur,
  (SELECT avg(umur) FROM siswa) AS rata_umur
FROM siswa
ORDER BY id;

SELECT '=== 1b. Satu nilai ===' AS label;
SELECT (SELECT max(skor) FROM nilai) AS skor_tertinggi;

-- -----------------------------------------------------------------------------
-- 2. Subquery dengan IN
-- -----------------------------------------------------------------------------
-- Subquery menghasilkan DAFTAR nilai. IN mengecek apakah nilai query luar
-- termasuk dalam daftar tersebut. Di sini: siswa yang punya nilai minimal 80.
SELECT '=== 2. IN ===' AS label;
SELECT id, nama, kota
FROM siswa
WHERE id IN (
  SELECT siswa_id FROM nilai WHERE skor >= 80
)
ORDER BY id;

-- -----------------------------------------------------------------------------
-- 3. Subquery dengan NOT IN
-- -----------------------------------------------------------------------------
-- NOT IN adalah kebalikan IN: ambil baris yang TIDAK termasuk dalam daftar.
-- Pastikan subquery tidak menghasilkan NULL, karena NULL di dalam daftar
-- membuat NOT IN tidak cocok dengan apa pun.
SELECT '=== 3. NOT IN ===' AS label;
SELECT id, nama, kota
FROM siswa
WHERE id NOT IN (
  SELECT siswa_id FROM nilai WHERE skor >= 80
)
ORDER BY id;

-- -----------------------------------------------------------------------------
-- 4. Subquery dengan EXISTS
-- -----------------------------------------------------------------------------
-- EXISTS hanya mengecek ADA/TIDAK ADA baris, bukan isinya. Hasilnya benar jika
-- subquery mengembalikan minimal satu baris. `SELECT 1` sudah cukup.
SELECT '=== 4. EXISTS ===' AS label;
SELECT 'ada nilai minimal 90' AS keterangan
WHERE EXISTS (SELECT 1 FROM nilai WHERE skor >= 90);

-- -----------------------------------------------------------------------------
-- 5. Correlated subquery
-- -----------------------------------------------------------------------------
-- Correlated subquery merujuk kolom dari query luar (di sini `s.id`).
-- Subquery dijalankan ulang untuk setiap siswa, sehingga menghitung jumlah
-- nilai per siswa. Pola ini mirip GROUP BY, tapi hasilnya melekat per baris.
SELECT '=== 5. Correlated ===' AS label;
SELECT
  s.nama,
  s.kota,
  (SELECT count(*) FROM nilai AS n WHERE n.siswa_id = s.id) AS jumlah_nilai
FROM siswa AS s
ORDER BY s.id;

SELECT '=== 5b. EXISTS correlated ===' AS label;
SELECT s.nama, s.kota
FROM siswa AS s
WHERE EXISTS (
  SELECT 1
  FROM nilai AS n
  WHERE n.siswa_id = s.id AND n.skor >= 90
)
ORDER BY s.nama;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Tampilkan semua nilai beserta nilai tertinggi dari subquery
--               scalar dengan alias `skor_max`.
-- 2. [Mudah]    Tampilkan siswa yang id-nya IN daftar (1, 3, 5) memakai
--               subquery SELECT literal, urut menurut id.
-- 3. [Sedang]   Tampilkan siswa yang memiliki nilai 'SQL' memakai subquery IN,
--               urut menurut nama.
-- 4. [Sedang]   Tampilkan siswa yang TIDAK memiliki nilai 'Python' memakai
--               NOT IN, urut menurut id.
-- 5. [Tantangan] Buat correlated subquery yang menampilkan nama siswa dan skor
--               SQL-nya (null jika tidak ada), urut menurut nama. Bandingkan
--               hasilnya dengan INNER JOIN: baris mana yang beda?
-- =============================================================================
