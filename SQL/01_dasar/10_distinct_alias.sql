-- =============================================================================
-- MATERI 10 - DISTINCT & ALIAS
-- =============================================================================
--
-- PRASYARAT : materi 09 (GROUP BY & HAVING)
-- ESTIMASI  : 30 menit
-- FILE      : 01_dasar/10_distinct_alias.sql
--
-- PETA BAGIAN:
--   1. DISTINCT menghilangkan duplikat
--   2. DISTINCT pada beberapa kolom
--   3. Alias kolom
--   4. Alias tabel
--   5. Kombinasi DISTINCT, alias, dan WHERE
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 01_dasar/10_distinct_alias.sql"
--   bash      : sqlite3 :memory: < 01_dasar/10_distinct_alias.sql
--
-- CATATAN:
--   DISTINCT bekerja pada KOMBINASI semua kolom yang disebut, bukan satu per satu.
--   Alias hanya nama sementara untuk hasil query; tidak mengubah tabel asli.
--   ORDER BY boleh memakai alias kolom, dan itu sering dipakai di laporan.
-- =============================================================================

.headers on
.mode list
.separator " | "

CREATE TABLE siswa (
  id INTEGER PRIMARY KEY,
  nama TEXT,
  kota TEXT,
  jurusan TEXT
);
INSERT INTO siswa (id, nama, kota, jurusan) VALUES
  (1, 'Andi', 'Jakarta',  'Informatika'),
  (2, 'Budi', 'Bandung',  'Informatika'),
  (3, 'Siti', 'Jakarta',  'Manajemen'),
  (4, 'Dewi', 'Surabaya', 'Informatika'),
  (5, 'Rani', 'Bandung',  'Manajemen'),
  (6, 'Tono', 'Jakarta',  'Informatika');

-- -----------------------------------------------------------------------------
-- 1. DISTINCT
-- -----------------------------------------------------------------------------
-- DISTINCT mengembalikan setiap nilai hanya sekali. Bandingkan dengan SELECT
-- biasa yang menampilkan semua kemunculan termasuk duplikat.
SELECT '=== 1. Tanpa DISTINCT ===' AS label;
SELECT kota FROM siswa ORDER BY kota;

SELECT '=== 1b. Dengan DISTINCT ===' AS label;
SELECT DISTINCT kota FROM siswa ORDER BY kota;

-- -----------------------------------------------------------------------------
-- 2. DISTINCT beberapa kolom
-- -----------------------------------------------------------------------------
-- Duplikat dihapus berdasarkan kombinasi nilai semua kolom yang disebut.
-- Di sini pasangan (Jakarta, Informatika) tetap muncul meski keduanya duplikat
-- jika dilihat per kolom.
SELECT '=== 2. DISTINCT dua kolom ===' AS label;
SELECT DISTINCT kota, jurusan FROM siswa ORDER BY kota, jurusan;

-- -----------------------------------------------------------------------------
-- 3. Alias kolom
-- -----------------------------------------------------------------------------
-- `AS` membuat nama kolom hasil lebih deskriptif. Alias dengan spasi perlu
-- tanda kutip dua; alias tanpa spasi boleh langsung ditulis.
SELECT '=== 3. Alias kolom ===' AS label;
SELECT
  nama AS "Nama Mahasiswa",
  kota AS domisili,
  jurusan AS program_studi
FROM siswa
ORDER BY nama;

-- -----------------------------------------------------------------------------
-- 4. Alias tabel
-- -----------------------------------------------------------------------------
-- Alias tabel ditulis setelah nama tabel dan dipakai sebagai awalan kolom.
-- Ini sangat membantu saat query melibatkan lebih dari satu tabel (JOIN).
SELECT '=== 4. Alias tabel ===' AS label;
SELECT s.nama, s.kota
FROM siswa AS s
WHERE s.kota = 'Jakarta'
ORDER BY s.nama;

-- -----------------------------------------------------------------------------
-- 5. Kombinasi
-- -----------------------------------------------------------------------------
-- DISTINCT, WHERE, alias kolom, dan alias tabel bisa dipakai dalam satu query.
-- ORDER BY di akhir memakai alias kolom supaya hasil tetap deterministik.
SELECT '=== 5. Semua digabung ===' AS label;
SELECT DISTINCT
  s.kota AS kota_asal,
  s.jurusan AS program
FROM siswa AS s
WHERE s.jurusan = 'Informatika'
ORDER BY kota_asal, program;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Tampilkan daftar jurusan unik diurutkan menurut nama jurusan.
-- 2. [Mudah]    Tampilkan `nama` dengan alias `mahasiswa` dan `kota` dengan
--               alias `domisili`, urut menurut nama.
-- 3. [Sedang]   Tampilkan kombinasi unik kota dan jurusan hanya untuk kota
--               'Jakarta' atau 'Bandung'.
-- 4. [Sedang]   Pakai alias tabel `s` untuk menampilkan siswa yang jurusannya
--               'Manajemen', urut menurut kota lalu nama.
-- 5. [Tantangan] Tampilkan pasangan unik (kota, jurusan) dengan alias `wilayah`
--               dan `prodi`, lalu urutkan menurut alias tersebut. Jelaskan
--               kenapa DISTINCT tidak bisa dijalankan sebelum WHERE.
-- =============================================================================
