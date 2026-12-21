-- =============================================================================
-- MATERI 28 - TRIGGER
-- =============================================================================
--
-- PRASYARAT : materi 16 (constraint), materi 27 (UPSERT)
-- ESTIMASI  : 40 menit
-- FILE      : 03_lanjutan/28_trigger.sql
--
-- PETA BAGIAN:
--   1. Konsep trigger dan tabel contoh
--   2. AFTER INSERT: mencatat audit
--   3. AFTER UPDATE OF ... WHEN: hanya saat kolom tertentu berubah
--   4. BEFORE DELETE: mengizinkan atau memblokir penghapusan
--   5. Trigger pada UPSERT dan urutan eksekusi
--   6. DROP TRIGGER serta batasan trigger di SQLite
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 03_lanjutan/28_trigger.sql"
--   bash      : sqlite3 :memory: < 03_lanjutan/28_trigger.sql
--
-- CATATAN:
--   Trigger berjalan otomatis saat INSERT/UPDATE/DELETE terjadi; tidak dipanggil
--   manual. Di SQLite, trigger hanya bisa BEFORE/AFTER/INSTEAD OF, bukan alih-alih
--  untuk setiap baris: satu trigger dijalankan per baris yang tersentuh.
--   NEW berisi nilai baru, OLD berisi nilai lama. `RAISE(IGNORE)` membatalkan
--   operasi tanpa error; `RAISE(ABORT, 'pesan')` membatalkan dengan error.
-- =============================================================================

.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. Konsep trigger dan tabel contoh
-- -----------------------------------------------------------------------------
-- Kita simpan barang dan sebuah tabel audit. Setiap perubahan pada barang akan
-- dicatat otomatis oleh trigger, tanpa mengubah kode aplikasi.
SELECT '=== 1. Tabel awal ===' AS label;

CREATE TABLE barang (
  kode TEXT PRIMARY KEY,
  nama TEXT NOT NULL,
  stok INTEGER NOT NULL DEFAULT 0 CHECK (stok >= 0),
  harga REAL NOT NULL CHECK (harga >= 0)
);

CREATE TABLE audit (
  id INTEGER PRIMARY KEY,
  waktu TEXT NOT NULL,
  keterangan TEXT NOT NULL
);

INSERT INTO barang (kode, nama, stok, harga) VALUES
  ('A-01', 'Pensil', 20, 2500.0),
  ('A-02', 'Buku',   10, 12000.0);

SELECT b.kode, b.nama, b.stok, b.harga FROM barang AS b ORDER BY b.kode;

-- -----------------------------------------------------------------------------
-- 2. AFTER INSERT: mencatat audit
-- -----------------------------------------------------------------------------
-- Struktur umum:
--   CREATE TRIGGER nama AFTER INSERT ON tabel
--   BEGIN
--     ... pernyataan SQL ...;
--   END;
-- Kita pakai waktu tetap supaya output deterministik.
SELECT '=== 2. Trigger AFTER INSERT ===' AS label;

CREATE TRIGGER barang_setelah_insert
AFTER INSERT ON barang
BEGIN
  INSERT INTO audit (waktu, keterangan)
  VALUES ('2026-02-01 08:00:00', 'tambah ' || NEW.kode || ' stok=' || NEW.stok);
END;

INSERT INTO barang (kode, nama, stok, harga)
VALUES ('A-03', 'Penggaris', 15, 5000.0);

SELECT a.id, a.waktu, a.keterangan FROM audit AS a ORDER BY a.id;

-- -----------------------------------------------------------------------------
-- 3. AFTER UPDATE OF ... WHEN: hanya saat kolom tertentu berubah
-- -----------------------------------------------------------------------------
-- `OF stok` membatasi trigger hanya saat kolom stok disebut dalam UPDATE.
-- `WHEN NEW.stok <> OLD.stok` mencegah audit saat nilai tidak berubah.
SELECT '=== 3. Trigger AFTER UPDATE ===' AS label;

CREATE TRIGGER barang_setelah_update_stok
AFTER UPDATE OF stok ON barang
WHEN NEW.stok <> OLD.stok
BEGIN
  INSERT INTO audit (waktu, keterangan)
  VALUES (
    '2026-02-01 09:00:00',
    'ubah ' || NEW.kode || ': ' || OLD.stok || ' -> ' || NEW.stok
  );
END;

UPDATE barang SET stok = 18 WHERE kode = 'A-01';
-- UPDATE ini TIDAK memicu trigger karena nilainya sama.
UPDATE barang SET stok = 18 WHERE kode = 'A-01';
-- UPDATE ini juga TIDAK memicu trigger karena kolom stok tidak disebut.
UPDATE barang SET nama = 'Pensil HB' WHERE kode = 'A-01';

SELECT a.id, a.waktu, a.keterangan FROM audit AS a ORDER BY a.id;
SELECT b.kode, b.nama, b.stok FROM barang AS b ORDER BY b.kode;

-- -----------------------------------------------------------------------------
-- 4. BEFORE DELETE: mengizinkan atau memblokir penghapusan
-- -----------------------------------------------------------------------------
-- RAISE(IGNORE) membatalkan DELETE secara diam-diam. Ini aman untuk demo karena
-- tidak menghasilkan pesan error. Untuk aplikasi nyata, RAISE(ABORT, 'pesan')
-- lebih informatif, tetapi akan menghentikan eksekusi file SQL.
SELECT '=== 4. Trigger BEFORE DELETE ===' AS label;

CREATE TRIGGER barang_jaga_hapus
BEFORE DELETE ON barang
WHEN OLD.kode = 'A-02'
BEGIN
  SELECT RAISE(IGNORE);
END;

-- Kedua DELETE dijalankan; hanya A-03 yang benar-benar terhapus.
DELETE FROM barang WHERE kode = 'A-02';
DELETE FROM barang WHERE kode = 'A-03';

SELECT b.kode, b.nama, b.stok FROM barang AS b ORDER BY b.kode;

SELECT '=== 4b. Audit setelah penghapusan ===' AS label;
SELECT a.id, a.waktu, a.keterangan FROM audit AS a ORDER BY a.id;

-- -----------------------------------------------------------------------------
-- 5. Trigger pada UPSERT dan urutan eksekusi
-- -----------------------------------------------------------------------------
-- UPSERT yang memperbarui baris memicu AFTER UPDATE; yang menyisipkan memicu
-- AFTER INSERT. Kedua trigger di atas juga ikut berjalan.
SELECT '=== 5. UPSERT memicu trigger ===' AS label;

INSERT INTO barang (kode, nama, stok, harga) VALUES
  ('A-01', 'Pensil HB', 2, 2600.0),
  ('A-04', 'Map', 6, 3000.0)
ON CONFLICT(kode) DO UPDATE SET
  stok = barang.stok + excluded.stok;

SELECT b.kode, b.nama, b.stok FROM barang AS b ORDER BY b.kode;

SELECT '=== 5b. Audit terakhir ===' AS label;
SELECT a.id, a.keterangan FROM audit AS a ORDER BY a.id;

-- -----------------------------------------------------------------------------
-- 6. DROP TRIGGER serta batasan trigger di SQLite
-- -----------------------------------------------------------------------------
-- Trigger tidak bisa di-UPDATE; harus dihapus lalu dibuat ulang.
-- SQLite juga tidak mendukung `FOR EACH ROW` (semuanya per baris) dan tidak
-- punya trigger AFTER SELECT.
SELECT '=== 6. Menghapus dan membuat ulang trigger ===' AS label;

DROP TRIGGER barang_setelah_insert;

CREATE TRIGGER barang_setelah_insert
AFTER INSERT ON barang
BEGIN
  INSERT INTO audit (waktu, keterangan)
  VALUES ('2026-02-01 10:00:00', 'tambah (baru) ' || NEW.kode);
END;

INSERT INTO barang (kode, nama, stok, harga)
VALUES ('A-05', 'Karet', 9, 1500.0);

SELECT a.id, a.keterangan FROM audit AS a ORDER BY a.id;

-- -----------------------------------------------------------------------------
-- VERIFIKASI SINGKAT
-- -----------------------------------------------------------------------------
SELECT '=== Ringkasan ===' AS label;
SELECT
  (SELECT COUNT(*) FROM barang) AS jumlah_barang,
  (SELECT COUNT(*) FROM audit) AS jumlah_audit,
  (SELECT SUM(stok) FROM barang) AS total_stok;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Buat trigger AFTER INSERT pada tabel baru `pelanggan` yang
--               menulis keterangan ke tabel audit, lalu sisipkan satu baris.
-- 2. [Mudah]    Tampilkan isi tabel audit terurut berdasarkan id.
-- 3. [Sedang]   Buat trigger AFTER UPDATE OF harga dengan WHEN yang hanya
--               aktif jika harga berubah lebih dari 1000, lalu uji dua UPDATE:
--               satu yang memicu dan satu yang tidak.
-- 4. [Sedang]   Buat trigger BEFORE DELETE yang memakai RAISE(IGNORE) untuk
--               melindungi barang dengan kode 'A-01', lalu jalankan DELETE.
-- 5. [Tantangan] Gabungkan UPSERT dengan trigger audit: sisipkan tiga baris
--               sekaligus (satu baris lama, dua baris baru), lalu tunjukkan
--               bahwa 3 entri audit baru muncul dengan urutan yang jelas.
-- =============================================================================
