-- =============================================================================
-- MATERI 07 - UPDATE & DELETE
-- =============================================================================
--
-- PRASYARAT : materi 06 (ORDER BY & LIMIT)
-- ESTIMASI  : 35 menit
-- FILE      : 01_dasar/07_update_delete.sql
--
-- PETA BAGIAN:
--   1. UPDATE satu kolom
--   2. UPDATE beberapa kolom dan ekspresi
--   3. WHERE wajib pada UPDATE
--   4. DELETE dan WHERE wajib
--   5. RETURNING melihat baris yang berubah
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 01_dasar/07_update_delete.sql"
--   bash      : sqlite3 :memory: < 01_dasar/07_update_delete.sql
--
-- CATATAN:
--   UPDATE dan DELETE tanpa WHERE mengenai SEMUA baris. Biasakan menulis WHERE,
--   atau cek dulu dengan SELECT memakai kondisi yang sama.
--   RETURNING tersedia sejak SQLite 3.35; di versi lama gunakan SELECT terpisah.
--   Karena database memakai `:memory:`, semua perubahan hilang saat klien ditutup.
-- =============================================================================

.headers on
.mode list
.separator " | "

CREATE TABLE barang (
  id INTEGER PRIMARY KEY,
  nama TEXT,
  stok INTEGER,
  harga REAL
);
INSERT INTO barang (id, nama, stok, harga) VALUES
  (1, 'Pensil',    50,  2500),
  (2, 'Buku',      20, 15000),
  (3, 'Penggaris', 35,  5000),
  (4, 'Penghapus',  0,  2000);

-- -----------------------------------------------------------------------------
-- 1. UPDATE satu kolom
-- -----------------------------------------------------------------------------
-- Bentuk umum: UPDATE tabel SET kolom = nilai WHERE kondisi;
-- Kita lihat keadaan awal, ubah satu baris, lalu lihat lagi hasilnya.
SELECT '=== 1. Sebelum UPDATE ===' AS label;
SELECT id, nama, stok FROM barang ORDER BY id;

UPDATE barang SET stok = 30 WHERE id = 4;

SELECT '=== 1b. Sesudah UPDATE ===' AS label;
SELECT id, nama, stok FROM barang ORDER BY id;

-- -----------------------------------------------------------------------------
-- 2. Beberapa kolom dan ekspresi
-- -----------------------------------------------------------------------------
-- Pisahkan beberapa kolom dengan koma. Nilai baru boleh berupa ekspresi yang
-- memakai nilai kolom lama, misalnya `harga = harga + 1000`.
SELECT '=== 2. UPDATE ekspresi ===' AS label;
UPDATE barang
SET harga = harga + 1000, stok = stok + 5
WHERE id = 2;
SELECT id, nama, stok, harga FROM barang ORDER BY id;

-- -----------------------------------------------------------------------------
-- 3. WHERE wajib pada UPDATE
-- -----------------------------------------------------------------------------
-- Tanpa WHERE, semua baris berubah. Contoh berbahaya sengaja dikomentari:
--   UPDATE barang SET stok = 0;   -- JANGAN dijalankan di data nyata
-- Verifikasi dulu berapa baris yang akan tersentuh dengan SELECT memakai
-- kondisi yang sama seperti WHERE pada UPDATE.
SELECT '=== 3. Cek dulu sebelum UPDATE ===' AS label;
SELECT count(*) AS baris_yang_akan_berubah FROM barang WHERE stok > 0;
UPDATE barang SET stok = stok - 1 WHERE stok > 0;
SELECT id, nama, stok FROM barang ORDER BY id;

-- -----------------------------------------------------------------------------
-- 4. DELETE dan WHERE wajib
-- -----------------------------------------------------------------------------
-- Bentuk umum: DELETE FROM tabel WHERE kondisi;
-- Sama seperti UPDATE, DELETE tanpa WHERE mengosongkan seluruh tabel.
--   DELETE FROM barang;   -- JANGAN dijalankan kecuali memang mau mengosongkan
SELECT '=== 4. DELETE satu baris ===' AS label;
DELETE FROM barang WHERE id = 3;
SELECT id, nama, stok, harga FROM barang ORDER BY id;

-- -----------------------------------------------------------------------------
-- 5. RETURNING
-- -----------------------------------------------------------------------------
-- RETURNING mengembalikan baris yang baru saja disisipkan, diubah, atau dihapus.
-- Berguna untuk mengambil id yang dibuat otomatis tanpa query tambahan.
SELECT '=== 5. RETURNING ===' AS label;
UPDATE barang SET stok = stok + 1 WHERE id = 1 RETURNING id, nama, stok;
INSERT INTO barang (id, nama, stok, harga)
VALUES (5, 'Spidol', 12, 9000)
RETURNING id, nama, stok;
DELETE FROM barang WHERE id = 2 RETURNING id, nama;

SELECT '=== 5b. Kondisi akhir ===' AS label;
SELECT id, nama, stok, harga FROM barang ORDER BY id;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Ubah harga 'Pensil' menjadi 3000, lalu tampilkan semua barang.
-- 2. [Mudah]    Tambah stok 'Spidol' sebanyak 10 dengan ekspresi `stok + 10`.
-- 3. [Sedang]   Kurangi stok semua barang yang stoknya lebih dari 10 sebanyak 2,
--               lalu cek hasilnya dengan SELECT ber ORDER BY.
-- 4. [Sedang]   Hapus barang yang harga di atas 10000, gunakan RETURNING untuk
--               melihat baris yang terhapus.
-- 5. [Tantangan] Buat urutan langkah aman: cek dulu jumlah baris dengan SELECT, baru
--               jalankan DELETE memakai WHERE yang sama. Jelaskan mengapa urutan
--               ini mencegah penghapusan seluruh tabel.
-- =============================================================================
