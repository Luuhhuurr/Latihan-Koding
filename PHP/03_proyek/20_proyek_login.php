<?php
declare(strict_types=1);
header('Content-Type: text/html; charset=utf-8');
/*
  =============================================================================
  PROYEK 02 - LOGIN DAN PROTEKSI HALAMAN
  =============================================================================

  PRASYARAT : materi 13 (session & cookie), materi 15 (keamanan)
  ESTIMASI  : 80 menit
  FILE      : 03_proyek/20_proyek_login.php

  PETA BAGIAN:
    1. Gambaran besar proyek
    2. Menyimpan data pengguna
    3. Proses login
    4. Session setelah login
    5. Proteksi halaman
    6. Peran pengguna
    7. Proses keluar
    8. Penyempurnaan
    +  Latihan

  AKUN CONTOH:
    admin    / admin123     (peran admin)
    belajar  / belajar123   (peran pengguna)

  CATATAN:
    Data pengguna disimpan di data/user.json. Password di sana
    sudah berupa hash, bukan teks biasa.
  =============================================================================
*/

session_start();

/* ------------------------------------------------------------------
   Fungsi bantu
   ------------------------------------------------------------------ */

function penggunaBaca(): array
{
    $jalur = __DIR__ . '/data/user.json';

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

function penggunaCari(string $username): ?array
{
    foreach (penggunaBaca() as $pengguna) {
        if (($pengguna['username'] ?? '') === $username) {
            return $pengguna;
        }
    }

    return null;
}

function sudahLogin(): bool
{
    return isset($_SESSION['pengguna']) && is_array($_SESSION['pengguna']);
}

function penggunaSaatIni(): ?array
{
    return sudahLogin() ? $_SESSION['pengguna'] : null;
}

function admin(): bool
{
    $pengguna = penggunaSaatIni();

    return $pengguna !== null && ($pengguna['peran'] ?? '') === 'admin';
}

function teksAman(?string $teks): string
{
    return htmlspecialchars((string) $teks, ENT_QUOTES, 'UTF-8');
}

/* ------------------------------------------------------------------
   Proses dari form
   ------------------------------------------------------------------ */

$pesanGalat  = '';
$suksesLogin = false;

if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    $aksi = $_POST['aksi'] ?? '';

    if ($aksi === 'login') {
        $username = trim((string) ($_POST['username'] ?? ''));
        $password = (string) ($_POST['password'] ?? '');

        if ($username === '' || $password === '') {
            $pesanGalat = 'Username dan password wajib diisi';
        } else {
            $pengguna = penggunaCari($username);

            // Pesan galat sengaja sama untuk username tidak dikenal
            // dan password salah, supaya penyerang tidak bisa menebak
            // username mana yang terdaftar.
            if ($pengguna === null || !password_verify($password, (string) $pengguna['password'])) {
                $pesanGalat = 'Username atau password salah';
            } else {
                session_regenerate_id(true);

                $_SESSION['pengguna'] = [
                    'id'       => (int) $pengguna['id'],
                    'username' => (string) $pengguna['username'],
                    'nama'     => (string) $pengguna['nama'],
                    'email'    => (string) $pengguna['email'],
                    'peran'    => (string) $pengguna['peran'],
                ];
                $_SESSION['login_pada'] = date('Y-m-d H:i:s');

                $suksesLogin = true;
            }
        }
    }

    if ($aksi === 'keluar') {
        $_SESSION = [];

        if (ini_set('session.use_cookies', '1')) {
            $params = session_get_cookie_params();
            setcookie(
                session_name(),
                '',
                time() - 42000,
                $params['path'],
                $params['domain'],
                (bool) $params['secure'],
                (bool) $params['httponly']
            );
        }

        session_destroy();
        header('Location: ' . basename(__FILE__));
        exit;
    }
}

/* ------------------------------------------------------------------
   Status halaman
   ------------------------------------------------------------------ */

$halaman = $_GET['halaman'] ?? 'beranda';
$daftarHalaman = ['beranda', 'profil', 'laporan', 'pengguna'];
?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Proyek 02 &mdash; Login dan Proteksi Halaman</title>
  <meta name="description" content="Proyek PHP 02: membangun login dengan session, verifikasi password memakai hash, proteksi halaman, pembagian peran admin dan pengguna, serta proses keluar.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
  <style>
    .login-kotak {
      max-width: 24rem;
      margin: 0 auto;
      padding: 1.4rem;
      border: 1px solid #d9e2ec;
      border-radius: 12px;
      background: #fff;
      box-shadow: 0 8px 24px rgba(15, 23, 42, .06);
    }

    .login-kotak h2 {
      margin: 0 0 .3rem;
      font-size: 1.15rem;
      color: #0f172a;
    }

    .login-kotak p.keterangan {
      margin: 0 0 1rem;
      font-size: .86rem;
      color: #64748b;
    }

    .login-kotak label {
      display: block;
      margin-bottom: .25rem;
      font-size: .86rem;
      font-weight: 600;
      color: #334155;
    }

    .login-kotak input[type="text"],
    .login-kotak input[type="password"] {
      width: 100%;
      padding: .55rem .7rem;
      border: 1px solid #cbd5e1;
      border-radius: 8px;
      font: inherit;
      font-size: .92rem;
      margin-bottom: .8rem;
    }

    .login-kotak input:focus {
      outline: 3px solid #bfdbfe;
      outline-offset: 1px;
      border-color: #2563eb;
    }

    .login-kotak button {
      width: 100%;
      padding: .6rem 1rem;
      border: 1px solid #2563eb;
      border-radius: 8px;
      background: #2563eb;
      color: #fff;
      font: inherit;
      font-size: .92rem;
      cursor: pointer;
    }

    .login-kotak button:hover { background: #1d4ed8; }

    .login-kotak button:focus-visible {
      outline: 3px solid #fbbf24;
      outline-offset: 2px;
    }

    .login-galat {
      margin: 0 0 .9rem;
      padding: .55rem .7rem;
      border-radius: 8px;
      background: #fef2f2;
      border: 1px solid #fecaca;
      color: #b91c1c;
      font-size: .86rem;
    }

    .login-sukses {
      margin: 0 0 .9rem;
      padding: .55rem .7rem;
      border-radius: 8px;
      background: #ecfdf5;
      border: 1px solid #a7f3d0;
      color: #047857;
      font-size: .86rem;
    }

    .akun-contoh {
      margin-top: 1rem;
      padding-top: .9rem;
      border-top: 1px dashed #cbd5e1;
      font-size: .8rem;
      color: #64748b;
    }

    .akun-contoh code {
      background: #f1f5f9;
      padding: .05rem .3rem;
      border-radius: 4px;
    }

    .dasbor-kartu {
      border: 1px solid #d9e2ec;
      border-radius: 10px;
      padding: 1rem;
      background: #fff;
      margin-bottom: 1rem;
    }

    .dasbor-kartu h2 {
      margin: 0 0 .5rem;
      font-size: 1.05rem;
      color: #0f172a;
    }

    .dasbor-nav {
      display: flex;
      flex-wrap: wrap;
      gap: .4rem;
      margin-bottom: 1.2rem;
    }

    .dasbor-nav a {
      padding: .35rem .75rem;
      border: 1px solid #cbd5e1;
      border-radius: 999px;
      font-size: .84rem;
      color: #334155;
      text-decoration: none;
    }

    .dasbor-nav a:hover {
      background: #f1f5f9;
    }

    .dasbor-nav a.aktif {
      background: #2563eb;
      border-color: #2563eb;
      color: #fff;
    }

    .tabel-akun {
      width: 100%;
      border-collapse: collapse;
      font-size: .88rem;
    }

    .tabel-akun th,
    .tabel-akun td {
      padding: .5rem .6rem;
      border-bottom: 1px solid #e2e8f0;
      text-align: left;
    }

    .tabel-akun th {
      background: #f8fafc;
      font-size: .8rem;
      text-transform: uppercase;
      letter-spacing: .04em;
      color: #475569;
    }
  </style>
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP &middot; 03_proyek &middot; Proyek 02</p>
    <h1>Login dan Proteksi Halaman</h1>
    <p class="ringkas">
      Proyek ini menggabungkan session, verifikasi password, dan pembagian
      peran menjadi satu aplikasi yang bisa dipakai. Halaman yang dilindungi
      hanya bisa dibuka setelah pengguna berhasil login.
    </p>
    <ul class="meta">
      <li>Level: menengah</li>
      <li>Estimasi: 80 menit</li>
      <li>Prasyarat: materi 13 dan 15</li>
      <li>Butuh: PHP 8 + browser</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">Gambaran besar proyek</a></li>
      <li><a href="#bagian-2">Menyimpan data pengguna</a></li>
      <li><a href="#bagian-3">Proses login</a></li>
      <li><a href="#bagian-4">Session setelah login</a></li>
      <li><a href="#bagian-5">Proteksi halaman</a></li>
      <li><a href="#bagian-6">Peran pengguna</a></li>
      <li><a href="#bagian-7">Proses keluar</a></li>
      <li><a href="#bagian-8">Penyempurnaan</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Menyusun aplikasi dengan halaman login dan halaman terlindungi.</li>
      <li>Memverifikasi password terhadap hash yang tersimpan.</li>
      <li>Menyimpan identitas pengguna di session dengan aman.</li>
      <li>Melindungi halaman dari diakses tanpa login.</li>
      <li>Membatasi akses berdasarkan peran pengguna.</li>
      <li>Menghapus session dengan benar saat pengguna keluar.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> Gambaran besar proyek</h2>

    <p>
      Aplikasi ini punya dua bagian. Bagian pertama adalah form login
      yang terbuka untuk semua orang. Bagian kedua adalah dasbor
      yang hanya bisa dibuka setelah login berhasil.
    </p>

    <table>
      <caption>Halaman dalam proyek ini</caption>
      <thead>
        <tr>
          <th scope="col">Halaman</th>
          <th scope="col">Siapa yang boleh</th>
        </tr>
      </thead>
      <tbody>
        <tr><td>Form login</td><td>Semua orang</td></tr>
        <tr><td>Beranda dasbor</td><td>Pengguna yang sudah login</td></tr>
        <tr><td>Profil</td><td>Pengguna yang sudah login</td></tr>
        <tr><td>Laporan</td><td>Pengguna yang sudah login</td></tr>
        <tr><td>Daftar pengguna</td><td>Hanya admin</td></tr>
      </tbody>
    </table>

    <aside class="catatan">
      <strong>Struktur folder</strong>
      Data pengguna ada di <code>data/user.json</code>. Proyek nyata
      biasanya memakai database, tapi berkas JSON cukup untuk
      menunjukkan alurnya.
    </aside>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> Menyimpan data pengguna</h2>

    <p>
      Setiap pengguna punya id, username, nama, email, hash password,
      dan peran. Password disimpan sebagai hash bcrypt.
    </p>

    <div class="kode">
      <div class="kode-judul">data/user.json</div>
<pre><code>[
    {
        "id": 1,
        "username": "admin",
        "nama": "Admin Latihan",
        "email": "admin@latihan.test",
        "password": "$2y$10$...",
        "peran": "admin",
        "dibuat_pada": "2026-10-01 08:00:00"
    }
]</code></pre>
    </div>

    <p>
      Password di berkas ini sudah berupa hash. Password yang asli
      hanya diketahui pembuatnya, dan program ini hanya bisa
      memverifikasi, tidak bisa membaca password.
    </p>

    <div class="kode">
      <div class="kode-judul">cari-pengguna.php</div>
<pre><code>&lt;?php
function penggunaCari(string $username): ?array
{
    foreach (penggunaBaca() as $pengguna) {
        if (($pengguna['username'] ?? '') === $username) {
            return $pengguna;
        }
    }

    return null;
}</code></pre>
    </div>

    <aside class="peringatan">
      <strong>Jangan simpan password dalam bentuk apa pun</strong>
      Hash pun tetap perlu dijaga. Kalau berkasnya bocor,
      penyerang bisa mencoba banyak kombinasi password untuk
      mendapatkan hash aslinya. Minimalkan akses ke berkas data.
    </aside>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> Proses login</h2>

    <p>
      Alur login: baca input, cari pengguna berdasarkan username,
      lalu verifikasi password dengan
      <code>password_verify()</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">proses-login.php</div>
<pre><code>&lt;?php
if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    $username = trim((string) ($_POST['username'] ?? ''));
    $password = (string) ($_POST['password'] ?? '');

    if ($username === '' || $password === '') {
        $pesanGalat = 'Username dan password wajib diisi';
    } else {
        $pengguna = penggunaCari($username);

        if ($pengguna === null || !password_verify($password, $pengguna['password'])) {
            $pesanGalat = 'Username atau password salah';
        } else {
            session_regenerate_id(true);
            $_SESSION['pengguna'] = [
                'id'       =&gt; (int) $pengguna['id'],
                'username' =&gt; (string) $pengguna['username'],
                'nama'     =&gt; (string) $pengguna['nama'],
                'email'    =&gt; (string) $pengguna['email'],
                'peran'    =&gt; (string) $pengguna['peran'],
            ];
        }
    }
}</code></pre>
    </div>

    <p>
      Dua detail penting di sini. Pertama, pesan galat untuk
      username yang tidak dikenal sama persis dengan password yang
      salah, supaya penyerang tidak bisa menebak username mana yang
      terdaftar. Kedua, <code>session_regenerate_id(true)</code> membuat
      id session baru, supaya id lama yang mungkin sudah bocor tidak
      lagi berlaku.
    </p>

    <aside class="tips">
      <strong>Selalu mulai session dari awal</strong>
      Memulai session baru setiap kali berhasil login menutup celah
      session fixation, yaitu serangan yang memaksa pengguna
      memakai id session yang sudah diketahui penyerang.
    </aside>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Session setelah login</h2>

    <p>
      Data yang disimpan di session hanya yang dibutuhkan selama
      login. Jangan simpan password di sini.
    </p>

    <div class="kode">
      <div class="kode-judul">isi-session.php</div>
<pre><code>&lt;?php
$_SESSION['pengguna'] = [
    'id'       =&gt; (int) $pengguna['id'],
    'username' =&gt; (string) $pengguna['username'],
    'nama'     =&gt; (string) $pengguna['nama'],
    'email'    =&gt; (string) $pengguna['email'],
    'peran'    =&gt; (string) $pengguna['peran'],
];
$_SESSION['login_pada'] = date('Y-m-d H:i:s');</code></pre>
    </div>

    <p>
      Untuk membaca, buat fungsi kecil supaya seluruh aplikasi memakai
      cara yang sama.
    </p>

    <div class="kode">
      <div class="kode-judul">baca-session.php</div>
<pre><code>&lt;?php
function sudahLogin(): bool
{
    return isset($_SESSION['pengguna']) &amp;&amp; is_array($_SESSION['pengguna']);
}

function penggunaSaatIni(): ?array
{
    return sudahLogin() ? $_SESSION['pengguna'] : null;
}</code></pre>
    </div>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Proteksi halaman</h2>

    <p>
      Halaman terlindungi dimulai dengan pemeriksaan login sebelum
      menampilkan apa pun.
    </p>

    <div class="kode">
      <div class="kode-judul">proteksi.php</div>
<pre><code>&lt;?php
session_start();

if (!sudahLogin()) {
    header('Location: login.php');
    exit;
}

$pengguna = penggunaSaatIni();</code></pre>
    </div>

    <p>
      Yang penting, pemeriksaan dilakukan <strong>sebelum</strong>
      ada output HTML. Kalau header sudah terkirim, fungsi
      <code>header()</code> tidak bisa dipakai lagi.
    </p>

    <div class="kode">
      <div class="kode-judul">urutan-salah.php</div>
<pre><code>&lt;?php
echo '&lt;p&gt;Selamat datang&lt;/p&gt;';   // header terkirim di sini

header('Location: login.php');     // tidak ada efek
exit;</code></pre>
    </div>

    <aside class="peringatan">
      <strong>Jangan pakai redirect setelah output</strong>
      Kalau terlanjur keluar, pengalihan akan gagal diam-diam dan
      pengguna melihat isi halaman yang seharusnya tertutup.
    </aside>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> Peran pengguna</h2>

    <p>
      Selain sudah login, beberapa halaman juga memeriksa peran.
    </p>

    <div class="kode">
      <div class="kode-judul">peran.php</div>
<pre><code>&lt;?php
function admin(): bool
{
    $pengguna = penggunaSaatIni();

    return $pengguna !== null &amp;&amp; ($pengguna['peran'] ?? '') === 'admin';
}

// Di halaman yang hanya untuk admin
if (!admin()) {
    http_response_code(403);
    echo 'Halaman ini hanya untuk admin';
    exit;
}</code></pre>
    </div>

    <p>
      Peran yang umum adalah <code>admin</code>,
      <code>pengguna</code>, dan <code>tamu</code>. Dengan begitu
      aturan akses cukup satu baris per halaman.
    </p>

    <aside class="catatan">
      <strong>Periksa di server, jangan hanya di menu</strong>
      Menyembunyikan tautan dari pengguna yang tidak berhak bukan
      keamanan. Aturannya tetap harus diperiksa di server.
    </aside>
  </section>

  <!-- ===================== BAGIAN 7 ===================== -->
  <section class="bagian" id="bagian-7">
    <h2><span class="nomor">7</span> Proses keluar</h2>

    <p>
      Keluar berarti menghapus isi session, menghapus cookie session,
      lalu mengarahkan pengguna kembali ke halaman login.
    </p>

    <div class="kode">
      <div class="kode-judul">keluar.php</div>
<pre><code>&lt;?php
$_SESSION = [];

if (ini_set('session.use_cookies', '1')) {
    $params = session_get_cookie_params();
    setcookie(
        session_name(),
        '',
        time() - 42000,
        $params['path'],
        $params['domain'],
        (bool) $params['secure'],
        (bool) $params['httponly']
    );
}

session_destroy();
header('Location: login.php');
exit;</code></pre>
    </div>

    <p>
      Untuk logout dari halaman lain, method-nya harus POST. Kalau
      memakai GET, siapa pun bisa membuat pengguna keluar dengan
      membuka tautan.
    </p>

    <div class="kode">
      <div class="kode-judul">tombol-keluar.php</div>
<pre><code>&lt;form method="post" action="logout.php"&gt;
    &lt;input type="hidden" name="aksi" value="keluar"&gt;
    &lt;button type="submit"&gt;Keluar&lt;/button&gt;
&lt;/form&gt;</code></pre>
    </div>
  </section>

  <!-- ===================== BAGIAN 8 ===================== -->
  <section class="bagian" id="bagian-8">
    <h2><span class="nomor">8</span> Penyempurnaan</h2>

    <p>
      Aplikasi yang sudah berjalan masih bisa disempurnakan dengan
      beberapa hal berikut.
    </p>

    <ul>
      <li>Batasi jumlah percobaan login gagal dari satu alamat.</li>
      <li>Kirim tautan reset password ke email terdaftar.</li>
      <li>Catat riwayat login, waktu dan alamat IP.</li>
      <li>Simpan waktu login terakhir dan tampilkan di profil.</li>
      <li>Ganti penyimpanan JSON dengan database ketika data bertambah.</li>
    </ul>

    <p>
      Untuk session yang bertahan lebih lama, atur cookie-nya dengan
      <code>session_set_cookie_params()</code> sebelum
      <code>session_start()</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">cookie-session.php</div>
<pre><code>&lt;?php
session_set_cookie_params([
    'lifetime' =&gt; 0,
    'path'     =&gt; '/',
    'httponly' =&gt; true,
    'secure'   =&gt; true,   // hanya untuk HTTPS
    'samesite' =&gt; 'Lax',
]);

session_start();</code></pre>
    </div>

    <aside class="catatan">
      <strong>Ingat urutan</strong>
      <code>session_set_cookie_params()</code> harus dipanggil
      <strong>sebelum</strong> <code>session_start()</code>.
    </aside>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Simpan di folder terpisah, misalnya
      <code>PHP/latihan-20/</code>.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat fungsi <code>penggunaCari(string $username): ?array</code>
        yang mencari pengguna di berkas JSON.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat halaman login yang memvalidasi username dan password
        memakai <code>password_verify()</code>.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat halaman beranda yang mengarahkan pengguna ke form login
        kalau session belum berisi data pengguna.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Tambahkan halaman daftar pengguna yang hanya bisa dibuka admin,
        lengkap dengan pemeriksaan peran di server.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Tambahkan tombol keluar yang menghapus session dan cookie
        dengan method POST.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Tambahkan pembatasan percobaan login: simpan jumlah kegagalan
        di session, kunci form selama tiga menit setelah lima kali
        gagal, dan tampilkan sisa waktunya.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="19_proyek_daftar_pendaftar.php">Proyek 01: Pendaftaran</a>
    <a href="21_proyek_crud.php">Proyek 03: CRUD Produk &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Proyek 02 &middot; Login dan Proteksi Halaman &middot; Kurikulum PHP
  </div>
</footer>

<!-- ===================== APLIKASI ===================== -->
<section class="wrap" id="aplikasi">
  <h2><span class="nomor">&#9635;</span> Aplikasi yang berjalan</h2>
  <p>
    Form login dan dasbor di bawah ini memakai kode yang sama persis
    dengan contoh di atas.
  </p>

<?php if ($suksesLogin): ?>
  <p class="login-sukses">Berhasil masuk. Selamat datang di dasbor.</p>
<?php endif; ?>

<?php if (!sudahLogin()): ?>
  <div class="login-kotak">
    <h2>Masuk</h2>
    <p class="keterangan">Gunakan salah satu akun contoh di bawah.</p>

<?php if ($pesanGalat !== ''): ?>
    <p class="login-galat"><?= teksAman($pesanGalat) ?></p>
<?php endif; ?>

    <form method="post" action="">
      <input type="hidden" name="aksi" value="login">
      <label for="app-username">Username</label>
      <input type="text" id="app-username" name="username"
             value="<?= teksAman((string) ($_POST['username'] ?? '')) ?>"
             autocomplete="username">
      <label for="app-password">Password</label>
      <input type="password" id="app-password" name="password" autocomplete="current-password">
      <button type="submit">Masuk</button>
    </form>

    <div class="akun-contoh">
      Akun contoh:<br>
      <code>admin</code> / <code>admin123</code> (admin)<br>
      <code>belajar</code> / <code>belajar123</code> (pengguna)
    </div>
  </div>
<?php else: ?>
<?php $pengguna = penggunaSaatIni(); ?>
  <div class="dasbor-kartu">
    <h2>Halo, <?= teksAman((string) ($pengguna['nama'] ?? '')) ?></h2>
    <p>
      Anda masuk sebagai <strong><?= teksAman((string) ($pengguna['username'] ?? '')) ?></strong>
      dengan peran <strong><?= teksAman((string) ($pengguna['peran'] ?? '')) ?></strong>.
      Login pada <?= teksAman((string) ($_SESSION['login_pada'] ?? '-')) ?>.
    </p>

    <nav class="dasbor-nav" aria-label="Halaman dasbor">
<?php foreach ($daftarHalaman as $item): ?>
<?php if ($item === 'pengguna' && !admin()) { continue; } ?>
      <a class="<?= $halaman === $item ? 'aktif' : '' ?>"
         href="?halaman=<?= teksAman($item) ?>"><?= teksAman(ucfirst($item)) ?></a>
<?php endforeach; ?>
    </nav>

<?php if ($halaman === 'beranda'): ?>
    <p>
      Halaman ini hanya bisa dibaca setelah login. Coba buka
      <code>20_proyek_login.php?halaman=beranda</code> di tab
      incognito tanpa login, dan lihat apa yang terjadi.
    </p>
<?php elseif ($halaman === 'profil'): ?>
    <table class="tabel-akun">
      <caption>Data profil</caption>
      <tbody>
        <tr><th scope="row">Id</th><td><?= (int) ($pengguna['id'] ?? 0) ?></td></tr>
        <tr><th scope="row">Username</th><td><?= teksAman((string) ($pengguna['username'] ?? '')) ?></td></tr>
        <tr><th scope="row">Nama</th><td><?= teksAman((string) ($pengguna['nama'] ?? '')) ?></td></tr>
        <tr><th scope="row">Email</th><td><?= teksAman((string) ($pengguna['email'] ?? '')) ?></td></tr>
        <tr><th scope="row">Peran</th><td><?= teksAman((string) ($pengguna['peran'] ?? '')) ?></td></tr>
      </tbody>
    </table>
<?php elseif ($halaman === 'laporan'): ?>
    <table class="tabel-akun">
      <caption>Ringkasan aktivitas</caption>
      <thead>
        <tr><th scope="col">Aktivitas</th><th scope="col">Jumlah</th></tr>
      </thead>
      <tbody>
        <tr><td>Halaman dibuka</td><td><?= (int) ($_SESSION['jumlah_buka'] ?? 1) ?></td></tr>
        <tr><td>Waktu login</td><td><?= teksAman((string) ($_SESSION['login_pada'] ?? '-')) ?></td></tr>
      </tbody>
    </table>
<?php elseif ($halaman === 'pengguna'): ?>
    <table class="tabel-akun">
      <caption>Daftar pengguna terdaftar</caption>
      <thead>
        <tr>
          <th scope="col">Id</th>
          <th scope="col">Username</th>
          <th scope="col">Nama</th>
          <th scope="col">Peran</th>
        </tr>
      </thead>
      <tbody>
<?php foreach (penggunaBaca() as $baris): ?>
        <tr>
          <td><?= (int) ($baris['id'] ?? 0) ?></td>
          <td><?= teksAman((string) ($baris['username'] ?? '')) ?></td>
          <td><?= teksAman((string) ($baris['nama'] ?? '')) ?></td>
          <td><?= teksAman((string) ($baris['peran'] ?? '')) ?></td>
        </tr>
<?php endforeach; ?>
      </tbody>
    </table>
<?php else: ?>
    <p>Halaman tidak dikenal.</p>
<?php endif; ?>

    <form method="post" action="" style="margin-top:1rem">
      <input type="hidden" name="aksi" value="keluar">
      <button type="submit" style="width:auto;background:#dc2626;border-color:#dc2626">Keluar</button>
    </form>
  </div>
<?php endif; ?>
</section>

</body>
</html>
