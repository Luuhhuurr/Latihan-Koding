<?php
declare(strict_types=1);
header('Content-Type: text/html; charset=utf-8');
/*
  =============================================================================
  PROYEK 04 - BLOG SEDERHANA
  =============================================================================

  PRASYARAT : materi 10 (include dan require), materi 16 (validasi)
  ESTIMASI  : 100 menit
  FILE      : 03_proyek/22_proyek_blog.php

  PETA BAGIAN:
    1. Gambaran besar proyek
    2. Struktur berkas
    3. Membaca artikel
    4. Slug dan alamat artikel
    5. Halaman daftar artikel
    6. Halaman satu artikel
    7. Mencari dan menyaring
    8. Menambah artikel
    +  Latihan

  CATATAN:
    Data artikel ada di data/artikel.json. Setiap artikel punya
    judul, slug, penulis, kategori, ringkasan, isi, tanggal, dan tag.
  =============================================================================
*/

/* ------------------------------------------------------------------
   Lapisan data
   ------------------------------------------------------------------ */

function artikelSemua(): array
{
    $jalur = __DIR__ . '/data/artikel.json';

    if (!is_file($jalur)) {
        return [];
    }

    $isi = file_get_contents($jalur);
    if ($isi === false) {
        return [];
    }

    $data = json_decode($isi, true);

    return is_array($data) ? $data : [];
}

function artikelSimpan(array $daftar): bool
{
    $isi = json_encode(
        $daftar,
        JSON_PRETTY_PRINT | JSON_UNESCAPED_UNICODE | JSON_UNESCAPED_SLASHES
    );

    if ($isi === false) {
        return false;
    }

    return file_put_contents(__DIR__ . '/data/artikel.json', $isi) !== false;
}

function artikelCariSlug(string $slug): ?array
{
    foreach (artikelSemua() as $artikel) {
        if ((string) ($artikel['slug'] ?? '') === $slug) {
            return $artikel;
        }
    }

    return null;
}

function artikelCari(int $id): ?array
{
    foreach (artikelSemua() as $artikel) {
        if ((int) ($artikel['id'] ?? 0) === $id) {
            return $artikel;
        }
    }

    return null;
}

function artikelTambah(array $data): int
{
    $daftar = artikelSemua();

    $idTerbesar = 0;
    foreach ($daftar as $artikel) {
        $idTerbesar = max($idTerbesar, (int) ($artikel['id'] ?? 0));
    }

    $data['id'] = $idTerbesar + 1;
    $daftar[] = $data;

    artikelSimpan($daftar);

    return (int) $data['id'];
}

/* ------------------------------------------------------------------
   Utilitas
   ------------------------------------------------------------------ */

function slugBuat(string $judul): string
{
    $slug = strtolower(trim($judul));
    $slug = preg_replace('/[^a-z0-9]+/', '-', $slug) ?? '';
    $slug = trim($slug, '-');

    return $slug === '' ? 'artikel' : $slug;
}

function slugUnik(string $slug): string
{
    $kandidat = $slug;
    $suffix   = 2;

    while (artikelCariSlug($kandidat) !== null) {
        $kandidat = $slug . '-' . $suffix;
        $suffix++;
    }

    return $kandidat;
}

function potongTeks(string $teks, int $panjang = 140): string
{
    $teks = trim(preg_replace('/\s+/', ' ', strip_tags($teks)) ?? '');

    if (mb_strlen($teks) <= $panjang) {
        return $teks;
    }

    return mb_substr($teks, 0, $panjang) . '...';
}

function tanggalIndo(string $tanggal): string
{
    $waktu = strtotime($tanggal);
    if ($waktu === false) {
        return $tanggal;
    }

    $bulan = [
        1 => 'Januari', 'Februari', 'Maret', 'April', 'Mei', 'Juni',
        'Juli', 'Agustus', 'September', 'Oktober', 'November', 'Desember',
    ];

    return date('j', $waktu) . ' ' . $bulan[(int) date('n', $waktu)]
        . ' ' . date('Y', $waktu);
}

function teksAman(?string $teks): string
{
    return htmlspecialchars((string) $teks, ENT_QUOTES, 'UTF-8');
}

/* ------------------------------------------------------------------
   Permintaan
   ------------------------------------------------------------------ */

$pesan      = '';
$jenisPesan = 'sukses';

$slug  = trim((string) ($_GET['slug'] ?? ''));
$cari  = trim((string) ($_GET['cari'] ?? ''));
$tag   = trim((string) ($_GET['tag'] ?? ''));

if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    $aksi = $_POST['aksi'] ?? '';

    if ($aksi === 'tambah') {
        $judul    = trim((string) ($_POST['judul'] ?? ''));
        $kategori = trim((string) ($_POST['kategori'] ?? ''));
        $ringkasan = trim((string) ($_POST['ringkasan'] ?? ''));
        $isi      = trim((string) ($_POST['isi'] ?? ''));
        $penulis  = trim((string) ($_POST['penulis'] ?? ''));
        $tagMasuk = trim((string) ($_POST['tag'] ?? ''));

        $galat = [];

        if ($judul === '') {
            $galat['judul'] = 'Judul wajib diisi';
        }
        if ($isi === '') {
            $galat['isi'] = 'Isi artikel wajib diisi';
        }
        if ($penulis === '') {
            $galat['penulis'] = 'Nama penulis wajib diisi';
        }

        if ($galat === []) {
            $daftarTag = array_values(array_filter(array_map(
                'trim',
                explode(',', $tagMasuk)
            )));

            $artikelBaru = [
                'judul'     => $judul,
                'slug'      => slugUnik(slugBuat($judul)),
                'penulis'   => $penulis,
                'kategori'  => $kategori === '' ? 'umum' : $kategori,
                'ringkasan' => $ringkasan === '' ? potongTeks($isi) : $ringkasan,
                'isi'       => $isi,
                'tanggal'   => date('Y-m-d H:i:s'),
                'tag'       => $daftarTag,
            ];

            $idBaru = artikelTambah($artikelBaru);
            $pesan  = 'Artikel berhasil ditambahkan';
            header('Location: ' . basename(__FILE__) . '?pesan=' . urlencode($pesan));
            exit;
        }

        $jenisPesan = 'galat';
        $pesan      = 'Periksa kembali isian yang ditandai';
    }
}

if (isset($_GET['pesan'])) {
    $pesan = (string) $_GET['pesan'];
}

/* ------------------------------------------------------------------
   Data untuk ditampilkan
   ------------------------------------------------------------------ */

$artikelDipilih = null;

if ($slug !== '') {
    $artikelDipilih = artikelCariSlug($slug);
}

$daftarArtikel = artikelSemua();

usort($daftarArtikel, static function (array $a, array $b): int {
    return strcmp(
        (string) ($b['tanggal'] ?? ''),
        (string) ($a['tanggal'] ?? '')
    );
});

if ($cari !== '') {
    $daftarArtikel = array_values(array_filter(
        $daftarArtikel,
        static function (array $artikel) use ($cari): bool {
            $needle = mb_strtolower($cari);
            $judul  = mb_strtolower((string) ($artikel['judul'] ?? ''));
            $isi    = mb_strtolower((string) ($artikel['isi'] ?? ''));

            return str_contains($judul, $needle) || str_contains($isi, $needle);
        }
    ));
}

if ($tag !== '') {
    $daftarArtikel = array_values(array_filter(
        $daftarArtikel,
        static function (array $artikel) use ($tag): bool {
            foreach ((array) ($artikel['tag'] ?? []) as $isiTag) {
                if (strtolower((string) $isiTag) === strtolower($tag)) {
                    return true;
                }
            }

            return false;
        }
    ));
}

$daftarTag = [];
foreach (artikelSemua() as $artikel) {
    foreach ((array) ($artikel['tag'] ?? []) as $isiTag) {
        $daftarTag[(string) $isiTag] = ($daftarTag[(string) $isiTag] ?? 0) + 1;
    }
}
ksort($daftarTag);
?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Proyek 04 &mdash; Blog Sederhana</title>
  <meta name="description" content="Proyek PHP 04: blog sederhana dengan daftar artikel, halaman artikel berdasarkan slug, pencarian, penyaringan tag, dan form tambah artikel.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
  <style>
    .blog-daftar {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(17rem, 1fr));
      gap: 1rem;
      margin: 1rem 0;
    }

    .blog-artikel {
      border: 1px solid #d9e2ec;
      border-radius: 10px;
      background: #fff;
      padding: 1rem;
    }

    .blog-artikel h3 {
      margin: 0 0 .3rem;
      font-size: 1.02rem;
      line-height: 1.35;
      color: #0f172a;
    }

    .blog-artikel h3 a {
      color: inherit;
      text-decoration: none;
    }

    .blog-artikel h3 a:hover {
      color: #2563eb;
      text-decoration: underline;
    }

    .blog-meta {
      margin: 0 0 .5rem;
      font-size: .78rem;
      color: #64748b;
    }

    .blog-ringkas {
      margin: 0 0 .7rem;
      font-size: .87rem;
      color: #475569;
    }

    .blog-tag {
      display: inline-block;
      margin: 0 .25rem .25rem 0;
      padding: .1rem .5rem;
      border-radius: 999px;
      background: #eff6ff;
      border: 1px solid #bfdbfe;
      color: #1d4ed8;
      font-size: .74rem;
      text-decoration: none;
    }

    .blog-tag:hover { background: #dbeafe; }

    .blog-alat {
      display: flex;
      flex-wrap: wrap;
      gap: .5rem;
      align-items: center;
      margin-bottom: 1rem;
    }

    .blog-alat input[type="text"],
    .blog-alat select {
      padding: .45rem .6rem;
      border: 1px solid #cbd5e1;
      border-radius: 8px;
      font: inherit;
      font-size: .88rem;
    }

    .blog-alat input[type="text"] {
      flex: 1 1 220px;
      min-width: 0;
    }

    .blog-alat input:focus,
    .blog-alat select:focus {
      outline: 3px solid #bfdbfe;
      outline-offset: 1px;
      border-color: #2563eb;
    }

    .blog-alat button {
      padding: .45rem .85rem;
      border: 1px solid #2563eb;
      border-radius: 8px;
      background: #2563eb;
      color: #fff;
      font: inherit;
      font-size: .86rem;
      cursor: pointer;
    }

    .blog-alat button:hover { background: #1d4ed8; }

    .blog-isi {
      max-width: 42rem;
      line-height: 1.7;
      color: #1f2937;
    }

    .blog-isi p { margin: 0 0 1rem; }

    .blog-isi h3 {
      margin: 1.4rem 0 .5rem;
      font-size: 1.05rem;
      color: #0f172a;
    }

    .blog-form {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(14rem, 1fr));
      gap: .8rem;
      padding: 1rem;
      border: 1px solid #d9e2ec;
      border-radius: 10px;
      background: #f8fafc;
    }

    .blog-form .penuh { grid-column: 1 / -1; }

    .blog-form label {
      display: block;
      margin-bottom: .25rem;
      font-size: .84rem;
      font-weight: 600;
      color: #334155;
    }

    .blog-form input,
    .blog-form textarea {
      width: 100%;
      padding: .5rem .65rem;
      border: 1px solid #cbd5e1;
      border-radius: 8px;
      font: inherit;
      font-size: .9rem;
      background: #fff;
    }

    .blog-form input:focus,
    .blog-form textarea:focus {
      outline: 3px solid #bfdbfe;
      outline-offset: 1px;
      border-color: #2563eb;
    }

    .blog-form textarea {
      min-height: 7rem;
      resize: vertical;
    }

    .blog-form .galat {
      margin: .25rem 0 0;
      font-size: .8rem;
      color: #b91c1c;
    }

    .blog-form button {
      padding: .5rem 1rem;
      border: 1px solid #2563eb;
      border-radius: 8px;
      background: #2563eb;
      color: #fff;
      font: inherit;
      font-size: .88rem;
      cursor: pointer;
      justify-self: start;
    }

    .blog-form button:hover { background: #1d4ed8; }
  </style>
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP &middot; 03_proyek &middot; Proyek 04</p>
    <h1>Blog Sederhana</h1>
    <p class="ringkas">
      Proyek terakhir ini merangkum semuanya: membaca data, membuat
      slug, menampilkan daftar, membuka satu artikel, mencari lewat
      kata kunci, menyaring lewat tag, dan menambah artikel baru.
    </p>
    <ul class="meta">
      <li>Level: menengah</li>
      <li>Estimasi: 100 menit</li>
      <li>Prasyarat: materi 10 dan 16</li>
      <li>Butuh: PHP 8 + browser</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">Gambaran besar proyek</a></li>
      <li><a href="#bagian-2">Struktur berkas</a></li>
      <li><a href="#bagian-3">Membaca artikel</a></li>
      <li><a href="#bagian-4">Slug dan alamat artikel</a></li>
      <li><a href="#bagian-5">Halaman daftar artikel</a></li>
      <li><a href="#bagian-6">Halaman satu artikel</a></li>
      <li><a href="#bagian-7">Mencari dan menyaring</a></li>
      <li><a href="#bagian-8">Menambah artikel</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Menyusun struktur blog yang bisa dikembangkan.</li>
      <li>Mengubah judul menjadi slug yang aman untuk alamat.</li>
      <li>Menampilkan daftar artikel beserta ringkasannya.</li>
      <li>Menampilkan isi satu artikel lengkap dengan tag.</li>
      <li>Mencari artikel dan menyaring berdasarkan tag.</li>
      <li>Menambah artikel baru lengkap dengan validasi.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> Gambaran besar proyek</h2>

    <p>
      Blog selalu punya dua tampilan. Halaman daftar menampilkan
      semua artikel secara ringkas. Halaman artikel menampilkan satu
      artikel secara utuh. Keduanya memakai data yang sama.
    </p>

    <table>
      <caption>Tampilan dalam proyek ini</caption>
      <thead>
        <tr>
          <th scope="col">Tampilan</th>
          <th scope="col">Alamat</th>
          <th scope="col">Isi</th>
        </tr>
      </thead>
      <tbody>
        <tr><td>Daftar</td><td><code>22_proyek_blog.php</code></td><td>Judul, ringkasan, penulis, tanggal</td></tr>
        <tr><td>Artikel</td><td><code>?slug=contoh-artikel</code></td><td>Isi lengkap dan tag</td></tr>
        <tr><td>Cari</td><td><code>?cari=php</code></td><td>Daftar hasil pencarian</td></tr>
        <tr><td>Tag</td><td><code>?tag=javascript</code></td><td>Daftar artikel dengan tag itu</td></tr>
      </tbody>
    </table>

    <aside class="catatan">
      <strong>Satu berkas, banyak tampilan</strong>
      Blog sederhana seperti ini cukup satu berkas PHP. Logika inti
      menentukan tampilan mana yang dirender.
    </aside>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> Struktur berkas</h2>

    <p>
      Proyek nyata biasanya memisahkan berkas supaya lebih mudah
      dirawat.
    </p>

    <div class="kode">
      <div class="kode-judul">struktur</div>
<pre><code>blog/
├── index.php          daftar artikel
├── artikel.php        satu artikel
├── admin/
│   ├── tambah.php     form tambah artikel
│   └── simpan.php     proses simpan
├── inc/
│   ├── fungsi.php     lapisan data
│   └── template.php   bagian atas dan bawah halaman
└── data/
    └── artikel.json   data artikel</code></pre>
    </div>

    <p>
      Pada proyek ini semuanya digabung ke satu berkas, tapi pemisahan
     -layered menggunakan <code>include</code> seperti yang dipelajari
      di materi 10.
    </p>

    <div class="kode">
      <div class="kode-judul">pisah.php</div>
<pre><code>&lt;?php
require __DIR__ . '/inc/fungsi.php';

$artikel = artikelCariSlug($_GET['slug'] ?? '');

require __DIR__ . '/inc/template.php';</code></pre>
    </div>

    <aside class="tips">
      <strong>Pisahkan lapisan</strong>
      Letakkan pemrosesan di atas, keluaran HTML di bawah. Kalau
      keduanya bercampur, filenya cepat jadi sulit dibaca.
    </aside>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> Membaca artikel</h2>

    <p>
      Fungsi pembacaan artikel sama polanya seperti CRUD produk.
    </p>

    <div class="kode">
      <div class="kode-judul">artikel-semua.php</div>
<pre><code>&lt;?php
function artikelSemua(): array
{
    $jalur = __DIR__ . '/data/artikel.json';

    if (!is_file($jalur)) {
        return [];
    }

    $isi = file_get_contents($jalur);
    if ($isi === false) {
        return [];
    }

    $data = json_decode($isi, true);

    return is_array($data) ? $data : [];
}</code></pre>
    </div>

    <p>
      Daftar artikel diurutkan berdasarkan tanggal, yang terbaru di
      atas.
    </p>

    <div class="kode">
      <div class="kode-judul">urut.php</div>
<pre><code>&lt;?php
usort($daftarArtikel, static function (array $a, array $b): int {
    return strcmp(
        (string) ($b['tanggal'] ?? ''),
        (string) ($a['tanggal'] ?? '')
    );
});</code></pre>
    </div>

    <aside class="catatan">
      <strong>Urutkan dari yang paling baru</strong>
      Bandingkan tanggal secara terbalik, dengan <code>strcmp()</code>
      yang membandingkan string. Urutan naik dipakai, lalu dibalik
      begitu saja.
    </aside>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Slug dan alamat artikel</h2>

    <p>
      Slug adalah versi judul yang aman untuk alamat internet. Judul
      "Belajar PHP Dasar" menjadi <code>belajar-php-dasar</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">slug.php</div>
<pre><code>&lt;?php
function slugBuat(string $judul): string
{
    $slug = strtolower(trim($judul));
    $slug = preg_replace('/[^a-z0-9]+/', '-', $slug) ?? '';
    $slug = trim($slug, '-');

    return $slug === '' ? 'artikel' : $slug;
}</code></pre>
    </div>

    <p>
      Karena slug harus unik, ada pemeriksaan tambahan. Kalau slug sudah
      dipakai, angka ditambahkan di akhir.
    </p>

    <div class="kode">
      <div class="kode-judul">slug-unik.php</div>
<pre><code>&lt;?php
function slugUnik(string $slug): string
{
    $kandidat = $slug;
    $suffix   = 2;

    while (artikelCariSlug($kandidat) !== null) {
        $kandidat = $slug . '-' . $suffix;
        $suffix++;
    }

    return $kandidat;
}</code></pre>
    </div>

    <aside class="peringatan">
      <strong>Slug yang berubah setelah artikel terbit</strong>
      Kalau slug diubah, alamat lama tidak lagi bekerja. Blog sungguhan
      biasanya menyimpan slug lama dan mengalihkan secara otomatis.
    </aside>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Halaman daftar artikel</h2>

    <p>
      Daftar menampilkan judul sebagai tautan, ringkasan, nama penulis,
      dan tanggal. Ringkasan diambil dari isi kalau tidak diisi manual.
    </p>

    <div class="kode">
      <div class="kode-judul">ringkasan.php</div>
<pre><code>&lt;?php
function potongTeks(string $teks, int $panjang = 140): string
{
    $teks = trim(preg_replace('/\s+/', ' ', strip_tags($teks)) ?? '');

    if (mb_strlen($teks) &lt;= $panjang) {
        return $teks;
    }

    return mb_substr($teks, 0, $panjang) . '...';
}</code></pre>
    </div>

    <div class="kode">
      <div class="kode-judul">daftar-artikel.php</div>
<pre><code>&lt;?php foreach ($daftarArtikel as $artikel): ?&gt;
    &lt;article class="blog-artikel"&gt;
        &lt;h3&gt;
            &lt;a href="?slug=&lt;?= rawurlencode($artikel['slug']) ?&gt;"&gt;
                &lt;?= htmlspecialchars($artikel['judul'], ENT_QUOTES, 'UTF-8') ?&gt;
            &lt;/a&gt;
        &lt;/h3&gt;
        &lt;p class="blog-meta"&gt;
            &lt;?= htmlspecialchars($artikel['penulis'], ENT_QUOTES, 'UTF-8') ?&gt;
            &middot; &lt;?= tanggalIndo($artikel['tanggal']) ?&gt;
        &lt;/p&gt;
        &lt;p class="blog-ringkas"&gt;&lt;?= potongTeks($artikel['ringkasan']) ?&gt;&lt;/p&gt;
    &lt;/article&gt;
&lt;?php endforeach; ?&gt;</code></pre>
    </div>

    <aside class="catatan">
      <strong>Slug di URL memakai rawurlencode</strong>
      Berbeda dengan teks biasa, slug yang masuk ke alamat disandikan
      supaya karakter khusus tidak merusak tautan.
    </aside>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> Halaman satu artikel</h2>

    <p>
      Saat slug diberikan, cari artikelnya. Kalau tidak ada, tampilkan
      pesan bahwa artikel tidak ditemukan.
    </p>

    <div class="kode">
      <div class="kode-judul">buka-artikel.php</div>
<pre><code>&lt;?php
$slug = trim((string) ($_GET['slug'] ?? ''));
$artikelDipilih = null;

if ($slug !== '') {
    $artikelDipilih = artikelCariSlug($slug);
}</code></pre>
    </div>

    <p>
      Isi artikel boleh berisi paragraf dan subjudul. Karena berasal
      dari data yang bisa disunting pengguna, isinya harus dibersihkan
      dari tag berbahaya sebelum ditampilkan.
    </p>

    <div class="kode">
      <div class="kode-judul">bersihkan-isi.php</div>
<pre><code>&lt;?php
function bersihkan(string $html): string
{
    $html = strip_tags($html, '&lt;p&gt;&lt;br&gt;&lt;strong&gt;&lt;em&gt;&lt;h3&gt;&lt;h4&gt;&lt;ul&gt;&lt;ol&gt;&lt;li&gt;');
    $html = htmlspecialchars($html, ENT_QUOTES, 'UTF-8');

    return nl2br($html);
}</code></pre>
    </div>

    <aside class="peringatan">
      <strong>Jangan pakai strip_tags tanpa daftar tag yang diizinkan</strong>
      <code>strip_tags()</code> tanpa daftar akan membuang semua tag,
      termasuk paragraf. Daftar tag yang diizinkan membuat tampilan
      tetap rapi.
    </aside>
  </section>

  <!-- ===================== BAGIAN 7 ===================== -->
  <section class="bagian" id="bagian-7">
    <h2><span class="nomor">7</span> Mencari dan menyaring</h2>

    <p>
      Pencarian membaca judul dan isi artikel. Penyaringan memilih
      artikel yang punya tag tertentu.
    </p>

    <div class="kode">
      <div class="kode-judul">cari-tag.php</div>
<pre><code>&lt;?php
if ($tag !== '') {
    $daftarArtikel = array_values(array_filter(
        $daftarArtikel,
        static function (array $artikel) use ($tag): bool {
            foreach ((array) $artikel['tag'] as $isiTag) {
                if (strtolower($isiTag) === strtolower($tag)) {
                    return true;
                }
            }

            return false;
        }
    ));
}</code></pre>
    </div>

    <p>
      Daftar seluruh tag beserta jumlahnya bisa dihitung sekali, lalu
      dipakai untuk menampilkan tautan tag.
    </p>

    <div class="kode">
      <div class="kode-judul">hitung-tag.php</div>
<pre><code>&lt;?php
$daftarTag = [];

foreach (artikelSemua() as $artikel) {
    foreach ((array) $artikel['tag'] as $isiTag) {
        $daftarTag[$isiTag] = ($daftarTag[$isiTag] ?? 0) + 1;
    }
}

ksort($daftarTag);</code></pre>
    </div>

    <aside class="catatan">
      <strong>Penyaringan berjalan berurutan</strong>
      Pencarian dulu, lalu tag. Kalau keduanya dipakai, hasilnya
      artikel yang memenuhi syarat pencarian sekaligus punya tag itu.
    </aside>
  </section>

  <!-- ===================== BAGIAN 8 ===================== -->
  <section class="bagian" id="bagian-8">
    <h2><span class="nomor">8</span> Menambah artikel</h2>

    <p>
      Form tambah memvalidasi judul, isi, dan nama penulis. Tag ditulis
      sebagai daftar dipisahkan koma, lalu diubah menjadi larik.
    </p>

    <div class="kode">
      <div class="kode-judul">simpan-artikel.php</div>
<pre><code>&lt;?php
$daftarTag = array_values(array_filter(array_map(
    'trim',
    explode(',', $tagMasuk)
)));

$artikelBaru = [
    'judul'     =&gt; $judul,
    'slug'      =&gt; slugUnik(slugBuat($judul)),
    'penulis'   =&gt; $penulis,
    'kategori'  =&gt; $kategori === '' ? 'umum' : $kategori,
    'ringkasan' =&gt; $ringkasan === '' ? potongTeks($isi) : $ringkasan,
    'isi'       =&gt; $isi,
    'tanggal'   =&gt; date('Y-m-d H:i:s'),
    'tag'       =&gt; $daftarTag,
];

artikelTambah($artikelBaru);</code></pre>
    </div>

    <aside class="tips">
      <strong>Setelah simpan, arahkan ke daftar</strong>
      memakai <code>header('Location: ...'); exit;</code> supaya tombol
      tambah tidak membuat artikel ganda saat halaman dimuat ulang.
    </aside>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Simpan di folder terpisah, misalnya
      <code>PHP/latihan-22/</code>.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat fungsi <code>artikelSemua()</code> yang membaca
        <code>artikel.json</code> dan mengembalikan larik.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat fungsi <code>slugBuat()</code> dan buktikan hasilnya
        memakai beberapa judul berbeda.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Tampilkan daftar artikel dalam bentuk kartu: judul, penulis,
        tanggal, dan ringkasan.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Buat halaman artikel yang membaca <code>?slug=</code> dan
        menampilkan isi lengkap, lengkap dengan pesan artikel tidak
        ditemukan.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Tambahkan pencarian pada judul dan isi, serta tautan untuk
        setiap tag yang muncul.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Tambahkan form tambah artikel: slug dibuat otomatis dan
        dijamin unik, ringkasan otomatis bila dikosongkan, dan tag
        dipecah dari daftar berkoma.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="21_proyek_crud.php">Proyek 03: CRUD Produk</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Proyek 04 &middot; Blog Sederhana &middot; Kurikulum PHP
  </div>
</footer>

<!-- ===================== APLIKASI ===================== -->
<section class="wrap" id="aplikasi">
  <h2><span class="nomor">&#9635;</span> Aplikasi yang berjalan</h2>

<?php if ($pesan !== ''): ?>
  <p class="<?= $jenisPesan === 'galat' ? 'peringatan' : 'catatan' ?>">
    <?= teksAman($pesan) ?>
  </p>
<?php endif; ?>

<?php if ($artikelDipilih !== null): ?>
  <h3><?= teksAman((string) ($artikelDipilih['judul'] ?? '')) ?></h3>
  <p class="blog-meta">
    <?= teksAman((string) ($artikelDipilih['penulis'] ?? '')) ?>
    &middot; <?= tanggalIndo((string) ($artikelDipilih['tanggal'] ?? '')) ?>
    &middot; <?= teksAman((string) ($artikelDipilih['kategori'] ?? '')) ?>
  </p>

  <div class="blog-isi">
<?php foreach (explode("\n\n", (string) ($artikelDipilih['isi'] ?? '')) as $paragraf): ?>
<?php if (trim($paragraf) !== ''): ?>
    <p><?= nl2br(teksAman(trim($paragraf))) ?></p>
<?php endif; ?>
<?php endforeach; ?>
  </div>

  <p>
<?php foreach ((array) ($artikelDipilih['tag'] ?? []) as $isiTag): ?>
    <a class="blog-tag" href="?tag=<?= rawurlencode((string) $isiTag) ?>"><?= teksAman((string) $isiTag) ?></a>
<?php endforeach; ?>
  </p>

  <p><a class="tombol" href="<?= basename(__FILE__) ?>">&larr; Kembali ke daftar artikel</a></p>

<?php else: ?>

  <form class="blog-alat" method="get" action="">
    <input type="text" name="cari" value="<?= teksAman($cari) ?>"
           placeholder="Cari judul atau isi artikel" aria-label="Kata kunci pencarian">
    <select name="tag" aria-label="Saring tag">
      <option value="">Semua tag</option>
<?php foreach ($daftarTag as $namaTag => $jumlahTag): ?>
      <option value="<?= teksAman((string) $namaTag) ?>"
        <?= $tag === (string) $namaTag ? 'selected' : '' ?>>
        <?= teksAman((string) $namaTag) ?> (<?= (int) $jumlahTag ?>)
      </option>
<?php endforeach; ?>
    </select>
    <button type="submit">Tampilkan</button>
  </form>

  <p class="blog-meta">
    Menampilkan <?= count($daftarArtikel) ?> artikel
<?php if ($cari !== ''): ?>
    untuk kata kunci &ldquo;<?= teksAman($cari) ?>&rdquo;
<?php endif; ?>
<?php if ($tag !== ''): ?>
    dengan tag &ldquo;<?= teksAman($tag) ?>&rdquo;
<?php endif; ?>
  </p>

  <div class="blog-daftar">
<?php if ($daftarArtikel === []): ?>
    <p>Tidak ada artikel yang cocok.</p>
<?php else: ?>
<?php foreach ($daftarArtikel as $artikel): ?>
    <article class="blog-artikel">
      <h3>
        <a href="?slug=<?= rawurlencode((string) ($artikel['slug'] ?? '')) ?>">
          <?= teksAman((string) ($artikel['judul'] ?? '')) ?>
        </a>
      </h3>
      <p class="blog-meta">
        <?= teksAman((string) ($artikel['penulis'] ?? '')) ?>
        &middot; <?= tanggalIndo((string) ($artikel['tanggal'] ?? '')) ?>
      </p>
      <p class="blog-ringkas"><?= teksAman(potongTeks((string) ($artikel['ringkasan'] ?? ''))) ?></p>
      <p>
<?php foreach ((array) ($artikel['tag'] ?? []) as $isiTag): ?>
        <a class="blog-tag" href="?tag=<?= rawurlencode((string) $isiTag) ?>"><?= teksAman((string) $isiTag) ?></a>
<?php endforeach; ?>
      </p>
    </article>
<?php endforeach; ?>
<?php endif; ?>
  </div>

  <h3>Tambah artikel</h3>
  <form class="blog-form" method="post" action="">
    <input type="hidden" name="aksi" value="tambah">

    <div class="penuh">
      <label for="blog-judul">Judul</label>
      <input type="text" id="blog-judul" name="judul"
             value="<?= teksAman((string) ($_POST['judul'] ?? '')) ?>">
<?php if (isset($galat['judul'])): ?>
      <p class="galat"><?= teksAman($galat['judul']) ?></p>
<?php endif; ?>
    </div>

    <div>
      <label for="blog-penulis">Penulis</label>
      <input type="text" id="blog-penulis" name="penulis"
             value="<?= teksAman((string) ($_POST['penulis'] ?? '')) ?>">
<?php if (isset($galat['penulis'])): ?>
      <p class="galat"><?= teksAman($galat['penulis']) ?></p>
<?php endif; ?>
    </div>

    <div>
      <label for="blog-kategori">Kategori</label>
      <input type="text" id="blog-kategori" name="kategori"
             value="<?= teksAman((string) ($_POST['kategori'] ?? '')) ?>"
             placeholder="misalnya php">
    </div>

    <div>
      <label for="blog-tag">Tag</label>
      <input type="text" id="blog-tag" name="tag"
             value="<?= teksAman((string) ($_POST['tag'] ?? '')) ?>"
             placeholder="pisahkan dengan koma">
    </div>

    <div class="penuh">
      <label for="blog-ringkasan">Ringkasan</label>
      <input type="text" id="blog-ringkasan" name="ringkasan"
             value="<?= teksAman((string) ($_POST['ringkasan'] ?? '')) ?>"
             placeholder="boleh dikosongkan, dibuat otomatis dari isi">
    </div>

    <div class="penuh">
      <label for="blog-isi">Isi artikel</label>
      <textarea id="blog-isi" name="isi"><?= teksAman((string) ($_POST['isi'] ?? '')) ?></textarea>
<?php if (isset($galat['isi'])): ?>
      <p class="galat"><?= teksAman($galat['isi']) ?></p>
<?php endif; ?>
    </div>

    <div class="penuh">
      <button type="submit">Terbitkan artikel</button>
    </div>
  </form>
<?php endif; ?>
</section>

</body>
</html>
