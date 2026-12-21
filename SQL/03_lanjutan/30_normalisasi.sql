-- =============================================================================
-- MATERI 30 - NORMALISASI 1NF / 2NF / 3NF
-- =============================================================================
--
-- PRASYARAT : materi 03 (CREATE TABLE) & 11 (JOIN)
-- ESTIMASI  : 45 menit
-- FILE      : 03_lanjutan/30_normalisasi.sql
--
-- PETA BAGIAN:
--   1. Kenapa normalisasi
--   2. 1NF: hilangkan grup berulang
--   3. 2NF: hilangkan ketergantungan parsial
--   4. 3NF: hilangkan ketergantungan transitif
--   5. Hasil akhir & trade-off
--   +  Latihan
--
-- CARA MENJALANKAN:
--   PowerShell: sqlite3 :memory: ".read 03_lanjutan/30_normalisasi.sql"
--   bash      : sqlite3 :memory: < 03_lanjutan/30_normalisasi.sql
--
-- CATATAN:
--   Tabel `mentah` sengaja dibuat buruk untuk diperlihatkan masalahnya.
--   Semua tabel di sini dibuat di database :memory: sehingga tidak meninggalkan file.
-- =============================================================================

.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. Masalah awal
-- -----------------------------------------------------------------------------
SELECT '=== 1. Tabel mentah (belum 1NF) ===' AS label;
CREATE TABLE mentah (
  siswa TEXT,
  kelas TEXT,
  hobi TEXT,
  wali TEXT,
  telepon_wali TEXT
);
INSERT INTO mentah VALUES
  ('Budi', '12A', 'Sepak Bola, Membaca', 'Pak Adi', '081-111'),
  ('Budi', '12A', 'Sepak Bola, Membaca', 'Pak Adi', '081-111');
SELECT * FROM mentah ORDER BY siswa, hobi;
-- Masalah: sel hobi berisi banyak nilai, dan baris duplikat.

-- -----------------------------------------------------------------------------
-- 2. 1NF
-- -----------------------------------------------------------------------------
SELECT '=== 2. 1NF: satu nilai per sel ===' AS label;
CREATE TABLE siswa_1nf (
  siswa TEXT NOT NULL,
  kelas TEXT NOT NULL,
  hobi TEXT NOT NULL
);
INSERT INTO siswa_1nf VALUES
  ('Budi', '12A', 'Sepak Bola'),
  ('Budi', '12A', 'Membaca'),
  ('Sari', '12A', 'Menulis');
SELECT * FROM siswa_1nf ORDER BY siswa, hobi;

-- -----------------------------------------------------------------------------
-- 3. 2NF
-- -----------------------------------------------------------------------------
SELECT '=== 3. 2NF: tabel terpisah untuk entitas berbeda ===' AS label;
CREATE TABLE siswa_2nf (
  id INTEGER PRIMARY KEY,
  nama TEXT NOT NULL,
  kelas_id INTEGER NOT NULL
);
CREATE TABLE kelas_2nf (
  id INTEGER PRIMARY KEY,
  nama TEXT NOT NULL,
  wali TEXT NOT NULL
);
CREATE TABLE hobi_2nf (
  siswa_id INTEGER NOT NULL,
  hobi TEXT NOT NULL,
  PRIMARY KEY (siswa_id, hobi)
);
INSERT INTO kelas_2nf VALUES (1, '12A', 'Pak Adi');
INSERT INTO siswa_2nf VALUES (1, 'Budi', 1), (2, 'Sari', 1);
INSERT INTO hobi_2nf VALUES (1, 'Sepak Bola'), (1, 'Membaca'), (2, 'Menulis');
SELECT s.nama, k.nama AS kelas, k.wali
FROM siswa_2nf s JOIN kelas_2nf k ON s.kelas_id = k.id
ORDER BY s.nama;

-- -----------------------------------------------------------------------------
-- 4. 3NF
-- -----------------------------------------------------------------------------
SELECT '=== 4. 3NF: wali tidak duplikat di kelas ===' AS label;
CREATE TABLE wali_3nf (
  id INTEGER PRIMARY KEY,
  nama TEXT NOT NULL,
  telepon TEXT NOT NULL
);
CREATE TABLE kelas_3nf (
  id INTEGER PRIMARY KEY,
  nama TEXT NOT NULL,
  wali_id INTEGER NOT NULL REFERENCES wali_3nf(id)
);
INSERT INTO wali_3nf VALUES (1, 'Pak Adi', '081-111'), (2, 'Bu Rina', '081-222');
INSERT INTO kelas_3nf VALUES (1, '12A', 1), (2, '12B', 2);
SELECT k.nama AS kelas, w.nama AS wali, w.telepon
FROM kelas_3nf k JOIN wali_3nf w ON k.wali_id = w.id
ORDER BY k.nama;

-- -----------------------------------------------------------------------------
-- 5. Trade-off
-- -----------------------------------------------------------------------------
SELECT '=== 5. Join diperlukan setelah normalisasi ===' AS label;
SELECT s.nama, k.nama AS kelas, w.nama AS wali, h.hobi
FROM siswa_2nf s
JOIN kelas_3nf k ON s.kelas_id = k.id
JOIN wali_3nf w ON k.wali_id = w.id
JOIN hobi_2nf h ON h.siswa_id = s.id
ORDER BY s.nama, h.hobi;
