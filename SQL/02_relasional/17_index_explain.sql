-- =============================================================================
-- MATERI 17 - INDEX & EXPLAIN QUERY PLAN
-- =============================================================================
--
-- PRASYARAT : materi 05 (WHERE), materi 06 (ORDER BY)
-- ESTIMASI  : 45 menit
-- FILE      : 02_relasional/17_index_explain.sql
--
-- PETA BAGIAN:
--   1. Data contoh
--   2. Membaca EXPLAIN QUERY PLAN
--   3. Tanpa index: SCAN
--   4. Index sederhana: SEARCH
--   5. Index gabungan untuk WHERE + ORDER BY
--   6. Covering index
--   7. Index pada ekspresi & kapan index tidak dipakai
--   8. Ringkasan
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 02_relasional/17_index_explain.sql"
--   bash      : sqlite3 :memory: < 02_relasional/17_index_explain.sql
--
-- CATATAN:
--   EXPLAIN QUERY PLAN menampilkan RENCANA eksekusi, bukan hasil query. Kolom
--   `detail` memuat kata kunci seperti SCAN (baca semua baris), SEARCH (lompat
--   lewat index), dan COVERING INDEX (index saja cukup). Nama tabel/index di
--   bawah sengaja tetap supaya output mudah dibandingkan. Rencana dapat berbeda
--   antarversi SQLite, tetapi pola SCAN -> SEARCH adalah inti materi ini.
-- =============================================================================

-- Pengaturan tampilan klien sqlite3 (dot-command, bukan perintah SQL).
.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. Data contoh
-- -----------------------------------------------------------------------------
-- Tabel kecil dipakai supaya rencana query mudah dibaca. Tidak ada UNIQUE selain
-- PRIMARY KEY INTEGER, jadi tidak ada autoindex yang muncul di EXPLAIN.
CREATE TABLE pegawai (
  id      INTEGER PRIMARY KEY,
  nama    TEXT NOT NULL,
  bagian  TEXT NOT NULL,
  gaji    INTEGER NOT NULL
);

INSERT INTO pegawai (id, nama, bagian, gaji) VALUES
  (1, 'Andi',  'Teknik',     9000000),
  (2, 'Budi',  'Teknik',     7500000),
  (3, 'Siti',  'Teknik',    10500000),
  (4, 'Dewi',  'Penjualan',  6800000),
  (5, 'Eko',   'Penjualan',  8200000),
  (6, 'Fajar', 'Penjualan',  7200000),
  (7, 'Gita',  'HRD',        6500000),
  (8, 'Hani',  'HRD',        7800000);

SELECT '=== 1. Data contoh ===' AS label;
SELECT id, nama, bagian, gaji FROM pegawai ORDER BY id;

-- -----------------------------------------------------------------------------
-- 2. Membaca EXPLAIN QUERY PLAN
-- -----------------------------------------------------------------------------
-- Cukup menaruh EXPLAIN QUERY PLAN di depan SELECT. Empat kolom yang tampil
-- adalah id langkah, induk, kolom yang tidak dipakai, dan penjelasan rencana.
SELECT '=== 2. Bentuk EXPLAIN QUERY PLAN ===' AS label;
EXPLAIN QUERY PLAN
SELECT id, nama FROM pegawai WHERE id = 5;

-- -----------------------------------------------------------------------------
-- 3. Tanpa index: SCAN
-- -----------------------------------------------------------------------------
-- Belum ada index pada `gaji`, sehingga SQLite membaca seluruh tabel untuk
-- mencari nilai. Perhatikan kata SCAN pada detail.
SELECT '=== 3. Rencana tanpa index pada gaji ===' AS label;
EXPLAIN QUERY PLAN
SELECT id, nama, gaji FROM pegawai WHERE gaji = 8200000;

SELECT '=== 3. Hasil query ===' AS label;
SELECT id, nama, gaji FROM pegawai WHERE gaji = 8200000 ORDER BY id;

-- -----------------------------------------------------------------------------
-- 4. Index sederhana: SEARCH
-- -----------------------------------------------------------------------------
-- CREATE INDEX membuat struktur pencarian terpisah. Rencana berubah menjadi
-- SEARCH ... USING INDEX. Hasil query tetap sama persis seperti sebelumnya.
SELECT '=== 4. Membuat index gaji ===' AS label;
CREATE INDEX idx_pegawai_gaji ON pegawai(gaji);

SELECT '=== 4. Rencana dengan index ===' AS label;
EXPLAIN QUERY PLAN
SELECT id, nama, gaji FROM pegawai WHERE gaji = 8200000;

SELECT '=== 4. Hasil query ===' AS label;
SELECT id, nama, gaji FROM pegawai WHERE gaji = 8200000 ORDER BY id;

-- -----------------------------------------------------------------------------
-- 5. Index gabungan untuk WHERE + ORDER BY
-- -----------------------------------------------------------------------------
-- Urutan kolom penting: `bagian` dipakai untuk filter, `gaji` untuk pengurutan.
-- Index (bagian, gaji) menjawab keduanya sehingga tidak perlu sort tambahan.
SELECT '=== 5. Index gabungan ===' AS label;
CREATE INDEX idx_pegawai_bagian_gaji ON pegawai(bagian, gaji);

EXPLAIN QUERY PLAN
SELECT id, nama, bagian, gaji
FROM pegawai
WHERE bagian = 'Teknik'
ORDER BY gaji;

SELECT '=== 5. Hasil query ===' AS label;
SELECT id, nama, bagian, gaji
FROM pegawai
WHERE bagian = 'Teknik'
ORDER BY gaji, id;

-- -----------------------------------------------------------------------------
-- 6. Covering index
-- -----------------------------------------------------------------------------
-- Jika semua kolom yang dibutuhkan ada di dalam index, SQLite tidak perlu
-- membuka baris tabel. Index lama dihapus agar rencana memilih index baru ini.
SELECT '=== 6. Covering index ===' AS label;
DROP INDEX idx_pegawai_gaji;
DROP INDEX idx_pegawai_bagian_gaji;
CREATE INDEX idx_pegawai_cover ON pegawai(bagian, gaji, nama);

EXPLAIN QUERY PLAN
SELECT nama, gaji
FROM pegawai
WHERE bagian = 'Teknik'
ORDER BY gaji;

SELECT '=== 6. Hasil query ===' AS label;
SELECT nama, gaji
FROM pegawai
WHERE bagian = 'Teknik'
ORDER BY gaji, nama;

-- -----------------------------------------------------------------------------
-- 7. Index pada ekspresi & kapan index tidak dipakai
-- -----------------------------------------------------------------------------
-- Index bisa dibuat pada hasil fungsi, bukan hanya kolom. Index seperti ini
-- dipakai bila WHERE menulis ekspresi yang persis sama. Sebaliknya, LIKE dengan
-- wildcard di depan tidak bisa memakai index biasa.
SELECT '=== 7. Index ekspresi ===' AS label;
CREATE INDEX idx_pegawai_nama_lower ON pegawai(lower(nama));

EXPLAIN QUERY PLAN
SELECT id, nama FROM pegawai WHERE lower(nama) = 'andi';

SELECT '=== 7. Hasil index ekspresi ===' AS label;
SELECT id, nama FROM pegawai WHERE lower(nama) = 'andi' ORDER BY id;

SELECT '=== 7. LIKE wildcard di depan tetap SCAN ===' AS label;
EXPLAIN QUERY PLAN
SELECT id, nama FROM pegawai WHERE nama LIKE '%di%';

SELECT '=== 7. Hasil LIKE ===' AS label;
SELECT id, nama FROM pegawai WHERE nama LIKE '%di%' ORDER BY id;

-- -----------------------------------------------------------------------------
-- 8. Ringkasan
-- -----------------------------------------------------------------------------
-- Index mempercepat WHERE/JOIN/ORDER BY, tetapi memperlambat INSERT/UPDATE dan
-- memakan ruang. Pasang index pada kolom yang sering dipakai untuk mencari.
SELECT '=== 8. Index yang dibuat ===' AS label;
SELECT name AS nama_index, tbl_name AS nama_tabel
FROM sqlite_master
WHERE type = 'index'
ORDER BY name;

SELECT '=== 8. Ringkasan ===' AS label;
SELECT 'SCAN'           AS kata_kunci, 'membaca seluruh baris tabel' AS arti
UNION ALL SELECT 'SEARCH',        'melompat lewat index'
UNION ALL SELECT 'COVERING INDEX', 'index saja cukup, tabel tidak dibaca'
ORDER BY kata_kunci;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Jalankan EXPLAIN QUERY PLAN untuk
--               `SELECT * FROM pegawai WHERE nama = 'Siti';` sebelum index
--               dibuat, lalu sebutkan kata kunci pada kolom detail.
-- 2. [Mudah]    Buat index pada kolom `nama`, lalu jalankan lagi EXPLAIN yang
--               sama. Bandingkan hasilnya.
-- 3. [Sedang]   Buat index pada `(bagian, gaji)` dan jelaskan mengapa urutan
--               kedua kolom itu penting untuk query dengan WHERE bagian dan
--               ORDER BY gaji.
-- 4. [Sedang]   Buat covering index yang memuat `bagian`, `gaji`, dan `nama`,
--               lalu buktikan dengan EXPLAIN bahwa tabel tidak dibaca.
-- 5. [Tantangan] Buat index ekspresi `lower(nama)`, bandingkan rencana query
--               `WHERE lower(nama) = 'andi'` dengan `WHERE nama LIKE 'And%'`.
--               Jelaskan mengapa salah satu tetap SCAN.
-- =============================================================================
