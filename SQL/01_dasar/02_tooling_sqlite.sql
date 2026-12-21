-- =============================================================================
-- MATERI 02 - TOOLING SQLITE
-- =============================================================================
--
-- PRASYARAT : materi 01 (hello SQL)
-- ESTIMASI  : 30 menit
-- FILE      : 01_dasar/02_tooling_sqlite.sql
--
-- PETA BAGIAN:
--   1. sqlite3 dan database :memory:
--   2. Dot-command: perintah klien, bukan SQL
--   3. Mengatur tampilan: .headers, .mode, .separator
--   4. Mode tampilan lain: column, box, csv
--   5. Mengintip struktur: .tables dan .schema
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 01_dasar/02_tooling_sqlite.sql"
--   bash      : sqlite3 :memory: < 01_dasar/02_tooling_sqlite.sql
--
-- CATATAN:
--   `:memory:` adalah database sementara di RAM. Saat klien sqlite3 ditutup,
--   semua data hilang dan tidak ada file .db yang tertinggal di repo.
--   Dot-command diawali titik, diproses oleh klien sqlite3, dan TIDAK diakhiri `;`.
--   Kembalikan mode ke `.mode list` sebelum selesai supaya output mudah dibaca.
-- =============================================================================

.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. sqlite3 dan database :memory:
-- -----------------------------------------------------------------------------
-- Klien sqlite3 bisa membuka dua jenis database:
--   sqlite3 data.db     -> tersimpan di file, tetap ada setelah klien ditutup
--   sqlite3 :memory:    -> hanya di RAM, hilang saat klien ditutup
-- Kurikulum ini memakai `:memory:` supaya repo tetap bersih (tanpa file database).
SELECT '=== 1. Database sementara ===' AS label;
SELECT ':memory:' AS database, 'RAM' AS lokasi, 'hilang saat keluar' AS nasib;

-- -----------------------------------------------------------------------------
-- 2. Dot-command
-- -----------------------------------------------------------------------------
-- Dot-command diawali titik dan dijalankan klien sqlite3 SEBELUM SQL dikirim ke
-- mesin database. Contoh: .help, .tables, .schema, .mode, .headers, .exit.
-- Bedanya dengan SQL: tidak memakai `;` dan tidak dikenal di dalam program aplikasi.
SELECT '=== 2. Dot-command ===' AS label;
SELECT '.help' AS perintah, 'daftar semua dot-command' AS fungsi
UNION ALL SELECT '.exit', 'keluar dari klien sqlite3'
UNION ALL SELECT '.tables', 'daftar tabel di database aktif'
ORDER BY perintah;

-- -----------------------------------------------------------------------------
-- 3. Mengatur tampilan
-- -----------------------------------------------------------------------------
-- .headers on   -> tampilkan baris nama kolom
-- .mode list    -> satu baris per record, kolom dipisah oleh `.separator`
-- .separator    -> pemisah antar kolom (boleh lebih dari satu karakter)
-- Kita siapkan tabel kecil supaya efek pengaturan tampilan terlihat jelas.
CREATE TABLE buku (
  id INTEGER PRIMARY KEY,
  judul TEXT,
  harga REAL
);
INSERT INTO buku (id, judul, harga) VALUES
  (1, 'SQL Dasar', 45000),
  (2, 'SQLite Praktis', 60000),
  (3, 'Relasi Data', 75000);

SELECT '=== 3. Mode list ===' AS label;
SELECT id, judul, harga FROM buku ORDER BY id;

-- -----------------------------------------------------------------------------
-- 4. Mode tampilan lain
-- -----------------------------------------------------------------------------
-- .mode column -> kolom rapi dengan jarak otomatis
-- .mode box    -> kotak unicode, nyaman dibaca di terminal
-- .mode csv    -> dipisah koma, cocok untuk diekspor ke spreadsheet
-- Mode hanya mengubah CARA MENAMPILKAN hasil, bukan data di dalam tabel.
SELECT '=== 4a. Mode column ===' AS label;
.mode column
SELECT id, judul, harga FROM buku ORDER BY id;

SELECT '=== 4b. Mode box ===' AS label;
.mode box
SELECT id, judul, harga FROM buku ORDER BY id;

SELECT '=== 4c. Mode csv ===' AS label;
.mode csv
SELECT id, judul, harga FROM buku ORDER BY id;

.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 5. .tables dan .schema
-- -----------------------------------------------------------------------------
-- `.tables`       -> mencantumkan tabel yang ada di database aktif
-- `.schema buku`  -> menampilkan perintah CREATE TABLE asli dari tabel buku
-- Keduanya dot-command, jadi tidak diakhiri titik koma.
SELECT '=== 5. Struktur database ===' AS label;
.tables
.schema buku

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Jalankan ulang file ini, lalu ubah `.separator` menjadi `::` dan
--               amati perubahan pada output mode list.
-- 2. [Mudah]    Tambahkan dot-command `.headers off` di awal file, jalankan, lalu
--               kembalikan ke `.headers on`. Apa yang berubah?
-- 3. [Sedang]   Tambahkan satu baris buku ke tabel, lalu tampilkan semua baris
--               dengan `.mode column` dan urutan menurut harga.
-- 4. [Sedang]   Coba jalankan `.mode markdown` lalu bandingkan hasilnya dengan
--               `.mode box`. Mode apa yang paling mudah dibaca menurut Anda?
-- 5. [Tantangan] Buat tabel kedua bernama `penerbit`, isi dua baris, lalu gunakan
--               `.tables` dan `.schema penerbit` untuk memverifikasi strukturnya.
-- =============================================================================
