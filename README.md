# Belajar & Latihan Koding

Kumpulan kurikulum belajar pemrograman dari nol, disusun sebagai file
materi mandiri. Setiap file berisi penjelasan, demo yang bisa langsung
dijalankan, dan latihan di bagian akhir.

Dua belas jalur belajar tersedia, masing-masing lengkap dengan halaman daftar
materi (`index.html`) dan peta materi (`README.md`):

| Jalur | Materi | Isi |
|-------|--------|-----|
| [`C++/`](C++/) | 64 | Dasar C++ sampai C++23: struktur data, OOP, template & STL, modern C++, dan C++23 |
| [`HTML/`](HTML/) | 23 | Struktur dokumen, semantik, aksesibilitas, dan form |
| [`CSS/`](CSS/) | 23 | Tampilan: cascade, tipografi, box model, flexbox, grid, responsif, tema, dan animasi |
| [`JS/`](JS/) | 24 | Bahasa JavaScript: sintaks, DOM, event, async, storage, OOP, modul, dan prototype |
| [`PHP/`](PHP/) | 22 | PHP 8: sintaks, OOP, session, upload, keamanan, validasi, PDO, REST API, dan 4 proyek |
| [`Golang/`](Golang/) | 36 | Go 1.22+: dasar, struktur data, interface, generics, JSON, HTTP, goroutine, channel, testing, dan 4 proyek |
| [`Python/`](Python/) | 36 | Python 3.10+: dasar, struktur data, OOP, dataclass, generator, decorator, JSON, regex, testing, SQLite, HTTP, dan 4 proyek |
| [`Rust/`](Rust/) | 36 | Rust edition 2021: ownership, borrowing, struct, trait, generics, lifetime, iterator, error, JSON, testing, thread, HTTP, dan 4 proyek |
| [`Java/`](Java/) | 36 | Java 21: OOP, koleksi, generics, lambda, stream, JSON manual, thread, HTTP, testing, dan 4 proyek |
| [`TypeScript/`](TypeScript/) | 36 | TypeScript dengan Node 24: tipe dasar, interface, generics, mapped/conditional type, async bertipe, REST API, dan 4 proyek |
| [`NodeJS/`](NodeJS/) | 36 | Node 24: ESM, fs, HTTP, stream, worker thread, crypto, testing, REST tanpa framework, dan 4 proyek |
| [`SQL/`](SQL/) | 36 | SQLite: SELECT, JOIN, CTE, window function, JSON, upsert, optimasi, keamanan, dan 4 proyek |

Total **408 materi** di dua belas jalur.

## Mulai dari Mana

| Tujuan | Jalur yang tepat |
|--------|------------------|
| Belajar dasar pemrograman lewat compiled language | C++ |
| Belajar bahasa yang ringkas untuk otomasi & data | Python |
| Belajar bahasa compiled modern untuk CLI & backend | Golang atau Rust |
| Belajar OOP klasik yang banyak dipakai di industri & enterprise | Java |
| Belajar bahasa compiled yang aman dari data race dan fokus pada ownership | Rust |
| Membangun halaman web | HTML → CSS → JS |
| Lanjut ke web modern yang aman dari salah tipe | TypeScript |
| Membangun sisi server dengan JavaScript | Node.js |
| Membangun sisi server | PHP |
| Menyimpan & mengambil data terstruktur | SQL |
| Ingin paham cara kerja web | HTML dulu, baru CSS |

HTML adalah pondasi: kerangka dan makna halaman. CSS menentukan tampilannya.
JavaScript menentukan perilakunya. TypeScript menambahkan tipe statis di atas
JavaScript. Node.js menjalankan JavaScript di sisi server. PHP juga bekerja di
sisi server. SQL mengelola data relasional. Python cocok untuk otomasi,
pengolahan data, dan skrip sehari-hari. Golang cocok untuk CLI, layanan
backend, dan program yang butuh konkurensi. Rust cocok untuk sistem yang
menuntut keamanan memori dan konkurensi tanpa data race, seperti CLI, layanan
backend, dan tools sistem.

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

Materi Golang butuh Go 1.22 atau lebih baru. Jalankan dari folder `Golang/`:

```bash
cd Golang
go run 01_dasar/01_hello_world.go
```

Peta materi dan proyeknya ada di [`Golang/README.md`](Golang/README.md).

Materi Python butuh Python 3.10 atau lebih baru dan memakai standard library
saja. Jalankan dari folder `Python/`:

```bash
cd Python
python 01_dasar/01_hello_world.py
```

Peta materi dan proyeknya ada di [`Python/README.md`](Python/README.md).

Materi Rust butuh Rust toolchain (`rustc` & `cargo`) edition 2021 atau lebih
baru dan memakai standard library saja. Kompilasi lalu jalankan dari folder
`Rust/`:

```powershell
cd Rust
rustc --edition 2021 01_dasar/01_hello_world.rs -o 01_hello_world.exe
.\01_hello_world.exe
```

Peta materi dan proyeknya ada di [`Rust/README.md`](Rust/README.md).

Materi Java butuh JDK 21 atau lebih baru dan memakai standard library saja.
Kompilasi lalu jalankan dari folder `Java/`:

```powershell
cd Java
javac -encoding UTF-8 -d out 01_dasar/01_hello_world.java
java -cp out HelloWorld
```

Karena nama file diawali angka, tiap materi memakai class package-private
bukan `public class`. Peta materi dan proyeknya ada di
[`Java/README.md`](Java/README.md).

Materi TypeScript butuh Node 24 atau lebih baru dan dijalankan langsung lewat
type stripping (tanpa `tsc`):

```powershell
cd TypeScript
node 01_dasar/01_hello_typescript.ts
```

Peta materi, aturan sintaks yang boleh dipakai, dan proyeknya ada di
[`TypeScript/README.md`](TypeScript/README.md).

Materi Node.js juga butuh Node 24 dan memakai standard library saja:

```powershell
cd NodeJS
node 01_dasar/01_hello_node.js
```

Peta materi dan proyeknya ada di [`NodeJS/README.md`](NodeJS/README.md).

Materi SQL butuh `sqlite3` dan memakai database `:memory:` (tanpa server):

```powershell
cd SQL
sqlite3 :memory: ".read 01_dasar/01_hello_sql.sql"
```

Di bash gunakan `sqlite3 :memory: < 01_dasar/01_hello_sql.sql`. Peta materi
dan proyeknya ada di [`SQL/README.md`](SQL/README.md).

## Struktur Repo

```
.
├── C++/          kurikulum C++ (64 materi)
├── HTML/         kurikulum HTML (23 materi)
├── CSS/          kurikulum CSS (23 materi)
├── JS/           kurikulum JavaScript (24 materi)
├── PHP/          kurikulum PHP (22 materi)
├── Golang/       kurikulum Go (36 materi)
├── Python/       kurikulum Python (36 materi)
├── Rust/         kurikulum Rust (36 materi)
├── Java/         kurikulum Java (36 materi)
├── TypeScript/   kurikulum TypeScript (36 materi)
├── NodeJS/       kurikulum Node.js (36 materi)
├── SQL/          kurikulum SQL (36 materi)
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
- Materi Rust diuji kompilasi tanpa warning memakai `rustc --edition 2021`;
  materi 29 juga diuji lewat `rustc --test`.
- Materi Java diuji kompilasi dengan `javac -encoding UTF-8` lalu dijalankan
  dengan `java -cp out`; folder `out` hanya bersifat sementara.
- Materi TypeScript dijalankan dengan `node file.ts` (type stripping, tanpa
  `tsc` atau dependency); hanya memakai sintaks yang erasable.
- Materi Node.js dijalankan dengan `node file.js` memakai standard library;
  server lokal memakai port sementara dan ditutup sebelum selesai.
- Materi SQL dijalankan dengan `sqlite3 :memory:` sehingga tidak ada file
  database yang tertinggal; semua query multi-baris memakai `ORDER BY`.
