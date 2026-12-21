-- =============================================================================
-- MATERI 01 - HELLO SQL
-- =============================================================================
--
-- PRASYARAT : belum ada
-- ESTIMASI  : 30 menit
-- FILE      : 01_dasar/01_hello_sql.sql
--
-- PETA BAGIAN:
--   1. SQL itu bahasa query, bukan bahasa pemrograman
--   2. Menjalankan file .sql dengan sqlite3
--   3. SELECT literal & alias
--   4. Komentar dan penamaan
--   5. Membaca hasil query
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 01_dasar/01_hello_sql.sql"
--   bash      : sqlite3 :memory: < 01_dasar/01_hello_sql.sql
--
-- CATATAN:
--   `:memory:` membuat database sementara di RAM: tidak ada file yang dibuat,
--   jadi repo tetap bersih. Semua contoh memakai SQLite, tapi konsep SELECT,
--   WHERE, JOIN, dan GROUP BY berlaku juga di MySQL/PostgreSQL.
--   Akhiran titik koma `;` wajib pada setiap perintah SQL.
-- =============================================================================

-- -----------------------------------------------------------------------------
-- 1 & 2. Menjalankan SQL
-- -----------------------------------------------------------------------------
-- Dot-command (diawali titik) adalah perintah klien sqlite3, BUKAN SQL:
--   .headers on     -> tampilkan nama kolom
--   .mode list      -> satu baris per record
--   .separator      -> pemisah antar kolom
--   .help           -> daftar perintah klien
.headers on
.mode list
.separator " | "

SELECT '=== 1. Program pertama ===' AS label;
SELECT 'Halo, SQL!' AS pesan;

-- -----------------------------------------------------------------------------
-- 3. SELECT literal & alias
-- -----------------------------------------------------------------------------
-- SELECT bisa menampilkan nilai tetap tanpa tabel. `AS` memberi nama kolom.
SELECT '=== 2. SELECT literal ===' AS label;
SELECT
  21 AS umur,
  'Rust' AS bahasa,
  3.14 AS pi,
  1 = 1 AS benar;

-- -----------------------------------------------------------------------------
-- 4. Komentar
-- -----------------------------------------------------------------------------
-- Komentar satu baris diawali `--`.
/* Komentar
   beberapa baris
   juga diabaikan SQLite. */
SELECT '=== 3. Komentar ===' AS label;
SELECT 'teks di dalam query tidak dijalankan' AS contoh; -- komentar di akhir baris

-- -----------------------------------------------------------------------------
-- 5. Membaca hasil
-- -----------------------------------------------------------------------------
SELECT '=== 4. Ringkasan ===' AS label;
SELECT
  'SELECT' AS perintah_paling_umum,
  ';' AS akhiran_wajib,
  ':memory:' AS database_tanpa_file;

-- =============================================================================
-- LATIHAN
-- =============================================================================
-- 1. [Mudah]    Tambahkan SELECT yang menampilkan nama Anda sebagai `nama`.
-- 2. [Mudah]    Tampilkan tiga literal dengan tipe berbeda (teks, angka, desimal).
-- 3. [Sedang]   Ubah `.separator` menjadi `,` lalu jalankan lagi; amati outputnya.
-- 4. [Sedang]   Coba hapus titik koma pada salah satu SELECT, lalu baca pesan
--               error dari sqlite3. Perbaiki kembali.
-- 5. [Tantangan] Buat query SELECT yang menampilkan hasil operasi aritmetika
--               (misalnya 7 * 6) dengan alias `hasil`, lalu jelaskan kenapa
--               SQL bisa dipakai sebagai kalkulator sederhana.
-- =============================================================================
