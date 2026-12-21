-- =============================================================================
-- MATERI 11 - INNER JOIN
-- =============================================================================
--
-- PRASYARAT : materi 10 (DISTINCT & alias)
-- ESTIMASI  : 40 menit
-- FILE      : 02_relasional/11_join_inner.sql
--
-- PETA BAGIAN:
--   1. Kenapa data dipisah ke beberapa tabel
--   2. INNER JOIN dasar
--   3. Kunci asing sebagai penghubung
--   4. Kolom ambiguous dan awalan tabel
--   5. Alias tabel pada JOIN
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 02_relasional/11_join_inner.sql"
--   bash      : sqlite3 :memory: < 02_relasional/11_join_inner.sql
--
-- CATATAN:
--   INNER JOIN hanya mengembalikan baris yang punya pasangan di kedua tabel.
--   Baris dengan kunci asing NULL atau tanpa pasangan tidak muncul.
--   Jika dua tabel punya kolom bernama sama, awali dengan nama/alias tabel
--   supaya SQLite tidak bingung (error: ambiguous column name).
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
-- 1. Kenapa data dipisah
-- -----------------------------------------------------------------------------
-- Menyimpan nama kota berulang kali di tabel siswa menciptakan redundansi.
-- Kita simpan kota sekali di tabel `kota`, lalu siswa cukup menyimpan `kota_id`.
SELECT '=== 1. Tabel siswa ===' AS label;
SELECT id, nama, kota_id FROM siswa ORDER BY id;

SELECT '=== 1b. Tabel kota ===' AS label;
SELECT id, nama FROM kota ORDER BY id;

-- -----------------------------------------------------------------------------
-- 2. INNER JOIN dasar
-- -----------------------------------------------------------------------------
-- Bentuk umum:
--   SELECT ... FROM tabel_a INNER JOIN tabel_b ON tabel_a.kunci = tabel_b.kunci;
-- `ON` menentukan syarat pencocokan baris. Kata `INNER` boleh dihilangkan:
-- `JOIN` saja berarti INNER JOIN.
SELECT '=== 2. INNER JOIN ===' AS label;
SELECT siswa.nama AS nama_siswa, kota.nama AS nama_kota
FROM siswa
INNER JOIN kota ON siswa.kota_id = kota.id
ORDER BY siswa.id;

-- Perhatikan: Rani tidak muncul (kota_id NULL) dan Yogyakarta tidak muncul
-- (tidak ada siswa yang memilihnya). INNER JOIN hanya mengambil irisan.

-- -----------------------------------------------------------------------------
-- 3. Kunci asing sebagai penghubung
-- -----------------------------------------------------------------------------
-- `REFERENCES kota(id)` pada `siswa.kota_id` mendokumentasikan bahwa nilai
-- tersebut harus merujuk ke baris di tabel kota. `.schema` menampilkan relasinya.
SELECT '=== 3. Kunci asing ===' AS label;
.schema siswa
SELECT count(*) AS siswa_terhubung FROM siswa WHERE kota_id IS NOT NULL;

-- -----------------------------------------------------------------------------
-- 4. Kolom ambiguous
-- -----------------------------------------------------------------------------
-- Kedua tabel punya kolom `nama`, sehingga `SELECT nama FROM siswa JOIN kota`
-- akan menghasilkan error "ambiguous column name: nama".
-- Solusinya: awali kolom dengan nama tabel, misalnya `siswa.nama`.
SELECT '=== 4. Kolom dikualifikasi ===' AS label;
SELECT
  siswa.id AS id_siswa,
  siswa.nama AS nama_siswa,
  kota.nama AS nama_kota
FROM siswa
JOIN kota ON siswa.kota_id = kota.id
ORDER BY id_siswa;

-- -----------------------------------------------------------------------------
-- 5. Alias tabel pada JOIN
-- -----------------------------------------------------------------------------
-- Alias memperpendek penulisan dan membuat query lebih mudah dibaca.
-- Setelah diberi alias, nama tabel asli tidak bisa dipakai lagi di query itu.
SELECT '=== 5. Alias tabel ===' AS label;
SELECT
  s.nama AS siswa,
  k.nama AS kota
FROM siswa AS s
JOIN kota AS k ON s.kota_id = k.id
ORDER BY k.nama, s.nama;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Tampilkan nama siswa dan nama kota untuk semua siswa yang
--               kota_id-nya terisi, urut menurut id siswa.
-- 2. [Mudah]    Tambah satu baris kota bernama 'Malang' dengan id 5, lalu
--               tampilkan semua kota urut menurut id.
-- 3. [Sedang]   Tampilkan siswa yang kotanya 'Jakarta' atau 'Bandung' memakai
--               INNER JOIN dan WHERE, urut menurut nama kota lalu nama siswa.
-- 4. [Sedang]   Ubah query yang salah `SELECT nama FROM siswa JOIN kota ...`
--               menjadi query yang benar dengan awalan tabel, lalu jelaskan error
--               yang muncul sebelumnya.
-- 5. [Tantangan] Buat tabel ketiga `nilai` (siswa_id, mata_kuliah, skor), isi tiga
--               baris, lalu gabungkan tiga tabel dengan dua INNER JOIN sehingga
--               menampilkan nama siswa, nama kota, dan skor.
-- =============================================================================
