-- =============================================================================
-- MATERI 32 - KEAMANAN SQL
-- =============================================================================
--
-- PRASYARAT : materi 05 (WHERE)
-- ESTIMASI  : 40 menit
-- FILE      : 03_lanjutan/32_keamanan_sql.sql
--
-- PETA BAGIAN:
--   1. Apa itu SQL injection
--   2. Demo string berbahaya
--   3. Prepared statement dengan .parameter
--   4. Parameter untuk LIMIT & LIKE
--   5. Prinsip dasar
--   +  Latihan
--
-- CARA MENJALANKAN:
--   PowerShell: sqlite3 :memory: ".read 03_lanjutan/32_keamanan_sql.sql"
--   bash      : sqlite3 :memory: < 03_lanjutan/32_keamanan_sql.sql
--
-- CATATAN:
--   Dot-command `.parameter` adalah cara sqlite3 mengikat nilai ke placeholder
--   `:nama`. Di aplikasi (Node/Java/Python) gunakan API prepared statement
--   yang setara — jangan pernah menyambung string pengguna ke query.
-- =============================================================================

.headers on
.mode list
.separator " | "

CREATE TABLE pengguna (
  id INTEGER PRIMARY KEY,
  nama TEXT NOT NULL,
  kota TEXT NOT NULL
);
INSERT INTO pengguna (id, nama, kota) VALUES
  (1, 'Budi', 'Bandung'),
  (2, 'Sari', 'Jakarta'),
  (3, 'Andi', 'Surabaya');

-- -----------------------------------------------------------------------------
-- 1 & 2. Masalah
-- -----------------------------------------------------------------------------
SELECT '=== 1. Query yang disambung string ===' AS label;
SELECT 'SELECT * FROM pengguna WHERE nama = ''Budi''' AS query_aman;
SELECT 'SELECT * FROM pengguna WHERE nama = ''Budi'' OR ''1''=''1''' AS query_berbahaya;

SELECT '=== 2. Dampaknya ===' AS label;
-- Query berikut meniru apa yang terjadi bila input disambung langsung:
-- semua baris kembali karena kondisi OR selalu benar.
SELECT id, nama, kota FROM pengguna WHERE nama = 'Budi' OR '1'='1' ORDER BY id;

-- -----------------------------------------------------------------------------
-- 3. Prepared statement
-- -----------------------------------------------------------------------------
SELECT '=== 3. Parameter dengan .parameter ===' AS label;
.parameter set :cari "Budi' OR '1'='1"
SELECT 'nilai parameter:', :cari AS nilai;
SELECT id, nama, kota FROM pengguna WHERE nama = :cari ORDER BY id;
-- Karena nilai diperlakukan sebagai DATA, tidak ada baris yang cocok.

.parameter set :cari2 "Budi"
SELECT id, nama, kota FROM pengguna WHERE nama = :cari2 ORDER BY id;

-- -----------------------------------------------------------------------------
-- 4. Parameter lain
-- -----------------------------------------------------------------------------
SELECT '=== 4. LIMIT & LIKE ===' AS label;
.parameter set :batas 2
.parameter set :pola "Ja%"
SELECT id, nama FROM pengguna WHERE kota LIKE :pola ORDER BY id LIMIT :batas;

-- -----------------------------------------------------------------------------
-- 5. Prinsip
-- -----------------------------------------------------------------------------
SELECT '=== 5. Prinsip dasar ===' AS label;
SELECT 'pakai placeholder untuk semua input pengguna' AS aturan
UNION ALL SELECT 'validasi tipe & panjang sebelum query'
UNION ALL SELECT 'batasi hak akses database'
UNION ALL SELECT 'jangan pernah mempercayai input klien'
ORDER BY aturan;
