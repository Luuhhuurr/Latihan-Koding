-- =============================================================================
-- MATERI 05 - WHERE & OPERATOR
-- =============================================================================
--
-- PRASYARAT : materi 04 (INSERT & SELECT)
-- ESTIMASI  : 35 menit
-- FILE      : 01_dasar/05_where_operator.sql
--
-- PETA BAGIAN:
--   1. WHERE dasar: =, <>, >, <
--   2. AND dan OR (serta kurung)
--   3. BETWEEN
--   4. IN dan NOT IN
--   5. LIKE dengan % dan _
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 01_dasar/05_where_operator.sql"
--   bash      : sqlite3 :memory: < 01_dasar/05_where_operator.sql
--
-- CATATAN:
--   WHERE menyaring BARIS sebelum kolom ditampilkan.
--   Teks dibandingkan persis (`=`), sedangkan `LIKE` dipakai untuk pencocokan
--   pola. Tanggal sebaiknya disimpan sebagai teks ISO `YYYY-MM-DD` agar
--   perbandingan leksikografis sama dengan perbandingan waktu.
-- =============================================================================

.headers on
.mode list
.separator " | "

CREATE TABLE siswa (
  id INTEGER PRIMARY KEY,
  nama TEXT,
  kota TEXT,
  umur INTEGER,
  ipk REAL,
  masuk TEXT
);
INSERT INTO siswa (id, nama, kota, umur, ipk, masuk) VALUES
  (1, 'Andi', 'Jakarta',   20, 3.75, '2024-01-15'),
  (2, 'Budi', 'Bandung',   21, 3.20, '2024-02-03'),
  (3, 'Siti', 'Jakarta',   19, 3.90, '2024-02-20'),
  (4, 'Dewi', 'Surabaya',  22, 3.55, '2024-03-11'),
  (5, 'Rani', 'Bandung',   18, 3.10, '2024-03-25'),
  (6, 'Tono', 'Jakarta',   23, 2.95, '2024-04-02');

-- -----------------------------------------------------------------------------
-- 1. WHERE dasar
-- -----------------------------------------------------------------------------
-- WHERE diikuti kondisi yang bernilai benar/salah. Operator umum:
--   =  sama dengan        <> (atau !=) tidak sama dengan
--   >  lebih besar        <  lebih kecil
--   >= lebih besar/sama   <= lebih kecil/sama
SELECT '=== 1. WHERE dasar ===' AS label;
SELECT id, nama, kota FROM siswa WHERE kota = 'Jakarta' ORDER BY id;
SELECT id, nama, umur FROM siswa WHERE umur >= 21 ORDER BY umur, id;
SELECT id, nama, kota FROM siswa WHERE kota <> 'Jakarta' ORDER BY id;

-- -----------------------------------------------------------------------------
-- 2. AND dan OR
-- -----------------------------------------------------------------------------
-- AND -> kedua kondisi harus benar. OR -> cukup salah satu yang benar.
-- AND lebih kuat dari OR, jadi gunakan kurung untuk kelompok yang jelas.
SELECT '=== 2. AND ===' AS label;
SELECT id, nama, kota, umur
FROM siswa
WHERE kota = 'Jakarta' AND umur >= 20
ORDER BY id;

SELECT '=== 2b. OR ===' AS label;
SELECT id, nama, kota, umur
FROM siswa
WHERE kota = 'Bandung' OR umur >= 23
ORDER BY id;

SELECT '=== 2c. Kurung ===' AS label;
SELECT id, nama, kota, umur
FROM siswa
WHERE (kota = 'Jakarta' OR kota = 'Bandung') AND umur < 21
ORDER BY id;

-- -----------------------------------------------------------------------------
-- 3. BETWEEN
-- -----------------------------------------------------------------------------
-- BETWEEN a AND b mencakup kedua ujung (inklusif): a <= nilai <= b.
-- Berlaku untuk angka, teks, dan tanggal format ISO.
SELECT '=== 3. BETWEEN angka ===' AS label;
SELECT id, nama, umur
FROM siswa
WHERE umur BETWEEN 19 AND 21
ORDER BY umur, id;

SELECT '=== 3b. BETWEEN tanggal ===' AS label;
SELECT id, nama, masuk
FROM siswa
WHERE masuk BETWEEN '2024-02-01' AND '2024-03-31'
ORDER BY masuk, id;

-- -----------------------------------------------------------------------------
-- 4. IN dan NOT IN
-- -----------------------------------------------------------------------------
-- IN memeriksa apakah nilai termasuk dalam sebuah daftar. Lebih pendek daripada
-- beberapa kondisi `=` yang digabung OR. NOT IN kebalikannya.
SELECT '=== 4. IN ===' AS label;
SELECT id, nama, kota
FROM siswa
WHERE kota IN ('Jakarta', 'Surabaya')
ORDER BY kota, id;

SELECT '=== 4b. NOT IN ===' AS label;
SELECT id, nama, kota
FROM siswa
WHERE kota NOT IN ('Jakarta', 'Surabaya')
ORDER BY kota, id;

-- -----------------------------------------------------------------------------
-- 5. LIKE
-- -----------------------------------------------------------------------------
-- LIKE mencocokkan pola teks:
--   % -> nol atau lebih karakter
--   _ -> tepat satu karakter
-- LIKE biasanya case-insensitive untuk huruf ASCII di SQLite.
SELECT '=== 5. LIKE ===' AS label;
SELECT id, nama FROM siswa WHERE nama LIKE 'A%' ORDER BY id;
SELECT id, nama FROM siswa WHERE nama LIKE '%i' ORDER BY id;
SELECT id, nama FROM siswa WHERE nama LIKE '_udi' ORDER BY id;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Tampilkan siswa yang berumur tepat 21 tahun, urut menurut nama.
-- 2. [Mudah]    Tampilkan siswa yang kota asalnya bukan 'Bandung' memakai `<>`.
-- 3. [Sedang]   Tampilkan siswa yang ipk di atas 3.50 DAN masuk sebelum
--               '2024-03-01', urut menurut ipk menurun.
-- 4. [Sedang]   Tampilkan siswa yang namanya diawali 'S' atau berakhir 'i',
--               urut menurut id.
-- 5. [Tantangan] Buat query yang menampilkan siswa dengan umur BETWEEN 19 AND 22
--               DAN kota IN ('Jakarta','Bandung'), lalu jelaskan beda hasilnya
--               jika AND diganti OR.
-- =============================================================================
