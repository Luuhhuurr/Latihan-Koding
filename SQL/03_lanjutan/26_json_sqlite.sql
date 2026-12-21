-- =============================================================================
-- MATERI 26 - JSON DI SQLITE
-- =============================================================================
--
-- PRASYARAT : materi 19 (CASE), materi 20 (fungsi string)
-- ESTIMASI  : 40 menit
-- FILE      : 03_lanjutan/26_json_sqlite.sql
--
-- PETA BAGIAN:
--   1. JSON disimpan sebagai teks pada kolom
--   2. json_valid: memeriksa JSON yang sah
--   3. json_extract: mengambil nilai dengan path
--   4. json_each: menjadikan array/objek sebagai baris
--   5. json_array & json_object: membuat JSON dari SQL
--   6. Memfilter dan mengagregasi isi JSON
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 03_lanjutan/26_json_sqlite.sql"
--   bash      : sqlite3 :memory: < 03_lanjutan/26_json_sqlite.sql
--
-- CATATAN:
--   SQLite tidak punya tipe JSON tersendiri: JSON disimpan sebagai TEXT biasa.
--   Fungsi JSON1 sudah menjadi bawaan SQLite sejak versi 3.38, jadi tidak perlu
--   extension tambahan. Semua output diurutkan agar deterministik.
--   Operator `->` menghasilkan JSON, sedangkan `->>` menghasilkan teks SQL polos.
-- =============================================================================

.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. JSON disimpan sebagai teks pada kolom
-- -----------------------------------------------------------------------------
-- Kita memakai kolom TEXT biasa. Keuntungannya: fleksibel untuk atribut yang
-- tidak tetap. Kekurangannya: bukan relasional, jadi sulit di-index per kunci.
SELECT '=== 1. Menyiapkan data JSON ===' AS label;

CREATE TABLE profil (
  id INTEGER PRIMARY KEY,
  nama TEXT NOT NULL,
  data TEXT NOT NULL
);

INSERT INTO profil (id, nama, data) VALUES
  (1, 'Budi', '{"kota":"Bandung","hobi":["membaca","lari"],"aktif":true,"skor":88}'),
  (2, 'Sari', '{"kota":"Surabaya","hobi":["memasak"],"aktif":false,"skor":95}'),
  (3, 'Andi', '{"kota":"Bandung","hobi":[],"aktif":true,"skor":72}');

SELECT p.id, p.nama, p.data FROM profil AS p ORDER BY p.id;

-- -----------------------------------------------------------------------------
-- 2. json_valid: memeriksa JSON yang sah
-- -----------------------------------------------------------------------------
-- json_valid(x) returns 1 untuk JSON sah, 0 untuk JSON rusak, NULL untuk NULL.
-- Pakai ini sebagai penjaga sebelum mengambil data dari sumber eksternal.
SELECT '=== 2. json_valid ===' AS label;

SELECT
  json_valid('{"a":1}') AS objek_sah,
  json_valid('[1,2,3]') AS array_sah,
  json_valid('{a:1}') AS rusak,
  json_valid(NULL) AS input_null;

SELECT p.id, p.nama, json_valid(p.data) AS sah FROM profil AS p ORDER BY p.id;

-- Baris dengan JSON rusak bisa disaring sebelum diproses lebih lanjut.
SELECT p.id, p.nama
FROM profil AS p
WHERE json_valid(p.data) = 1
ORDER BY p.id;

-- -----------------------------------------------------------------------------
-- 3. json_extract: mengambil nilai dengan path
-- -----------------------------------------------------------------------------
-- Path selalu diawali `$`. `$.kota` = kunci objek, `$.hobi[0]` = elemen array.
-- json_extract mengembalikan tipe SQLite: true/false menjadi 1/0.
SELECT '=== 3. json_extract ===' AS label;

SELECT
  p.id,
  p.nama,
  json_extract(p.data, '$.kota') AS kota,
  json_extract(p.data, '$.skor') AS skor,
  json_extract(p.data, '$.aktif') AS aktif,
  json_extract(p.data, '$.hobi[0]') AS hobi_pertama
FROM profil AS p
ORDER BY p.id;

-- Operator `->` (JSON) dan `->>` (teks) adalah pintasan untuk json_extract.
SELECT '=== 3b. Operator -> dan ->> ===' AS label;

SELECT
  p.id,
  p.data -> '$.kota' AS kota_json,
  p.data ->> '$.kota' AS kota_teks,
  p.data ->> '$.hobi[1]' AS hobi_kedua
FROM profil AS p
ORDER BY p.id;

-- -----------------------------------------------------------------------------
-- 4. json_each: menjadikan array/objek sebagai baris
-- -----------------------------------------------------------------------------
-- json_each menghasilkan kolom key, value, type, atom, id, parent, fullkey, path.
-- Karena json_each punya kolom `id`, awali dengan alias tabel agar tidak ambigu.
SELECT '=== 4. json_each pada array ===' AS label;

SELECT
  p.id AS profil_id,
  p.nama,
  je.key AS urutan,
  je.value AS hobi,
  je.type AS tipe_nilai
FROM profil AS p, json_each(p.data, '$.hobi') AS je
ORDER BY p.id, je.key;

SELECT '=== 4b. json_each pada objek ===' AS label;

SELECT
  p.id AS profil_id,
  je.key AS kunci,
  je.value AS nilai,
  je.type AS tipe_nilai
FROM profil AS p, json_each(p.data) AS je
WHERE p.id = 1
ORDER BY je.key;

-- json_array_length berguna untuk jumlah elemen tanpa membuat baris baru.
SELECT '=== 4c. Panjang array ===' AS label;

SELECT p.id, p.nama, json_array_length(p.data, '$.hobi') AS jumlah_hobi
FROM profil AS p
ORDER BY p.id;

-- -----------------------------------------------------------------------------
-- 5. json_array & json_object: membuat JSON dari SQL
-- -----------------------------------------------------------------------------
-- Kebalikan dari json_extract: kita bisa merakit JSON langsung di query.
SELECT '=== 5. Membuat JSON ===' AS label;

SELECT
  json_object('nama', 'Budi', 'umur', 21) AS objek,
  json_array('merah', 'hijau', 3) AS array,
  json_array(
    json_object('id', 1, 'nama', 'A'),
    json_object('id', 2, 'nama', 'B')
  ) AS array_objek;

-- json_group_array adalah agregat: gabungkan banyak baris jadi satu array JSON.
SELECT '=== 5b. Agregat menjadi JSON ===' AS label;

SELECT json_group_array(json_object('id', q.id, 'nama', q.nama)) AS semua_profil
FROM (SELECT p.id, p.nama FROM profil AS p ORDER BY p.id) AS q;

-- -----------------------------------------------------------------------------
-- 6. Memfilter dan mengagregasi isi JSON
-- -----------------------------------------------------------------------------
-- Fungsi JSON bisa dipakai di WHERE, GROUP BY, dan ORDER BY seperti kolom biasa.
SELECT '=== 6a. Filter berdasarkan isi JSON ===' AS label;

SELECT
  p.id,
  p.nama,
  json_extract(p.data, '$.kota') AS kota,
  json_extract(p.data, '$.skor') AS skor
FROM profil AS p
WHERE json_extract(p.data, '$.kota') = 'Bandung'
ORDER BY skor DESC, p.id;

SELECT '=== 6b. Agregasi per kunci JSON ===' AS label;

SELECT
  json_extract(p.data, '$.kota') AS kota,
  COUNT(*) AS jumlah,
  ROUND(AVG(json_extract(p.data, '$.skor')), 2) AS rata_skor
FROM profil AS p
GROUP BY json_extract(p.data, '$.kota')
ORDER BY kota;

-- -----------------------------------------------------------------------------
-- VERIFIKASI SINGKAT
-- -----------------------------------------------------------------------------
SELECT '=== Ringkasan ===' AS label;
SELECT
  COUNT(*) AS total_profil,
  SUM(json_valid(data)) AS json_sah,
  SUM(json_extract(data, '$.aktif')) AS total_aktif
FROM profil;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Tambahkan satu baris profil baru dengan kota "Yogyakarta" dan
--               hobi hanya satu elemen, lalu tampilkan semua profil.
-- 2. [Mudah]    Tampilkan id, nama, dan kota semua profil memakai operator `->>`.
-- 3. [Sedang]   Tampilkan semua hobi dari semua profil dengan json_each, urutkan
--               berdasarkan id profil lalu urutan hobi.
-- 4. [Sedang]   Buat query yang menampilkan profil dengan skor di atas 80 dan
--               kota bukan "Bandung", gunakan json_extract di WHERE.
-- 5. [Tantangan] Gabungkan json_each dengan GROUP BY untuk menghitung jumlah
--               hobi unik per kota, lalu tampilkan hasilnya secara terurut.
-- =============================================================================
