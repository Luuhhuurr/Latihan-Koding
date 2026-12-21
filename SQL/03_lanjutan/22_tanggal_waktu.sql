-- =============================================================================
-- MATERI 22 - TANGGAL & WAKTU
-- =============================================================================
--
-- PRASYARAT : materi 05 (WHERE), materi 06 (ORDER BY)
-- ESTIMASI  : 45 menit
-- FILE      : 03_lanjutan/22_tanggal_waktu.sql
--
-- PETA BAGIAN:
--   1. Data contoh & format ISO
--   2. date() dan modifier
--   3. strftime(): format tampilan
--   4. julianday(): selisih hari
--   5. Filter dan urutan tanggal
--   6. datetime() dan unixepoch()
--   7. Ringkasan & jebakan
--   +  Latihan
--
-- CARA MENJALANKAN (dari folder SQL/):
--   PowerShell: sqlite3 :memory: ".read 03_lanjutan/22_tanggal_waktu.sql"
--   bash      : sqlite3 :memory: < 03_lanjutan/22_tanggal_waktu.sql
--
-- CATATAN:
--   SQLite menyimpan tanggal sebagai TEKS, bukan tipe khusus. Format yang
--   dipakai adalah ISO 8601: `YYYY-MM-DD` untuk tanggal dan
--   `YYYY-MM-DD HH:MM:SS` untuk waktu. Semua contoh memakai tanggal TETAP
--   seperti '2026-12-20' (bukan 'now') agar hasilnya selalu sama setiap kali
--   dijalankan. Semua SELECT multibar memakai ORDER BY.
-- =============================================================================

-- Pengaturan tampilan klien sqlite3 (dot-command, bukan perintah SQL).
.headers on
.mode list
.separator " | "

-- -----------------------------------------------------------------------------
-- 1. Data contoh & format ISO
-- -----------------------------------------------------------------------------
-- Bulan dan hari sengaja ditulis dua digit ('12', '20', '01'). Ini penting
-- karena pengurutan teks akan sama dengan pengurutan kronologis.
CREATE TABLE acara (
  id      INTEGER PRIMARY KEY,
  nama    TEXT NOT NULL,
  tanggal TEXT NOT NULL,
  mulai   TEXT NOT NULL
);

INSERT INTO acara (id, nama, tanggal, mulai) VALUES
  (1, 'Kickoff',       '2026-12-01', '2026-12-01 09:00:00'),
  (2, 'Workshop SQL',  '2026-12-20', '2026-12-20 13:30:00'),
  (3, 'Ujian',         '2026-12-25', '2026-12-25 08:00:00'),
  (4, 'Evaluasi',      '2027-01-05', '2027-01-05 10:15:00');

SELECT '=== 1. Data contoh ===' AS label;
SELECT id, nama, tanggal, mulai FROM acara ORDER BY tanggal, id;

-- -----------------------------------------------------------------------------
-- 2. date() dan modifier
-- -----------------------------------------------------------------------------
-- `date(x, modifier, ...)` mengembalikan tanggal dalam bentuk 'YYYY-MM-DD'.
-- Modifier ditulis sebagai teks, misalnya '+7 days' atau '-1 month'.
SELECT '=== 2. date() dan modifier ===' AS label;
SELECT '2026-12-20'                       AS dasar,
       date('2026-12-20')                  AS sama,
       date('2026-12-20', '+7 days')       AS tujuh_hari_kemudian,
       date('2026-12-20', '-1 month')      AS satu_bulan_sebelumnya,
       date('2026-12-20', 'weekday 1')     AS senin_terdekat,
       date('2026-12-20', 'start of month') AS awal_bulan;

-- -----------------------------------------------------------------------------
-- 3. strftime(): format tampilan
-- -----------------------------------------------------------------------------
-- `strftime(format, x)` mengubah tanggal ke format lain:
-- %d = hari, %m = bulan, %Y = tahun, %H = jam, %M = menit, %w = hari dalam
-- minggu (0 = Minggu), %j = hari ke dalam tahun.
SELECT '=== 3. strftime tanggal ===' AS label;
SELECT id,
       tanggal,
       strftime('%d/%m/%Y', tanggal) AS format_indonesia,
       strftime('%Y-%m', tanggal)    AS bulan_saja,
       strftime('%w', tanggal)       AS hari_ke,
       strftime('%j', tanggal)       AS hari_dalam_tahun
FROM acara
ORDER BY id;

SELECT '=== 3. strftime waktu ===' AS label;
SELECT id,
       mulai,
       strftime('%H:%M', mulai)          AS jam_menit,
       strftime('%d %B %Y', mulai)       AS tanggal_panjang
FROM acara
ORDER BY id;

-- -----------------------------------------------------------------------------
-- 4. julianday(): selisih hari
-- -----------------------------------------------------------------------------
-- `julianday(x)` mengubah tanggal menjadi jumlah hari sejak 4714 SM. Selisih
-- dua julianday langsung memberi jarak dalam hari. CAST dipakai agar output
-- berupa bilangan bulat tanpa desimal.
SELECT '=== 4. Selisih terhadap 2026-12-20 ===' AS label;
SELECT id,
       nama,
       tanggal,
       CAST(ROUND(julianday(tanggal) - julianday('2026-12-20')) AS INTEGER) AS selisih_hari
FROM acara
ORDER BY id;

SELECT '=== 4. Contoh julianday ===' AS label;
SELECT julianday('2026-12-20') AS hari_20,
       julianday('2026-12-25') AS hari_25,
       julianday('2026-12-25') - julianday('2026-12-20') AS jarak;

-- -----------------------------------------------------------------------------
-- 5. Filter dan urutan tanggal
-- -----------------------------------------------------------------------------
-- Karena format ISO memakai padding nol, perbandingan teks BETWEEN dan ORDER BY
-- bekerja seperti perbandingan tanggal yang sebenarnya.
SELECT '=== 5. Acara di bulan Desember 2026 ===' AS label;
SELECT id, nama, tanggal
FROM acara
WHERE tanggal BETWEEN '2026-12-20' AND '2026-12-31'
ORDER BY tanggal, id;

SELECT '=== 5. Urutan kronologis ===' AS label;
SELECT id, nama, tanggal
FROM acara
ORDER BY tanggal, id;

-- -----------------------------------------------------------------------------
-- 6. datetime() dan unixepoch()
-- -----------------------------------------------------------------------------
-- `datetime` menghasilkan 'YYYY-MM-DD HH:MM:SS'. `unixepoch` menghasilkan
-- jumlah detik sejak 1970-01-01 (UTC).
SELECT '=== 6. datetime dengan modifier ===' AS label;
SELECT datetime('2026-12-20 13:30:00')                    AS waktu_asli,
       datetime('2026-12-20 13:30:00', '+2 hours')        AS dua_jam_kemudian,
       datetime('2026-12-20 13:30:00', '-30 minutes')    AS mundur_30_menit;

SELECT '=== 6. unixepoch ===' AS label;
SELECT '2026-12-20' AS tanggal,
       unixepoch('2026-12-20')            AS detik_unix,
       unixepoch('2026-12-20 00:00:00')   AS detik_unix_lengkap;

-- -----------------------------------------------------------------------------
-- 7. Ringkasan & jebakan
-- -----------------------------------------------------------------------------
-- Simpan tanggal dalam format ISO agar bisa diurutkan sebagai teks. Hindari
-- '2026-1-5': sebagai teks ia akan salah urut terhadap '2026-12-20'. Fungsi
-- seperti date('now') sengaja tidak dipakai di sini karena hasilnya berubah
-- menurut hari saat file dijalankan.
SELECT '=== 7. Ringkasan ===' AS label;
SELECT 'date(x, mod)'   AS fungsi, 'tanggal YYYY-MM-DD' AS hasil
UNION ALL SELECT 'strftime(f, x)', 'format bebas'
UNION ALL SELECT 'julianday(x)',   'jumlah hari (untuk selisih)'
UNION ALL SELECT 'datetime(x, mod)', 'tanggal + jam'
UNION ALL SELECT 'unixepoch(x)',   'detik sejak 1970'
ORDER BY fungsi;

-- =============================================================================
-- ===== LATIHAN =====
-- =============================================================================
-- 1. [Mudah]    Tampilkan hasil date('2026-12-20', '+14 days') dan
--               date('2026-12-20', '-2 weeks') dalam satu baris.
-- 2. [Mudah]    Untuk setiap acara, tampilkan `id`, `nama`, dan tanggal dalam
--               format 'DD-MM-YYYY' memakai strftime, diurutkan berdasarkan id.
-- 3. [Sedang]   Hitung selisih hari setiap acara terhadap '2026-12-20' memakai
--               julianday, lalu urutkan berdasarkan selisih menurun dan id.
-- 4. [Sedang]   Tampilkan acara antara '2026-12-15' dan '2026-12-31', sertakan
--               jam dalam format HH:MM, urutkan berdasarkan tanggal lalu id.
-- 5. [Tantangan] Buat daftar lima tanggal berurutan mulai '2026-12-20' dengan
--               memakai CTE rekursif (materi 25): '2026-12-20' sampai
--               '2026-12-24'. Untuk tiap tanggal, tampilkan juga nama hari
--               (strftime('%w')) dan selisih hari terhadap '2026-12-20',
--               diurutkan berdasarkan tanggal.
-- =============================================================================
