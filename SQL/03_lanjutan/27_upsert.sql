-- =============================================================================
-- MATERI 27 - UPSERT (ON CONFLICT)
-- =============================================================================
--
-- PRASYARAT : materi 16 (constraint), materi 07 (UPDATE/RETURNING)
-- ESTIMASI  : 35 menit
-- FILE      : 03_lanjutan/27_upsert.sql
--
-- PETA BAGIAN:
--   1. Konflik kunci dan tabel contoh
--   2. Cara lama: INSERT OR IGNORE / INSERT OR REPLACE
--   3. ON CONFLICT DO NOTHING
--   4. ON CONFLICT DO UPDATE (UPSERT sejati)
--   5. RETURNING setelah UPSERT
--   6. UPSERT banyak baris sekaligus
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 03_lanjutan/27_upsert.sql"
--   bash      : sqlite3 :memory: < 03_lanjutan/27_upsert.sql
--
-- CATATAN:
--   UPSERT = INSERT jika baris belum ada, UPDATE jika sudah ada.
--   `excluded` adalah nama tabel istimewa yang berisi nilai dari VALUES.
--   ON CONFLICT hanya bekerja jika ada constraint UNIQUE/PRIMARY KEY yang cocok.
--   Semua tanggal memakai nilai tetap, bukan fungsi waktu saat ini.
-- =============================================================================

.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. Konflik kunci dan tabel contoh
-- -----------------------------------------------------------------------------
-- Kita punya stok per kode barang. Kode adalah PRIMARY KEY, jadi dua INSERT
-- dengan kode sama akan menimbulkan konflik.
SELECT '=== 1. Tabel dan data awal ===' AS label;

CREATE TABLE stok (
  kode TEXT PRIMARY KEY,
  nama TEXT NOT NULL,
  qty INTEGER NOT NULL DEFAULT 0 CHECK (qty >= 0),
  harga REAL NOT NULL CHECK (harga >= 0),
  update_terakhir TEXT NOT NULL
);

INSERT INTO stok (kode, nama, qty, harga, update_terakhir) VALUES
  ('B-01', 'Pensil', 40, 2500.0, '2026-01-05'),
  ('B-02', 'Buku',   15, 12000.0, '2026-01-05'),
  ('B-03', 'Penggaris', 8, 5000.0, '2026-01-05');

SELECT s.kode, s.nama, s.qty, s.harga, s.update_terakhir
FROM stok AS s
ORDER BY s.kode;

-- -----------------------------------------------------------------------------
-- 2. Cara lama: INSERT OR IGNORE / INSERT OR REPLACE
-- -----------------------------------------------------------------------------
-- OR IGNORE membuang baris baru tanpa pesan. OR REPLACE menghapus baris lama
-- lalu menyisipkan baris baru (bisa mengubah rowid dan memicu ON DELETE).
SELECT '=== 2a. INSERT OR IGNORE ===' AS label;

INSERT OR IGNORE INTO stok (kode, nama, qty, harga, update_terakhir)
VALUES ('B-02', 'Buku edisi baru', 99, 99000.0, '2026-01-06');

SELECT s.kode, s.nama, s.qty FROM stok AS s ORDER BY s.kode;

SELECT '=== 2b. INSERT OR REPLACE ===' AS label;

INSERT OR REPLACE INTO stok (kode, nama, qty, harga, update_terakhir)
VALUES ('B-03', 'Penggaris 30cm', 20, 5500.0, '2026-01-06');

SELECT s.kode, s.nama, s.qty FROM stok AS s ORDER BY s.kode;

-- Kedua cara di atas kurang fleksibel: IGNORE tidak mengubah apa pun, REPLACE
-- menimpa semua kolom (kolom yang tidak disebut jadi NULL/default).
-- -----------------------------------------------------------------------------
-- 3. ON CONFLICT DO NOTHING
-- -----------------------------------------------------------------------------
-- Versi ON CONFLICT yang setara dengan OR IGNORE, tapi lebih eksplisit:
-- kita menyebut constraint mana yang dipantau.
SELECT '=== 3. ON CONFLICT DO NOTHING ===' AS label;

INSERT INTO stok (kode, nama, qty, harga, update_terakhir)
VALUES ('B-01', 'Pensil', 999, 9999.0, '2026-01-07')
ON CONFLICT(kode) DO NOTHING;

SELECT s.kode, s.nama, s.qty FROM stok AS s ORDER BY s.kode;

-- -----------------------------------------------------------------------------
-- 4. ON CONFLICT DO UPDATE (UPSERT sejati)
-- -----------------------------------------------------------------------------
-- Di sini baris lama DIPERBARUI, bukan dibuang. `stok.qty` adalah nilai lama,
-- `excluded.qty` adalah nilai yang dikirim pada INSERT.
SELECT '=== 4. ON CONFLICT DO UPDATE ===' AS label;

INSERT INTO stok (kode, nama, qty, harga, update_terakhir)
VALUES ('B-01', 'Pensil', 10, 2700.0, '2026-01-08')
ON CONFLICT(kode) DO UPDATE SET
  qty = stok.qty + excluded.qty,
  harga = excluded.harga,
  update_terakhir = excluded.update_terakhir;

SELECT s.kode, s.nama, s.qty, s.harga, s.update_terakhir
FROM stok AS s
ORDER BY s.kode;

-- Baris yang benar-benar baru tetap disisipkan seperti biasa.
SELECT '=== 4b. Baris baru tetap masuk ===' AS label;

INSERT INTO stok (kode, nama, qty, harga, update_terakhir)
VALUES ('B-04', 'Spidol', 12, 8000.0, '2026-01-08')
ON CONFLICT(kode) DO UPDATE SET
  qty = stok.qty + excluded.qty;

SELECT s.kode, s.nama, s.qty FROM stok AS s ORDER BY s.kode;

-- -----------------------------------------------------------------------------
-- 5. RETURNING setelah UPSERT
-- -----------------------------------------------------------------------------
-- RETURNING memberi tahu baris mana yang masuk/diperbarui tanpa SELECT ulang.
SELECT '=== 5. UPSERT dengan RETURNING ===' AS label;

INSERT INTO stok (kode, nama, qty, harga, update_terakhir)
VALUES ('B-02', 'Buku', 5, 12500.0, '2026-01-09')
ON CONFLICT(kode) DO UPDATE SET
  qty = stok.qty + excluded.qty,
  update_terakhir = excluded.update_terakhir
RETURNING kode, qty, update_terakhir;

-- -----------------------------------------------------------------------------
-- 6. UPSERT banyak baris sekaligus
-- -----------------------------------------------------------------------------
-- Satu pernyataan INSERT ... VALUES (...), (...) bisa menangani banyak baris.
SELECT '=== 6. UPSERT multi-baris ===' AS label;

INSERT INTO stok (kode, nama, qty, harga, update_terakhir) VALUES
  ('B-01', 'Pensil', 5, 2700.0, '2026-01-10'),
  ('B-03', 'Penggaris 30cm', 3, 5500.0, '2026-01-10'),
  ('B-05', 'Map', 7, 3000.0, '2026-01-10')
ON CONFLICT(kode) DO UPDATE SET
  qty = stok.qty + excluded.qty,
  update_terakhir = excluded.update_terakhir;

SELECT s.kode, s.nama, s.qty, s.harga, s.update_terakhir
FROM stok AS s
ORDER BY s.kode;

-- -----------------------------------------------------------------------------
-- VERIFIKASI SINGKAT
-- -----------------------------------------------------------------------------
SELECT '=== Ringkasan stok ===' AS label;
SELECT
  COUNT(*) AS jumlah_jenis,
  SUM(qty) AS total_qty,
  ROUND(SUM(qty * harga), 2) AS nilai_stok
FROM stok;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Sisipkan barang baru "Karet" (K-01) dengan qty 10 memakai
--               ON CONFLICT DO NOTHING, lalu tampilkan seluruh stok.
-- 2. [Mudah]    Ulangi INSERT kode K-01 dengan qty 4. Amati bahwa baris tidak
--               bertambah karena aturan DO NOTHING.
-- 3. [Sedang]   Ubah pernyataan itu menjadi ON CONFLICT DO UPDATE sehingga qty
--               bertambah 4, lalu cek hasilnya dengan SELECT berurut.
-- 4. [Sedang]   Tambahkan RETURNING pada UPSERT di atas dan jelaskan bedanya
--               dengan SELECT setelah INSERT.
-- 5. [Tantangan] Buat UPSERT tiga baris sekaligus yang menambah qty baris lama
--               dan menyisipkan baris baru, lalu tampilkan ringkasan nilai stok.
-- =============================================================================
