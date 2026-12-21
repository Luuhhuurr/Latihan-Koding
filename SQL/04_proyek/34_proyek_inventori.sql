-- =============================================================================
-- PROYEK 34 - INVENTORI & LAPORAN
-- =============================================================================
--
-- PRASYARAT : materi 16 (constraint), 18 (transaksi), 09 (GROUP BY)
-- ESTIMASI  : 50 menit
-- FILE      : 04_proyek/34_proyek_inventori.sql
--
-- PETA BAGIAN:
--   1. Schema barang & mutasi
--   2. Seed data
--   3. Transaksi stok
--   4. Laporan nilai & stok minimum
--   5. Verifikasi akhir
--   +  Latihan
--
-- CARA MENJALANKAN:
--   PowerShell: sqlite3 :memory: ".read 04_proyek/34_proyek_inventori.sql"
--   bash      : sqlite3 :memory: < 04_proyek/34_proyek_inventori.sql
--
-- CATATAN:
--   Mutasi stok dicatat di tabel terpisah agar riwayat tidak hilang.
--   Semua laporan diurutkan.
-- =============================================================================

.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. Schema
-- -----------------------------------------------------------------------------
SELECT '=== 1. Schema ===' AS label;
CREATE TABLE barang (
  kode TEXT PRIMARY KEY,
  nama TEXT NOT NULL,
  harga INTEGER NOT NULL CHECK (harga > 0),
  stok INTEGER NOT NULL DEFAULT 0 CHECK (stok >= 0)
);
CREATE TABLE mutasi (
  id INTEGER PRIMARY KEY,
  kode TEXT NOT NULL REFERENCES barang(kode),
  delta INTEGER NOT NULL,
  keterangan TEXT NOT NULL
);

-- -----------------------------------------------------------------------------
-- 2. Seed
-- -----------------------------------------------------------------------------
SELECT '=== 2. Seed ===' AS label;
INSERT INTO barang (kode, nama, harga, stok) VALUES
  ('P01', 'Oli', 45000, 12),
  ('B01', 'Ban', 250000, 4),
  ('A01', 'Aki', 380000, 2);
SELECT kode, nama, harga, stok FROM barang ORDER BY kode;

-- -----------------------------------------------------------------------------
-- 3. Transaksi
-- -----------------------------------------------------------------------------
SELECT '=== 3. Transaksi stok ===' AS label;
BEGIN;
UPDATE barang SET stok = stok + 3 WHERE kode = 'P01';
INSERT INTO mutasi (kode, delta, keterangan) VALUES ('P01', 3, 'penerimaan');
UPDATE barang SET stok = stok - 2 WHERE kode = 'B01' AND stok >= 2;
INSERT INTO mutasi (kode, delta, keterangan) VALUES ('B01', -2, 'penjualan');
COMMIT;
SELECT kode, stok FROM barang ORDER BY kode;

SELECT '=== 3b. Mutasi tercatat ===' AS label;
SELECT id, kode, delta, keterangan FROM mutasi ORDER BY id;

-- -----------------------------------------------------------------------------
-- 4. Laporan
-- -----------------------------------------------------------------------------
SELECT '=== 4. Nilai inventori ===' AS label;
SELECT
  COUNT(*) AS jenis,
  SUM(stok) AS total_stok,
  SUM(harga * stok) AS total_nilai
FROM barang;

SELECT '=== 4b. Nilai per barang ===' AS label;
SELECT kode, nama, harga * stok AS nilai
FROM barang ORDER BY nilai DESC, kode ASC;

SELECT '=== 4c. Stok minimum (< 5) ===' AS label;
SELECT kode, nama, stok FROM barang WHERE stok < 5 ORDER BY stok, kode;

-- -----------------------------------------------------------------------------
-- 5. Verifikasi
-- -----------------------------------------------------------------------------
SELECT '=== 5. Verifikasi ===' AS label;
SELECT b.kode, b.stok, COALESCE(SUM(m.delta), 0) AS total_mutasi
FROM barang b LEFT JOIN mutasi m ON m.kode = b.kode
GROUP BY b.kode, b.stok
ORDER BY b.kode;

-- =============================================================================
-- LATIHAN
-- =============================================================================
-- 1. [Mudah]    Tambah barang baru lewat INSERT dan tampilkan laporan.
-- 2. [Mudah]    Tampilkan barang dengan stok = 0.
-- 3. [Sedang]   Tambah CHECK bahwa mutasi tidak boleh nol.
-- 4. [Sedang]   Buat trigger yang mengubah stok otomatis saat mutasi ditambah.
-- 5. [Tantangan] Buat laporan per bulan memakai strftime pada kolom tanggal.
-- =============================================================================
