<?php
declare(strict_types=1);
header('Content-Type: text/html; charset=utf-8');
/*
  =============================================================================
  MATERI 09 - FORM & SUPERGLOBAL
  =============================================================================

  PRASYARAT : materi 04 (percabangan), materi 08 (string)
  ESTIMASI  : 50 menit
  FILE      : 01_dasar/09_form_superglobal.php

  PETA BAGIAN:
    1. Cara kerja form dan HTTP method
    2. Mengenalkan variabel superglobal
    3. Membaca $_GET
    4. Membaca $_POST
    5. Nilai default dan input yang tidak terkirim
    6. Menyimpan data di $_SESSION
    7. Form yang memproses dirinya sendiri
    +  Latihan

  CATATAN:
    Semua data yang masuk ke $_GET dan $_POST berasal dari
    luar program. Perlakukan setiap nilainya sebagai teks
    yang belum dipercaya, bukan sebagai data yang sudah rapi.
  =============================================================================
*/
session_start();
?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Materi 09 &mdash; Form &amp; Superglobal</title>
  <meta name="description" content="Materi PHP 09: cara kerja form HTML, variabel superglobal PHP, membaca data GET dan POST, nilai default, session, serta form yang memproses dirinya sendiri.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
  <style>
    .form-latihan {
      max-width: 32rem;
      margin: 0;
      padding: 1rem;
      border: 1px solid #d9e2ec;
      border-radius: 10px;
      background: #f8fafc;
    }

    .form-latihan p {
      margin: 0 0 .8rem;
      font-size: .9rem;
      color: #475569;
    }

    .form-latihan label {
      display: block;
      margin-bottom: .25rem;
      font-weight: 600;
      font-size: .88rem;
      color: #1e293b;
    }

    .form-latihan input[type="text"],
    .form-latihan input[type="email"],
    .form-latihan input[type="number"],
    .form-latihan select,
    .form-latihan textarea {
      width: 100%;
      padding: .5rem .65rem;
      border: 1px solid #cbd5e1;
      border-radius: 8px;
      font: inherit;
      font-size: .9rem;
      background: #fff;
    }

    .form-latihan input:focus,
    .form-latihan select:focus,
    .form-latihan textarea:focus {
      outline: 3px solid #bfdbfe;
      outline-offset: 1px;
      border-color: #2563eb;
    }

    .form-latihan textarea {
      min-height: 5rem;
      resize: vertical;
    }

    .form-latihan .baris {
      margin-bottom: .8rem;
    }

    .form-latihan button {
      padding: .5rem 1rem;
      border: 1px solid #2563eb;
      border-radius: 8px;
      background: #2563eb;
      color: #fff;
      font: inherit;
      font-size: .9rem;
      cursor: pointer;
    }

    .form-latihan button:hover {
      background: #1d4ed8;
    }

    .form-latihan button:focus-visible {
      outline: 3px solid #fbbf24;
      outline-offset: 2px;
    }

    .hasil-form {
      margin: 1rem 0 0;
      padding: .8rem .9rem;
      border-radius: 9px;
      background: #ecfdf5;
      border: 1px solid #a7f3d0;
      font-size: .9rem;
      color: #065f46;
    }

    .hasil-form h3 {
      margin: 0 0 .5rem;
      font-size: .95rem;
    }

    .hasil-form dl {
      margin: 0;
      display: grid;
      grid-template-columns: auto 1fr;
      gap: .25rem .8rem;
    }

    .hasil-form dt {
      font-weight: 600;
    }

    .hasil-form dd {
      margin: 0;
      word-break: break-word;
    }
  </style>
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP &middot; 01_dasar &middot; Materi 09</p>
    <h1>Form &amp; Superglobal</h1>
    <p class="ringkas">
      Form adalah cara paling umum mengirim data dari browser ke server
      PHP. Materi ini menjelaskan cara kerja form, variabel superglobal
      yang menampung datanya, dan cara memproses data itu dengan aman.
    </p>
    <ul class="meta">
      <li>Level: pemula</li>
      <li>Estimasi: 50 menit</li>
      <li>Prasyarat: materi 04 dan 08</li>
      <li>Butuh: PHP 8 + browser</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">Cara kerja form dan HTTP method</a></li>
      <li><a href="#bagian-2">Mengenalkan variabel superglobal</a></li>
      <li><a href="#bagian-3">Membaca $_GET</a></li>
      <li><a href="#bagian-4">Membaca $_POST</a></li>
      <li><a href="#bagian-5">Nilai default dan input yang tidak terkirim</a></li>
      <li><a href="#bagian-6">Menyimpan data di $_SESSION</a></li>
      <li><a href="#bagian-7">Form yang memproses dirinya sendiri</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Menjelaskan alur data dari form browser menuju program PHP.</li>
      <li>Mengenalkan variabel superglobal yang tersedia di PHP.</li>
      <li>Membaca data dari <code>$_GET</code> dan <code>$_POST</code>.</li>
      <li>Memberi nilai default dan menangani input yang tidak terkirim.</li>
      <li>Menyimpan data antar halaman dengan <code>$_SESSION</code>.</li>
      <li>Membangun form yang memproses dirinya sendiri dengan aman.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> Cara kerja form dan HTTP method</h2>

    <p>
      Saat pengguna mengisi form lalu menekan tombol kirim, browser
      mengambil nilai setiap input dan mengirimkannya ke alamat yang
      disebut pada atribut <code>action</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">form-dasar.php</div>
<pre><code>&lt;form action="profil.php" method="post"&gt;
    &lt;label for="nama"&gt;Nama&lt;/label&gt;
    &lt;input type="text" id="nama" name="nama"&gt;

    &lt;button type="submit"&gt;Kirim&lt;/button&gt;
&lt;/form&gt;</code></pre>
    </div>

    <table>
      <caption>Perbandingan GET dan POST</caption>
      <thead>
        <tr>
          <th scope="col">Aspek</th>
          <th scope="col">GET</th>
          <th scope="col">POST</th>
        </tr>
      </thead>
      <tbody>
        <tr><td>Data dikirim di</td><td>Bagian alamat URL</td><td>Badan permintaan</td></tr>
        <tr><td>Terlihat di alamat</td><td>Ya</td><td>Tidak</td></tr>
        <tr><td>Batas panjang</td><td>Praktis sekitar 2000 karakter</td><td>Jauh lebih besar</td></tr>
        <tr><td>Cocok untuk</td><td>Filter, pagination, pencarian</td><td>Formulir, login, unggahan</td></tr>
      </tbody>
    </table>

    <aside class="peringatan">
      <strong>Jangan pernah pakai GET untuk password</strong>
      Data yang dikirim dengan GET muncul di riwayat browser dan
      di log server. Gunakan POST untuk semua data sensitif.
    </aside>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> Mengenalkan variabel superglobal</h2>

    <p>
      PHP menyediakan beberapa variabel bawaan yang disebut
      superglobal. Variabel ini tersedia di mana saja tanpa perlu
      deklarasi, dan isinya/request dari luar program.
    </p>

    <table>
      <caption>Daftar superglobal yang paling sering dipakai</caption>
      <thead>
        <tr>
          <th scope="col">Variabel</th>
          <th scope="col">Isi</th>
        </tr>
      </thead>
      <tbody>
        <tr><td><code>$_GET</code></td><td>Data dari query string pada alamat URL.</td></tr>
        <tr><td><code>$_POST</code></td><td>Data dari body form yang dikirim dengan method POST.</td></tr>
        <tr><td><code>$_REQUEST</code></td><td>Gabungan <code>$_GET</code> dan <code>$_POST</code>.</td></tr>
        <tr><td><code>$_SESSION</code></td><td>Data yang bertahan selama session pengguna.</td></tr>
        <tr><td><code>$_COOKIE</code></td><td>Data cookie yang dikirim browser.</td></tr>
        <tr><td><code>$_SERVER</code></td><td>Informasi tentang server dan permintaan.</td></tr>
        <tr><td><code>$_FILES</code></td><td>Informasi file yang diunggah lewat form.</td></tr>
      </tbody>
    </table>

    <div class="kode">
      <div class="kode-judul">server.php</div>
<pre><code>&lt;?php
echo 'Metode: ' . ($_SERVER['REQUEST_METHOD'] ?? 'tidak diketahui') . "\n";
echo 'URL: ' . ($_SERVER['REQUEST_URI'] ?? 'tidak diketahui');</code></pre>
    </div>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> Membaca $_GET</h2>

    <p>
      Data GET dikirim sebagai pasangan kunci dan nilai di bagian alamat
      URL, yang disebut query string.
    </p>

    <div class="kode">
      <div class="kode-judul">alamat.html</div>
<pre><code>&lt;a href="artikel.php?id=12&amp;kategori=belajar"&gt;Baca artikel&lt;/a&gt;</code></pre>
    </div>

    <div class="kode">
      <div class="kode-judul">artikel.php</div>
<pre><code>&lt;?php
$id        = $_GET['id'] ?? null;
$kategori  = $_GET['kategori'] ?? null;

echo 'ID: ' . var_export($id, true);
echo 'Kategori: ' . var_export($kategori, true);</code></pre>
    </div>

    <p>
      Karena data GET bisa diubah oleh siapa saja di bilah alamat,
      nilainya harus selalu diperlakukan sebagai teks. Untuk angka,
      ubah dengan <code>intval()</code> atau <code>filter_input()</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">ambil-angka.php</div>
<pre><code>&lt;?php
$id = filter_input(INPUT_GET, 'id', FILTER_VALIDATE_INT);

if ($id === false || $id === null) {
    echo 'ID tidak valid';
    exit;
}

echo 'ID valid: ' . $id;</code></pre>
    </div>

    <aside class="catatan">
      <strong>filter_input lebih aman</strong>
      Fungsi ini memfilter sebelum data masuk ke program, sehingga
      program bekerja dengan nilai yang sudah bertipe benar.
    </aside>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Membaca $_POST</h2>

    <p>
      Data POST tidak terlihat di alamat URL, tapi tidak otomatis aman
      dari manipulasi. Nilainya tetap perlu diperiksa.
    </p>

    <div class="kode">
      <div class="kode-judul">daftar.php</div>
<pre><code>&lt;?php
if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    $nama  = trim($_POST['nama'] ?? '');
    $email = trim($_POST['email'] ?? '');

    echo 'Nama: ' . htmlspecialchars($nama, ENT_QUOTES, 'UTF-8');
    echo 'Email: ' . htmlspecialchars($email, ENT_QUOTES, 'UTF-8');
}</code></pre>
    </div>

    <p>
      Atribut <code>name</code> pada input menentukan kunci di dalam
      <code>$_POST</code>. Input yang tidak punya atribut
      <code>name</code> tidak ikut terkirim.
    </p>

    <div class="kode">
      <div class="kode-judul">input-tanpa-name.php</div>
<pre><code>&lt;input type="text" name="nama"&gt;        &lt;!-- terkirim --&gt;
&lt;input type="text" id="nick"&gt;           &lt;!-- tidak terkirim --&gt;
&lt;input type="checkbox" name="minat[]" value="web"&gt;
&lt;input type="checkbox" name="minat[]" value="desain"&gt;</code></pre>
    </div>

    <p>
      Input checkbox dengan nama yang sama dan diakhiri
      <code>[]</code> akan dikirim sebagai array.
    </p>

    <div class="kode">
      <div class="kode-judul"> baca-array.php</div>
<pre><code>&lt;?php
$minat = $_POST['minat'] ?? [];

if (!is_array($minat)) {
    $minat = [];
}

foreach ($minat as $item) {
    echo htmlspecialchars((string) $item, ENT_QUOTES, 'UTF-8') . "\n";
}</code></pre>
    </div>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Nilai default dan input yang tidak terkirim</h2>

    <p>
      Kalau pengguna tidak mengisi field, field itu tidak terkirim sama
      sekali. Mengakses kuncinya langsung akan memunculkan peringatan
      <em>Undefined array key</em>.
    </p>

    <div class="kode">
      <div class="kode-judul">aman.php</div>
<pre><code>&lt;?php
// Belum aman: bisa memunculkan peringatan
$nama = $_POST['nama'];

// Aman: ada nilai bawaan
$nama = $_POST['nama'] ?? '';

// Aman: ada nilai bawaan dan tetap berupa string
$nama = trim((string) ($_POST['nama'] ?? ''));

// Kalau nilai string kosong memang tidak boleh, gunakan:
if (!isset($_POST['nama']) || trim($_POST['nama']) === '') {
    echo 'Nama wajib diisi';
}</code></pre>
    </div>

    <p>
      Untuk form yang memproses dirinya sendiri, nilai yang sudah
      diinput pengguna sebaiknya dikembalikan ke dalam atribut
      <code>value</code> supaya pengguna tidak perlu mengetik ulang.
    </p>

    <div class="kode">
      <div class="kode-judul">kembalikan-nilai.php</div>
<pre><code>&lt;?php
$nama = trim((string) ($_POST['nama'] ?? ''));
?>
&lt;input type="text" name="nama"
       value="&lt;?= htmlspecialchars($nama, ENT_QUOTES, 'UTF-8') ?&gt;"&gt;</code></pre>
    </div>

    <aside class="tips">
      <strong>Pakai isset, bukan empty</strong>
      <code>empty()</code> menganggap nilai <code>"0"</code> sebagai
      kosong. Untuk nomor atau kode yang bisa bernilai nol, pakai
      <code>isset()</code> lalu periksa panjangnya sendiri.
    </aside>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> Menyimpan data di $_SESSION</h2>

    <p>
      Session menyimpan data di server dan mengaitkannya dengan
      pengunjung lewat cookie. Data session bertahan selama cookie
      session masih ada di browser.
    </p>

    <div class="kode">
      <div class="kode-judul">session.php</div>
<pre><code>&lt;?php
// Harus dipanggil sebelum ada output HTML
session_start();

// Menyimpan
$_SESSION['nama'] = 'Andi';
$_SESSION['waktu'] = time();

// Membaca
echo $_SESSION['nama'] ?? 'Tamu';

// Menghapus satu kunci
unset($_SESSION['nama']);

// Menghapus semua
session_destroy();</code></pre>
    </div>

    <p>
      Perhatikan <code>session_start()</code> harus dipanggil paling
      awal, sebelum ada output apa pun. Kalau ada teks atau spasi
      sebelumnya, PHP akan memunculkan peringatan
      <em>headers already sent</em>.
    </p>

    <div class="kode">
      <div class="kode-judul">dua-halaman.php</div>
<pre><code>&lt;?php
// halaman-1.php
session_start();
$_SESSION['kota'] = 'Bandung';
header('Location: halaman-2.php');
exit;

// halaman-2.php
session_start();
echo 'Kota tersimpan: ' . ($_SESSION['kota'] ?? 'belum ada');</code></pre>
    </div>

    <aside class="catatan">
      <strong>Session bukan penyimpanan permanen</strong>
      Data session bisa hilang kalau cookie dihapus pengguna, atau
      kalau server sudah mengatur garbage collection untuk data yang
      sudah lama tidak dipakai.
    </aside>
  </section>

  <!-- ===================== BAGIAN 7 ===================== -->
  <section class="bagian" id="bagian-7">
    <h2><span class="nomor">7</span> Form yang memproses dirinya sendiri</h2>

    <p>
      Pola paling umum di PHP adalah satu berkas yang sekaligus
      menampilkan form dan memproses hasil submit-nya. Program memeriksa
      method permintaan lebih dulu, baru memproses datanya.
    </p>

    <div class="kode">
      <div class="kode-judul">pola-dasar.php</div>
<pre><code>&lt;?php
$error = '';
$sukses = false;

if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    $nama = trim((string) ($_POST['nama'] ?? ''));

    if ($nama === '') {
        $error = 'Nama wajib diisi.';
    } else {
        $sukses = true;
    }
}
?&gt;</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Form yang memproses dirinya sendiri</p>
<?php
      $namaPengguna = trim((string) ($_POST['nama'] ?? ''));
      $pesanKesalahan = '';
      $hasil = '';

      if ($_SERVER['REQUEST_METHOD'] === 'POST') {
          if ($namaPengguna === '') {
              $pesanKesalahan = 'Nama wajib diisi.';
          } elseif (mb_strlen($namaPengguna) < 3) {
              $pesanKesalahan = 'Nama minimal tiga karakter.';
          } else {
              $hasil = 'Halo, ' . htmlspecialchars($namaPengguna, ENT_QUOTES, 'UTF-8')
                  . '! Data kamu sudah diterima.';
          }
      }
?>
      <form class="form-latihan" method="post" action="">
        <p>Isi form lalu tekan tombol kirim. Halaman ini memproses datanya sendiri.</p>
        <div class="baris">
          <label for="demo-09-nama">Nama lengkap</label>
          <input type="text" id="demo-09-nama" name="nama"
                 value="<?= htmlspecialchars($namaPengguna, ENT_QUOTES, 'UTF-8') ?>">
        </div>
        <div class="baris">
          <button type="submit">Kirim</button>
        </div>
<?php
      if ($pesanKesalahan !== '') {
          echo '<p class="hasil-form" style="background:#fef2f2;border-color:#fecaca;color:#991b1b">'
              . htmlspecialchars($pesanKesalahan, ENT_QUOTES, 'UTF-8')
              . '</p>';
      }
      if ($hasil !== '') {
          echo '<p class="hasil-form">' . $hasil . '</p>';
      }
?>
      </form>
    </div>

    <p>
      Pola di atas sudah menangani dua hal penting: memeriksa method
      permintaan, dan mengembalikan nilai yang sudah diketik ke dalam
      form.
    </p>

    <aside class="peringatan">
      <strong>Periksa method-nya</strong>
      Tanpa pemeriksaan <code>REQUEST_METHOD</code>, program akan
      memproses form setiap kali halaman dibuka, termasuk saat
      pengguna baru sekadar ingin melihat halaman.
    </aside>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Simpan di folder terpisah, misalnya
      <code>PHP/latihan-09/</code>.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat form dengan satu input teks, lalu tampilkan teks yang
        diketik pengguna memakai <code>$_POST</code>.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat form dengan dua input: nama dan umur. Tampilkan keduanya
        dalam bentuk tabel.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat halaman yang membaca parameter <code>?kategori=</code>
        dari URL memakai <code>$_GET</code>, dan tampilkan kategori
        yang dipilih lewat <code>filter_input()</code>.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Buat form pendaftaran sederhana dengan validasi: nama wajib,
        email harus mengandung tanda <code>@</code>, dan umur minimal
        10 tahun. Tampilkan pesan galat per field.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Simpan pilihan dropdown pengguna ke <code>$_SESSION</code> di
        satu halaman, lalu tampilkan di halaman lain.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Bangun polling sederhana: form untuk menambahkan pilihan
        baru, daftar pilihan yang tersimpan di session, dan tombol
        hapus untuk menghapus pilihan berdasarkan nomor urut.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="08_string.php">Materi 08: String</a>
    <a href="10_include_require.php">Materi 10: Include &amp; Require &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Materi 09 &middot; Form &amp; Superglobal &middot; Kurikulum PHP
  </div>
</footer>

</body>
</html>
