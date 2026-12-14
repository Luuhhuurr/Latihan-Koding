<?php
declare(strict_types=1);

header('Content-Type: text/html; charset=utf-8');

/*
  =============================================================================
  PROYEK 01 - FORM PENDAFTARAN DENGAN VALIDASI SERVER-SIDE
  =============================================================================

  PRASYARAT : materi 09 (form & superglobal), materi 16 (validasi input)
  ESTIMASI  : 60 menit
  FILE      : 03_proyek/19_proyek_daftar_pendaftar.php
  DATA      : 03_proyek/data/peserta.json

  PETA BAGIAN:
    1. Gambaran umum proyek
    2. Menyiapkan penyimpanan JSON
    3. Membangun formulir pendaftaran
    4. Validasi di sisi server
    5. Menyimpan peserta baru
    6. Menampilkan daftar peserta
    +  Latihan

  CATATAN:
    Proyek ini memakai file JSON, bukan MySQL, supaya langsung bisa dijalankan
    tanpa menyiapkan database. Pola penyimpanan yang sama dipakai proyek 20-22.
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
// Lokasi file data. __DIR__ selalu menunjuk folder tempat file ini berada,
// jadi path-nya tetap benar walau halaman dipanggil dari folder lain.
// ---------------------------------------------------------------------------

const DATA_PESERTA = __DIR__ . '/data/peserta.json';

/**
 * Daftar minat yang boleh dipilih. Mengandung nilai ini saja yang diterima
 * server, bukan hanya nilai yang tampil di <select>.
 *
 * @var array<string, string>
 */
$minatTersedia = [
    'web'      => 'Pengembangan Web',
    'mobile'   => 'Pengembangan Mobile',
    'data'     => 'Analitik Data',
    'jaringan' => 'Jaringan dan Server',
    'desain'   => 'Desain Antarmuka',
];

// ---------------------------------------------------------------------------
// Session dipakai hanya untuk pesan singkat (flash message), supaya halaman
// bisa di-refresh tanpa mengirim ulang formulir.
// ---------------------------------------------------------------------------

if (session_status() === PHP_SESSION_NONE) {
    session_start();
}

/**
 * Membaca daftar peserta dari file JSON.
 *
 * @return array<int, array<string, mixed>>
 */
function bacaPeserta(string $path): array
{
    if (!is_file($path)) {
        return [];
    }

    $isi = file_get_contents($path);
    if ($isi === false || trim($isi) === '') {
        return [];
    }

    $data = json_decode($isi, true);
    if (!is_array($data)) {
        return [];
    }

    // Pastikan isinya benar-benar daftar peserta (indeks berupa angka).
    $hasil = [];
    foreach ($data as $baris) {
        if (is_array($baris)) {
            $hasil[] = $baris;
        }
    }

    return $hasil;
}

/**
 * Menulis ulang daftar peserta ke file JSON.
 *
 * @param array<int, array<string, mixed>> $peserta
 */
function simpanPeserta(string $path, array $peserta): bool
{
    $json = json_encode(
        $peserta,
        JSON_PRETTY_PRINT | JSON_UNESCAPED_UNICODE | JSON_UNESCAPED_SLASHES
    );

    if ($json === false) {
        return false;
    }

    $hasil = file_put_contents($path, $json);

    return $hasil !== false;
}

/**
 * Membersihkan nilai dari $_POST: memangkas spasi di kedua ujung.
 */
function nilaiBersih(array $sumber, string $kunci): string
{
    if (!isset($sumber[$kunci]) || !is_string($sumber[$kunci])) {
        return '';
    }

    return trim($sumber[$kunci]);
}

/**
 * Memeriksa satu aturan validasi.
 *
 * Fungsi ini sengaja dibuat terpisah supaya aturan bisa diuji satu per satu
 * dan supaya file utama tidak jadi terlalu panjang.
 */
function cekNama(string $nama): ?string
{
    if ($nama === '') {
        return 'Nama wajib diisi.';
    }

    if (mb_strlen($nama) < 3) {
        return 'Nama minimal 3 karakter.';
    }

    if (mb_strlen($nama) > 60) {
        return 'Nama maksimal 60 karakter.';
    }

    if (!preg_match("/^[\p{L}\p{M} .'\-]+$/u", $nama)) {
        return 'Nama hanya boleh berisi huruf, spasi, tanda hubung, dan tanda kutip.';
    }

    return null;
}

/**
 * Memeriksa alamat surel.
 */
function cekEmail(string $email): ?string
{
    if ($email === '') {
        return 'Alamat surel wajib diisi.';
    }

    if (filter_var($email, FILTER_VALIDATE_EMAIL) === false) {
        return 'Alamat surel tidak valid.';
    }

    if (mb_strlen($email) > 120) {
        return 'Alamat surel terlalu panjang.';
    }

    return null;
}

/**
 * Memeriksa umur peserta.
 */
function cekUmur(string $umur): ?string
{
    if ($umur === '') {
        return 'Umur wajib diisi.';
    }

    if (!ctype_digit($umur)) {
        return 'Umur harus berupa angka bulat.';
    }

    $angka = (int)$umur;
    if ($angka < 15) {
        return 'Umur minimal 15 tahun.';
    }

    if ($angka > 60) {
        return 'Umur maksimal 60 tahun.';
    }

    return null;
}

/**
 * Memeriksa pilihan minat terhadap daftar yang diizinkan.
 *
 * @param array<string, string> $minatTersedia
 */
function cekMinat(string $minat, array $minatTersedia): ?string
{
    if ($minat === '') {
        return 'Pilih salah satu minat.';
    }

    if (!array_key_exists($minat, $minatTersedia)) {
        return 'Pilihan minat tidak dikenal.';
    }

    return null;
}

/**
 * Menghitung nomor peserta berikutnya.
 *
 * @param array<int, array<string, mixed>> $peserta
 */
function idBerikutnya(array $peserta): int
{
    $terbesar = 0;
    foreach ($peserta as $baris) {
        $id = isset($baris['id']) ? (int)$baris['id'] : 0;
        if ($id > $terbesar) {
            $terbesar = $id;
        }
    }

    return $terbesar + 1;
}

/**
 * Menampilkan waktu daftar dalam format yang enak dibaca.
 */
function waktuRingkas(string $waktu): string
{
    $timestamp = strtotime($waktu);
    if ($timestamp === false) {
        return $waktu;
    }

    return date('d/m/Y H:i', $timestamp);
}

// ---------------------------------------------------------------------------
// Proses pengiriman formulir.
// ---------------------------------------------------------------------------

$pesanSukses = '';
$pesanGagal = '';
$kesalahan = [];

// Nilai lama disimpan supaya isi formulir tidak hilang saat validasi gagal.
$old = [
    'nama'  => '',
    'email' => '',
    'umur'  => '',
    'minat' => '',
];

$aksi = $_POST['aksi'] ?? ($_GET['aksi'] ?? '');

if ($_SERVER['REQUEST_METHOD'] === 'POST' && $aksi === 'daftar') {
    $old['nama']  = nilaiBersih($_POST, 'nama');
    $old['email'] = nilaiBersih($_POST, 'email');
    $old['umur']  = nilaiBersih($_POST, 'umur');
    $old['minat'] = nilaiBersih($_POST, 'minat');

    $kesalahan = [];

    // 1. Validasi tiap field.
    $kesalahan['nama']  = cekNama($old['nama']);
    $kesalahan['email'] = cekEmail($old['email']);
    $kesalahan['umur']  = cekUmur($old['umur']);
    $kesalahan['minat'] = cekMinat($old['minat'], $minatTersedia);

    // Buang entri yang tidak bermasalah supaya foreach di bawah ringkas.
    $kesalahan = array_filter($kesalahan);

    // 2. Surel harus unik. Peserta dengan surel sama tidak diizinkan masuk
    //    dua kali ke kelas.
    if ($kesalahan === []) {
        $peserta = bacaPeserta(DATA_PESERTA);
        foreach ($peserta as $baris) {
            $surelLama = strtolower((string)($baris['email'] ?? ''));
            if ($surelLama === strtolower($old['email'])) {
                $kesalahan['email'] = 'Alamat surel ini sudah terdaftar.';
                break;
            }
        }
    }

    // 3. Simpan kalau tidak ada satu pun kesalahan.
    if ($kesalahan === []) {
        $peserta = bacaPeserta(DATA_PESERTA);

        $peserta[] = [
            'id'          => idBerikutnya($peserta),
            'nama'        => $old['nama'],
            'email'       => $old['email'],
            'umur'        => (int)$old['umur'],
            'minat'       => $old['minat'],
            'minat_nama'  => $minatTersedia[$old['minat']],
            'daftar_pada' => date('Y-m-d H:i:s'),
        ];

        if (simpanPeserta(DATA_PESERTA, $peserta)) {
            $pesanSukses = 'Pendaftaran berhasil. Data peserta sudah disimpan.';
            // Formulir dikosongkan setelah berhasil.
            $old = ['nama' => '', 'email' => '', 'umur' => '', 'minat' => ''];
        } else {
            $pesanGagal = 'Data gagal disimpan. Periksa hak tulis folder data.';
        }
    } else {
        $pesanGagal = 'Ada ' . count($kesalahan) . ' isian yang perlu diperbaiki.';
    }
}

// Pesan singkat dari permintaan sebelumnya (misalnya setelah menghapus).
if (isset($_SESSION['flash'])) {
    $pesanSukses = (string)$_SESSION['flash'];
    unset($_SESSION['flash']);
}

// ---------------------------------------------------------------------------
// Hapus satu peserta. Tombol hapus mengirim POST berisi id.
// ---------------------------------------------------------------------------

if ($_SERVER['REQUEST_METHOD'] === 'POST' && $aksi === 'hapus') {
    $idHapus = (int)($_POST['id'] ?? 0);
    $peserta = bacaPeserta(DATA_PESERTA);

    $tersisa = [];
    $ditemukan = false;
    foreach ($peserta as $baris) {
        if ((int)($baris['id'] ?? 0) === $idHapus) {
            $ditemukan = true;
            continue;
        }
        $tersisa[] = $baris;
    }

    if ($ditemukan && simpanPeserta(DATA_PESERTA, $tersisa)) {
        $_SESSION['flash'] = 'Peserta dengan nomor ' . $idHapus . ' sudah dihapus.';
    } else {
        $pesanGagal = 'Peserta tidak ditemukan atau gagal dihapus.';
    }
}

// Daftar peserta untuk ditampilkan.
$daftarPeserta = bacaPeserta(DATA_PESERTA);
$jumlahPeserta = count($daftarPeserta);

?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Proyek 01 &mdash; Form Pendaftaran</title>
  <meta name="description" content="Proyek PHP: formulir pendaftaran dengan validasi di sisi server dan penyimpanan ke file JSON.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
  <style>
    /* --- gaya khusus proyek 19 --- */
    .proyek-19-demo {
      border: 2px dashed #4f46e5;
      border-radius: 12px;
      padding: 1rem 1.1rem;
      margin: 1rem 0;
      background: #f8f7ff;
    }
    .proyek-19-judul {
      display: inline-block;
      font-size: .78rem;
      letter-spacing: .06em;
      text-transform: uppercase;
      color: #4f46e5;
      font-weight: 700;
      margin: 0 0 .6rem;
    }
    .proyek-19-panel {
      background: #fff;
      border: 1px solid #ddd6fe;
      border-radius: 10px;
      padding: 1rem 1.1rem;
      margin-bottom: 1rem;
    }
    .proyek-19-panel > :last-child { margin-bottom: 0; }
    .proyek-19-form label {
      display: block;
      font-weight: 600;
      font-size: .92rem;
      margin-bottom: .25rem;
    }
    .proyek-19-form input[type="text"],
    .proyek-19-form input[type="email"],
    .proyek-19-form input[type="number"],
    .proyek-19-form select {
      width: 100%;
      max-width: 26rem;
      padding: .5rem .6rem;
      border: 1px solid #c7c2f0;
      border-radius: 8px;
      font: inherit;
      background: #fff;
      color: #1f2937;
    }
    .proyek-19-form input:focus,
    .proyek-19-form select:focus {
      outline: 2px solid #4f46e5;
      outline-offset: 1px;
    }
    .proyek-19-form .proyek-19-satuan {
      display: block;
      font-size: .82rem;
      color: #6b7280;
      margin: .2rem 0 0;
    }
    .proyek-19-form .proyek-19-baris {
      margin: 0 0 .9rem;
    }
    .proyek-19-tombol {
      display: inline-block;
      padding: .5rem 1rem;
      border: 0;
      border-radius: 8px;
      background: #4f46e5;
      color: #fff;
      font: inherit;
      font-weight: 600;
      cursor: pointer;
    }
    .proyek-19-tombol:hover { background: #3730a3; }
    .proyek-19-tombol.pale {
      background: #fff;
      color: #b91c1c;
      border: 1px solid #fca5a5;
      padding: .3rem .6rem;
      font-size: .82rem;
    }
    .proyek-19-tombol.pale:hover { background: #fef2f2; }
    .proyek-19-pesan {
      padding: .65rem .85rem;
      border-radius: 8px;
      font-size: .93rem;
      margin: 0 0 1rem;
      border-left: 5px solid;
    }
    .proyek-19-pesan.oke {
      background: #ecfdf5;
      border-color: #16a34a;
      color: #14532d;
    }
    .proyek-19-pesan.gagal {
      background: #fff5f5;
      border-color: #dc2626;
      color: #7f1d1d;
    }
    .proyek-19-salah {
      display: block;
      color: #b91c1c;
      font-size: .84rem;
      margin: .25rem 0 0;
    }
    .proyek-19-tabel {
      width: 100%;
      border-collapse: collapse;
      font-size: .9rem;
      background: #fff;
    }
    .proyek-19-tabel caption {
      text-align: left;
      font-weight: 700;
      padding-bottom: .4rem;
      color: #4338ca;
    }
    .proyek-19-tabel th,
    .proyek-19-tabel td {
      border: 1px solid #e5e7eb;
      padding: .45rem .6rem;
      text-align: left;
      vertical-align: top;
    }
    .proyek-19-tabel thead th {
      background: #eef2ff;
      color: #312e81;
    }
    .proyek-19-tabel tbody tr:nth-child(even) { background: #fafaff; }
    .proyek-19-kosong {
      padding: 1rem;
      text-align: center;
      color: #6b7280;
      background: #fff;
      border: 1px dashed #c7c2f0;
      border-radius: 10px;
    }
    .proyek-19-tag {
      display: inline-block;
      background: #eef2ff;
      color: #3730a3;
      border-radius: 999px;
      padding: .1rem .6rem;
      font-size: .78rem;
      white-space: nowrap;
    }
  </style>
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP · 03_proyek · Proyek 01</p>
    <h1>Form Pendaftaran</h1>
    <p class="ringkas">
      Proyek pertama merangkai everything yang sudah dipelajari: membaca
      <code>$_POST</code>, memvalidasi isian di sisi server, menyimpan data ke
      file JSON, lalu menampilkan kembali daftar pesertanya.
    </p>
    <ul class="meta">
      <li>Level: menengah</li>
      <li>Estimasi: 60 menit</li>
      <li>Prasyarat: materi 09, materi 16</li>
      <li>Butuh: PHP 8+ + terminal</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">Gambaran umum proyek</a></li>
      <li><a href="#bagian-2">Menyiapkan penyimpanan JSON</a></li>
      <li><a href="#bagian-3">Membangun formulir pendaftaran</a></li>
      <li><a href="#bagian-4">Validasi di sisi server</a></li>
      <li><a href="#bagian-5">Menyimpan peserta baru</a></li>
      <li><a href="#bagian-6">Menampilkan daftar peserta</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Menyusun alur Request-Validate-Store-Display dalam satu file.</li>
      <li>Membaca dan menulis data JSON dengan aman dari berkas rusak.</li>
      <li>Memvalidasi isian formulir di sisi server dengan pesan galat per field.</li>
      <li>Menyimpan nilai formulir kembali ke formulir saat validasi gagal.</li>
      <li>Menampilkan daftar peserta hasil penyimpanan dalam bentuk tabel.</li>
      <li>Menjelaskan kenapa file JSON hanya cocok untuk belajar.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> Gambaran umum proyek</h2>

    <p>
      Aplikasi pendaftaran biasanya punya empat tahap: membaca kiriman
      formulir, memeriksa isian, menyimpan data, lalu menampilkan daftar.
      Proyek ini mengerjakan keempatnya tanpa framework dan tanpa database.
    </p>

    <table>
      <caption>Isi proyek pendaftaran</caption>
      <thead>
        <tr>
          <th scope="col">Berkas</th>
          <th scope="col">Peran</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td><code>19_proyek_daftar_pendaftar.php</code></td>
          <td>Halaman utama: formulir, proses, dan daftar peserta</td>
        </tr>
        <tr>
          <td><code>data/peserta.json</code></td>
          <td>Tempat penyimpanan data peserta</td>
        </tr>
        <tr>
          <td><code>data/artikel.json</code></td>
          <td>Dipakai proyek 04 (blog)</td>
        </tr>
        <tr>
          <td><code>data/produk.json</code></td>
          <td>Dipakai proyek 03 (CRUD produk)</td>
        </tr>
        <tr>
          <td><code>data/user.json</code></td>
          <td>Dipakai proyek 02 (login)</td>
        </tr>
      </tbody>
    </table>

    <p>
      Data peserta disimpan dalam bentuk array of array. Setiap peserta adalah
      satu array asosiatif dengan kunci yang jelas, supaya mudah dibaca dan
      mudah diproses.
    </p>

    <div class="kode">
      <div class="kode-judul">isi data/peserta.json setelah satu peserta masuk</div>
<pre><code>[
    {
        "id": 1,
        "nama": "Siti Rahma",
        "email": "siti@latihan.test",
        "umur": 21,
        "minat": "web",
        "minat_nama": "Pengembangan Web",
        "daftar_pada": "2026-12-12 09:15:22"
    }
]</code></pre>
    </div>

    <aside class="catatan">
      <strong>Kenapa pakai file JSON dan bukan MySQL?</strong>
      Supaya proyek bisa langsung dijalankan setelah mengunduh repo, tanpa
      membuat database, tanpa tabel, tanpa mengatur kata sandi. Untuk
      pembelajaran, file JSON cukup. Untuk aplikasi sungguhan, database
      jauh lebih tepat karena bisa menangani banyak pengguna sekaligus.
    </aside>

    <div class="proyek-19-demo">
      <p class="proyek-19-judul">Demo — jumlah peserta saat ini</p>
      <p style="margin-top:0">
        File <code>data/peserta.json</code> saat ini memuat
        <strong><?= e((string)$jumlahPeserta) ?></strong> peserta.
        Isi file bisa dibaca langsung kapan saja memakai editor teks.
      </p>
      <p style="margin-bottom:0">
        Lokasi file yang dipakai:
        <code><?= e(str_replace('\\', '/', DATA_PESERTA)) ?></code>
      </p>
    </div>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> Menyiapkan penyimpanan JSON</h2>

    <p>
      Dua fungsi ini menjadi tulang punggung seluruh proyek di folder ini:
      satu untuk membaca, satu untuk menulis. Fungsi biasanya ditulis di
      bagian atas file, lalu dipanggil dari mana pun.
    </p>

    <div class="kode">
      <div class="kode-judul">fungsi baca dan tulis</div>
<pre><code>function bacaPeserta(string $path): array
{
    if (!is_file($path)) {
        return [];
    }

    $isi = file_get_contents($path);
    if ($isi === false || trim($isi) === '') {
        return [];
    }

    $data = json_decode($isi, true);
    if (!is_array($data)) {
        return [];
    }

    return $data;
}

function simpanPeserta(string $path, array $peserta): bool
{
    $json = json_encode(
        $peserta,
        JSON_PRETTY_PRINT | JSON_UNESCAPED_UNICODE | JSON_UNESCAPED_SLASHES
    );

    if ($json === false) {
        return false;
    }

    return file_put_contents($path, $json) !== false;
}</code></pre>
    </div>

    <h3>Kenapa diperiksa satu per satu?</h3>

    <p>
      <code>file_get_contents()</code> bisa mengembalikan
      <code>false</code> kalau file tidak ada atau tidak boleh dibaca.
      <code>json_decode()</code> bisa mengembalikan <code>null</code> kalau
      isinya bukan JSON yang sah — misalnya file masih disunting manual dan
      ada koma nyasar di baris terakhir. Tanpa pemeriksaan, nilai
      <code>null</code> akan ikut terhitung dan tersimpan dan merusak seluruh data.
    </p>

    <table>
      <caption>Penanganan kondisi gagal saat membaca JSON</caption>
      <thead>
        <tr>
          <th scope="col">Kondisi</th>
          <th scope="col">Tanda</th>
          <th scope="col">Penanganan</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td>File belum ada</td>
          <td><code>is_file()</code> bernilai <code>false</code></td>
          <td>Kembalikan array kosong</td>
        </tr>
        <tr>
          <td>File kosong</td>
          <td><code>trim($isi) === ''</code></td>
          <td>Kembalikan array kosong</td>
        </tr>
        <tr>
          <td>Isi rusak</td>
          <td><code>json_decode()</code> bernilai <code>null</code></td>
          <td>Kembalikan array kosong, jangan simpan apa pun</td>
        </tr>
        <tr>
          <td>Tidak bisa ditulis</td>
          <td><code>file_put_contents()</code> bernilai <code>false</code></td>
          <td>Tampilkan pesan gagal ke pengguna</td>
        </tr>
      </tbody>
    </table>

    <aside class="peringatan">
      <strong>Jangan pernah menimpa file data tanpa cadangan</strong>
      <code>file_put_contents()</code> menimpa file dari awal. Kalau proses
      di tengah jalan gagal, isi lama bisa hilang. Untuk belajar ini
      tidak masalah, tapi di aplikasi sungguhan biasakan menyimpan salinan
      sebelum menimpa.
    </aside>

    <div class="kode">
      <div class="kode-judul">menyimpan dengan format rapi</div>
<pre><code>$json = json_encode(
    $peserta,
    JSON_PRETTY_PRINT      |  // indentasi 4 spasi
    JSON_UNESCAPED_UNICODE  |  // huruf Indonesia tetap terbaca
    JSON_UNESCAPED_SLASHES    // tanda / tidak jadi \& garap
);</code></pre>
    </div>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> Membangun formulir pendaftaran</h2>

    <p>
      Formulir dikirim dengan metode <code>POST</code>. Alasannya sederhana:
      isian form pendaftaran mengandung data pribadi yang tidak boleh
      muncul di alamat halaman, dan method <code>GET</code> memang dirancang
      untuk mengambil data, bukan mengirim.
    </p>

    <div class="kode">
      <div class="kode-judul">kerangka formulir</div>
<pre><code>&lt;form method="post" action=""&gt;
    &lt;input type="hidden" name="aksi" value="daftar"&gt;

    &lt;p&gt;
        &lt;label&gt;Nama lengkap&lt;/label&gt;
        &lt;input type="text" name="nama" value="&lt;?= e($old['nama']) ?&gt;"&gt;
    &lt;/p&gt;

    &lt;button type="submit"&gt;Daftar sekarang&lt;/button&gt;
&lt;/form&gt;</code></pre>
    </div>

    <p>
      Ada dua hal penting di kerangka itu. Pertama, input
      <code>aksi=daftar</code> supaya server tahu halaman ini harus
      memproses formulir, bukan sekadar menampilkannya. Kedua, nilai
      <code>value</code> diisi dari variabel <code>$old</code>, sehingga
      apa pun yang sudah diketik pembaca tidak hilang saat ada galat.
    </p>

    <aside class="tips">
      <strong>Isi ulang formulir setelah gagal</strong>
      Pengalaman buruk paling sering terjadi karena pembaca harus mengetik
      ulang semuanya. Menyimpan isian ke variabel lalu memakainya lagi
      sebagai nilai default <code>value</code> membuat proses terasa
      mulus. Perhatikan bahwa nilainya tetap dibungkus
      <code>htmlspecialchars()</code>.
    </aside>

    <div class="kode">
      <div class="kode-judul">membaca nilai POST dengan aman</div>
<pre><code>function nilaiBersih(array $sumber, string $kunci): string
{
    if (!isset($sumber[$kunci]) || !is_string($sumber[$kunci])) {
        return '';
    }

    return trim($sumber[$kunci]);
}</code></pre>
    </div>

    <p>
      Pengecekan <code>is_string()</code> penting karena <code>$_POST</code>
      bisa berisi array kalau pembaca mengirim
      <code>nama[]=a&amp; nama[]=b</code>. Tanpa penjagaan, fungsi
      <code>trim()</code> akan gagal dan halaman menghasilkan galat.
    </p>

    <div class="proyek-19-demo">
      <p class="proyek-19-judul">Demo — formulir pendaftaran</p>
      <div class="proyek-19-panel">
        <form class="proyek-19-form" method="post" action="">
          <input type="hidden" name="aksi" value="daftar">

          <?php if ($pesanSukses !== ''): ?>
            <p class="proyek-19-pesan oke"><?= e($pesanSukses) ?></p>
          <?php endif; ?>
          <?php if ($pesanGagal !== ''): ?>
            <p class="proyek-19-pesan gagal"><?= e($pesanGagal) ?></p>
          <?php endif; ?>

          <div class="proyek-19-baris">
            <label for="p19-nama">Nama lengkap</label>
            <input type="text" id="p19-nama" name="nama"
                   value="<?= e($old['nama']) ?>"
                   placeholder="Contoh: Siti Rahma">
            <?php if (isset($kesalahan['nama'])): ?>
              <span class="proyek-19-salah"><?= e((string)$kesalahan['nama']) ?></span>
            <?php endif; ?>
          </div>

          <div class="proyek-19-baris">
            <label for="p19-email">Alamat surel</label>
            <input type="email" id="p19-email" name="email"
                   value="<?= e($old['email']) ?>"
                   placeholder="nama@contoh.test">
            <?php if (isset($kesalahan['email'])): ?>
              <span class="proyek-19-salah"><?= e((string)$kesalahan['email']) ?></span>
            <?php endif; ?>
          </div>

          <div class="proyek-19-baris">
            <label for="p19-umur">Umur</label>
            <input type="number" id="p19-umur" name="umur" min="15" max="60"
                   value="<?= e($old['umur']) ?>" placeholder="21">
            <span class="proyek-19-satuan">Umur antara 15 sampai 60 tahun.</span>
            <?php if (isset($kesalahan['umur'])): ?>
              <span class="proyek-19-salah"><?= e((string)$kesalahan['umur']) ?></span>
            <?php endif; ?>
          </div>

          <div class="proyek-19-baris">
            <label for="p19-minat">Minat belajar</label>
            <select id="p19-minat" name="minat">
              <option value="">-- Pilih minat --</option>
              <?php foreach ($minatTersedia as $nilai => $label): ?>
                <option value="<?= e($nilai) ?>"
                  <?= ($old['minat'] === $nilai) ? 'selected' : '' ?>>
                  <?= e($label) ?>
                </option>
              <?php endforeach; ?>
            </select>
            <?php if (isset($kesalahan['minat'])): ?>
              <span class="proyek-19-salah"><?= e((string)$kesalahan['minat']) ?></span>
            <?php endif; ?>
          </div>

          <button class="proyek-19-tombol" type="submit">Daftar sekarang</button>
        </form>
      </div>
      <p style="margin-bottom:0">
        Coba isi nama satu huruf saja, surel tanpa tanda <code>@</code>, umur
        <code>7</code>, lalu pilih minat lalu tekan tombol. Galat akan muncul
        di bawah field yang bermasalah.
      </p>
    </div>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Validasi di sisi server</h2>

    <p>
      Atribut <code>required</code> dan <code>type="email"</code> di
      formulir cuma AQUA untuk kenyamanan pembaca. Setelah tombol ditekan,
      data bisa saja sampai tanpa atribut itu — misalnya lewat program lain
      atau dengan mengedit permintaan secara langsung. Karena itu, server
      wajib memeriksa ulang.
    </p>

    <div class="kode">
      <div class="kode-judul">satu fungsi per aturan</div>
<pre><code>function cekUmur(string $umur): ?string
{
    if ($umur === '') {
        return 'Umur wajib diisi.';
    }

    if (!ctype_digit($umur)) {
        return 'Umur harus berupa angka bulat.';
    }

    $angka = (int)$umur;
    if ($angka &lt; 15) {
        return 'Umur minimal 15 tahun.';
    }

    if ($angka &gt; 60) {
        return 'Umur maksimal 60 tahun.';
    }

    return null;
}</code></pre>
    </div>

    <p>
      Fungsi pemeriksaan mengembalikan <code>null</code> kalau isiannya
      benar, dan pesan galat kalau tidak. <code>null</code> dalam PHP berarti
      "tidak ada nilai", jadi bisa dipakai sebagai penanda dengan cara yang
      rapi: galat ada kalau hasilnya bukan <code>null</code>.
    </p>

    <table>
      <caption>Aturan validasi proyek ini</caption>
      <thead>
        <tr>
          <th scope="col">Field</th>
          <th scope="col">Aturan</th>
          <th scope="col">Cara memeriksa</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td>Nama</td>
          <td>Wajib, 3 sampai 60 karakter, huruf saja</td>
          <td><code>mb_strlen()</code> dan <code>preg_match()</code></td>
        </tr>
        <tr>
          <td>Surel</td>
          <td>Wajib, format surel, maksimal 120 karakter</td>
          <td><code>filter_var()</code> dengan <code>FILTER_VALIDATE_EMAIL</code></td>
        </tr>
        <tr>
          <td>Umur</td>
          <td>Wajib, angka bulat, 15 sampai 60</td>
          <td><code>ctype_digit()</code> lalu perbandingan</td>
        </tr>
        <tr>
          <td>Minat</td>
          <td>Wajib, salah satu dari daftar yang diizinkan</td>
          <td><code>array_key_exists()</code> terhadap daftar minat</td>
        </tr>
        <tr>
          <td>Surel unik</td>
          <td>Tidak boleh sama dengan peserta lain</td>
          <td>Telusuri daftar peserta yang sudah ada</td>
        </tr>
      </tbody>
    </table>

    <div class="kode">
      <div class="kode-judul">mengumpulkan galat</div>
<pre><code>$kesalahan = [];

$kesalahan['nama']  = cekNama($old['nama']);
$kesalahan['email'] = cekEmail($old['email']);
$kesalahan['umur']  = cekUmur($old['umur']);
$kesalahan['minat'] = cekMinat($old['minat'], $minatTersedia);

// Yang bernilai null dibuang, sisanya adalah galat.
$kesalahan = array_filter($kesalahan);

// Simpan hanya kalau tidak ada galat sama sekali.
if ($kesalahan === []) {
    // ... proses simpan
}</code></pre>
    </div>

    <aside class="peringatan">
      <strong>Jangan pernah mempercayai nilai dari <code>$_POST</code> begitu saja</strong>
      Angka pun bisa diisi <code>abc</code>, pilihan <code>minat</code> bisa
      berisi apa saja di luar daftar, dan panjang teks bisa dibuat sangat
      besar untuk membebani server. Validasi bukan hiasan tampilan, tapi
      bagian dari keamanan aplikasi.
    </aside>

    <div class="kode">
      <div class="kode-judul">memeriksa daftar pilihan</div>
<pre><code>function cekMinat(string $minat, array $minatTersedia): ?string
{
    if ($minat === '') {
        return 'Pilih salah satu minat.';
    }

    if (!array_key_exists($minat, $minatTersedia)) {
        return 'Pilihan minat tidak dikenal.';
    }

    return null;
}</code></pre>
    </div>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Menyimpan peserta baru</h2>

    <p>
      Penyimpanan dimulai dari membaca data lama, menambahkan satu peserta
      baru, lalu menulis ulang seluruh daftar. Urutan ini penting: kalau
      ditulis terbalik, data lama akan hilang.
    </p>

    <div class="kode">
      <div class="kode-judul">menambah peserta</div>
<pre><code>$peserta = bacaPeserta(DATA_PESERTA);

$peserta[] = [
    'id'          =&gt; idBerikutnya($peserta),
    'nama'        =&gt; $old['nama'],
    'email'       =&gt; $old['email'],
    'umur'        =&gt; (int)$old['umur'],
    'minat'       =&gt; $old['minat'],
    'minat_nama'  =&gt; $minatTersedia[$old['minat']],
    'daftar_pada' =&gt; date('Y-m-d H:i:s'),
];

if (simpanPeserta(DATA_PESERTA, $peserta)) {
    $pesanSukses = 'Pendaftaran berhasil. Data peserta sudah disimpan.';
} else {
    $pesanGagal = 'Data gagal disimpan. Periksa hak tulis folder data.';
}</code></pre>
    </div>

    <p>
      Dua detail kecil yang sering terlewat. Pertama, nilai <code>id</code>
      dihitung dari data yang sudah ada, bukan dari jumlah elemen, supaya
      nomor peserta tidak bentrok setelah ada peserta yang dihapus.
    </p>

    <div class="kode">
      <div class="kode-judul">menghitung nomor berikutnya</div>
<pre><code>function idBerikutnya(array $peserta): int
{
    $terbesar = 0;
    foreach ($peserta as $baris) {
        $id = isset($baris['id']) ? (int)$baris['id'] : 0;
        if ($id &gt; $terbesar) {
            $terbesar = $id;
        }
    }

    return $terbesar + 1;
}</code></pre>
    </div>

    <p>
      Kedua, nilai <code>minat</code> disimpan dua kali: kode-nya
      (<code>web</code>) dan nama yang lebih enak dibaca
      (<code>Pengembangan Web</code>). Kode dipakai untuk logika, misalnya
      menyaring peserta per minat. Nama disimpan supaya halaman tidak perlu
      mencari-cari label setiap kali ditampilkan.
    </p>

    <aside class="catatan">
      <strong>Kenapa tanggal disimpan sebagai teks?</strong>
      Format <code>Y-m-d H:i:s</code> bisa dibaca dan diurutkan dengan benar
      karena formatnya berurut dari tahun ke detik. Nilai seperti
      <code>12-12-2026</code> tidak bisa diurutkan dengan benar.
      <code>date()</code> menghasilkan format yang tepat.
    </aside>

    <div class="proyek-19-demo">
      <p class="proyek-19-judul">Demo — simpan peserta tanpa form</p>
      <p style="margin-top:0">
        Formulir di bagian 3 sudah menyimpan data sungguhan ke
        <code>peserta.json</code>. Coba kirim satu peserta, lalu buka file
        itu di editor teks. Isinya langsung berubah.
      </p>
      <p style="margin-bottom:0">
        Daftar peserta saat ini:
        <strong><?= e((string)$jumlahPeserta) ?></strong> orang.
      </p>
    </div>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> Menampilkan daftar peserta</h2>

    <p>
      Bagian terakhir membaca ulang file dan menampilkannya sebagai tabel.
      Karena file dibaca ulang tiap kali halaman dibuka, daftar ini selalu
      mencerminkan isi file terbaru.
    </p>

    <div class="kode">
      <div class="kode-judul">menampilkan tabel</div>
<pre><code>&lt;table class="proyek-19-tabel"&gt;
    &lt;caption&gt;Peserta terdaftar&lt;/caption&gt;
    &lt;thead&gt;
        &lt;tr&gt;
            &lt;th scope="col"&gt;No&lt;/th&gt;
            &lt;th scope="col"&gt;Nama&lt;/th&gt;
            &lt;th scope="col"&gt;Surel&lt;/th&gt;
            &lt;th scope="col"&gt;Umur&lt;/th&gt;
            &lt;th scope="col"&gt;Minat&lt;/th&gt;
        &lt;/tr&gt;
    &lt;/thead&gt;
    &lt;tbody&gt;
        &lt;?php foreach ($daftarPeserta as $baris): ?&gt;
            &lt;tr&gt;
                &lt;td&gt;&lt;?= e((string)$baris['id']) ?&gt;&lt;/td&gt;
                &lt;td&gt;&lt;?= e((string)$baris['nama']) ?&gt;&lt;/td&gt;
            &lt;/tr&gt;
        &lt;?php endforeach; ?&gt;
    &lt;/tbody&gt;
&lt;/table&gt;</code></pre>
    </div>

    <p>
      Perhatikan <code>scope="col"</code> pada setiap
      <code>th</code>. Atribut itu tidak mengubah tampilan, tetapi memberi
      informasi ke pembaca layar bahwa sel tersebut adalah kepala kolom.
    </p>

    <div class="proyek-19-demo">
      <p class="proyek-19-judul">Demo — daftar peserta hasil penyimpanan</p>

      <?php if ($daftarPeserta === []): ?>
        <div class="proyek-19-kosong">
          Belum ada peserta. Isi formulir di bagian 3 untuk menambah satu.
        </div>
      <?php else: ?>
        <table class="proyek-19-tabel">
          <caption>Peserta terdaftar (<?= e((string)$jumlahPeserta) ?>)</caption>
          <thead>
            <tr>
              <th scope="col">No</th>
              <th scope="col">Nama</th>
              <th scope="col">Surel</th>
              <th scope="col">Umur</th>
              <th scope="col">Minat</th>
              <th scope="col">Daftar pada</th>
              <th scope="col">Aksi</th>
            </tr>
          </thead>
          <tbody>
            <?php foreach ($daftarPeserta as $baris): ?>
              <tr>
                <td><?= e((string)($baris['id'] ?? '')) ?></td>
                <td><?= e((string)($baris['nama'] ?? '')) ?></td>
                <td><?= e((string)($baris['email'] ?? '')) ?></td>
                <td><?= e((string)($baris['umur'] ?? '')) ?></td>
                <td>
                  <span class="proyek-19-tag">
                    <?= e((string)($baris['minat_nama'] ?? ($baris['minat'] ?? ''))) ?>
                  </span>
                </td>
                <td><?= e(waktuRingkas((string)($baris['daftar_pada'] ?? ''))) ?></td>
                <td>
                  <form method="post" action="">
                    <input type="hidden" name="aksi" value="hapus">
                    <input type="hidden" name="id" value="<?= e((string)($baris['id'] ?? '')) ?>">
                    <button class="proyek-19-tombol pale" type="submit"
                            onclick="return confirm('Hapus peserta ini?')">
                      Hapus
                    </button>
                  </form>
                </td>
              </tr>
            <?php endforeach; ?>
          </tbody>
        </table>
      <?php endif; ?>

      <p style="margin-bottom:0">
        Tombol hapus mengirim <code>POST</code> berisi nomor peserta. Server
        membaca ulang daftar, melewati satu baris, lalu menulis ulang sisanya.
        Karena penghapusan sulit dibatalkan, tombolnya meminta konfirmasi
        lebih dulu.
      </p>
    </div>

    <h3>Ringkasan alur satu permintaan</h3>

    <table>
      <caption>Alur permintaan halaman pendaftaran</caption>
      <thead>
        <tr>
          <th scope="col">Langkah</th>
          <th scope="col">Yang terjadi</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td>1</td>
          <td>Browser mengirim <code>POST</code> berisi isian formulir</td>
        </tr>
        <tr>
          <td>2</td>
          <td>Server membaca isian ke variabel <code>$old</code></td>
        </tr>
        <tr>
          <td>3</td>
          <td>Setiap field diperiksa, galat dikumpulkan di <code>$kesalahan</code></td>
        </tr>
        <tr>
          <td>4</td>
          <td>Kalau ada galat, formulir ditampilkan lagi dengan isian lama</td>
        </tr>
        <tr>
          <td>5</td>
          <td>Kalau bersih, peserta baru ditambahkan dan file ditulis ulang</td>
        </tr>
        <tr>
          <td>6</td>
          <td>Halaman menampilkan pesan dan daftar peserta terbaru</td>
        </tr>
      </tbody>
    </table>

    <aside class="tips">
      <strong>Langkah berikutnya</strong>
      Proyek ini menyimpan data dan menampilkannya. Proyek berikutnya menambah
      satu lapis: melindungi halaman dengan session, memeriksa password dengan
      <code>password_verify()</code>, danisman yang akan berpindah dari
     Mtamu menjadi pengguna yang sudah masuk.
    </aside>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan di folder <code>latihan-19/</code>, jangan menimpa file
      materi ini.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Tambahkan field <em>nomor telepon</em> pada formulir. Validasi
        hanya boleh berisi angka, panjang 9 sampai 15 digit, dan kosongkan
        galatnya bila isian tidak valid.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Tambahkan pilihan <em>kelas</em> (pagi, siang, malam) memakai pola
        yang sama seperti pilihan minat: daftar di server, validasi dengan
        <code>array_key_exists()</code>.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Tampilkan jumlah peserta per minat di bawah tabel, memakai
        <code>array_count_values()</code> pada array kode minat.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Tambahkan fitur pencarian peserta berdasarkan nama. Gunakan method
        <code>GET</code> dan saring array <code>$daftarPeserta</code> dengan
        <code>stripos()</code>, lalu tampilkan hasilnya di tabel yang sama.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Pisahkan seluruh proyek menjadi tiga berkas:
        <code>pembantu.php</code> (fungsi baca dan tulis),
        <code>proses.php</code> (logika formulir), dan
        <code>19_proyek_daftar_pendaftar.php</code> (tampilan). Gunakan
        <code>require_once</code> supaya fungsi tidak dimuat dua kali.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Buat halaman <code>unduh.php</code> yang mengirim daftar peserta
        sebagai berkas CSV. Gunakan <code>fputcsv()</code> ke tembak
        <code>php://output</code>, lalu atur header
        <code>Content-Type: text/csv</code> dan
        <code>Content-Disposition: attachment</code>.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="../02_lanjutan/18_rest_api.php">Materi 18: REST API</a>
    <a href="20_proyek_login.php">Proyek 02: Login &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Proyek 01 · Form Pendaftaran · Kurikulum PHP
  </div>
</footer>

</body>
</html>
