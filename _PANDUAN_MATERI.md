# Panduan Penulisan Materi (CSS / JS / PHP / Golang / Python / Rust / Java)

Semua kurikulum di repo ini memakai **konvensi yang sama**. Baca panduan ini
sebelum menulis file materi apa pun.

## Format materi

Satu materi = satu file HTML utuh (untuk CSS & JS) atau satu file `.php` utuh
(untuk PHP). File bisa dibuka/dijalankan sendiri tanpa file lain, kecuali demo
yang memang butuh aset bersama.

### 1. Banner komentar di paling atas

Untuk HTML/CSS/JS, banner berupa komentar HTML **setelah `<!DOCTYPE html>`**:

```html
<!DOCTYPE html>
<!--
  =============================================================================
  MATERI 07 - BOX MODEL
  =============================================================================

  PRASYARAT : materi 03 (cascade & spesifisitas)
  ESTIMASI  : 30 menit
  FILE      : 01_dasar/07_box_model.html

  PETA BAGIAN:
    1. Anatomi box model
    2. content, padding, border, margin
    3. Properti width/height
    4. Border-box vs content-box
    5. Margin collapse
    6. Menghitung ukuran elemen
    +  Latihan

  CATATAN:
    Penjelasan singkat hal yang paling sering membuat bingung.
  =============================================================================
-->
```

Untuk PHP, banner berupa komentar PHP **sebelum** baris HTML pertama:

```php
<?php
/*
  =============================================================================
  MATERI 07 - FUNGSI
  =============================================================================
  ... (isi sama)
  =============================================================================
*/
?>
<!DOCTYPE html>
```

### 2. Kerangka halaman (HTML & CSS & JS)

```html
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Materi 07 — Box Model</title>
  <meta name="description" content="Ringkasan materi.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">CSS · 01_dasar · Materi 07</p>
    <h1>Judul Materi</h1>
    <p class="ringkas">2-3 kalimat ringkasan inti materi.</p>
    <ul class="meta">
      <li>Level: pemula</li>
      <li>Estimasi: 30 menit</li>
      <li>Prasyarat: materi 03</li>
      <li>Butuh: browser + editor teks</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">Judul bagian 1</a></li>
      ...
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>5 butir tujuan harus bisa diukur (bukan "memahami CSS").</li>
    </ul>
  </section>

  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> Judul bagian</h2>
    ...
  </section>

  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <ol>
      <li><span class="label-level level-mudah">Mudah</span> ...</li>
      <li><span class="label-level level-sedang">Sedang</span> ...</li>
      <li><span class="label-level level-tantangan">Tantangan</span> ...</li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="08_display.html">Materi 08: Display &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Materi 07 · Box Model · Kurikulum CSS
  </div>
</footer>

</body>
</html>
```

> Untuk PHP, file `index.php` dan folder `assets/` ada satu level di atas folder
> materi, jadi path tetap `../assets/materi.css`. Materi PHP **wajib** mengirim
> header charset lewat PHP: `header('Content-Type: text/html; charset=utf-8');`

## Kelas CSS yang tersedia (dari `assets/materi.css`)

Jangan buat CSS baru untuk hal yang sudah ada. Pakai kelas ini:

| Kelas | Kegunaan |
|-------|----------|
| `.wrap` | wadah lebar maksimum 920px, sudah ter-center |
| `.lesson-header` | kepala halaman berwarna gradien |
| `.kicker` / `.ringkas` / `.meta` | label kecil / ringkasan / daftar chip |
| `.toc` | kotak daftar isi |
| `.tujuan` | kotak tujuan belajar (kiri garis ungu) |
| `.bagian` | kotak satu bagian materi |
| `.nomor` | lingkaran nomor bagian (juga dipakai untuk `&check;` di Latihan) |
| `.kode` + `.kode-judul` + `<pre><code>` | blok kode gelap |
| `.demo` + `.demo-label` | kotak demo bergaris putus-putus (hasil render asli) |
| `.catatan` / `.peringatan` / `.tips` | kotak catatan (biru) / peringatan (merah) / tips (hijau) |
| `.grid-2` / `.grid-3` | grid otomatis untuk kartu |
| `.kartu` | kartu kecil; isi dengan `h3` + `p` |
| `.baik` / `.buruk` | garis kiri hijau/merah pada kartu |
| `.latihan` | blok latihan (garis atas ungu) |
| `.label-level` + `.level-mudah`/`.level-sedang`/`.level-tantangan` | label tingkat kesulitan |
| `.nav-bawah` | navigasi materi sebelumnya/berikutnya |
| `.lesson-footer` | kaki halaman |
| `.tombol` | tombol ungu (anchor styled) |

Di dalam `.demo`, elemen form sudah diberi style otomatis: `input`, `select`,
`textarea`, `button`, `fieldset`, `legend`.

## Aturan isi

1. Bahasa Indonesia. Tag, atribut, dan istilah teknis tetap bahasa Inggris.
2. Satu konsep nyata per bagian. Jangan menggabung terlalu banyak topik.
3. Setiap konsep penting punya **demo live** di dalam `<div class="demo">`.
4. Kode yang ditampilkan di blok `<div class="kode">` harus **di-escape**
   (`&lt;` `&gt;` `&amp;`), supaya tag-nya terlihat sebagai teks.
5. Tabel memakai `<caption>`, `<thead>`, `<th scope="col">`.
6. Sisipkan minimal satu `.catatan`, satu `.peringatan`, atau satu `.tips` di
   setiap materi (hal yang paling sering membuat bingung / salah).
7. Blok LATIHAN di akhir: 3-6 tugas bertingkat, tanpa jawaban.
8. Penulisan ringkas: paragraf pendek, tanpa pengulangan. Tabel lebih baik
   daripada paragraf panjang.
9. **Jangan** menulis jawaban latihan di file materi.
10. Jangan menyebut sumber eksternal yang tidak bisa diakses. Rujuk ke MDN dengan
    sebutan umum ("dokumentasi MDN").

## Aturan khusus per kurikulum

### CSS
- Materi CSS adalah halaman HTML yang **mengajarkan CSS**. Demo harus
  menunjukkan efek CSS secara nyata.
- CSS demo ditulis di `<style>` di dalam `<head>` dengan awalan
  `/* --- demo materi 07 --- */` supaya mudah dibedakan dari CSS halaman.
- Materilayout wajib memuat CSS yang bisa disalin-paste ke file terpisah
  sebagai latihan.
- Selalu jelaskan *kenapa* nilai tertentu dipakai, bukan hanya *apa*.

### JS
- Materi JS adalah halaman HTML + `<script>`.
- Untuk demo yang butuh interaksi, taruh `<script>` di **akhir `<body>`**
  (atau pakai `defer` di `<head>`).
- Demo harus benar-benar bisa diklik/diisi oleh pembaca.
- Tampilkan `console.log` yang penting sebagai **output terlihat di halaman**
  (misalnya menulis ke elemen `<pre id="output">`), bukan hanya ke console.
- Ilustrasi kode di blok `.kode` tetap di-escape.
- Jangan memakai framework atau library eksternal (offline, tanpa internet).
- Explain `const`/`let` vs `var`, dan kapan `==` salah (`===` benar).

### PHP
- Semua materi `.php` starts with `<?php` dan memakai `declare(strict_types=1);`
  (kecuali materi yang membahas fundraising tipe secara eksplisit — tetap
  boleh pakai, tapi jelaskan).
- Demo harus benar-benar dijalankan PHP (bukan JavaScript) supaya pembaca
  melihat hasil server-side.
- Ingatkan cara menjalankan: `php -S localhost:8000` dari folder kurikulum.
- Code displayed in `.kode` blocks harus di-escape sama seperti HTML
  (blok kode PHP: `<?php` → `&lt;?php`).
- Jangan melakukan operasi database pada materi dasar; PDO/MySQL ada di
  section 02.
- Hindari `echo` langsung tanpa `htmlspecialchars()` saat menampilkan input
  user — tunjukkan pola yang aman.

### Golang
- Materi berupa file `.go` utuh `package main` dengan `func main()`, dijalankan
  dari folder `Golang/` dengan `go run <section>/<file>.go`.
- Banner komentar di atas file memuat: judul materi, prasyarat, estimasi,
  path file, peta bagian, cara menjalankan, dan catatan.
- Setiap file mandiri: tanpa dependency eksternal (standard library saja),
  memakai `go.mod` di akar folder `Golang/`, dan kompatibel dengan Go 1.22+.
- Demo harus benar-benar dijalankan dan outputnya deterministik (urutkan map
  sebelum ditampilkan, hindari goroutine tanpa sinkronisasi).
- Kode wajib diformat dengan `gofmt`.
- Variabel atau import yang tidak dipakai adalah error; jangan meninggalkan
  kode yang tidak bisa di-compile.
- File uji (`_test.go`) diletakkan di subfolder package sendiri, bukan
  bercampur dengan file `package main` lain.
- Blok LATIHAN di akhir file berupa komentar: 3-6 tugas bertingkat, tanpa
  jawaban.

### Python
- Materi berupa file `.py` utuh yang dijalankan dari folder `Python/` dengan
  `python <section>/<file>.py`, kompatibel dengan Python 3.10+.
- Banner komentar 25 baris pertama memuat: judul materi, prasyarat, estimasi,
  path file, peta bagian, cara menjalankan, dan catatan.
- Setiap file mandiri dan memakai **standard library saja** (tanpa `pip
  install`), dengan format PEP 8 dan indentasi 4 spasi.
- Demo harus benar-benar dijalankan, output berlabel, dan deterministik:
  `random` diberi seed, `set` ditampilkan lewat `sorted()`, tanggal memakai
  nilai tetap di demo utama, dan server lokal dimatikan di blok `finally`.
- `input()` yang memblokir hanya dipakai di materi 06 dan mode interaktif
  proyek; materi lain harus selesai tanpa menunggu input.
- File yang menulis data memakai `tempfile` atau database `:memory:` agar
  tidak meninggalkan berkas di repo.
- Blok LATIHAN di akhir file berupa komentar: 3-6 tugas bertingkat, tanpa
  jawaban.

### Rust
- Materi berupa file `.rs` utuh dengan `fn main()` yang dikompilasi dari folder
  `Rust/` memakai `rustc --edition 2021 <section>/<file>.rs -o <nama>` lalu
  dijalankan, atau dijelaskan padanannya dengan `cargo`.
- Banner komentar di atas file memuat: judul materi, prasyarat, estimasi,
  path file, peta bagian, cara menjalankan, dan catatan.
- Setiap file mandiri, memakai **standard library saja** (tanpa crate
  eksternal), dan kompatibel dengan Rust edition 2021.
- Demo harus benar-benar dikompilasi dan dijalankan; output berlabel dan
  deterministik (iterasi `HashMap` diurutkan sebelum ditampilkan, data acak
  memakai nilai tetap, thread digabung lalu hasilnya diurutkan).
- Kode wajib diformat dengan `rustfmt` (indentasi 4 spasi). Usahakan bebas
  warning compiler; jangan meninggalkan binary atau file data di repo. File
  yang menulis data memakai folder sementara dan membersihkannya sendiri.
- Materi pengujian memakai modul `#[cfg(test)]` dan harus lulus
  `rustc --edition 2021 --test <file>.rs`.
- Server HTTP lokal memakai `127.0.0.1` dengan port sementara (`:0`), diuji
  lewat `TcpStream`, lalu dimatikan sebelum program selesai.
- Blok LATIHAN di akhir file berupa komentar: 3-6 tugas bertingkat, tanpa
  jawaban.

### Java
- Materi berupa file `.java` utuh yang dikompilasi dari folder `Java/` memakai
  `javac -encoding UTF-8 -d out <section>/<file>.java` lalu dijalankan dengan
  `java -cp out <NamaClass>`. Target: Java 21, standard library saja.
- Banner komentar /** ... */ di atas file memuat judul materi, prasyarat,
  estimasi, path file, peta bagian, cara menjalankan, dan catatan.
- Karena nama file diawali angka, file materi TIDAK memakai `public class`
  (nama public class wajib sama persis dengan nama file). Gunakan class
  package-private bernama PascalCase dengan `public static void main`; class
  pembantu non-public diperbolehkan di file yang sama.
- Setiap file punya `main` yang benar-benar bisa dijalankan dan output berlabel.
  Hindari `Scanner` yang menunggu input di demo utama; baca input dari argumen
  atau data contoh yang sudah disiapkan.
- Output deterministik: `HashMap`/`HashSet` diurutkan sebelum dicetak, data
  acak memakai `new Random(seed)`, thread di-`join` lalu hasilnya diurutkan.
- File yang menulis data memakai `System.getProperty("java.io.tmpdir")` dan
  membersihkan folder/filenya di akhir. Jangan meninggalkan `.class` di repo.
- Server lokal memakai `HttpServer` di `127.0.0.1` port `0`, diuji lewat
  `HttpClient`, lalu dihentikan sebelum program selesai.
- Gunakan `try-with-resources` untuk file/stream, `List.of`/`Map.of` untuk data
  tetap, dan hindari warning compiler yang tidak perlu. Format: indentasi 4
  spasi, gunakan gaya Java standar (kurung kurawal di akhir baris).
- Blok LATIHAN di akhir file berupa komentar: 3-6 tugas bertingkat, tanpa
  jawaban.

### TypeScript
- Materi berupa file `.ts` utuh yang dijalankan dengan `node <section>/<file>.ts`
  (Node 24+ type stripping). Tidak wajib memakai `tsc`; jelaskan `tsc` sebagai
  pengecek tipe opsional di materi 02.
- Hanya sintaks **erasable**: type annotation, `type`, `interface`, `as`,
  `satisfies`, generic, `import type`. Jangan pakai `enum`, `namespace`,
  parameter property, atau decorator.
- Banner komentar /** ... */ berisi judul, prasyarat, estimasi, path, peta
  bagian, cara menjalankan, dan catatan. Satu konsep per bagian, demo berlabel,
  output deterministik.
- Blok LATIHAN 3-6 tugas bertingkat sebagai komentar di akhir, tanpa jawaban.

### Node.js
- Materi berupa file `.js` utuh (ESM) yang dijalankan dengan
  `node <section>/<file>.js`. Node 24, standard library saja, tanpa dependency
  npm.
- Banner komentar /** ... */ berisi judul, prasyarat, estimasi, path, peta
  bagian, cara menjalankan, dan catatan. Demo berlabel & deterministik.
- Server lokal memakai port `0`, diuji lalu ditutup; worker/thread di-join;
  berkas memakai folder sementara dan dibersihkan.
- Blok LATIHAN 3-6 tugas bertingkat sebagai komentar di akhir, tanpa jawaban.

### SQL
- Materi berupa file `.sql` utuh yang dijalankan dari folder `SQL/` dengan
  `sqlite3 :memory: ".read 01_dasar/file.sql"` (PowerShell) atau
  `sqlite3 :memory: < 01_dasar/file.sql` (bash).
- Banner komentar `--` berisi judul, prasyarat, estimasi, path, peta bagian,
  cara menjalankan, dan catatan. Gunakan `SELECT '=== Judul ===' AS label;`
  untuk memberi label output.
- Setiap query yang menghasilkan banyak baris wajib diakhiri `ORDER BY` agar
  deterministik. Data tanggal memakai nilai tetap.
- Jangan meninggalkan file database; gunakan `:memory:` kecuali materi yang
  secara eksplisit membahas file sementara.
- Blok LATIHAN 3-6 tugas bertingkat sebagai komentar `--` di akhir, tanpa
  jawaban.

## Nama file

- Huruf kecil, underscore, awalan nomor urut dua digit.
- Contoh: `01_dasar/07_box_model.html`, `01_dasar/07_fungsi.php`.
- Nama file = slug topik dalam Bahasa Indonesia.

## Navigasi

- `nav-bawah` di setiap materi: link ke `../index.html` dan ke materi
  sebelumnya/berikutnya (sesuai urutan nomor).
- Untuk materi pertama, hanya link ke `../index.html` + materi berikutnya.
- Untuk materi terakhir, hanya link ke `../index.html` + materi sebelumnya.
