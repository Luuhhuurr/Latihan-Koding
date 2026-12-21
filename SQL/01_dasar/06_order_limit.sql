-- =============================================================================
-- MATERI 06 - ORDER BY & LIMIT
-- =============================================================================
--
-- PRASYARAT : materi 05 (WHERE & operator)
-- ESTIMASI  : 30 menit
-- FILE      : 01_dasar/06_order_limit.sql
--
-- PETA BAGIAN:
--   1. ORDER BY ASC (urutan default)
--   2. DESC untuk urutan menurun
--   3. Mengurutkan beberapa kolom
--   4. LIMIT membatasi jumlah baris
--   5. OFFSET untuk halaman berikutnya
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 01_dasar/06_order_limit.sql"
--   bash      : sqlite3 :memory: < 01_dasar/06_order_limit.sql
--
-- CATATAN:
--   Tanpa ORDER BY, urutan baris dari SQLite TIDAK dijamin, walau hasilnya
--   sering terlihat berurutan. Pasangkan LIMIT dengan ORDER BY agar hasil
--   selalu deterministik.
--   Klausa WHERE tetap ditulis sebelum ORDER BY dan LIMIT.
-- =============================================================================

.headers on
.mode list
.separator " | "

CREATE TABLE buku (
  id INTEGER PRIMARY KEY,
  judul TEXT,
  kategori TEXT,
  harga INTEGER,
  rating REAL
);
INSERT INTO buku (id, judul, kategori, harga, rating) VALUES
  (1, 'SQL Dasar',        'Database', 45000, 4.5),
  (2, 'SQLite Praktis',   'Database', 60000, 4.8),
  (3, 'Python Cepat',     'Pemrograman', 55000, 4.2),
  (4, 'Relasi Data',      'Database', 75000, 4.9),
  (5, 'Web Modern',       'Pemrograman', 50000, 4.0),
  (6, 'Statistik Ringan', 'Data',     40000, 3.9);

-- -----------------------------------------------------------------------------
-- 1. ORDER BY ASC
-- -----------------------------------------------------------------------------
-- ORDER BY kolom mengurutkan hasil. Arah default adalah ASC (menaik):
-- angka dari kecil ke besar, teks dari A ke Z.
SELECT '=== 1. ORDER BY ASC ===' AS label;
SELECT judul, harga FROM buku ORDER BY harga ASC;
SELECT judul, kategori FROM buku ORDER BY judul; -- ASC boleh tidak ditulis

-- -----------------------------------------------------------------------------
-- 2. DESC
-- -----------------------------------------------------------------------------
-- DESC membalik arah urutan: angka dari besar ke kecil, teks dari Z ke A.
SELECT '=== 2. ORDER BY DESC ===' AS label;
SELECT judul, rating FROM buku ORDER BY rating DESC;
SELECT judul, harga FROM buku ORDER BY judul DESC;

-- -----------------------------------------------------------------------------
-- 3. Beberapa kolom
-- -----------------------------------------------------------------------------
-- Pisahkan kriteria dengan koma. Urutan pertama menjadi kunci utama; kriteria
-- berikutnya dipakai hanya jika nilai kunci utama sama (tie).
SELECT '=== 3. Multi-kolom ===' AS label;
SELECT kategori, judul, harga
FROM buku
ORDER BY kategori ASC, harga DESC;

-- -----------------------------------------------------------------------------
-- 4. LIMIT
-- -----------------------------------------------------------------------------
-- LIMIT n hanya mengembalikan n baris pertama setelah proses ORDER BY.
-- Biasa dipakai untuk "top N", misalnya buku termahal atau terbaik.
SELECT '=== 4. LIMIT ===' AS label;
SELECT judul, harga FROM buku ORDER BY harga DESC LIMIT 3;
SELECT judul, rating FROM buku ORDER BY rating DESC LIMIT 2;

-- -----------------------------------------------------------------------------
-- 5. OFFSET
-- -----------------------------------------------------------------------------
-- OFFSET n melewati n baris pertama, lalu LIMIT mengambil sejumlah baris.
-- Pola ini dipakai untuk pagination: LIMIT = ukuran halaman, OFFSET = halaman.
-- Penulisan alternatif: LIMIT 2, 2 artinya LIMIT 2 OFFSET 2.
SELECT '=== 5. Halaman 1 ===' AS label;
SELECT judul, harga FROM buku ORDER BY harga DESC LIMIT 2 OFFSET 0;

SELECT '=== 5b. Halaman 2 ===' AS label;
SELECT judul, harga FROM buku ORDER BY harga DESC LIMIT 2 OFFSET 2;

SELECT '=== 5c. Alternatif LIMIT, OFFSET ===' AS label;
SELECT judul, harga FROM buku ORDER BY harga DESC LIMIT 2, 2;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Tampilkan semua buku diurutkan menurut judul dari A ke Z.
-- 2. [Mudah]    Tampilkan 3 buku dengan harga termurah (judul dan harga saja).
-- 3. [Sedang]   Tampilkan buku kategori 'Database' diurutkan menurut rating
--               menurun, lalu ambil 2 teratas.
-- 4. [Sedang]   Tampilkan halaman ketiga dengan ukuran halaman 2 berdasarkan
--               harga menurun (OFFSET 4).
-- 5. [Tantangan] Urutkan menurut kategori menaik, lalu rating menurun, tetapi
--               tampilkan hanya baris ke-3 sampai ke-5. Jelaskan fungsi kunci
--               kedua saat dua buku punya kategori sama.
-- =============================================================================
