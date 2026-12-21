-- =============================================================================
-- MATERI 18 - VIEW & TRANSAKSI
-- =============================================================================
--
-- PRASYARAT : materi 07 (UPDATE/DELETE), materi 12 (LEFT JOIN)
-- ESTIMASI  : 45 menit
-- FILE      : 02_relasional/18_view_transaksi.sql
--
-- PETA BAGIAN:
--   1. Tabel akun & mutasi
--   2. CREATE VIEW
--   3. Transaksi sukses: BEGIN -> COMMIT
--   4. Transaksi dibatalkan: ROLLBACK
--   5. SAVEPOINT: rollback sebagian
--   6. CREATE VIEW juga ikut transaksi
--   7. Ringkasan
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 02_relasional/18_view_transaksi.sql"
--   bash      : sqlite3 :memory: < 02_relasional/18_view_transaksi.sql
--
-- CATATAN:
--   Semua perubahan di sini terjadi di database :memory:, jadi tidak ada file
--   yang tersisa. BEGIN membuka transaksi, COMMIT menyimpan, ROLLBACK
--   membatalkan semua perubahan sejak BEGIN. View tidak menyimpan data; ia
--   menyimpan query yang dijalankan setiap kali view dibaca.
-- =============================================================================

-- Pengaturan tampilan klien sqlite3 (dot-command, bukan perintah SQL).
.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. Tabel akun & mutasi
-- -----------------------------------------------------------------------------
-- Saldo tidak boleh negatif; setiap mutasi harus bertanda DEBIT atau KREDIT
-- dengan jumlah positif. Tanggal memakai format ISO tetap agar urutannya pasti.
CREATE TABLE akun (
  kode  TEXT PRIMARY KEY,
  nama  TEXT NOT NULL,
  saldo INTEGER NOT NULL CHECK (saldo >= 0)
);

CREATE TABLE mutasi (
  id        INTEGER PRIMARY KEY,
  kode_akun TEXT NOT NULL REFERENCES akun(kode),
  jenis     TEXT NOT NULL CHECK (jenis IN ('DEBIT', 'KREDIT')),
  jumlah    INTEGER NOT NULL CHECK (jumlah > 0),
  tanggal   TEXT NOT NULL
);

INSERT INTO akun (kode, nama, saldo) VALUES
  ('A01', 'Andi', 1000000),
  ('A02', 'Budi',  500000),
  ('A03', 'Siti',  750000);

SELECT '=== 1. Data awal akun ===' AS label;
SELECT kode, nama, saldo FROM akun ORDER BY kode;

-- -----------------------------------------------------------------------------
-- 2. CREATE VIEW
-- -----------------------------------------------------------------------------
-- View menyederhanakan query yang dipakai berulang. `ringkasan_akun` menggabung
-- saldo dengan banyaknya mutasi. `akun_aktif` memakai view pertama sebagai
-- sumber: view boleh dibangun di atas view lain.
SELECT '=== 2. Membuat view ===' AS label;
CREATE VIEW ringkasan_akun AS
SELECT a.kode,
       a.nama,
       a.saldo,
       COUNT(m.id) AS jumlah_mutasi
FROM akun a
LEFT JOIN mutasi m ON m.kode_akun = a.kode
GROUP BY a.kode, a.nama, a.saldo;

CREATE VIEW akun_aktif AS
SELECT kode, nama, saldo, jumlah_mutasi
FROM ringkasan_akun
WHERE jumlah_mutasi > 0;

SELECT kode, nama, saldo, jumlah_mutasi FROM ringkasan_akun ORDER BY kode;

SELECT '=== 2. View belum punya mutasi ===' AS label;
SELECT kode, nama FROM akun_aktif ORDER BY kode;

-- -----------------------------------------------------------------------------
-- 3. Transaksi sukses: BEGIN -> COMMIT
-- -----------------------------------------------------------------------------
-- Empat perintah di bawah adalah SATU kesatuan. COMMIT membuat semuanya permanen
-- sekaligus. Bila salah satu gagal, seluruh transaksi bisa dibatalkan.
SELECT '=== 3. Transaksi transfer (COMMIT) ===' AS label;
BEGIN;
UPDATE akun SET saldo = saldo - 200000 WHERE kode = 'A01';
UPDATE akun SET saldo = saldo + 200000 WHERE kode = 'A02';
INSERT INTO mutasi (id, kode_akun, jenis, jumlah, tanggal)
VALUES (1, 'A01', 'DEBIT', 200000, '2026-12-20');
INSERT INTO mutasi (id, kode_akun, jenis, jumlah, tanggal)
VALUES (2, 'A02', 'KREDIT', 200000, '2026-12-20');
COMMIT;

SELECT kode, nama, saldo FROM akun ORDER BY kode;
SELECT kode, nama, saldo, jumlah_mutasi FROM ringkasan_akun ORDER BY kode;

-- -----------------------------------------------------------------------------
-- 4. Transaksi dibatalkan: ROLLBACK
-- -----------------------------------------------------------------------------
-- Perubahan terlihat DALAM transaksi, lalu hilang setelah ROLLBACK. Ini cara
-- aman mencoba serangkaian UPDATE tanpa merusak data asli.
SELECT '=== 4. Di dalam transaksi (belum disimpan) ===' AS label;
BEGIN;
UPDATE akun SET saldo = saldo - 300000 WHERE kode = 'A03';
UPDATE akun SET saldo = saldo + 300000 WHERE kode = 'A01';
INSERT INTO mutasi (id, kode_akun, jenis, jumlah, tanggal)
VALUES (3, 'A03', 'DEBIT', 300000, '2026-12-21');
INSERT INTO mutasi (id, kode_akun, jenis, jumlah, tanggal)
VALUES (4, 'A01', 'KREDIT', 300000, '2026-12-21');

SELECT kode, saldo FROM akun ORDER BY kode;
SELECT kode, nama, saldo, jumlah_mutasi FROM ringkasan_akun ORDER BY kode;

SELECT '=== 4. Setelah ROLLBACK ===' AS label;
ROLLBACK;
SELECT kode, saldo FROM akun ORDER BY kode;
SELECT kode, nama, saldo, jumlah_mutasi FROM ringkasan_akun ORDER BY kode;

-- -----------------------------------------------------------------------------
-- 5. SAVEPOINT: rollback sebagian
-- -----------------------------------------------------------------------------
-- SAVEPOINT membuat titik awal di dalam transaksi. ROLLBACK TO hanya membatalkan
-- perubahan setelah titik itu; RELEASE menutup titik tanpa membatalkan.
SELECT '=== 5. Savepoint ===' AS label;
BEGIN;
UPDATE akun SET saldo = saldo - 50000 WHERE kode = 'A02';
SAVEPOINT titik;
UPDATE akun SET saldo = saldo - 50000 WHERE kode = 'A02';

SELECT '=== 5. Sebelum ROLLBACK TO ===' AS label;
SELECT kode, saldo FROM akun WHERE kode = 'A02' ORDER BY kode;

ROLLBACK TO titik;
RELEASE titik;

SELECT '=== 5. Sesudah ROLLBACK TO ===' AS label;
SELECT kode, saldo FROM akun WHERE kode = 'A02' ORDER BY kode;
COMMIT;

SELECT '=== 5. Saldo akhir ===' AS label;
SELECT kode, saldo FROM akun ORDER BY kode;

-- -----------------------------------------------------------------------------
-- 6. CREATE VIEW juga ikut transaksi
-- -----------------------------------------------------------------------------
-- DDL (CREATE/ALTER/DROP) di SQLite juga transaksional. View yang dibuat di
-- bawah dibatalkan, sehingga tidak muncul di sqlite_master.
SELECT '=== 6. View sebelum percobaan ===' AS label;
SELECT name FROM sqlite_master WHERE type = 'view' ORDER BY name;

BEGIN;
CREATE VIEW view_sementara AS SELECT kode FROM akun;
ROLLBACK;

SELECT '=== 6. View sesudah ROLLBACK ===' AS label;
SELECT name FROM sqlite_master WHERE type = 'view' ORDER BY name;

-- -----------------------------------------------------------------------------
-- 7. Ringkasan
-- -----------------------------------------------------------------------------
-- Pakai transaksi untuk operasi yang harus berhasil semua atau tidak sama
-- sekali (misalnya memindahkan saldo antarakun).
SELECT '=== 7. Ringkasan ===' AS label;
SELECT 'BEGIN'     AS perintah, 'membuka transaksi' AS arti
UNION ALL SELECT 'COMMIT',   'menyimpan semua perubahan'
UNION ALL SELECT 'ROLLBACK', 'membatalkan semua perubahan'
UNION ALL SELECT 'SAVEPOINT', 'titik awal di dalam transaksi'
ORDER BY perintah;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Buat view `daftar_akun` yang menampilkan `kode` dan `nama`
--               dari tabel akun, lalu baca dengan ORDER BY kode.
-- 2. [Mudah]    Jalankan `BEGIN; UPDATE akun SET saldo = saldo + 1000 WHERE
--               kode = 'A01'; ROLLBACK;` lalu buktikan saldonya tidak berubah.
-- 3. [Sedang]   Lakukan transfer 100000 dari A03 ke A02 di dalam satu transaksi
--               yang diakhiri COMMIT. Sertakan dua baris mutasi.
-- 4. [Sedang]   Ulangi transfer di atas, tetapi akhiri dengan ROLLBACK. Tampilkan
--               saldo sebelum dan sesudah untuk membuktikan tidak ada yang
--               tersimpan.
-- 5. [Tantangan] Buat transaksi dengan SAVEPOINT: lakukan dua UPDATE berturut,
--               batalkan hanya UPDATE kedua dengan ROLLBACK TO, lalu COMMIT.
--               Tampilkan saldo akhir dan jelaskan mengapa UPDATE pertama tetap
--               tersimpan.
-- =============================================================================
