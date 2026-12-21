# Belajar & Latihan SQL

Kurikulum **SQL dari nol sampai lanjutan** memakai **SQLite**: dari `SELECT`
pertama sampai JOIN, CTE, window function, JSON, optimasi, keamanan, dan 4
proyek. Setiap file `.sql` bisa dijalankan langsung dengan `sqlite3` memakai
database `:memory:` — **tanpa server, tanpa file database, tanpa installasi**.

Total: **32 materi inti** + **4 proyek** (36 file).

> Semua konsep (`SELECT`, `WHERE`, `JOIN`, `GROUP BY`, transaksi) berlaku juga
> di MySQL/PostgreSQL. Catatan perbedaan sintaks disisipkan di materi yang
> relevan, tetapi demo tetap memakai SQLite agar bisa dijalankan di mana saja.

## Struktur

| Folder | Materi | Fokus |
|--------|--------|-------|
| `01_dasar` | 01-10 | SELECT, tooling sqlite3, CREATE TABLE, INSERT, WHERE, ORDER/LIMIT, UPDATE/DELETE, agregasi, GROUP BY/HAVING, DISTINCT |
| `02_relasional` | 11-18 | INNER/OUTER JOIN, subquery, CTE, set operator, constraint, index & EXPLAIN, view & transaksi |
| `03_lanjutan` | 19-32 | CASE, fungsi string/angka/tanggal, NULL, window function, recursive CTE, JSON, upsert, trigger, CSV, normalisasi, optimasi, keamanan |
| `04_proyek` | 33-36 | To-do, inventori, analitik penjualan, migrasi schema |

## Peta Materi

### 01 - Dasar

| No | File | Topik |
|----|------|-------|
| 01 | `01_hello_sql.sql` | SELECT literal, dot-command, komentar, alias |
| 02 | `02_tooling_sqlite.sql` | `sqlite3 :memory:`, `.mode`, `.headers`, `.tables` |
| 03 | `03_create_table.sql` | CREATE TABLE, INTEGER/TEXT/REAL, PRIMARY KEY |
| 04 | `04_insert_select.sql` | INSERT, SELECT kolom, alias |
| 05 | `05_where_operator.sql` | WHERE, AND/OR, BETWEEN, IN, LIKE |
| 06 | `06_order_limit.sql` | ORDER BY, ASC/DESC, LIMIT, OFFSET |
| 07 | `07_update_delete.sql` | UPDATE, DELETE, WHERE wajib, RETURNING |
| 08 | `08_agregasi.sql` | COUNT, SUM, AVG, MIN, MAX |
| 09 | `09_group_having.sql` | GROUP BY, HAVING, urutan eksekusi |
| 10 | `10_distinct_alias.sql` | DISTINCT, alias kolom & tabel |

### 02 - Relasional

| No | File | Topik |
|----|------|-------|
| 11 | `11_join_inner.sql` | INNER JOIN, foreign key, ambiguity kolom |
| 12 | `12_join_outer.sql` | LEFT/RIGHT/FULL OUTER, keterbatasan SQLite |
| 13 | `13_subquery.sql` | Subquery scalar, IN, EXISTS, correlated |
| 14 | `14_cte.sql` | WITH, CTE dipakai berkali, CTE vs subquery |
| 15 | `15_set_operator.sql` | UNION, UNION ALL, INTERSECT, EXCEPT |
| 16 | `16_constraint.sql` | NOT NULL, UNIQUE, CHECK, DEFAULT, FK |
| 17 | `17_index_explain.sql` | CREATE INDEX, EXPLAIN QUERY PLAN |
| 18 | `18_view_transaksi.sql` | CREATE VIEW, BEGIN/COMMIT/ROLLBACK |

### 03 - Lanjutan

| No | File | Topik |
|----|------|-------|
| 19 | `19_case_expression.sql` | CASE sederhana & searched |
| 20 | `20_fungsi_string.sql` | substr, upper, lower, trim, replace, length |
| 21 | `21_fungsi_angka.sql` | round, abs, min/max skalar, modulo |
| 22 | `22_tanggal_waktu.sql` | date(), strftime(), julianday(), tanggal tetap |
| 23 | `23_null_handling.sql` | IS NULL, COALESCE, NULLIF |
| 24 | `24_window_function.sql` | ROW_NUMBER, RANK, LAG/LEAD, PARTITION BY |
| 25 | `25_recursive_cte.sql` | WITH RECURSIVE, deret & hierarki |
| 26 | `26_json_sqlite.sql` | json_extract, json_each, json_valid |
| 27 | `27_upsert.sql` | ON CONFLICT DO NOTHING / DO UPDATE |
| 28 | `28_trigger.sql` | CREATE TRIGGER, AFTER INSERT/UPDATE |
| 29 | `29_csv.sql` | `.mode csv`, `.import`, `.once` (file sementara) |
| 30 | `30_normalisasi.sql` | 1NF/2NF/3NF, redundansi, foreign key |
| 31 | `31_optimasi_query.sql` | Index, covering index, ANALYZE |
| 32 | `32_keamanan_sql.sql` | SQL injection, `.parameter`, prepared statement |

### 04 - Proyek

| No | File | Proyek |
|----|------|--------|
| 33 | `33_proyek_todo.sql` | Schema & CRUD to-do |
| 34 | `34_proyek_inventori.sql` | Stok & laporan inventori |
| 35 | `35_proyek_analitik.sql` | CTE + window + laporan penjualan |
| 36 | `36_proyek_migrasi.sql` | Version schema, seed, verifikasi |

## Cara Menjalankan

Dari folder `SQL/`, di **PowerShell**:

```powershell
cd "B:\Data\Latihan Koding\SQL"
sqlite3 :memory: ".read 01_dasar/01_hello_sql.sql"
```

Di **bash/Linux/macOS** (redirection `<` tidak didukung PowerShell):

```bash
cd SQL
sqlite3 :memory: < 01_dasar/01_hello_sql.sql
```

Ganti path sesuai materi. Cek SQLite dengan `sqlite3 --version`.

Catatan penting:

- `:memory:` membuat database di RAM. **Tidak ada file `.db` yang dibuat**, jadi
  setiap file SQL berdiri sendiri dan repo tetap bersih.
- Dot-command (`.read`, `.headers`, `.mode`, `.separator`, `.tables`,
  `.parameter`, `.exit`) adalah perintah **klien sqlite3**, bukan SQL.
- Setiap perintah SQL diakhiri `;`.
- Materi 29 memperlihatkan `.once`/`.import` CSV. Filenya dibuat di folder
  sementara sistem dan dijelaskan cara membersihkannya; tidak ada file di repo.

## Konvensi Setiap File

1. Banner komentar `--`: MATERI, PRASYARAT, ESTIMASI, FILE, PETA BAGIAN,
   CARA MENJALANKAN (PowerShell + bash), CATATAN.
2. Bagian bernomor dengan penjelasan Bahasa Indonesia sebelum query.
3. Label output: `SELECT '=== 1. Judul ===' AS label;`.
4. **Setiap SELECT multi-baris diakhiri `ORDER BY`** agar deterministik.
5. Tanggal dan angka memakai nilai tetap (tanpa `random()` / `CURRENT_DATE`).
6. Blok `LATIHAN`: 5 tugas (2 Mudah, 2 Sedang, 1 Tantangan), tanpa jawaban.

## Cara Belajar

Jalankan file → baca label output → cocokkan dengan query → ubah filter/nilai →
kerjakan LATIHAN. Urutan cepat: **dasar** 01-10 → **relasional** 11-18 →
**lanjutan** 19-32 → **proyek** 33-36.

Kalau mau lanjut ke backend, pasangkan dengan jalur **NodeJS** atau **Java**:
keduanya punya proyek CLI, REST API, dan penyimpanan JSON yang bisa diganti
dengan SQLite setelah materi ini.

## Progress

- [ ] `01_dasar` (10 materi)
- [ ] `02_relasional` (8 materi)
- [ ] `03_lanjutan` (14 materi)
- [ ] `04_proyek` (4 proyek)

## Catatan

- SQLite 3.53+ disarankan (window function & UPSERT sudah stabil).
- Tidak perlu MySQL/PostgreSQL server, user, atau password.
