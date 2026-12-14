<?php
declare(strict_types=1);
header('Content-Type: text/html; charset=utf-8');
/*
  =============================================================================
  MATERI 16 - VALIDASI INPUT
  =============================================================================

  PRASYARAT : materi 09 (form), materi 15 (keamanan)
  ESTIMASI  : 50 menit
  FILE      : 02_lanjutan/16_validasi.php

  PETA BAGIAN:
    1. Kenapa input perlu divalidasi
    2. Validasi di server, bukan hanya di browser
    3. Validasi dengan filter bawaan PHP
    4. Validasi manual per aturan
    5. Menyusun kumpulan aturan
    6. Menyimpan pesan galat per field
    7. Daftar periksa panjang, format, dan nilai
    +  Latihan

  CATATAN:
    Validasi yang baik memisahkan tiga hal: apa yang
   required, formatnya bagaimana, dan apakah nilainya
    masuk akal. Halaman ini memakai fungsi validate()
    yang mengembalikan daftar galat per field.
  =============================================================================
*/
?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Materi 16 &mdash; Validasi Input</title>
  <meta name="description" content="Materi PHP 16: validasi input di server, filter bawaan PHP, validasi manual, menyusun kumpulan aturan, menyimpan pesan galat per field, dan daftar periksa validasi.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
  <style>
    .form-valid {
      max-width: 34rem;
      margin: 0;
      padding: 1rem 1.1rem;
      border: 1px solid #d9e2ec;
      border-radius: 10px;
      background: #f8fafc;
    }

    .form-valid .baris {
      margin-bottom: .9rem;
    }

    .form-valid label {
      display: block;
      margin-bottom: .25rem;
      font-weight: 600;
      font-size: .88rem;
      color: #1e293b;
    }

    .form-valid input[type="text"],
    .form-valid input[type="email"],
    .form-valid input[type="number"],
    .form-valid select {
      width: 100%;
      padding: .5rem .65rem;
      border: 1px solid #cbd5e1;
      border-radius: 8px;
      font: inherit;
      font-size: .9rem;
      background: #fff;
    }

    .form-valid input.bermasalah {
      border-color: #ef4444;
      background: #fef2f2;
    }

    .form-valid input:focus,
    .form-valid select:focus {
      outline: 3px solid #bfdbfe;
      outline-offset: 1px;
      border-color: #2563eb;
    }

    .form-valid .galat {
      margin: .3rem 0 0;
      font-size: .82rem;
      color: #b91c1c;
    }

    .form-valid button {
      padding: .5rem 1rem;
      border: 1px solid #2563eb;
      border-radius: 8px;
      background: #2563eb;
      color: #fff;
      font: inherit;
      font-size: .9rem;
      cursor: pointer;
    }

    .form-valid button:hover { background: #1d4ed8; }

    .kartu-valid {
      border: 1px solid #dbe4f0;
      border-radius: 10px;
      padding: .9rem;
      background: #fff;
      height: 100%;
    }

    .kartu-valid h3 {
      margin: 0 0 .4rem;
      font-size: .98rem;
      color: #1e293b;
    }

    .kartu-valid p {
      margin: 0 0 .5rem;
      font-size: .87rem;
      color: #475569;
    }

    .kartu-valid ul {
      margin: 0;
      padding-left: 1.1rem;
      font-size: .85rem;
      color: #334155;
    }

    .kartu-valid li { margin-bottom: .2rem; }
  </style>
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP &middot; 02_lanjutan &middot; Materi 16</p>
    <h1>Validasi Input</h1>
    <p class="ringkas">
      Validasi memastikan data yang masuk ke program benar-benar sesuai
      aturan. Materi ini membahas kapan validasi dilakukan, cara memakai
      filter bawaan PHP, dan cara menyusun aturan yang rapi serta mudah
      dibaca.
    </p>
    <ul class="meta">
      <li>Level: menengah</li>
      <li>Estimasi: 50 menit</li>
      <li>Prasyarat: materi 09 dan 15</li>
      <li>Butuh: PHP 8 + browser</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">Kenapa input perlu divalidasi</a></li>
      <li><a href="#bagian-2">Validasi di server, bukan hanya di browser</a></li>
      <li><a href="#bagian-3">Validasi dengan filter bawaan PHP</a></li>
      <li><a href="#bagian-4">Validasi manual per aturan</a></li>
      <li><a href="#bagian-5">Menyusun kumpulan aturan</a></li>
      <li><a href="#bagian-6">Menyimpan pesan galat per field</a></li>
      <li><a href="#bagian-7">Daftar periksa panjang, format, dan nilai</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Menjelaskan perbedaan validasi di browser dan validasi di server.</li>
      <li>Memakai fungsi <code>filter_input()</code> beserta filter yang tersedia.</li>
      <li>Menyusun aturan validasi manual yang mudah dibaca.</li>
      <li>Mengumpulkan pesan galat per field dan menampilkannya kembali ke form.</li>
      <li>Menerapkan daftar periksa panjang, format, dan rentang nilai.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> Kenapa input perlu divalidasi</h2>

    <p>
      Ada dua alasan utama memvalidasi input.
    </p>

    <p>
      Yang pertama adalah kebenaran data. Data yang tidak sesuai aturan
      bisa merusak perhitungan, membuat program error, atau menghasilkan
      laporan yang salah.
    </p>

    <p>
      Yang kedua adalah keamanan. Input yang tidak divalidasi bisa
      dipakai untuk XSS, SQL injection, atau mencurangi
      aturan bisnis.
    </p>

    <div class="grid-3">
      <div class="kartu">
        <h3>Wajib</h3>
        <p>Field yang tidak boleh kosong, misalnya nama dan email.</p>
      </div>
      <div class="kartu">
        <h3>Format</h3>
        <p>Format nilai, misalnya email harus mengandung <code>@</code>.</p>
      </div>
      <div class="kartu">
        <h3>Rentang</h3>
        <p>Nilai harus masuk rentang, misalnya umur antara 10 dan 120.</p>
      </div>
    </div>

    <aside class="catatan">
      <strong>Validasi bukan satu pekerjaan</strong>
      Satu field bisa punya beberapa aturan sekaligus. Email wajib diisi,
      harus mengandung <code>@</code>, harus punya domain yang dikenal,
      dan panjangnya tidak melebihi batas.
    </aside>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> Validasi di server, bukan hanya di browser</h2>

    <p>
      HTML menyediakan atribut seperti <code>required</code>,
      <code>type="email"</code>, dan <code>min</code>. Atribut ini
      membantu pengguna, tapi tidak bisa diandalkan.
    </p>

    <div class="kode">
      <div class="kode-judul">browser-saja.php</div>
<pre><code>&lt;form method="post"&gt;
    &lt;input type="email" name="email" required&gt;
    &lt;input type="number" name="umur" min="10" max="120"&gt;
&lt;/form&gt;</code></pre>
    </div>

    <p>
      Atribut tersebut hanya bekerja di browser. Permintaan bisa dikirim
      tanpa membuka halaman sama sekali, memakai <code>curl</code> atau
      <code>Postman</code>. Jadi server harus memeriksa sendiri.
    </p>

    <div class="kode">
      <div class="kode-judul">server-wajib.php</div>
<pre><code>&lt;?php
$email = trim((string) ($_POST['email'] ?? ''));

if ($email === '' || !filter_var($email, FILTER_VALIDATE_EMAIL)) {
    echo 'Email tidak valid';
    exit;
}</code></pre>
    </div>

    <table>
      <caption>Peran validasi di browser dan server</caption>
      <thead>
        <tr>
          <th scope="col">Tempat</th>
          <th scope="col">Peran</th>
        </tr>
      </thead>
      <tbody>
        <tr><td>Browser</td><td>Memberi umpan balik cepat dan menghemat permintaan.</td></tr>
        <tr><td>Server</td><td>Menjaga keakuratan data dan keamanan. Wajib ada.</td></tr>
      </tbody>
    </table>

    <aside class="peringatan">
      <strong>Server adalah satu-satunya penjaga</strong>
      Kalau aturan hanya ada di browser, aturan itu bisa dilewati
      sepenuhnya. Perlakukan validasi browser sebagai kenyamanan, bukan
      sebagai proteksi.
    </aside>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> Validasi dengan filter bawaan PHP</h2>

    <p>
      PHP punya filter bawaan untuk sebagian besar tipe data. Fungsi
      <code>filter_input()</code> memfilter nilai sekaligus mengubah
      tipenya.
    </p>

    <table>
      <caption>Filter yang sering dipakai</caption>
      <thead>
        <tr>
          <th scope="col">Filter</th>
          <th scope="col">Kegunaan</th>
        </tr>
      </thead>
      <tbody>
        <tr><td><code>FILTER_VALIDATE_INT</code></td><td>Bilangan bulat dalam rentang tertentu.</td></tr>
        <tr><td><code>FILTER_VALIDATE_FLOAT</code></td><td>Bilangan pecahan.</td></tr>
        <tr><td><code>FILTER_VALIDATE_EMAIL</code></td><td>Format email.</td></tr>
        <tr><td><code>FILTER_VALIDATE_URL</code></td><td>Format URL.</td></tr>
        <tr><td><code>FILTER_VALIDATE_BOOLEAN</code></td><td>Nilai <code>true</code> atau <code>false</code>.</td></tr>
        <tr><td><code>FILTER_VALIDATE_IP</code></td><td>Format alamat IP.</td></tr>
        <tr><td><code>FILTER_SANITIZE_STRING</code></td><td>Menghapus tag HTML dari teks.</td></tr>
      </tbody>
    </table>

    <div class="kode">
      <div class="kode-judul">filter.php</div>
<pre><code>&lt;?php
$id = filter_input(INPUT_POST, 'id', FILTER_VALIDATE_INT, [
    'options' =&gt; ['min_range' =&gt; 1, 'max_range' =&gt; 100000],
]);

$email = filter_input(INPUT_POST, 'email', FILTER_VALIDATE_EMAIL);

$aktif = filter_input(INPUT_POST, 'aktif', FILTER_VALIDATE_BOOLEAN);

if ($id === false || $id === null) {
    echo 'ID tidak valid';
}

if ($email === false || $email === null) {
    echo 'Email tidak valid';
}</code></pre>
    </div>

    <p>
      Nilai balik filter punya tiga kemungkinan: nilai yang sudah
      difilter, <code>false</code> kalau gagal, dan <code>null</code>
      kalau inputnya tidak ada. Keduanya harus diperiksa.
    </p>

    <div class="kode">
      <div class="kode-judul">filter-dengan-label.php</div>
<pre><code>&lt;?php
$hasil = [
    'nama'   =&gt; filter_input(INPUT_POST, 'nama', FILTER_UNSAFE_RAW),
    'email'  =&gt; filter_input(INPUT_POST, 'email', FILTER_VALIDATE_EMAIL),
    'umur'   =&gt; filter_input(INPUT_POST, 'umur', FILTER_VALIDATE_INT),
];

foreach ($hasil as $nama =&gt; $nilai) {
    if ($nilai === false || $nilai === null) {
        echo $nama . ' tidak valid' . "\n";
    }
}</code></pre>
    </div>

    <aside class="catatan">
      <strong>FILTER_UNSAFE_RAW tidak membersihkan apa pun</strong>
      Filter itu hanya menandai bahwa nilai perlu dibersihkan sendiri.
      Untuk output HTML, tetap pakai <code>htmlspecialchars()</code>.
    </aside>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Validasi manual per aturan</h2>

    <p>
      Filter bawaan tidak mencakup semua aturan bisnis. Untuk aturan
      sendiri, tulis pemeriksaan manual yang jelas.
    </p>

    <div class="kode">
      <div class="kode-judul">manual.php</div>
<pre><code>&lt;?php
function validasiNama(string $nama): ?string
{
    $nama = trim($nama);

    if ($nama === '') {
        return 'Nama wajib diisi';
    }

    if (mb_strlen($nama) &lt; 3) {
        return 'Nama minimal tiga karakter';
    }

    if (mb_strlen($nama) &gt; 60) {
        return 'Nama maksimal enam puluh karakter';
    }

    if (!preg_match('/^[\p{L}\s\'.-]+$/u', $nama)) {
        return 'Nama hanya boleh berisi huruf, spasi, dan tanda baca';
    }

    return null;
}</code></pre>
    </div>

    <p>
      Fungsi ini mengembalikan <code>null</code> kalau datanya valid,
      dan pesan galat kalau tidak. Pola ini membuat pemanggilnya
      sederhana.
    </p>

    <div class="kode">
      <div class="kode-judul">pakai-manual.php</div>
<pre><code>&lt;?php
$galat = validasiNama($_POST['nama'] ?? '');

if ($galat !== null) {
    echo $galat;
    exit;
}

echo 'Nama valid';</code></pre>
    </div>

    <aside class="tips">
      <strong>Pakai preg_match dengan penanda u</strong>
      Pola seperti <code>/^[\p{L}\s]+$/u</code> bekerja pada huruf
      multibyte. Penanda <code>u</code> wajib ada, kalau tidak pola
      akan salah membaca karakter non-ASCII.
    </aside>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Menyusun kumpulan aturan</h2>

    <p>
      Untuk form dengan banyak field, lebih baik menuliskan semua aturan
      di satu tempat, lalu dijalankan sekaligus.
    </p>

    <div class="kode">
      <div class="kode-judul">validate.php</div>
<pre><code>&lt;?php
function validate(array $data): array
{
    $galat = [];

    $nama = trim((string) ($data['nama'] ?? ''));
    if ($nama === '') {
        $galat['nama'] = 'Nama wajib diisi';
    } elseif (mb_strlen($nama) &lt; 3) {
        $galat['nama'] = 'Nama minimal tiga karakter';
    }

    $email = trim((string) ($data['email'] ?? ''));
    if ($email === '') {
        $galat['email'] = 'Email wajib diisi';
    } elseif (!filter_var($email, FILTER_VALIDATE_EMAIL)) {
        $galat['email'] = 'Format email tidak valid';
    }

    $umur = filter_var($data['umur'] ?? null, FILTER_VALIDATE_INT);
    if ($umur === false || $umur === null) {
        $galat['umur'] = 'Umur harus berupa angka';
    } elseif ($umur &lt; 10 || $umur &gt; 120) {
        $galat['umur'] = 'Umur harus antara 10 dan 120';
    }

    return $galat;
}</code></pre>
    </div>

    <p>
      Fungsi ini selalu mengembalikan array. Kalau array-nya kosong,
      berarti semua data valid.
    </p>

    <div class="kode">
      <div class="kode-judul">pakai-validate.php</div>
<pre><code>&lt;?php
$galat = validate($_POST);

if ($galat === []) {
    echo 'Semua data valid';
    // Lanjut simpan ke database
} else {
    foreach ($galat as $field =&gt; $pesan) {
        echo $field . ': ' . $pesan . "\n";
    }
}</code></pre>
    </div>

    <aside class="catatan">
      <strong>Simpan juga nilai yang sudah dibersihkan</strong>
      Kalau validasi mengubah nilai, misalnya memotong spasi, simpan
      hasilnya supaya tidak perlu memproses ulang nanti.
    </aside>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> Menyimpan pesan galat per field</h2>

    <p>
      Form yang baik menampilkan pesan galat di dekat field yang
      bermasalah, dan mengembalikan nilai yang sudah diketik supaya
      pengguna tidak perlu mengulang.
    </p>

    <div class="kode">
      <div class="kode-judul">form-dengan-galat.php</div>
<pre><code>&lt;?php
$galat = [];

if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    $galat = validate($_POST);
}

$nama  = trim((string) ($_POST['nama'] ?? ''));
$email = trim((string) ($_POST['email'] ?? ''));
?&gt;

&lt;form method="post"&gt;
    &lt;input type="text" name="nama"
           class="&lt;?= isset($galat['nama']) ? 'bermasalah' : '' ?&gt;"
           value="&lt;?= htmlspecialchars($nama, ENT_QUOTES, 'UTF-8') ?&gt;"&gt;
    &lt;?php if (isset($galat['nama'])): ?&gt;
        &lt;p class="galat"&gt;&lt;?= htmlspecialchars($galat['nama'], ENT_QUOTES, 'UTF-8') ?&gt;&lt;/p&gt;
    &lt;?php endif; ?&gt;
&lt;/form&gt;</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Form dengan validasi server</p>
<?php
      $galatForm = [];
      $namaForm  = trim((string) ($_POST['nama'] ?? ''));
      $emailForm = trim((string) ($_POST['email'] ?? ''));
      $umurForm  = trim((string) ($_POST['umur'] ?? ''));

      if ($_SERVER['REQUEST_METHOD'] === 'POST') {
          $galatForm = [];

          if ($namaForm === '') {
              $galatForm['nama'] = 'Nama wajib diisi';
          } elseif (mb_strlen($namaForm) < 3) {
              $galatForm['nama'] = 'Nama minimal tiga karakter';
          }

          if ($emailForm === '') {
              $galatForm['email'] = 'Email wajib diisi';
          } elseif (!filter_var($emailForm, FILTER_VALIDATE_EMAIL)) {
              $galatForm['email'] = 'Format email tidak valid';
          }

          if ($umurForm === '') {
              $galatForm['umur'] = 'Umur wajib diisi';
          } else {
              $umurAngka = filter_var($umurForm, FILTER_VALIDATE_INT);
              if ($umurAngka === false) {
                  $galatForm['umur'] = 'Umur harus berupa angka';
              } elseif ($umurAngka < 10 || $umurAngka > 120) {
                  $galatForm['umur'] = 'Umur harus antara 10 dan 120';
              }
          }
      }
?>
      <form class="form-valid" method="post" action="">
        <div class="baris">
          <label for="demo-16-nama">Nama</label>
          <input type="text" id="demo-16-nama" name="nama"
                 class="<?= isset($galatForm['nama']) ? 'bermasalah' : '' ?>"
                 value="<?= htmlspecialchars($namaForm, ENT_QUOTES, 'UTF-8') ?>">
<?php if (isset($galatForm['nama'])): ?>
          <p class="galat"><?= htmlspecialchars($galatForm['nama'], ENT_QUOTES, 'UTF-8') ?></p>
<?php endif; ?>
        </div>
        <div class="baris">
          <label for="demo-16-email">Email</label>
          <input type="email" id="demo-16-email" name="email"
                 class="<?= isset($galatForm['email']) ? 'bermasalah' : '' ?>"
                 value="<?= htmlspecialchars($emailForm, ENT_QUOTES, 'UTF-8') ?>">
<?php if (isset($galatForm['email'])): ?>
          <p class="galat"><?= htmlspecialchars($galatForm['email'], ENT_QUOTES, 'UTF-8') ?></p>
<?php endif; ?>
        </div>
        <div class="baris">
          <label for="demo-16-umur">Umur</label>
          <input type="number" id="demo-16-umur" name="umur"
                 class="<?= isset($galatForm['umur']) ? 'bermasalah' : '' ?>"
                 value="<?= htmlspecialchars($umurForm, ENT_QUOTES, 'UTF-8') ?>">
<?php if (isset($galatForm['umur'])): ?>
          <p class="galat"><?= htmlspecialchars($galatForm['umur'], ENT_QUOTES, 'UTF-8') ?></p>
<?php endif; ?>
        </div>
        <div class="baris">
          <button type="submit">Periksa</button>
        </div>
<?php if ($_SERVER['REQUEST_METHOD'] === 'POST' && $galatForm === []): ?>
        <p class="kode">Semua data valid. Nama: <?= htmlspecialchars($namaForm, ENT_QUOTES, 'UTF-8') ?></p>
<?php endif; ?>
      </form>
    </div>
  </section>

  <!-- ===================== BAGIAN 7 ===================== -->
  <section class="bagian" id="bagian-7">
    <h2><span class="nomor">7</span> Daftar periksa panjang, format, dan nilai</h2>

    <p>
      Saat menulis aturan validasi, periksa tiga hal ini secara
      berurutan.
    </p>

    <h3>Panjang</h3>
    <p>
      Apakah nilai ini boleh kosong? Kalau tidak, minimal berapa
      karakter? Maksimal berapa? Cek panjang sebelum memeriksa format,
      supaya tidak memeriksa string kosong.
    </p>

    <h3>Format</h3>
    <p>
      Apakah nilainya cocok dengan pola yang diharapkan? Email, nomor
      telepon, kode pos, dan tanggal punya pola masing-masing.
    </p>

    <h3>Nilai</h3>
    <p>
      Apakah nilainya masuk akal secara bisnis? Umur harus positif dan
      tidak melebihi batas manusia. Harga tidak boleh negatif.
    </p>

    <div class="kode">
      <div class="kode-judul">berurutan.php</div>
<pre><code>&lt;?php
function validasiUmur(string $teks): ?string
{
    $teks = trim($teks);

    if ($teks === '') {
        return 'Umur wajib diisi';
    }

    if (mb_strlen($teks) &gt; 3) {
        return 'Umur terlalu panjang';
    }

    if (!preg_match('/^[0-9]+$/', $teks)) {
        return 'Umur hanya boleh berisi angka';
    }

    $umur = (int) $teks;
    if ($umur &lt; 10 || $umur &gt; 120) {
        return 'Umur harus antara 10 dan 120';
    }

    return null;
}</code></pre>
    </div>

    <aside class="catatan">
      <strong>Urutan itu penting</strong>
      Kalau pemeriksaan format dilakukan sebelum pemeriksaan panjang,
      pesan galatnya bisa membingungkan. Paling baik, cek yang paling
      dasar lebih dulu.
    </aside>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Simpan di folder terpisah, misalnya
      <code>PHP/latihan-16/</code>.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Tulis fungsi <code>validasiUmur(string $teks): ?string</code>
        yang memeriksa wajib diisi, panjang, format angka, dan rentang
        10 sampai 120.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Tulis fungsi <code>validasiEmail(string $teks): ?string</code>
        memakai <code>filter_var()</code> dengan
        <code>FILTER_VALIDATE_EMAIL</code>.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat form dengan satu input teks yang menampilkan pesan galat
        di bawah input kalau nilainya kosong.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Bangun fungsi <code>validate(array $data): array</code> yang
        memeriksa nama, email, umur, dan kota, lalu mengembalikan array
        galat per field.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Tambahkan aturan pilihan daftar putih, misalnya kategori artikel
        harus salah satu dari <code>belajar</code>,
        <code>teknologi</code>, atau <code>pengalaman</code>.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Bangun kelas <code>Validator</code> yang menyimpan daftar aturan
        per field, memeriksa semua field sekaligus, mengembalikan galat
        per field, dan bisa dipakai ulang di beberapa form.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="15_keamanan.php">Materi 15: Keamanan</a>
    <a href="17_database_pdo.php">Materi 17: Database PDO &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Materi 16 &middot; Validasi Input &middot; Kurikulum PHP
  </div>
</footer>

</body>
</html>
