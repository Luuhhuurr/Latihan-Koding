-- =============================================================================
-- MATERI 12 - OUTER JOIN
-- =============================================================================
--
-- PRASYARAT : materi 11 (INNER JOIN)
-- ESTIMASI  : 40 menit
-- FILE      : 02_relasional/12_join_outer.sql
--
-- PETA BAGIAN:
--   1. LEFT JOIN
--   2. RIGHT JOIN
--   3. FULL OUTER JOIN
--   4. Mencari baris tanpa pasangan dengan IS NULL
--   5. Keterbatasan SQLite dan emulasi portabel
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 02_relasional/12_join_outer.sql"
--   bash      : sqlite3 :memory: < 02_relasional/12_join_outer.sql
--
-- CATATAN:
--   Berbeda dengan INNER JOIN, OUTER JOIN tetap mempertahankan baris yang tidak
--   punya pasangan; kolom dari tabel lawan diisi NULL.
--   RIGHT JOIN dan FULL OUTER JOIN hanya didukung SQLite 3.39 ke atas. Di versi
--   lebih lama, tukar posisi tabel dan gunakan LEFT JOIN (lihat bagian 5).
-- =============================================================================

.headers on
.mode list
.separator " | "

CREATE TABLE kota (
  id INTEGER PRIMARY KEY,
  nama TEXT
);
INSERT INTO kota (id, nama) VALUES
  (1, 'Jakarta'),
  (2, 'Bandung'),
  (3, 'Surabaya'),
  (4, 'Yogyakarta');

CREATE TABLE siswa (
  id INTEGER PRIMARY KEY,
  nama TEXT,
  kota_id INTEGER REFERENCES kota(id)
);
INSERT INTO siswa (id, nama, kota_id) VALUES
  (1, 'Andi', 1),
  (2, 'Budi', 2),
  (3, 'Siti', 1),
  (4, 'Dewi', 3),
  (5, 'Rani', NULL);

-- -----------------------------------------------------------------------------
-- 1. LEFT JOIN
-- -----------------------------------------------------------------------------
-- LEFT JOIN mempertahankan SEMUA baris tabel kiri, walau tidak ada pasangan
-- di tabel kanan. Kolom kanan yang tidak ada pasangannya bernilai NULL.
-- Di sini Rani tetap muncul dengan kota NULL.
SELECT '=== 1. LEFT JOIN ===' AS label;
SELECT
  s.id AS id_siswa,
  s.nama AS siswa,
  k.nama AS kota
FROM siswa AS s
LEFT JOIN kota AS k ON s.kota_id = k.id
ORDER BY s.id;

-- -----------------------------------------------------------------------------
-- 2. RIGHT JOIN
-- -----------------------------------------------------------------------------
-- RIGHT JOIN mempertahankan SEMUA baris tabel kanan. Karena Yogyakarta tidak
-- punya siswa, barisnya tetap muncul dengan nama siswa NULL.
SELECT '=== 2. RIGHT JOIN ===' AS label;
SELECT
  k.id AS id_kota,
  s.nama AS siswa,
  k.nama AS kota
FROM siswa AS s
RIGHT JOIN kota AS k ON s.kota_id = k.id
ORDER BY k.id, s.id;

-- -----------------------------------------------------------------------------
-- 3. FULL OUTER JOIN
-- -----------------------------------------------------------------------------
-- FULL OUTER JOIN menggabungkan LEFT dan RIGHT: semua baris dari kedua tabel
-- tetap muncul. Baris tanpa pasangan mendapat NULL di sisi yang kosong.
SELECT '=== 3. FULL OUTER JOIN ===' AS label;
SELECT
  s.nama AS siswa,
  k.nama AS kota
FROM siswa AS s
FULL OUTER JOIN kota AS k ON s.kota_id = k.id
ORDER BY s.id, k.id;

-- -----------------------------------------------------------------------------
-- 4. Baris tanpa pasangan
-- -----------------------------------------------------------------------------
-- Untuk mengambil HANYA baris yang tidak punya pasangan, pakai WHERE kolom
-- dari sisi lawan IS NULL. Perhatikan: `= NULL` SALAH, karena NULL tidak sama
-- dengan apa pun, termasuk NULL.
SELECT '=== 4. Siswa tanpa kota ===' AS label;
SELECT s.nama, k.nama AS kota
FROM siswa AS s
LEFT JOIN kota AS k ON s.kota_id = k.id
WHERE k.id IS NULL
ORDER BY s.id;

SELECT '=== 4b. Kota tanpa siswa ===' AS label;
SELECT s.nama AS siswa, k.nama AS kota
FROM siswa AS s
RIGHT JOIN kota AS k ON s.kota_id = k.id
WHERE s.id IS NULL
ORDER BY k.id;

-- -----------------------------------------------------------------------------
-- 5. Keterbatasan SQLite dan emulasi portabel
-- -----------------------------------------------------------------------------
-- SQLite sebelum 3.39 belum mengenali RIGHT JOIN dan FULL OUTER JOIN.
-- Alternatif portabel:
--   RIGHT JOIN  -> tukar posisi tabel lalu pakai LEFT JOIN
--   FULL OUTER  -> UNION dari LEFT JOIN dan LEFT JOIN dengan tabel ditukar
-- UNION otomatis membuang duplikat, jadi baris yang cocok hanya muncul sekali.
SELECT '=== 5. Emulasi RIGHT JOIN ===' AS label;
SELECT k.nama AS kota, s.nama AS siswa
FROM kota AS k
LEFT JOIN siswa AS s ON s.kota_id = k.id
ORDER BY k.id, s.id;

SELECT '=== 5b. Emulasi FULL OUTER JOIN ===' AS label;
SELECT s.nama AS siswa, k.nama AS kota
FROM siswa AS s
LEFT JOIN kota AS k ON s.kota_id = k.id
UNION
SELECT s.nama, k.nama
FROM kota AS k
LEFT JOIN siswa AS s ON s.kota_id = k.id
WHERE s.id IS NULL
ORDER BY siswa, kota;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Tampilkan semua siswa beserta kotanya memakai LEFT JOIN, urut
--               menurut id siswa.
-- 2. [Mudah]    Tampilkan semua kota beserta siswa di dalamnya memakai RIGHT
--               JOIN, urut menurut id kota.
-- 3. [Sedang]   Tampilkan hanya siswa yang belum punya kota (kota NULL) dengan
--               LEFT JOIN dan WHERE ... IS NULL.
-- 4. [Sedang]   Tampilkan hanya kota yang tidak punya siswa, urut menurut nama
--               kota.
-- 5. [Tantangan] Tulis ulang query FULL OUTER JOIN di atas memakai UNION dan dua
--               LEFT JOIN, lalu bandingkan hasilnya. Jelaskan kenapa `= NULL`
--               tidak bisa dipakai untuk mencari baris tanpa pasangan.
-- =============================================================================
