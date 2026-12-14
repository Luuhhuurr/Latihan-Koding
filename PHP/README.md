# Belajar & Latihan PHP

Folder ini adalah kurikulum belajar **PHP dari nol sampai bisa membuat
aplikasi web yang benar-benar dinamis**. Disusun sebagai file materi mandiri:
setiap file adalah halaman `.php` utuh berisi penjelasan, demo yang **benar-benar
dijalankan PHP di server**, kode yang bisa disalin, dan latihan di bagian
akhir.

Total: **18 materi** dalam 2 section, plus **4 proyek** (form pendaftaran,
login, CRUD produk, blog).

> PHP adalah **bahasa pemrograman server-side**. Kode berjalan di server,
> hasilnya (HTML) dikirim ke browser. Berbeda dengan JavaScript yang berjalan
> di browser.

## Struktur

| Folder | Materi | Fokus |
|--------|--------|-------|
| `01_dasar` | 01-10 | Mengenal PHP, variabel & tipe data, operator, percabangan, perulangan, fungsi, array, string, form & superglobal, include & require |
| `02_lanjutan` | 11-18 | Kelas & OOP, pewarisan & interface, session & cookie, upload file, keamanan, validasi input, database & PDO, REST API |
| `03_proyek` | 19-22 | **Proyek 1:** form pendaftaran, **Proyek 2:** login, **Proyek 3:** CRUD produk, **Proyek 4:** blog |

Peta materi lengkap ada di bawah dan di `index.html` (buka lewat server
 lokal).

## Peta Materi

### 01 - Dasar

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 01 | `01_mengenal_php.php` | Mengenal PHP | PHP itu apa, cara menjalankan, tag `<?php ?>`, statement |
| 02 | `02_variabel_tipe_data.php` | Variabel & tipe data | Variabel, konstanta, tipe data, `declare(strict_types=1)` |
| 03 | `03_operator.php` | Operator | Aritmetika, perbandingan, logika, string, ternary |
| 04 | `04_percabangan.php` | Percabangan | `if/elseif/else`, `switch`, `match` |
| 05 | `05_perulangan.php` | Perulangan | `for`, `while`, `foreach`, `break`/`continue` |
| 06 | `06_fungsi.php` | Fungsi | Parameter, return, scope, fungsi bawaan |
| 07 | `07_array.php` | Array | Array indeks & asosiatif, `foreach`, fungsi array |
| 08 | `08_string.php` | String | Interpolasi, konversi, fungsi string |
| 09 | `09_form_superglobal.php` | Form & superglobal | GET/POST, `$_GET`, `$_POST`, `$_REQUEST` |
| 10 | `10_include_require.php` | Include & require | `include`, `require`, `_once`, pemecahan template |

### 02 - PHP Lanjutan

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 11 | `11_kelas_oop.php` | Kelas & OOP | Class, property, method, visibility, constructor |
| 12 | `12_pewarisan_interface.php` | Pewarisan & interface | Inheritance, interface, trait, abstract class |
| 13 | `13_session_cookie.php` | Session & cookie | Session, cookie, alur login, `session_regenerate_id` |
| 14 | `14_upload_file.php` | Upload file | Validasi MIME, ukuran, nama file aman |
| 15 | `15_keamanan.php` | Keamanan | XSS, SQL injection, hashing password, CSRF |
| 16 | `16_validasi.php` | Validasi input | Required, format, whitelist, pesan error |
| 17 | `17_database_pdo.php` | Database & PDO | PDO, prepared statement, CRUD, koneksi |
| 18 | `18_rest_api.php` | REST API | JSON, header HTTP, endpoint sederhana |

### 03 - Proyek

| No | File | Proyek | Yang dilatih |
|----|------|--------|--------------|
| 19 | `19_proyek_daftar_pendaftar.php` | Form pendaftaran | Validasi server-side, simpan ke JSON, tabel peserta |
| 20 | `20_proyek_login.php` | Login | Session, proteksi halaman, logout, hash password |
| 21 | `21_proyek_crud.php` | CRUD produk | Tambah, baca, ubah, hapus dengan file JSON |
| 22 | `22_proyek_blog.php` | Blog sederhana | Daftar artikel, detail per-ID, pencarian |

## Cara Menjalankan

> **Penting:** file `.php` **tidak bisa** dibuka dengan klik dua kali. Kode PHP
> harus dieksekusi oleh server. Kalau kamu klik dua kali, browser hanya
> menampilkan kode sumbernya.

### Server bawaan PHP

PHP punya server sendiri, tanpa perlu Apache:

```powershell
cd "B:\Data\Latihan Koding\PHP"
php -S localhost:8000
```

Lalu buka `http://localhost:8000/`.

Kalau `php` tidak ada di PATH (XAMPP), panggil executable-nya langsung:

```powershell
cd "B:\Data\Latihan Koding\PHP"
& "C:\xampp\php\php.exe" -S localhost:8000
```

### XAMPP

Alternatif: salin folder `PHP` ke `C:\xampp\htdocs\php-latihan`, lalu nyalakan
Apache di XAMPP Control Panel dan buka
`http://localhost/php-latihan/`.

### Cek PHP terpasang

```powershell
php --version
```

## Alat Bantu yang Dipakai

| Alat | Kegunaan |
|------|----------|
| PHP CLI / XAMPP | Menjalankan kode PHP |
| `php -l <file>` | Memeriksa sintaks tanpa menjalankan file |
| Browser (Chrome/Edge/Firefox) | Melihat hasil HTML yang dihasilkan server |
| VS Code + ekstensi PHP | Highlight syntax, Intelephense |
| Folder `data/` | Penyimpanan JSON untuk materiproyek |

## Konvensi Setiap File

1. **Komentar banner** di atas file: nomor, topik, prasyarat, dan peta bagian.
2. **Bagian 1..N**: satu konsep per bagian, dijelaskan sebelum demo.
3. **Demo live** di kotak bergaris putus-putus: itulah hasil render asli.
4. **Blok kode** ditampilkan terpisah agar tag-nya terlihat (di-escape).
5. **Kotak catatan/peringatan** untuk hal yang sering salah.
6. **Blok LATIHAN** di akhir: tugas bertingkat, tanpa jawaban.
7. Satu file = satu halaman utuh yang bisa dijalankan sendiri.
8. Halaman materi memakai `../assets/materi.css`; proyek punya `<style>` sendiri.
9. Teks memakai Bahasa Indonesia; nama fungsi tetap bahasa Inggris.

## Cara Belajar yang Disarankan

1. Jalankan server lokal, lalu buka materi dari `http://localhost:8000/`.
2. **Lihat hasil servernya**, lalu lihat kodenya (`Ctrl+U` untuk HTML hasil
   render, `Ctrl+U` juga menampilkan kode PHP-nya di browser).
3. Ubah satu nilai, muat ulang, amati perubahannya.
4. Cek sintaks tiap file sebelum believesional: `php -l nama-file.php`.
5. Sengaja buat kesalahan: lupa titik koma, salah nama variabel, salah tipe.
   Baca pesan error-nya.
6. Kerjakan `LATIHAN`. Simpan jawaban di file baru, jangan menimpa materi.
7. Sebelum lanjut, pastikan bisa menjelaskan **kenapa** kode itu ditulis
   begitu, bukan hanya hafal sintaksnya.

Urutan cepat sesuai tujuan:

- **Ingin cepat bisa bikin web dinamis:** 01 -> 09 -> 10 -> 19
- **Ingin paham PHP dengan benar:** selesaikan 01-10 dengan teliti
- **Ingin siap kerja sebagai backend:** 01-18, lalu 20-22, lalu database

## Progress

Centang setelah materi dibuka, demnya dicoba, dan latihannya dikerjakan.

- [ ] `01_dasar` (10 materi)
- [ ] `02_lanjutan` (8 materi)
- [ ] `03_proyek` (4 proyek)
- [ ] Semua proyek berjalan tanpa error PHP di terminal
- [ ] `php -l` tidak menemukan error di file yang kamu tulis

## Catatan

- **Proyek memakai file JSON, bukan MySQL**, supaya langsung jalan tanpa
  setup database. Materi 17 membahas PDO/MySQL dengan fallback tanpa database.
- **Input dari pengguna SELALU dibungkus `htmlspecialchars()`** saat
  ditampilkan. Ini dibahas sejak materi 09.
- **Password di-hash dengan `password_hash()`**, bukan md5/sha1. Materi 15
  menjelaskan kenapa.
- Materi ditulis untuk kejelasan belajar. Untuk proyek nyata, tambahkan
  pengujian, proteksi CSRF yang lengkap, dan code review.
