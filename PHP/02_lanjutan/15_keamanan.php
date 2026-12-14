<?php
declare(strict_types=1);
header('Content-Type: text/html; charset=utf-8');
/*
  =============================================================================
  MATERI 15 - KEAMANAN APLIKASI WEB
  =============================================================================

  PRASYARAT : materi 08 (string), materi 09 (form), materi 10 (include)
  ESTIMASI  : 60 menit
  FILE      : 02_lanjutan/15_keamanan.php

  PETA BAGIAN:
    1. Prinsip dasar keamanan web
    2. XSS dan cara mencegahnya
    3. SQL injection dan prepared statement
    4. Menyimpan password dengan benar
    5. CSRF dan token
    6. Header keamanan dan konfigurasi PHP
    7. Checklist sebelum ke server
    +  Latihan

  CATATAN:
    Halaman ini menunjukkan kode yang aman dan kode yang
    rawan, supaya perbedaannya terlihat langsung. Jangan
    pakai kode rawan di aplikasi sungguhan.
  =============================================================================
*/
?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Materi 15 &mdash; Keamanan Aplikasi Web</title>
  <meta name="description" content="Materi PHP 15: prinsip keamanan web, mencegah XSS, prepared statement untuk SQL injection, penyimpanan password dengan password_hash, token CSRF, header keamanan, dan checklist sebelum ke server.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
  <style>
    .demo-15-grid {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(16rem, 1fr));
      gap: 1rem;
    }

    .demo-15-kotak {
      border: 1px solid #dbe4f0;
      border-radius: 10px;
      padding: .9rem;
      background: #fff;
    }

    .demo-15-kotak.merah {
      border-color: #fecaca;
      background: #fef2f2;
    }

    .demo-15-kotak.hijau {
      border-color: #a7f3d0;
      background: #ecfdf5;
    }

    .demo-15-judul {
      margin: 0 0 .5rem;
      font: .78rem/1.4 ui-monospace, monospace;
      letter-spacing: .04em;
    }

    .merah .demo-15-judul { color: #b91c1c; }
    .hijau .demo-15-judul { color: #047857; }

    .demo-15-isi {
      margin: 0;
      font: .84rem/1.6 ui-monospace, monospace;
      white-space: pre-wrap;
      word-break: break-word;
      color: #1f2937;
    }
  </style>
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP &middot; 02_lanjutan &middot; Materi 15</p>
    <h1>Keamanan Aplikasi Web</h1>
    <p class="ringkas">
      Hampir semua celah keamanan berasal dari satu sumber: data dari luar
      program diperlakukan begitu saja. Materi ini membahas pola serangan
      yang paling umum dan cara mencegahnya di PHP.
    </p>
    <ul class="meta">
      <li>Level: menengah</li>
      <li>Estimasi: 60 menit</li>
      <li>Prasyarat: materi 08, 09, dan 10</li>
      <li>Butuh: PHP 8 + browser</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">Prinsip dasar keamanan web</a></li>
      <li><a href="#bagian-2">XSS dan cara mencegahnya</a></li>
      <li><a href="#bagian-3">SQL injection dan prepared statement</a></li>
      <li><a href="#bagian-4">Menyimpan password dengan benar</a></li>
      <li><a href="#bagian-5">CSRF dan token</a></li>
      <li><a href="#bagian-6">Header keamanan dan konfigurasi PHP</a></li>
      <li><a href="#bagian-7">Checklist sebelum ke server</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Menjelaskan tiga prinsip dasar yang berlaku untuk semua aplikasi web.</li>
      <li>Mengenali XSS dan mencegahnya dengan output escaping.</li>
      <li>Mengenali SQL injection dan memakai prepared statement.</li>
      <li>Menyimpan password memakai <code>password_hash()</code> dan <code>password_verify()</code>.</li>
      <li>Melindungi form dari CSRF memakai token.</li>
      <li>Menerapkan daftar periksa keamanan sebelum aplikasi dipublikasikan.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> Prinsip dasar keamanan web</h2>

    <p>
      Tiga prinsip ini berlaku hampir tanpa pengecualian:
    </p>

    <div class="grid-3">
      <div class="kartu">
        <h3>Jangan percaya input</h3>
        <p>
          Semua data yang berasal dari pengguna, query string, cookie, atau
          server lain harus dianggap sampai batas tertentu tidak tepercaya.
        </p>
      </div>
      <div class="kartu">
        <h3>Pakai API bawaan</h3>
        <p>
          Untuk query database, gunakan prepared statement. Untuk password,
          gunakan <code>password_hash()</code>. Untuk output HTML, gunakan
          <code>htmlspecialchars()</code>.
        </p>
      </div>
      <div class="kartu">
        <h3>Buka paling sedikit yang perlu</h3>
        <p>
          Jangan tampilkan pesan error mentah, jangan simpan data sensitif
          di log, dan jangan beri hak akses lebih dari yang dibutuhkan.
        </p>
      </div>
    </div>

    <p>
      Pemisahan antara data dan instruksi adalah inti dari keamanan web.
      Kalau data pengguna disisipkan langsung ke dalam perintah SQL atau
      ke dalam HTML, pengguna bisa menulis perintah sendiri.
    </p>

    <aside class="catatan">
      <strong>Validasi bukan pengganti escaping</strong>
      Validasi memastikan nilainya masuk akal, misalnya panjang email.
      Escaping memastikan nilainya aman saat ditampilkan atau dikirim
      ke database. Keduanya dibutuhkan.
    </aside>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> XSS dan cara mencegahnya</h2>

    <p>
      XSS terjadi ketika data pengguna dimasukkan ke halaman HTML tanpa
      di-escape, sehingga browser menganggapnya sebagai bagian dari kode
      halaman.
    </p>

    <div class="kode">
      <div class="kode-judul">xss-rawan.php</div>
<pre><code>&lt;?php
// Rawan: pengguna bisa mengetik &lt;script&gt;alert(1)&lt;/script&gt;
$nama = $_GET['nama'] ?? '';
echo "Halo, $nama!";</code></pre>
    </div>

    <div class="kode">
      <div class="kode-judul">xss-aman.php</div>
<pre><code>&lt;?php
$nama = $_GET['nama'] ?? '';
echo 'Halo, ' . htmlspecialchars($nama, ENT_QUOTES, 'UTF-8') . '!';</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Bandingkan keluaran mentah dan yang sudah di-escape</p>
      <div class="demo-15-grid">
<?php
      $contoh = [
          'Budi',
          '<script>alert("xss")</script>',
          '<img src=x onerror=alert(1)>',
          'Halo <b>Dunia</b>',
      ];

      foreach ($contoh as $teks) {
          echo '<div class="demo-15-kotak merah">';
          echo '<p class="demo-15-judul">tanpa escaping</p>';
          echo '<p class="demo-15-isi">' . htmlspecialchars(
              'echo "Halo, ' . $teks . '!";',
              ENT_QUOTES,
              'UTF-8'
          ) . '</p>';
          echo '<p class="demo-15-isi">' . $teks . '</p>';
          echo '</div>';

          echo '<div class="demo-15-kotak hijau">';
          echo '<p class="demo-15-judul">dengan escaping</p>';
          echo '<p class="demo-15-isi">' . htmlspecialchars(
              'echo "Halo, ' . $teks . '!";',
              ENT_QUOTES,
              'UTF-8'
          ) . '</p>';
          echo '<p class="demo-15-isi">' . htmlspecialchars(
              $teks,
              ENT_QUOTES,
              'UTF-8'
          ) . '</p>';
          echo '</div>';
      }
?>
      </div>
    </div>

    <p>
      Ada tiga jenis XSS yang perlu dipahami:
    </p>

    <table>
      <caption>Jenis XSS</caption>
      <thead>
        <tr>
          <th scope="col">Jenis</th>
          <th scope="col">Keterangan</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td>Reflected</td>
          <td>Data yang sama dikirim balik ke halaman yang sama.</td>
        </tr>
        <tr>
          <td>Stored</td>
          <td>Data disimpan dulu, lalu ditampilkan ke banyak pengguna.</td>
        </tr>
        <tr>
          <td>DOM based</td>
          <td>Data dimasukkan ke halaman lewat JavaScript dari sumber tak tepercaya.</td>
        </tr>
      </tbody>
    </table>

    <aside class="peringatan">
      <strong>Jangan hanya slapping output</strong>
      <code>htmlspecialchars()</code> melindungi output HTML. Kalau nilai
      masuk ke atribut JavaScript, gunakan <code>json_encode()</code>.
      Kalau masuk ke URL, gunakan <code>rawurlencode()</code>.
    </aside>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> SQL injection dan prepared statement</h2>

    <p>
      SQL injection terjadi ketika nilai pengguna disisipkan langsung ke
      dalam teks perintah SQL.
    </p>

    <div class="kode">
      <div class="kode-judul">sql-rawan.php</div>
<pre><code>&lt;?php
$id = $_GET['id'] ?? '0';

// Rawan: pengguna bisa menulis 1 OR 1=1
$sql = "SELECT * FROM artikel WHERE id = $id";
$hasil = $pdo->query($sql);</code></pre>
    </div>

    <p>
      Prepared statement memisahkan perintah dan data. Perintah SQL
      dikirim ke database lebih dulu, lalu datanya dikirim terpisah dan
      tidak pernah ditafsirkan sebagai bagian dari perintah.
    </p>

    <div class="kode">
      <div class="kode-judul">sql-aman.php</div>
<pre><code>&lt;?php
$stmt = $pdo-&gt;prepare('SELECT * FROM artikel WHERE id = :id');
$stmt-&gt;execute(['id' =&gt; (int) $id]);

$baris = $stmt-&gt;fetchAll();</code></pre>
    </div>

    <p>
      Yang sering dilupakan: nilai untuk parameter tetap perlu dib Casting
      ke tipe yang benar, dan placeholder untuk nama kolom atau tabel
      tidak bisa memakai parameter.
    </p>

    <div class="kode">
      <div class="kode-judul">sql-placeholder.php</div>
<pre><code>&lt;?php
// Nilai: aman memakai parameter
$stmt = $pdo-&gt;prepare('SELECT * FROM artikel WHERE kategori = :kategori');

// Nama kolom: hanya boleh dari daftar putih
$kolomDiizinkan = ['judul', 'tanggal', 'penulis'];
$kolom = $_GET['urutkan'] ?? 'tanggal';

if (!in_array($kolom, $kolomDiizinkan, true)) {
    $kolom = 'tanggal';
}

$sql = sprintf('SELECT * FROM artikel ORDER BY %s DESC', $kolom);</code></pre>
    </div>

    <aside class="tips">
      <strong>Query berparameter saja</strong>
      Biasakan memakai prepared statement untuk semua query, bukan hanya
      query yang tercatat rawan. Ini menghilangkan kelas bug yang
      paling sering terlewat.
    </aside>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Menyimpan password dengan benar</h2>

    <p>
      Password tidak boleh disimpan apa adanya, dan tidak boleh disimpan
      dengan hash biasa seperti <code>md5()</code> atau
      <code>sha1()</code>. Password yang sama menghasilkan hash yang
      sama, sehingga penyerang bisa memakai tabel hash siap pakai.
    </p>

    <div class="kode">
      <div class="kode-judul">password-aman.php</div>
<pre><code>&lt;?php
// Saat membuat akun
$hash = password_hash($password, PASSWORD_DEFAULT);
$stmt = $pdo-&gt;prepare('INSERT INTO users SET password = :password');
$stmt-&gt;execute(['password' =&gt; $hash]);

// Saat login
$stmt = $pdo-&gt;prepare('SELECT * FROM users WHERE email = :email');
$stmt-&gt;execute(['email' =&gt; $email]);
$user = $stmt-&gt;fetch();

if ($user &amp;&amp; password_verify($password, $user['password'])) {
    // Berhasil login
} else {
    // Gagal login
}</code></pre>
    </div>

    <p>
      <code>password_hash()</code> menghasilkan hash yang sudah berisi
      informasi soal algoritma dan salt-nya. Karena itu hash yang sama
      untuk password yang sama pun tetap berbeda setiap kali.
    </p>

    <div class="demo">
      <p class="demo-label">Hash password dan verifikasinya</p>
<?php
      $passwordContoh = 'rahasia-kuat-2026';

      $hashSatu  = password_hash($passwordContoh, PASSWORD_DEFAULT);
      $hashDua   = password_hash($passwordContoh, PASSWORD_DEFAULT);
      $hashLama  = password_hash($passwordContoh, PASSWORD_BCRYPT, ['cost' => 4]);

      echo '<table style="margin-bottom:0"><caption>Perbandingan bentuk penyimpanan password</caption>';
      echo '<thead><tr><th scope="col">Bentuk</th><th scope="col">Nilai</th><th scope="col">Panjang</th></tr></thead><tbody>';
      echo '<tr><td>Hash pertama</td><td><code>' . htmlspecialchars($hashSatu, ENT_QUOTES, 'UTF-8') . '</code></td><td>' . strlen($hashSatu) . '</td></tr>';
      echo '<tr><td>Hash kedua (password sama)</td><td><code>' . htmlspecialchars($hashDua, ENT_QUOTES, 'UTF-8') . '</code></td><td>' . strlen($hashDua) . '</td></tr>';
      echo '<tr><td>MD5 (jangan dipakai)</td><td><code>' . md5($passwordContoh) . '</code></td><td>' . strlen(md5($passwordContoh)) . '</td></tr>';
      echo '</tbody></table>';

      echo '<p class="kode" style="margin-top:1rem"><code>password_verify(\'' . htmlspecialchars($passwordContoh, ENT_QUOTES, 'UTF-8') . '\', $hash) &rarr; '
          . var_export(password_verify($passwordContoh, $hashSatu), true) . '</code></p>';
?>
    </div>

    <p>
      Kalau hash di database dibuat dengan algoritma lama, PHP tetap bisa
      memverifikasinya. Untuk memperbarui hash ke algoritma terbaru,
      panggil <code>password_needs_rehash()</code> saat pengguna berhasil
      login.
    </p>

    <div class="kode">
      <div class="kode-judul">rehash.php</div>
<pre><code>&lt;?php
if (password_verify($password, $user['password'])) {
    if (password_needs_rehash($user['password'], PASSWORD_DEFAULT)) {
        $hashBaru = password_hash($password, PASSWORD_DEFAULT);
        $stmt = $pdo-&gt;prepare('UPDATE users SET password = :password WHERE id = :id');
        $stmt-&gt;execute([
            'password' =&gt; $hashBaru,
            'id'       =&gt; $user['id'],
        ]);
    }

    // Lanjutkan proses login
}</code></pre>
    </div>

    <aside class="peringatan">
      <strong>Jangan pernah mengirim password lewat URL</strong>
      Password di query string akan tersimpan di riwayat browser dan
      log server. Selalu pakai POST dengan HTTPS.
    </aside>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> CSRF dan token</h2>

    <p>
      CSRF adalah serangan di mana halamanENDING buat pengguna yang sudah
      login, memaksa browser mengirim permintaan atas nama pengguna itu.
      Penyerang tidak perlu tahu passwordnya, cukup victim's token.
    </p>

    <div class="kode">
      <div class="kode-judul">csrf-token.php</div>
<pre><code>&lt;?php
// Mengambil atau membuat token
function csrfToken(): string
{
    if (empty($_SESSION['csrf_token'])) {
        $_SESSION['csrf_token'] = bin2hex(random_bytes(32));
    }

    return $_SESSION['csrf_token'];
}

// Memeriksa token saat memproses form
function csrfValid(?string $token): bool
{
    return is_string($token)
        &amp;&amp; !empty($_SESSION['csrf_token'])
        &amp;&amp; hash_equals($_SESSION['csrf_token'], $token);
}</code></pre>
    </div>

    <div class="kode">
      <div class="kode-judul">csrf-di-form.php</div>
<pre><code>&lt;?php
if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    if (!csrfValid($_POST['csrf_token'] ?? null)) {
        http_response_code(419);
        echo 'Sesi kedaluwarsa, muat ulang halaman';
        exit;
    }

    // Baru setelah token valid, proses datanya
}</code></pre>
    </div>

    <div class="kode">
      <div class="kode-judul">csrf-di-html.php</div>
<pre><code>&lt;form method="post"&gt;
    &lt;input type="hidden" name="csrf_token"
           value="&lt;?= htmlspecialchars(csrfToken(), ENT_QUOTES, 'UTF-8') ?&gt;"&gt;
    &lt;button type="submit"&gt;Kirim&lt;/button&gt;
&lt;/form&gt;</code></pre>
    </div>

    <aside class="catatan">
      <strong>Gunakan hash_equals</strong>
      Fungsi ini membandingkan string dalam waktu tetap, sehingga penyerang
      tidak bisa menebak tokennya karakter demi karakter.
    </aside>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> Header keamanan dan konfigurasi PHP</h2>

    <p>
      Header HTTP memberi petunjuk kepada browser tentang bagaimana
      halaman boleh dipakai.
    </p>

    <div class="kode">
      <div class="kode-judul">header-keamanan.php</div>
<pre><code>&lt;?php
header('X-Content-Type-Options: nosniff');
header('X-Frame-Options: DENY');
header('Referrer-Policy: strict-origin-when-cross-origin');
header("Content-Security-Policy: default-src 'self'");</code></pre>
    </div>

    <table>
      <caption>Arti setiap header</caption>
      <thead>
        <tr>
          <th scope="col">Header</th>
          <th scope="col">Fungsi</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td><code>X-Content-Type-Options</code></td>
          <td>Menyuruh browser tidak menebak tipe berkas.</td>
        </tr>
        <tr>
          <td><code>X-Frame-Options</code></td>
          <td>Melarang halaman ditampilkan di dalam frame situs lain.</td>
        </tr>
        <tr>
          <td><code>Referrer-Policy</code></td>
          <td>Mengatur berapa informasi alamat yang dikirim ke situs lain.</td>
        </tr>
        <tr>
          <td><code>Content-Security-Policy</code></td>
          <td>Menentukan dari mana sumber daya boleh dimuat.</td>
        </tr>
      </tbody>
    </table>

    <p>
      Untuk produksi, matikan tampilan error di PHP supaya detail
      internal tidak bocor ke pengguna.
    </p>

    <div class="kode">
      <div class="kode-judul">php.ini-produksi.php</div>
<pre><code>display_errors = Off
log_errors = On
error_reporting = E_ALL

; Jangan simpan kata sandi di dalam kode
; session.cookie_httponly = 1
; session.cookie_secure = 1</code></pre>
    </div>

    <aside class="peringatan">
      <strong>Jangan simpan rahasia di dalam kode</strong>
      Kredensial database, kunci API, dan token disimpan di berkas
      <code>.env</code> di luar folder publik, atau ambil dari
      variabel lingkungan.
    </aside>
  </section>

  <!-- ===================== BAGIAN 7 ===================== -->
  <section class="bagian" id="bagian-7">
    <h2><span class="nomor">7</span> Checklist sebelum ke server</h2>

    <ul>
      <li>Semua output HTML melewati <code>htmlspecialchars()</code>.</li>
      <li>Semua query database memakai prepared statement.</li>
      <li>Password disimpan dengan <code>password_hash()</code>.</li>
      <li>Session memakai cookie <code>HttpOnly</code> dan <code>Secure</code>.</li>
      <li>Form yang mengubah data memakai token CSRF.</li>
      <li>Upload file divalidasi tipe dan ukurannya, lalu disimpan di luar folder publik.</li>
      <li>Error tidak ditampilkan ke pengguna, hanya ditulis ke log.</li>
      <li>Aplikasi berjalan di HTTPS.</li>
      <li>Header keamanan sudah dipasang.</li>
      <li>Data cadangan dibuat dan sudah pernah diuji memulihkan.</li>
    </ul>

    <aside class="tips">
      <strong>Periksa dua kali</strong>
      Coba tanyakan diri sendiri: kalau nilai di luar program berisi
      tanda kutip, spasi, atau tanda asterisk, apakah program masih
      berperilaku benar?
    </aside>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Simpan di folder terpisah, misalnya
      <code>PHP/latihan-15/</code>.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat fungsi <code>aman(string $teks): string</code> yang
        melakukan escaping HTML, lalu pakai di semua tempat teks
        pengguna ditampilkan.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat fungsi <code>hashPassword</code> dan
        <code>cekPassword</code> memakai <code>password_hash()</code>
        dan <code>password_verify()</code>.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Tulis query prepared statement untuk mencari artikel berdasarkan
        kategori dan judul, dengan dua parameter bernama.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Bangun fungsi <code>csrfToken()</code> dan
        <code>csrfValid()</code>, lalu pasang token pada satu form dan
        periksa tokennya saat form diproses.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Tulis fungsi <code>urutkanOtomatis(array $baris, string $kolom): array</code>
        yang hanya menerima nama kolom dari daftar putih, dan tidak
        bisa diselipkan SQL.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Bangun lapisan akses data sederhana yang:
        seluruh query melewati satu kelas yang memakai prepared
        statement, menambahkan <code>password_needs_rehash()</code>
        saat login, dan menolak kolom di luar daftar putih.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="14_upload_file.php">Materi 14: Upload File</a>
    <a href="16_validasi.php">Materi 16: Validasi Input &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Materi 15 &middot; Keamanan Aplikasi Web &middot; Kurikulum PHP
  </div>
</footer>

</body>
</html>
