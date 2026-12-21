-- =============================================================================
-- MATERI 20 - FUNGSI STRING
-- =============================================================================
--
-- PRASYARAT : materi 04 (SELECT kolom & alias)
-- ESTIMASI  : 40 menit
-- FILE      : 03_lanjutan/20_fungsi_string.sql
--
-- PETA BAGIAN:
--   1. Data contoh
--   2. length, upper, lower
--   3. trim, ltrim, rtrim
--   4. substr
--   5. replace
--   6. instr & penggabungan teks
--   7. Ringkasan
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 03_lanjutan/20_fungsi_string.sql"
--   bash      : sqlite3 :memory: < 03_lanjutan/20_fungsi_string.sql
--
-- CATATAN:
--   Fungsi string tidak mengubah isi tabel; ia menghasilkan nilai baru pada
--   hasil SELECT. Indeks `substr` dan `instr` di SQLite MULAI DARI 1, bukan 0.
--   `upper`/`lower` hanya mengubah karakter ASCII. Semua SELECT multibar
--   memakai ORDER BY agar hasilnya selalu sama.
-- =============================================================================

-- Pengaturan tampilan klien sqlite3 (dot-command, bukan perintah SQL).
.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. Data contoh
-- -----------------------------------------------------------------------------
-- Kalimat sengaja memuat spasi di awal/akhir, huruf campur, tanda hubung, dan
-- kata 'sql' dengan huruf kecil agar setiap fungsi punya contoh nyata.
CREATE TABLE teks (
  id      INTEGER PRIMARY KEY,
  kalimat TEXT NOT NULL
);

INSERT INTO teks (id, kalimat) VALUES
  (1, '  halo DUNIA  '),
  (2, 'SQLite itu Mudah'),
  (3, 'belajar-sql-bareng'),
  (4, '  PELAJARI SQL  '),
  (5, 'sqlite');

SELECT '=== 1. Data contoh ===' AS label;
SELECT id, kalimat FROM teks ORDER BY id;

-- -----------------------------------------------------------------------------
-- 2. length, upper, lower
-- -----------------------------------------------------------------------------
-- `length` menghitung jumlah karakter. `upper`/`lower` mengubah huruf ASCII;
-- karakter di luar ASCII tidak ikut berubah.
SELECT '=== 2. length/upper/lower ===' AS label;
SELECT id,
       length(kalimat)  AS panjang,
       upper(kalimat)   AS huruf_besar,
       lower(kalimat)   AS huruf_kecil
FROM teks
ORDER BY id;

-- -----------------------------------------------------------------------------
-- 3. trim, ltrim, rtrim
-- -----------------------------------------------------------------------------
-- `trim` membuang spasi di kedua ujung; `ltrim` hanya kiri; `rtrim` hanya kanan.
-- Tanda '[' dan ']' dipakai supaya spasi yang tersisa terlihat jelas.
SELECT '=== 3. trim/ltrim/rtrim ===' AS label;
SELECT id,
       '[' || trim(kalimat)  || ']' AS kedua_uung,
       '[' || ltrim(kalimat) || ']' AS sisi_kiri,
       '[' || rtrim(kalimat) || ']' AS sisi_kanan
FROM teks
ORDER BY id;

-- -----------------------------------------------------------------------------
-- 4. substr
-- -----------------------------------------------------------------------------
-- Bentuk: substr(teks, awal) atau substr(teks, awal, panjang). Awal positif
-- dihitung dari kiri mulai 1; awal negatif dihitung dari ujung string.
SELECT '=== 4. substr ===' AS label;
SELECT id,
       substr(kalimat, 1, 5)  AS lima_depan,
       substr(kalimat, -5)    AS lima_belakang,
       substr(kalimat, 8, 3)  AS potong_tengah
FROM teks
ORDER BY id;

-- -----------------------------------------------------------------------------
-- 5. replace
-- -----------------------------------------------------------------------------
-- `replace(teks, lama, baru)` mengganti SEMUA kemunculan. Perhatikan bahwa
-- pencarian bersifat case-sensitive, jadi `sql` dan `SQL` berbeda.
SELECT '=== 5. replace ===' AS label;
SELECT id,
       replace(kalimat, 'sql', 'SQL')          AS ganti_sql,
       replace(trim(kalimat), ' ', '_')       AS spasi_jadi_garis
FROM teks
ORDER BY id;

-- -----------------------------------------------------------------------------
-- 6. instr & penggabungan teks
-- -----------------------------------------------------------------------------
-- `instr(teks, bagian)` mengembalikan posisi 1-based, atau 0 bila tidak ada.
-- Operator `||` menggabungkan dua teks (berbeda dengan `+` untuk angka).
SELECT '=== 6. instr ===' AS label;
SELECT id,
       instr(lower(kalimat), 'sql') AS posisi_sql,
       instr(kalimat, 'tidak_ada')  AS tidak_ketemu
FROM teks
ORDER BY id;

SELECT '=== 6. Contoh posisi ===' AS label;
SELECT substr('SQLite', 1, 2)  AS dua_depan,
       instr('SQLite', 'lite') AS posisi_lite,
       'SQL' || '-' || 'ite'   AS hasil_gabung;

-- -----------------------------------------------------------------------------
-- 7. Ringkasan
-- -----------------------------------------------------------------------------
-- Fungsi-fungsi ini bisa disusun (nested), misalnya
-- `upper(trim(substr(kalimat, 1, 5)))`.
SELECT '=== 7. Ringkasan ===' AS label;
SELECT 'length(x)'    AS fungsi, 'jumlah karakter' AS arti
UNION ALL SELECT 'upper(x)',  'huruf besar ASCII'
UNION ALL SELECT 'lower(x)',  'huruf kecil ASCII'
UNION ALL SELECT 'trim(x)',   'buang spasi di ujung'
UNION ALL SELECT 'substr(x,i,n)', 'potong dari posisi i sepanjang n'
UNION ALL SELECT 'replace(x,a,b)', 'ganti semua a dengan b'
UNION ALL SELECT 'instr(x,a)', 'posisi 1-based atau 0'
ORDER BY fungsi;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Tampilkan `id`, `kalimat`, dan `panjang` dari setiap teks,
--               diurutkan berdasarkan panjang menurun lalu id.
-- 2. [Mudah]    Tampilkan `id` dan hasil `trim(kalimat)` untuk semua baris,
--               diurutkan berdasarkan id.
-- 3. [Sedang]   Ambil tiga karakter pertama dari `trim(kalimat)`, ubah menjadi
--               huruf besar, lalu tampilkan bersama id dan urutkan berdasarkan
--               id.
-- 4. [Sedang]   Ganti semua spasi pada `trim(kalimat)` dengan tanda '-' dan
--               tampilkan juga posisi kemunculan 'sql' (case-insensitive).
--               Urutkan berdasarkan id.
-- 5. [Tantangan] Buat kolom `awalan` (5 karakter pertama), `akhiran` (4 karakter
--               terakhir), dan `bersih` (teks tanpa spasi ujung, semua huruf
--               kecil). Tampilkan id beserta ketiga kolom itu, urutkan berdasarkan
--               `bersih` lalu id.
-- =============================================================================
