-- =============================================================================
-- MATERI 29 - CSV DENGAN SQLITE3
-- =============================================================================
--
-- PRASYARAT : materi 02 (dot-command), materi 03 (CREATE TABLE)
-- ESTIMASI  : 35 menit
-- FILE      : 03_lanjutan/29_csv.sql
--
-- PETA BAGIAN:
--   1. Perintah klien untuk CSV: .mode, .headers, .once, .import
--   2. Menulis hasil SELECT ke file sementara dengan .once
--   3. Membaca CSV ke tabel dengan .import
--   4. Kutipan, koma di dalam nilai, dan NULL
--   5. Kembali ke .mode list dan membersihkan file sementara
--   6. Kapan CSV dipakai dan kapan tidak
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 03_lanjutan/29_csv.sql"
--   bash      : sqlite3 :memory: < 03_lanjutan/29_csv.sql
--
-- CATATAN:
--   Khusus materi ini kita MEMANG menulis dua file, karena topiknya adalah CSV.
--   Kedua file berada di folder sementara OS, bukan di repo:
--     C:\Users\M S I\AppData\Local\Temp\opencode\materi29_barang.csv
--     C:\Users\M S I\AppData\Local\Temp\opencode\materi29_kutip.csv
--   Keduanya dihapus otomatis di bagian 5 lewat `.system del /q`. Perhatikan
--   backslash ditulis dobel di `.system` karena parser dot-command memakai `\`
--   sebagai karakter escape. Di Linux/macOS ganti dengan `/tmp/materi29_*.csv`
--   dan `.system rm -f /tmp/materi29_*.csv`. Database tetap `:memory:`.
-- =============================================================================

.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. Perintah klien untuk CSV
-- -----------------------------------------------------------------------------
-- Ini adalah dot-command (perintah klien sqlite3), BUKAN perintah SQL:
--   .mode csv        -> output dalam format comma-separated values
--   .headers on      -> sertakan baris nama kolom
--   .once FILE       -> tulis hasil pernyataan berikutnya ke FILE
--   .import FILE TBL -> masukkan isi FILE ke tabel TBL
SELECT '=== 1. Dot-command yang dipakai ===' AS label;

.mode csv
SELECT '=== mode csv aktif: perhatikan koma ===' AS label;
SELECT 'A-01' AS kode, 'Pensil' AS nama, 2500 AS harga;

.mode list
.separator " | "
SELECT '=== kembali ke mode list ===' AS label;
SELECT 'A-01' AS kode, 'Pensil' AS nama, 2500 AS harga;

-- -----------------------------------------------------------------------------
-- 2. Menulis hasil SELECT ke file sementara dengan .once
-- -----------------------------------------------------------------------------
-- `.once` menimpa file yang sudah ada. Kita pakai path mutlak di folder
-- sementara OS supaya tidak ada berkas baru di dalam repo.
SELECT '=== 2. Menulis CSV ke folder sementara ===' AS label;

.mode csv
.headers on
.once 'C:/Users/M S I/AppData/Local/Temp/opencode/materi29_barang.csv'
SELECT kode, nama, harga
FROM (
  SELECT 'A-01' AS kode, 'Pensil' AS nama, 2500 AS harga
  UNION ALL SELECT 'A-02', 'Buku', 12000
  UNION ALL SELECT 'A-03', 'Penggaris', 5000
) AS q
ORDER BY q.kode;

-- File di atas sekarang berisi satu baris header + tiga baris data.
-- Kita tidak menampilkan isinya langsung; langkah berikutnya mengimpornya.
SELECT '=== 2b. File siap diimpor ===' AS label;
SELECT 'materi29_barang.csv' AS nama_file, 3 AS jumlah_baris_data;

-- -----------------------------------------------------------------------------
-- 3. Membaca CSV ke tabel dengan .import
-- -----------------------------------------------------------------------------
-- `--skip 1` melewati baris header agar tidak ikut menjadi data.
-- Tabel sudah dibuat lebih dulu supaya tipe kolomnya jelas.
SELECT '=== 3. Import CSV ke tabel ===' AS label;

CREATE TABLE barang_csv (
  kode TEXT PRIMARY KEY,
  nama TEXT NOT NULL,
  harga INTEGER NOT NULL
);

.mode csv
.import --skip 1 'C:/Users/M S I/AppData/Local/Temp/opencode/materi29_barang.csv' barang_csv

.mode list
.separator " | "
SELECT b.kode, b.nama, b.harga FROM barang_csv AS b ORDER BY b.kode;

SELECT '=== 3b. Jumlah baris hasil import ===' AS label;
SELECT COUNT(*) AS jumlah_barang FROM barang_csv;

-- -----------------------------------------------------------------------------
-- 4. Kutipan, koma di dalam nilai, dan NULL
-- -----------------------------------------------------------------------------
-- Penulis CSV yang benar membungkus nilai mengandung koma dengan tanda kutip
-- ganda. Mode csv dari sqlite3 melakukan itu secara otomatis.
SELECT '=== 4. Nilai dengan koma ===' AS label;

.mode csv
.headers on
.once 'C:/Users/M S I/AppData/Local/Temp/opencode/materi29_kutip.csv'
SELECT kode, nama, catatan
FROM (
  SELECT 'C-01' AS kode, 'Pensil' AS nama, 'murah, stok banyak' AS catatan
  UNION ALL SELECT 'C-02', 'Buku', 'cetak ulang, halaman 120'
) AS q
ORDER BY q.kode;

CREATE TABLE catatan_csv (
  kode TEXT PRIMARY KEY,
  nama TEXT NOT NULL,
  catatan TEXT
);

.import --skip 1 'C:/Users/M S I/AppData/Local/Temp/opencode/materi29_kutip.csv' catatan_csv

.mode list
.separator " | "
SELECT c.kode, c.nama, c.catatan FROM catatan_csv AS c ORDER BY c.kode;

-- Baris kosong di CSV menjadi NULL, bukan string kosong.
SELECT '=== 4b. Perilaku NULL ===' AS label;
SELECT
  quote('') AS string_kosong,
  quote(NULL) AS null_asli,
  COALESCE(NULL, 'pengganti') AS hasil_coalesce;

-- -----------------------------------------------------------------------------
-- 5. Kembali ke .mode list dan membersihkan file sementara
-- -----------------------------------------------------------------------------
-- Penting: selalu kembalikan mode ke `list` agar output berikutnya rapi.
.mode list
.separator " | "
SELECT '=== 5. Cleanup file sementara ===' AS label;

-- Dua baris `.system` di bawah menghapus kedua file di folder sementara OS.
-- Setelah dijalankan, tidak ada berkas yang tertinggal baik di repo maupun di
-- folder sementara. Jika dijalankan ulang, kedua file akan dibuat lagi lalu
-- dihapus lagi pada titik ini.
.system del /q "C:\\Users\\M S I\\AppData\\Local\\Temp\\opencode\\materi29_barang.csv"
.system del /q "C:\\Users\\M S I\\AppData\\Local\\Temp\\opencode\\materi29_kutip.csv"

SELECT 'Berkas sementara telah dihapus' AS status;

-- -----------------------------------------------------------------------------
-- 6. Kapan CSV dipakai dan kapan tidak
-- -----------------------------------------------------------------------------
SELECT '=== 6. Ringkasan ===' AS label;

SELECT
  (SELECT COUNT(*) FROM barang_csv) AS barang_terimport,
  (SELECT COUNT(*) FROM catatan_csv) AS catatan_terimport,
  '.once' AS untuk_menulis,
  '.import' AS untuk_membaca;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Ubah nama file sementara pada bagian 2 menjadi
--               materi29_barang2.csv, lalu jalankan ulang file ini.
-- 2. [Mudah]    Tambahkan satu baris data ke dalam UNION ALL di bagian 2 dan
--               amati jumlah baris hasil import di bagian 3.
-- 3. [Sedang]   Buat file CSV baru berisi tiga pelanggan, lalu impor ke tabel
--               `pelanggan_csv` dengan `--skip 1`.
-- 4. [Sedang]   Sisipkan satu nilai yang mengandung koma ke file CSV tersebut,
--               lalu cek bahwa nilainya utuh setelah diimpor.
-- 5. [Tantangan] Tulis urutan dot-command lengkap untuk mengekspor hasil query
--               gabungan (JOIN) ke CSV, mengimpornya ke tabel baru, lalu
--               membersihkan file sementara. Jelaskan kenapa `.once` harus
--               sebelum SELECT dan `.import` setelah tabel dibuat.
-- =============================================================================
