# Belajar & Latihan Koding

Kumpulan kurikulum belajar pemrograman dari nol, disusun sebagai file
materi mandiri. Setiap file berisi penjelasan, demo yang bisa langsung
dijalankan, dan latihan di bagian akhir.

Lima jalur belajar tersedia, masing-masing lengkap dengan halaman daftar
materi (`index.html`) dan peta materi (`README.md`):

| Jalur | Materi | Isi |
|-------|--------|-----|
| [`C++/`](C++/) | 64 | Dasar C++ sampai C++23: struktur data, OOP, template & STL, modern C++, dan C++23 |
| [`HTML/`](HTML/) | 23 | Struktur dokumen, semantik, aksesibilitas, dan form |
| [`CSS/`](CSS/) | 23 | Tampilan: cascade, tipografi, box model, flexbox, grid, responsif, tema, dan animasi |
| [`JS/`](JS/) | 24 | Bahasa JavaScript: sintaks, DOM, event, async, storage, OOP, modul, dan prototype |
| [`PHP/`](PHP/) | 22 | PHP 8: sintaks, OOP, session, upload, keamanan, validasi, PDO, REST API, dan 4 proyek |

Total **156 materi** di lima jalur.

## Mulai dari Mana

| Tujuan | Jalur yang tepat |
|--------|------------------|
| Belajar dasar pemrograman lewat compiled language | C++ |
| Membangun halaman web | HTML → CSS → JS |
| Membangun sisi server | PHP |
| Ingin paham cara kerja web | HTML dulu, baru CSS |

HTML adalah pondasi: kerangka dan makna halaman. CSS menentukan tampilannya.
JavaScript menentukan perilakunya. PHP bekerja di sisi server.

## Cara Menjalankan

Materi HTML, CSS, dan JavaScript adalah halaman web utuh. Cukup buka
`index.html` di browser, atau jalankan server statis dari root repo:

```bash
python -m http.server 8000
```

Lalu buka `http://localhost:8000/`.

Materi PHP butuh PHP 8 atau lebih baru. Jalankan server bawaan dari folder
`PHP/`:

```bash
cd PHP
php -S localhost:8000
```

Buka `http://localhost:8000/index.html`. Proyek di `PHP/03_proyek/` menyimpan
datanya di berkas JSON, jadi tidak perlu MySQL untuk mencobanya.

Materi C++ punya cara build sendiri per section, lihat
[`C++/README.md`](C++/README.md).

## Struktur Repo

```
.
├── C++/          kurikulum C++ (64 materi)
├── HTML/         kurikulum HTML (23 materi)
├── CSS/          kurikulum CSS (23 materi)
├── JS/           kurikulum JavaScript (24 materi)
├── PHP/          kurikulum PHP (22 materi)
├── _PANDUAN_MATERI.md   pedoman menulis materi
└── _RENCANA_MATERI.md   peta materi lengkap
```

Tiap folder kurikulum punya susunan yang sama: section bernomor
(`01_dasar`, `02_...`, `03_proyek`), file materi bernomor, folder `assets/`
untuk gaya bersama, `index.html` sebagai daftar materi, dan `README.md`
sebagai peta materi.

## Catatan

Semua materi ditulis dalam Bahasa Indonesia. Demo memakai data contoh yang
sudah disiapkan, jadi tidak perlu server eksternal, API berbayar, atau
instalasi database.
- Materi keamanan, validasi, dan session sengaja memuat pola yang benar
  (`password_hash`, prepared statement, token CSRF, `htmlspecialchars`) supaya
  bisa dipakai langsung sebagai acuan.
