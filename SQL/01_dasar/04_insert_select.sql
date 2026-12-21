-- =============================================================================
-- MATERI 04 - INSERT & SELECT
-- =============================================================================
--
-- PRASYARAT : materi 03 (CREATE TABLE)
-- ESTIMASI  : 30 menit
-- FILE      : 01_dasar/04_insert_select.sql
--
-- PETA BAGIAN:
--   1. INSERT satu baris dengan daftar kolom
--   2. INSERT banyak baris sekaligus
--   3. SELECT kolom tertentu
--   4. Alias kolom dengan AS
--   5. SELECT * versus kolom eksplisit
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 01_dasar/04_insert_select.sql"
--   bash      : sqlite3 :memory: < 01_dasar/04_insert_select.sql
--
-- CATATAN:
--   Selalu sebut daftar kolom pada INSERT. Jika tidak, nilai harus mengikuti
--   urutan kolom di tabel dan perubahan schema bisa memecah query Anda.
--   Teks dibungkus tanda kutip satu; angka ditulis tanpa tanda kutip.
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

-- -----------------------------------------------------------------------------
-- 1. INSERT satu baris
-- -----------------------------------------------------------------------------
-- Bentuk umum: INSERT INTO tabel (kolom1, kolom2) VALUES (nilai1, nilai2);
-- Jumlah kolom dan jumlah nilai harus sama persis.
SELECT '=== 1. INSERT satu baris ===' AS label;
INSERT INTO siswa (id, nama, kota, umur) VALUES (1, 'Andi', 'Jakarta', 20);
SELECT id, nama, kota, umur FROM siswa ORDER BY id;

-- -----------------------------------------------------------------------------
-- 2. INSERT banyak baris
-- -----------------------------------------------------------------------------
-- Satu perintah INSERT boleh diikuti beberapa grup VALUES, dipisah koma.
-- Ini lebih ringkas dan lebih cepat daripada banyak INSERT terpisah.
SELECT '=== 2. INSERT banyak baris ===' AS label;
INSERT INTO siswa (id, nama, kota, umur) VALUES
  (2, 'Budi', 'Bandung', 21),
  (3, 'Siti', 'Jakarta', 19),
  (4, 'Dewi', 'Surabaya', 22),
  (5, 'Rani', 'Bandung', 18);
SELECT id, nama, kota, umur FROM siswa ORDER BY id;

-- -----------------------------------------------------------------------------
-- 3. SELECT kolom tertentu
-- -----------------------------------------------------------------------------
-- SELECT tidak harus mengambil semua kolom. Sebut hanya yang dibutuhkan,
-- dipisah koma. Urutan kolom di hasil mengikuti urutan di daftar SELECT.
SELECT '=== 3. Pilih kolom tertentu ===' AS label;
SELECT nama, kota FROM siswa ORDER BY nama;
SELECT kota, umur FROM siswa ORDER BY umur, kota;

-- -----------------------------------------------------------------------------
-- 4. Alias kolom dengan AS
-- -----------------------------------------------------------------------------
-- `AS` memberi nama sementara pada kolom hasil. Alias dipakai untuk Judul yang
-- lebih ramah dibaca. Alias mengandung spasi ditulis dengan tanda kutip dua.
SELECT '=== 4. Alias kolom ===' AS label;
SELECT
  nama AS "Nama Siswa",
  kota AS domisili,
  umur AS usia
FROM siswa
ORDER BY nama;

-- -----------------------------------------------------------------------------
-- 5. SELECT * versus kolom eksplisit
-- -----------------------------------------------------------------------------
-- `*` mengambil semua kolom. Praktis untuk eksplorasi, tapi pada query final
-- sebaiknya sebut kolom eksplisit supaya hasil tetap stabil saat schema berubah.
SELECT '=== 5. SELECT * ===' AS label;
SELECT * FROM siswa ORDER BY id;

SELECT '=== 5b. Urutan kolom diubah ===' AS label;
SELECT kota, nama FROM siswa ORDER BY kota, nama;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Insert satu siswa baru dengan id 6, nama pilihan Anda, kota dan
--               umur sendiri, lalu tampilkan lagi semua baris.
-- 2. [Mudah]    Tampilkan hanya kolom `nama` dan `umur` dengan alias `nama_siswa`
--               dan `usia`, diurutkan menurut usia.
-- 3. [Sedang]   Insert tiga baris dalam satu perintah INSERT, lalu ubah urutan
--               kolom hasil menjadi `umur, kota, nama`.
-- 4. [Sedang]   Coba INSERT dengan daftar kolom yang jumlah nilainya tidak sama,
--               baca pesan error sqlite3, lalu perbaiki.
-- 5. [Tantangan] Buat tabel `nilai` (id, siswa_id, mata_kuliah, skor), isi tiga
--               baris, lalu tampilkan `nama` siswa dan `skor` dengan alias yang
--               mudah dibaca tanpa mengubah struktur tabel.
-- =============================================================================
