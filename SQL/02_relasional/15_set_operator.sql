-- =============================================================================
-- MATERI 15 - OPERATOR HIMPUNAN (SET OPERATOR)
-- =============================================================================
--
-- PRASYARAT : materi 10 (DISTINCT & alias), materi 14 (CTE)
-- ESTIMASI  : 40 menit
-- FILE      : 02_relasional/15_set_operator.sql
--
-- PETA BAGIAN:
--   1. Data contoh: dua tim
--   2. UNION: gabungan tanpa duplikat
--   3. UNION ALL: gabungan dengan duplikat
--   4. INTERSECT: irisan
--   5. EXCEPT: selisih
--   6. Menandai asal baris & aturan operator
--   7. Ringkasan
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 02_relasional/15_set_operator.sql"
--   bash      : sqlite3 :memory: < 02_relasional/15_set_operator.sql
--
-- CATATAN:
--   Operator himpunan menggabungkan BARIS dari dua query, bukan kolom (itu JOIN).
--   Jumlah kolom harus sama dan tipe harus saling cocok. Nama kolom hasil
--   diambil dari SELECT pertama. ORDER BY ditulis di paling akhir, bukan di
--   masing-masing query.
-- =============================================================================

-- Pengaturan tampilan klien sqlite3 (dot-command, bukan perintah SQL).
.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. Data contoh: dua tim
-- -----------------------------------------------------------------------------
-- Kedua tabel sengaja memuat beberapa nama yang sama supaya perilaku duplikat
-- terlihat jelas. Semua SELECT multibar diakhiri ORDER BY.
CREATE TABLE tim_a (
  id   INTEGER PRIMARY KEY,
  nama TEXT NOT NULL
);

CREATE TABLE tim_b (
  id   INTEGER PRIMARY KEY,
  nama TEXT NOT NULL
);

INSERT INTO tim_a (id, nama) VALUES
  (1, 'Andi'),
  (2, 'Budi'),
  (3, 'Siti'),
  (4, 'Dewi');

INSERT INTO tim_b (id, nama) VALUES
  (1, 'Budi'),
  (2, 'Eko'),
  (3, 'Siti'),
  (4, 'Fajar');

SELECT '=== 1. Data contoh: tim_a ===' AS label;
SELECT id, nama FROM tim_a ORDER BY id;

SELECT '=== 1. Data contoh: tim_b ===' AS label;
SELECT id, nama FROM tim_b ORDER BY id;

-- -----------------------------------------------------------------------------
-- 2. UNION: gabungan tanpa duplikat
-- -----------------------------------------------------------------------------
-- UNION membuang baris yang identik. 'Budi' dan 'Siti' hanya muncul sekali.
-- Alias `anggota` berasal dari SELECT pertama.
SELECT '=== 2. UNION ===' AS label;
SELECT nama AS anggota FROM tim_a
UNION
SELECT nama FROM tim_b
ORDER BY anggota;

-- -----------------------------------------------------------------------------
-- 3. UNION ALL: gabungan dengan duplikat
-- -----------------------------------------------------------------------------
-- UNION ALL mempertahankan semua baris, jadi lebih cepat karena tidak perlu
-- memeriksa duplikat. Gunakan jika duplikat memang diinginkan.
SELECT '=== 3. UNION ALL ===' AS label;
SELECT nama AS anggota FROM tim_a
UNION ALL
SELECT nama FROM tim_b
ORDER BY anggota;

SELECT '=== 3. Perbandingan jumlah baris ===' AS label;
WITH gabung_semua AS (
  SELECT nama FROM tim_a UNION ALL SELECT nama FROM tim_b
),
gabung_unik AS (
  SELECT nama FROM tim_a UNION SELECT nama FROM tim_b
)
SELECT (SELECT COUNT(*) FROM gabung_semua) AS dengan_duplikat,
       (SELECT COUNT(*) FROM gabung_unik)   AS tanpa_duplikat;

-- -----------------------------------------------------------------------------
-- 4. INTERSECT: irisan
-- -----------------------------------------------------------------------------
-- INTERSECT menampilkan baris yang muncul di KEDUA query. Duplikat dibuang.
SELECT '=== 4. INTERSECT ===' AS label;
SELECT nama AS anggota FROM tim_a
INTERSECT
SELECT nama FROM tim_b
ORDER BY anggota;

-- -----------------------------------------------------------------------------
-- 5. EXCEPT: selisih
-- -----------------------------------------------------------------------------
-- EXCEPT menampilkan baris dari query pertama yang TIDAK ada di query kedua.
-- Arahnya penting: tukar kedua query maka hasilnya berubah.
SELECT '=== 5. EXCEPT: hanya di tim_a ===' AS label;
SELECT nama AS hanya_di_a FROM tim_a
EXCEPT
SELECT nama FROM tim_b
ORDER BY hanya_di_a;

SELECT '=== 5. EXCEPT: hanya di tim_b ===' AS label;
SELECT nama AS hanya_di_b FROM tim_b
EXCEPT
SELECT nama FROM tim_a
ORDER BY hanya_di_b;

-- -----------------------------------------------------------------------------
-- 6. Menandai asal baris & aturan operator
-- -----------------------------------------------------------------------------
-- Trik umum: tambahkan kolom teks tetap di tiap query untuk mengetahui sumber
-- baris. Kolom tambahan harus berada di posisi yang sama pada kedua SELECT.
SELECT '=== 6. Gabungan dengan penanda sumber ===' AS label;
SELECT 'A' AS sumber, nama FROM tim_a
UNION ALL
SELECT 'B' AS sumber, nama FROM tim_b
ORDER BY sumber, nama;

SELECT '=== 6. Aturan ===' AS label;
SELECT 'jumlah kolom sama'     AS aturan_1,
       'tipe kolom cocok'      AS aturan_2,
       'alias dari SELECT#1'   AS aturan_3,
       'ORDER BY di akhir'     AS aturan_4;

-- -----------------------------------------------------------------------------
-- 7. Ringkasan
-- -----------------------------------------------------------------------------
-- Operator ini sendiri bisa dipakai untuk membuat tabel ringkasan kecil dari
-- literal. Tetap diurutkan dengan ORDER BY agar urutannya pasti.
SELECT '=== 7. Ringkasan operator ===' AS label;
SELECT 'UNION'          AS operator, 'baris unik dari kedua query' AS arti
UNION ALL SELECT 'UNION ALL',    'semua baris, duplikat dipertahankan'
UNION ALL SELECT 'INTERSECT',    'baris yang ada di kedua query'
UNION ALL SELECT 'EXCEPT',       'baris query pertama saja'
ORDER BY operator;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Tampilkan semua nama dari tim_a dan tim_b tanpa duplikat,
--               diurutkan menurut abjad.
-- 2. [Mudah]    Tampilkan semua nama dari kedua tim termasuk duplikat, lalu
--               urutkan berdasarkan nama.
-- 3. [Sedang]   Tampilkan nama yang hanya ada di tim_b, diurutkan menurut abjad.
-- 4. [Sedang]   Gabungkan kedua tabel dengan kolom `sumber` ('A' atau 'B') dan
--               kolom `id`, lalu urutkan berdasarkan sumber dan id.
-- 5. [Tantangan] Buat query yang menampilkan tiga kelompoksekaligus: `irisan`,
--               `hanya_a`, dan `hanya_b` lewat tiga SELECT yang digabung dengan
--               UNION ALL. Sertakan kolom `kelompok`, lalu urutkan berdasarkan
--               kelompok dan nama.
-- =============================================================================
