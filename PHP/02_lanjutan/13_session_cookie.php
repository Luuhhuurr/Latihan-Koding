<?php
declare(strict_types=1);

header('Content-Type: text/html; charset=utf-8');

/*
  =============================================================================
  MATERI 13 - SESSION & COOKIE
  =============================================================================

  PRASYARAT : materi 09 (form & superglobal), materi 12 (kelas & OOP)
  ESTIMASI  : 50 menit
  FILE      : 02_lanjutan/13_session_cookie.php

  PETA BAGIAN:
    1. Bedakan session dan cookie
    2. Menjalankan session: session_start() dan $_SESSION
    3. Session ID dan session_regenerate_id()
    4. Cookie: setcookie() dan expires
    5. Alur login lengkap dengan session
    6. Menghapus session dan cookie
    +  Latihan

  CATATAN:
    Session disimpan di server, cookie disimpan di browser. Yang dikirim
    bolak-balik antara keduanya biasanya hanya session ID.
  =============================================================================
*/

/**
 * Helper untuk menampilkan nilai yang berasal dari user.
 */
function e(string $teks): string
{
    return htmlspecialchars($teks, ENT_QUOTES, 'UTF-8');
}

// ---------------------------------------------------------------------------
// 1. Menyiapkan session SEBELUM ada output apa pun.
// ---------------------------------------------------------------------------

if (session_status() === PHP_SESSION_NONE) {
    session_start();
}

// ---------------------------------------------------------------------------
// 2. Data pengguna contoh (di aplikasi nyata ini berasal dari database).
// ---------------------------------------------------------------------------

/** @var array<string, string> $pengguna */
$pengguna = [
    'admin' => password_hash('rahasia123', PASSWORD_DEFAULT),
    'siti'  => password_hash('sandi456', PASSWORD_DEFAULT),
];

$pesanLogin = '';
$pesanLogout = '';

// ---------------------------------------------------------------------------
// 3. Proses login (POST).
// ---------------------------------------------------------------------------

if (($_SERVER['REQUEST_METHOD'] ?? '') === 'POST' && isset($_POST['aksi']) && $_POST['aksi'] === 'login') {
    $username = trim((string)($_POST['username'] ?? ''));
    $password = (string)($_POST['password'] ?? '');

    $hash = $pengguna[$username] ?? '';

    if ($username !== '' && $password !== '' && $hash !== '' && password_verify($password, $hash)) {
        // Cegah session fixation: id baru setiap kali hak akses berubah.
        session_regenerate_id(true);

        $_SESSION['user'] = [
            'username' => $username,
            'login_pada' => time(),
        ];

        $pesanLogin = 'Berhasil masuk sebagai ' . $username . '.';
    } else {
        $pesanLogin = 'Username atau password salah.';
        // Hapus session id yang mungkin sudah ada sebelum gagal login.
        unset($_SESSION['user']);
    }
}

// ---------------------------------------------------------------------------
// 4. Proses logout.
// ---------------------------------------------------------------------------

if (isset($_GET['logout'])) {
    // Kosongkan data session.
    $_SESSION = [];

    // Hapus cookie session di sisi browser.
    if (ini_get('session.use_cookies')) {
        $p = session_get_cookie_params();
        setcookie(
            session_name(),
            '',
            [
                'expires' => time() - 42000,
                'path' => $p['path'],
                'domain' => $p['domain'],
                'secure' => $p['secure'],
                'httponly' => $p['httponly'],
                'samesite' => $p['samesite'] ?? 'Lax',
            ]
        );
    }

    session_destroy();
    session_start();

    $pesanLogout = 'Anda sudah keluar. Session dihapus.';
}

// ---------------------------------------------------------------------------
// 5. Demo cookie: penghitung kunjungan.
// ---------------------------------------------------------------------------

$kunjungan = isset($_COOKIE['latihan_kunjungan']) ? (int)$_COOKIE['latihan_kunjungan'] : 0;
$kunjungan++;

setcookie('latihan_kunjungan', (string)$kunjungan, [
    'expires' => time() + 3600,
    'path' => '/',
    'httponly' => true,
    'secure' => false,   // localhost belum memakai HTTPS
    'samesite' => 'Lax',
]);

// ---------------------------------------------------------------------------
// 6. Demo cookie: preferensi yang bisa diubah pembaca.
// ---------------------------------------------------------------------------

if (isset($_GET['warna'])) {
    $warna = ($_GET['warna'] === 'gelap') ? 'gelap' : 'terang';
    setcookie('latihan_warna', $warna, [
        'expires' => time() + 3600,
        'path' => '/',
        'httponly' => true,
        'secure' => false,
        'samesite' => 'Lax',
    ]);
}

$warnaAktif = $_COOKIE['latihan_warna'] ?? 'terang';

// ---------------------------------------------------------------------------
// 7. Status session untuk ditampilkan.
// ---------------------------------------------------------------------------

$statusSession = session_status();
$statusTeks = match ($statusSession) {
    PHP_SESSION_ACTIVE => 'aktif',
    PHP_SESSION_NONE => 'belum dimulai',
    default => 'tidak diketahui',
};

$sudahLogin = isset($_SESSION['user']) && is_array($_SESSION['user']);
$userAktif = $sudahLogin ? (string)$_SESSION['user']['username'] : '';
$loginPada = $sudahLogin ? (int)$_SESSION['user']['login_pada'] : 0;

?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Materi 13 &mdash; Session &amp; Cookie</title>
  <meta name="description" content="Materi PHP 02: session, cookie, session_regenerate_id, alur login, dan cara menghapus session dengan aman.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP · 02_lanjutan · Materi 13</p>
    <h1>Session &amp; Cookie</h1>
    <p class="ringkas">
      Session menyimpan data di server dan hanya mengirim session ID lewat
      cookie. Cookie menyimpan data langsung di browser. Kita bedakan
      keduanya, lalu rakit alur login yang aman dari session fixation sampai
      logout.
    </p>
    <ul class="meta">
      <li>Level: menengah</li>
      <li>Estimasi: 50 menit</li>
      <li>Prasyarat: materi 09, materi 12</li>
      <li>Butuh: PHP 8+ + terminal</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">Bedakan session dan cookie</a></li>
      <li><a href="#bagian-2">Menjalankan session</a></li>
      <li><a href="#bagian-3">Session ID dan regenerasi</a></li>
      <li><a href="#bagian-4">Cookie dengan <code>setcookie()</code></a></li>
      <li><a href="#bagian-5">Alur login lengkap</a></li>
      <li><a href="#bagian-6">Menghapus session dan cookie</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Menjelaskan perbedaan session dan cookie dari sisi penyimpanan.</li>
      <li>Menjalankan session dengan benar dan menambah data ke
        <code>$_SESSION</code>.</li>
      <li>Mencegah session fixation dengan
        <code>session_regenerate_id(true)</code>.</li>
      <li>Mengatur cookie beserta waktu kedaluwarsa dan penanda amannya.</li>
      <li>Merakit alur login dan logout yang utuh.</li>
      <li>Menentukan kapan memakai session dan kapan memakai cookie.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> Bedakan session dan cookie</h2>

    <p>
      Keduanya sama-sama "menyimpan sesuatu antar permintaan HTTP", tapi
      tempatnya berbeda, dan itu menentukan risikonya.
    </p>

    <table>
      <caption>Perbandingan session dan cookie</caption>
      <thead>
        <tr>
          <th scope="col">Aspek</th>
          <th scope="col">Session</th>
          <th scope="col">Cookie</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td>Disimpan di</td>
          <td>Server (file atau cache)</td>
          <td>Browser pengguna</td>
        </tr>
        <tr>
          <td>Yang dikirim ke server</td>
          <td>Hanya session ID</td>
          <td>Seluruh isi cookie</td>
        </tr>
        <tr>
          <td>Bisa dibaca user</td>
          <td>Tidak (hanya ID-nya yang lewat)</td>
          <td>Bisa, lewat DevTools</td>
        </tr>
        <tr>
          <td>Ukuran</td>
          <td>Tidak terbatas berarti</td>
          <td>Sekitar 4 KB per cookie</td>
        </tr>
        <tr>
          <td>Umur</td>
          <td>Umumnya berakhir saat browser ditutup</td>
          <td>Ada <code>expires</code> eksplisit</td>
        </tr>
        <tr>
          <td>Cocok untuk</td>
          <td>Data login, keranjang, state</td>
          <td>Preferensi, penanda, tema</td>
        </tr>
      </tbody>
    </table>

    <p>
      Intinya begini: <strong>session = data sensitif di server</strong>,
      <strong>cookie = data kecil di browser</strong>. Kalau butuh
      menandatangani pengguna, pakai session. Kalau butuh mengingat pilihan
      tampilan, cookie sudah cukup.
    </p>

    <aside class="catatan">
      <strong>Kenapa session ID-nya sendiri yang dikirim lewat cookie?</strong>
      Itu memang desain bawaan PHP. Yang dikirim hanya ID acak, bukan data
      login. ID itu diperlakukan seperti kunci: begitu bocor, sesi orang lain
      bisa dibuka.
    </aside>

    <div class="demo">
      <p class="demo-label">Demo — posisi penyimpanan</p>
      <p style="margin-top:0">
        Buka DevTools &rarr; Application &rarr; Cookies untuk melihat cookie
        yang dibuat halaman ini. Bandingkan dengan file session di folder
        temp server: isinya jauh lebih banyak, tapi tidak pernah dikirim ke
        browser.
      </p>
      <p style="margin-bottom:0">
        Penghitung kunjungan di bawah memakai cookie, sedangkan status login
        memakai session. Arahkan <code>?warna=gelap</code> untuk melihat
        preferensi tersimpan.
      </p>
    </div>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> Menjalankan session</h2>

    <p>
      Session baru ada setelah <code>session_start()</code> dipanggil. Fungsi
      ini wajib berjalan <strong>sebelum</strong> ada output apa pun ke
      browser. Kalau ada teks atau spasi yang terkirim lebih dulu, PHP akan
      complained: <em>"headers already sent"</em>.
    </p>

    <div class="kode">
      <div class="kode-judul">session_dasar.php</div>
<pre><code>&lt;?php
declare(strict_types=1);

// WAJIB: sebelum output apa pun.
session_start();

// Simpan data ke session.
$_SESSION['user_id'] = 42;
$_SESSION['nama'] = 'Siti';

// Baca data session.
echo $_SESSION['nama'];   // Siti</code></pre>
    </div>

    <h3>Periksa dulu, baru mulai</h3>

    <p>
      Pola yang lebih aman adalah mengecek status session, supaya file ini
      bisa dipakai bersama file lain yang mungkin sudah memulai session.
    </p>

    <div class="kode">
      <div class="kode-judul">session_aman.php</div>
<pre><code>if (session_status() === PHP_SESSION_NONE) {
    session_start();
}

//_SRC_ di file lain (misalnya lewat require) juga aman,
 karena session_start() hanya dipanggil satu kali.</code></pre>
    </div>

    <h3>Isi <code>$_SESSION</code> bernama iterable</h3>

    <p>
      <code>$_SESSION</code> behaves seperti array biasa: bisa diisi, diubah,
      dihapus, dan dihitung.
    </p>

    <div class="kode">
      <div class="kode-judul">session_array.php</div>
<pre><code>$_SESSION['keranjang'] = [];

// Tambah item.
$_SESSION['keranjang'][] = ['id' =&gt; 7, 'jumlah' =&gt; 2];

// Jumlah isinya.
echo count($_SESSION['keranjang']);   // 1

// Hapus satu key.
unset($_SESSION['keranjang'][0]);</code></pre>
    </div>

    <aside class="peringatan">
      <strong>Jangan simpan data sensitif di cookie</strong>
      Cookie dibaca dan dimodifikasi oleh pengguna. Password, token API, atau
      nomor kartu tidak boleh pernah masuk ke cookie, Even kalau dienkripsi
      pun, karena kuncinya juga ada di browser.
    </aside>

    <div class="demo">
      <p class="demo-label">Demo — status session saat ini</p>
      <p style="margin-top:0">
        Status session: <strong><?= e($statusTeks) ?></strong>.
        Session ID aktif: <code><?= e(substr(session_id(), 0, 8)) ?>...</code>
        (dipotong supaya tidak utuh tampil).
      </p>
      <p style="margin-bottom:0">
        Jumlah kunjungan tercatat di cookie:
        <strong><?= e((string)$kunjungan) ?></strong>. Muat ulang halaman ini
        lagi untuk melihat angkanya bertambah.
      </p>
    </div>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> Session ID dan regenerasi</h2>

    <p>
      Session ID adalah kunci acak yang menghubungkan browser dengan data
      session di server. Kalau ID itu bocor — misalnya orang memakai komputer
      yang sama lalu menekan tombol "kembali" - session yang
      sudah selesai.
    </p>

    <p>
      Serangan itu namanya <strong>session fixation</strong>. Penangkalnya
      sederhana: setiap kali status pengguna berubah (login, logout, naik
      level akses), buat ID baru.
    </p>

    <div class="kode">
      <div class="kode-judul">regenerate.php</div>
<pre><code>// ID lama dibuang, ID baru dibuat dan langsung dipakai.
session_regenerate_id(true);

// Parameter true = hapus file session lama dari server.
// Parameter false (atau tanpa parameter) = file lama dibiarkan ada
// sampai masa berlakunya habis.</code></pre>
    </div>

    <aside class="catatan">
      <strong>Kenapa harus <code>true</code>?</strong>
      Kalau file session lama tidak dihapus, siapa pun yang somehow
      mengetahui ID lama masih bisa memakainya sampai file itu expire.
      Menghapus file lama menutup celah itu.
    </aside>

    <h3>Kapan harus regenerasi</h3>

    <table>
      <caption>Waktu yang tepat untuk memanggil <code>session_regenerate_id(true)</code></caption>
      <thead>
        <tr>
          <th scope="col">Momen</th>
          <th scope="col">Alasan</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td>Setelah login berhasil</td>
          <td>ID publik sebelum login jadi tidak berlaku lagi</td>
        </tr>
        <tr>
          <td>Setelah logout</td>
          <td>ID lama tidak boleh lagi dipakai</td>
        </tr>
        <tr>
          <td>Setelah naik privilege</td>
          <td>Misalnya dari tamu menjadi anggota</td>
        </tr>
        <tr>
          <td>Setiap beberapa menit aktif</td>
          <td>Rotasi berkala untuk memperpendek masa hidup ID</td>
        </tr>
      </tbody>
    </table>

    <div class="demo">
      <p class="demo-label">Demo — ID sebelum dan sesudah regenerasi</p>
      <p style="margin-top:0">
        Arahkan <code>?putar=1</code> untuk memaksa rotasi ID, lalu bandingkan
        potongan ID di baris ini dengan baris bawah.
      </p>
      <?php
      $idSebelum = session_id();
      if (isset($_GET['putar'])) {
          session_regenerate_id(true);
      }
      $idSesudah = session_id();
      ?>
      <p style="margin-bottom:0">
        Sebelum:
        <code><?= e(substr($idSebelum, 0, 8)) ?></code>,
        sesudah:
        <code><?= e(substr($idSesudah, 0, 8)) ?></code>.
        Berbeda?Ya, ID sudah dirotasi.
      </p>
    </div>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Cookie dengan <code>setcookie()</code></h2>

    <p>
      <code>setcookie()</code> mengirim header <code>Set-Cookie</code> ke
      browser. Karena header, fungsi ini juga harus dipanggil sebelum output.
    </p>

    <div class="kode">
      <div class="kode-judul">setcookie.php</div>
<pre><code>// Versi Positional (positional arguments)
setcookie('nama', 'Siti', time() + 3600, '/');

// Versi modern: gunakan array options.
setcookie('nama', 'Siti', [
    'expires'  =&gt; time() + 3600,   // 1 jam dari sekarang
    'path'     =&gt; '/',              // berlaku di seluruh situs
    'domain'   =&gt; '',
    'secure'   =&gt; true,             // hanya lewat HTTPS
    'httponly' =&gt; true,             // tidak bisa diakses JavaScript
    'samesite' =&gt; 'Lax',            // mitigasi CSRF
]);</code></pre>
    </div>

    <h3>Arti tiap penanda</h3>

    <table>
      <caption>Penanda keamanan pada cookie</caption>
      <thead>
        <tr>
          <th scope="col">Penanda</th>
          <th scope="col">Arti</th>
          <th scope="col">Saran</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td><code>expires</code></td>
          <td>Waktu berakhirnya cookie dalam bentuk timestamp Unix</td>
          <td>Isi bila cookie boleh bertahan lintas kunjungan</td>
        </tr>
        <tr>
          <td><code>path</code></td>
          <td>Direktori tempat cookie berlaku</td>
          <td><code>/</code> untuk situs keseluruhan</td>
        </tr>
        <tr>
          <td><code>secure</code></td>
          <td>Cookie hanya dikirim lewat koneksi HTTPS</td>
          <td><code>true</code> di produksi</td>
        </tr>
        <tr>
          <td><code>httponly</code></td>
          <td>Cookie tidak terbaca oleh JavaScript</td>
          <td><code>true</code> selalu</td>
        </tr>
        <tr>
          <td><code>samesite</code></td>
          <td>Kebijakan kirim cookie untuk lintas situs</td>
          <td><code>Lax</code> atau <code>Strict</code></td>
        </tr>
      </tbody>
    </table>

    <aside class="tips">
      <strong>Kenapa <code>secure</code> bernilai <code>false</code> di materi ini?</strong>
      Karena materi ini dijalankan di <code>http://localhost:8000</code>.
      Kalau <code>secure</code> disetel <code>true</code>, browser tidak akan
      mengirim cookie sama sekali di localhost, sehingga demo-nya tidak bisa
      dilihat. Di server sungguhan, selalu pakai <code>true</code>.
    </aside>

    <h3>Membaca dan menghapus cookie</h3>

    <div class="kode">
      <div class="kode-judul">baca_hapus_cookie.php</div>
<pre><code>// Membaca.
if (isset($_COOKIE['nama'])) {
    $nama = $_COOKIE['nama'];
}

// Menghapus: set waktu kedaluwarsa di masa lalu.
setcookie('nama', '', [
    'expires'  =&gt; time() - 3600,
    'path'     =&gt; '/',
    'httponly' =&gt; true,
    'secure'   =&gt; false,
    'samesite' =&gt; 'Lax',
]);</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Demo — cookie preferensi</p>
      <p style="margin-top:0">
        Preferensi saat ini: <strong><?= e($warnaAktif) ?></strong>.
        Pilih salah satu tombol di bawah, lalu muat ulang halaman.
      </p>
      <p style="margin-bottom:0">
        <a class="tombol" href="?warna=terang">Set terang</a>
        <a class="tombol" href="?warna=gelap">Set gelap</a>
      </p>
    </div>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Alur login lengkap dengan session</h2>

    <p>
      Login bukan sekadar "cocokkan username dan password". Urutannya harus
      benar: cek kredensial, regenerate ID, baru isi session.
    </p>

    <div class="kode">
      <div class="kode-judul">login.php</div>
<pre><code>&lt;?php
declare(strict_types=1);
session_start();

if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    $username = trim($_POST['username'] ?? '');
    $password = $_POST['password'] ?? '';

    // Di aplikasi nyata: ambil hash dari database.
    $hash = $cariHashUser($username);

    if ($username !== '' &amp;&amp; $hash !== ''
        &amp;&amp; password_verify($password, $hash)) {

        // 1. Ganti ID session (cegah session fixation).
        session_regenerate_id(true);

        // 2. Tandai pengguna sudah masuk.
        $_SESSION['user'] = [
            'username'  =&gt; $username,
            'login_pada' =&gt; time(),
        ];

        // 3. Arahkan ke halaman tujuan (umumnya pakai header Location).
        header('Location: dashboard.php');
        exit;
    }

    $error = 'Username atau password salah.';
}

// Mengakses halaman terproteksi.
if (!isset($_SESSION['user'])) {
    header('Location: login.php');
    exit;
}</code></pre>
    </div>

    <h3>Memeriksa apakah sudah masuk</h3>

    <div class="kode">
      <div class="kode-judul">cek_login.php</div>
<pre><code>if (isset($_SESSION['user'])) {
    echo 'Halo, ' . htmlspecialchars($_SESSION['user']['username']);
} else {
    echo 'Silakan masuk.';
}</code></pre>
    </div>

    <aside class="catatan">
      <strong>Selalu pakai <code>htmlspecialchars</code> saat menampilkan isi session</strong>
      Isi session sering berasal dari input pengguna. Tanpa escaping, nilai
      seperti <code>&lt;script&gt;</code> akan dieksekusi sebagai HTML.
    </aside>

    <h3>Contoh pengguna</h3>

    <table>
      <caption>Akun demo pada materi ini</caption>
      <thead>
        <tr>
          <th scope="col">Username</th>
          <th scope="col">Password</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td><code>admin</code></td>
          <td><code>rahasia123</code></td>
        </tr>
        <tr>
          <td><code>siti</code></td>
          <td><code>sandi456</code></td>
        </tr>
      </tbody>
    </table>

    <div class="demo">
      <p class="demo-label">Demo — login dan status sesi</p>

      <?php if ($pesanLogin !== ''): ?>
        <p style="margin-top:0"><strong><?= e($pesanLogin) ?></strong></p>
      <?php endif; ?>
      <?php if ($pesanLogout !== ''): ?>
        <p style="margin-top:0"><strong><?= e($pesanLogout) ?></strong></p>
      <?php endif; ?>

      <?php if ($sudahLogin): ?>
        <p style="margin-top:0">
          Anda masuk sebagai <strong><?= e($userAktif) ?></strong>
          sejak
          <code><?= e(date('H:i:s', $loginPada)) ?></code>.
        </p>
        <p style="margin-bottom:0">
          <a class="tombol" href="?logout=1">Keluar</a>
        </p>
      <?php else: ?>
        <form method="post" action="" style="margin-top:0">
          <input type="hidden" name="aksi" value="login">
          <p>
            <label>Username<br>
              <input type="text" name="username" value="" autocomplete="username">
            </label>
          </p>
          <p>
            <label>Password<br>
              <input type="password" name="password" autocomplete="current-password">
            </label>
          </p>
          <p style="margin-bottom:0">
            <button type="submit">Masuk</button>
          </p>
        </form>
      <?php endif; ?>
    </div>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> Menghapus session dan cookie</h2>

    <p>
      Logout yang benar membersihkan tiga hal: isi session, file session di
      server, dan cookie session di browser.
    </p>

    <div class="kode">
      <div class="kode-judul">logout.php</div>
<pre><code>&lt;?php
declare(strict_types=1);
session_start();

// 1. Kosongkan array session.
$_SESSION = [];

// 2. Hapus cookie session di browser.
if (ini_get('session.use_cookies')) {
    $p = session_get_cookie_params();

    setcookie(session_name(), '', [
        'expires'  =&gt; time() - 42000,
        'path'     =&gt; $p['path'],
        'domain'   =&gt; $p['domain'],
        'secure'   =&gt; $p['secure'],
        'httponly' =&gt; $p['httponly'],
        'samesite' =&gt; $p['samesite'] ?? 'Lax',
    ]);
}

// 3. Hancurkan session di server.
session_destroy();

// 4. Mulai session baru (opsional) supaya halaman berikutnya tidak error.
session_start();</code></pre>
    </div>

    <aside class="peringatan">
      <strong>Kesalahan umum: lupa langkah 2</strong>
      Kalau file session dihapus tapi cookie masih ada, browser akan terus
      mengirim ID lama. Server akan membuat session baru dengan ID itu, dan
     wyn VisitingNINGGbisa tahu bahwa session lama sebenarnya sudah
      diakhiri.
    </aside>

    <h3>Memeriksa session yang benar-benar kosong</h3>

    <div class="kode">
      <div class="kode-judul">session_kosong.php</div>
<pre><code>// Cara paling sederhana: unset per key.
unset($_SESSION['user']);

// Menghapus semua key sekaligus.
$_SESSION = [];

// Mengecek apakah masih ada isinya.
if (empty($_SESSION)) {
    echo 'Session sudah bersih.';
}</code></pre>
    </div>

    <table>
      <caption>Ringkasan fungsi session yang sering dipakai</caption>
      <thead>
        <tr>
          <th scope="col">Fungsi</th>
          <th scope="col">Kegunaan</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td><code>session_start()</code></td>
          <td>Memulai atau melanjutkan session</td>
        </tr>
        <tr>
          <td><code>session_id()</code></td>
          <td>Mengambil ID session saat ini</td>
        </tr>
        <tr>
          <td><code>session_regenerate_id(true)</code></td>
          <td>Mengganti ID session untuk mencegah session fixation</td>
        </tr>
        <tr>
          <td><code>session_destroy()</code></td>
          <td>Menghapus file session di server</td>
        </tr>
        <tr>
          <td><code>session_status()</code></td>
          <td>Melihat status session saat ini</td>
        </tr>
        <tr>
          <td><code>session_unset()</code></td>
          <td>Menghapus semua variabel session tanpa destroy</td>
        </tr>
      </tbody>
    </table>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Simpan jawabannya di folder
      <code>latihan-13/</code>, bukan di file materi ini.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat halaman <code>hitung.php</code> yang menambah angka di
        <code>$_SESSION['hitung']</code> setiap kali dibuka, lalu tampilkan
        nilainya. Tampilkan pula nilai mentahnya memakai
        <code>htmlspecialchars</code>.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat halaman <code>ingat.php</code> dengan form berisi satu input
        teks. Nilai input disimpan di cookie selama satu jam, lalu dibaca
        kembali dan ditampilkan di bawah form.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Tambahkan tombol <code>Hapus cookie</code> yang memanggil
        <code>setcookie()</code> dengan waktu kedaluwarsa di masa lalu, lalu
        pastikan nilai cookie lama tidak lagi terbaca.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Bangun file <code>login.php</code> dan <code>rahasia.php</code>.
        Setelah login berhasil, <code>rahasia.php</code> hanya boleh
        menampilkan isinya bila <code>$_SESSION['user']</code> ada; kalau
        tidak, tampilkan tautan kembali ke login.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Terapkan session fixation protection: panggil
        <code>session_regenerate_id(true)</code> tepat setelah login
        berhasil, dan tampilkan 8 karakter pertama session ID sebelum dan
        sesudahnya sebagai bukti.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Buat halaman <code>keranjang.php</code> dengan dua produk di
        <code>$_SESSION['keranjang']</code>. Tambahkan produk lewat
        <code>GET</code>, hapus lewat <code>GET</code>, dan tampilkan
        subtotal. Semua nilai dari <code>$_GET</code> wajib di-escape.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="12_pewarisan_interface.php">Materi 12: Pewarisan &amp; Interface</a>
    <a href="14_upload_file.php">Materi 14: Upload File &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Materi 13 · Session &amp; Cookie · Kurikulum PHP
  </div>
</footer>

</body>
</html>
