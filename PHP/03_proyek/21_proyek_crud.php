<?php
declare(strict_types=1);
header('Content-Type: text/html; charset=utf-8');
/*
  =============================================================================
  PROYEK 03 - CRUD PRODUK
  =============================================================================

  PRASYARAT : materi 16 (validasi), materi 17 (database PDO)
  ESTIMASI  : 90 menit
  FILE      : 03_proyek/21_proyek_crud.php

  PETA BAGIAN:
    1. Gambaran besar proyek
    2. Lapisan data
    3. Membaca daftar produk
    4. Mencari dan menyaring
    5. Menambah produk
    6. Mengubah produk
    7. Menghapus produk
    8. Merapikan kode
    +  Latihan

  CATATAN:
    Data produk disimpan di data/produk.json supaya proyek ini
    bisa dijalankan tanpa MySQL. Lapisan datanya dibuat terpisah
    supaya mudah ditukar ke PDO nanti.
  =============================================================================
*/

/* ------------------------------------------------------------------
   Lapisan data
   ------------------------------------------------------------------ */

function produkSemua(): array
{
    $jalur = __DIR__ . '/data/produk.json';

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

function produkSimpan(array $daftar): bool
{
    $jalur = __DIR__ . '/data/produk.json';
    $folder = dirname($jalur);

    if (!is_dir($folder)) {
        mkdir($folder, 0775, true);
    }

    $isi = json_encode(
        $daftar,
        JSON_PRETTY_PRINT | JSON_UNESCAPED_UNICODE | JSON_UNESCAPED_SLASHES
    );

    if ($isi === false) {
        return false;
    }

    return file_put_contents($jalur, $isi) !== false;
}

function produkCari(int $id): ?array
{
    foreach (produkSemua() as $produk) {
        if ((int) ($produk['id'] ?? 0) === $id) {
            return $produk;
        }
    }

    return null;
}

function produkTambah(array $data): int
{
    $daftar = produkSemua();

    $idTerbesar = 0;
    foreach ($daftar as $produk) {
        $idTerbesar = max($idTerbesar, (int) ($produk['id'] ?? 0));
    }

    $data['id'] = $idTerbesar + 1;
    $daftar[] = $data;

    produkSimpan($daftar);

    return (int) $data['id'];
}

function produkUbah(int $id, array $data): bool
{
    $daftar = produkSemua();
    $ketemu = false;

    foreach ($daftar as $index => $produk) {
        if ((int) ($produk['id'] ?? 0) === $id) {
            $data['id'] = $id;
            $daftar[$index] = $data;
            $ketemu = true;
            break;
        }
    }

    if (!$ketemu) {
        return false;
    }

    return produkSimpan($daftar);
}

function produkHapus(int $id): bool
{
    $daftar = produkSemua();
    $hasil  = [];

    foreach ($daftar as $produk) {
        if ((int) ($produk['id'] ?? 0) !== $id) {
            $hasil[] = $produk;
        }
    }

    if (count($hasil) === count($daftar)) {
        return false;
    }

    return produkSimpan($hasil);
}

/* ------------------------------------------------------------------
   Validasi
   ------------------------------------------------------------------ */

function produkValidasi(array $data): array
{
    $galat = [];

    $nama = trim((string) ($data['nama'] ?? ''));
    if ($nama === '') {
        $galat['nama'] = 'Nama produk wajib diisi';
    } elseif (mb_strlen($nama) > 100) {
        $galat['nama'] = 'Nama produk maksimal seratus karakter';
    }

    $kategori = trim((string) ($data['kategori'] ?? ''));
    $kategoriDiizinkan = ['Aksesori', 'Layar', 'Perangkat', 'Audio'];
    if (!in_array($kategori, $kategoriDiizinkan, true)) {
        $galat['kategori'] = 'Kategori harus salah satu dari: '
            . implode(', ', $kategoriDiizinkan);
    }

    $harga = filter_var($data['harga'] ?? null, FILTER_VALIDATE_INT);
    if ($harga === false || $harga === null) {
        $galat['harga'] = 'Harga harus berupa angka';
    } elseif ($harga <= 0) {
        $galat['harga'] = 'Harga harus lebih besar dari nol';
    }

    $stok = filter_var($data['stok'] ?? null, FILTER_VALIDATE_INT);
    if ($stok === false || $stok === null) {
        $galat['stok'] = 'Stok harus berupa angka';
    } elseif ($stok < 0) {
        $galat['stok'] = 'Stok tidak boleh negatif';
    }

    return $galat;
}

/* ------------------------------------------------------------------
   Proses permintaan
   ------------------------------------------------------------------ */

$pesan      = '';
$jenisPesan = 'sukses';
$galat      = [];

$aksi  = $_POST['aksi'] ?? ($_GET['aksi'] ?? '');
$idAksi = filter_input(INPUT_GET, 'id', FILTER_VALIDATE_INT);

if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    if ($aksi === 'tambah' || $aksi === 'ubah') {
        $data = [
            'kode'      => trim((string) ($_POST['kode'] ?? '')),
            'nama'      => trim((string) ($_POST['nama'] ?? '')),
            'kategori'  => trim((string) ($_POST['kategori'] ?? '')),
            'harga'     => filter_var($_POST['harga'] ?? null, FILTER_VALIDATE_INT) ?: 0,
            'stok'      => filter_var($_POST['stok'] ?? null, FILTER_VALIDATE_INT) ?: 0,
            'deskripsi' => trim((string) ($_POST['deskripsi'] ?? '')),
        ];

        $galat = produkValidasi($data);

        if ($galat === []) {
            if ($aksi === 'tambah') {
                $idBaru = produkTambah($data);
                $pesan  = 'Produk "' . $data['nama'] . '" berhasil ditambahkan';
                header('Location: ' . basename(__FILE__) . '?pesan=' . urlencode($pesan));
                exit;
            }

            $idUbah = (int) ($_POST['id'] ?? 0);
            if (produkUbah($idUbah, $data)) {
                $pesan = 'Produk "' . $data['nama'] . '" berhasil diubah';
                header('Location: ' . basename(__FILE__) . '?pesan=' . urlencode($pesan));
                exit;
            }

            $jenisPesan = 'galat';
            $pesan      = 'Produk dengan id tersebut tidak ditemukan';
        } else {
            $jenisPesan = 'galat';
            $pesan      = 'Periksa kembali isian yang ditandai';
        }
    }

    if ($aksi === 'hapus') {
        $idHapus = (int) ($_POST['id'] ?? 0);

        if (produkHapus($idHapus)) {
            $pesan = 'Produk berhasil dihapus';
        } else {
            $jenisPesan = 'galat';
            $pesan      = 'Produk dengan id tersebut tidak ditemukan';
        }

        header('Location: ' . basename(__FILE__) . '?pesan=' . urlencode($pesan));
        exit;
    }
}

if (isset($_GET['pesan'])) {
    $pesan = (string) $_GET['pesan'];
}

$formMode = 'tambah';
$formData = [
    'id' => 0,
    'kode' => '',
    'nama' => '',
    'kategori' => '',
    'harga' => '',
    'stok' => '',
    'deskripsi' => '',
];

if ($_SERVER['REQUEST_METHOD'] === 'POST' && $aksi === 'ubah') {
    $formMode = 'ubah';
    $formData = [
        'id' => (int) ($_POST['id'] ?? 0),
        'kode' => (string) ($_POST['kode'] ?? ''),
        'nama' => (string) ($_POST['nama'] ?? ''),
        'kategori' => (string) ($_POST['kategori'] ?? ''),
        'harga' => (string) ($_POST['harga'] ?? ''),
        'stok' => (string) ($_POST['stok'] ?? ''),
        'deskripsi' => (string) ($_POST['deskripsi'] ?? ''),
    ];
} elseif ($idAksi !== false && $idAksi !== null && $_SERVER['REQUEST_METHOD'] !== 'POST') {
    $produk = produkCari((int) $idAksi);
    if ($produk !== null) {
        $formMode = 'ubah';
        $formData = $produk;
    }
}

if ($_SERVER['REQUEST_METHOD'] === 'POST' && $aksi === 'tambah') {
    $formData = [
        'id' => 0,
        'kode' => (string) ($_POST['kode'] ?? ''),
        'nama' => (string) ($_POST['nama'] ?? ''),
        'kategori' => (string) ($_POST['kategori'] ?? ''),
        'harga' => (string) ($_POST['harga'] ?? ''),
        'stok' => (string) ($_POST['stok'] ?? ''),
        'deskripsi' => (string) ($_POST['deskripsi'] ?? ''),
    ];
}

/* ------------------------------------------------------------------
   Pencarian dan penyaringan
   ------------------------------------------------------------------ */

$kataKunci = trim((string) ($_GET['cari'] ?? ''));
$kategori   = trim((string) ($_GET['kategori'] ?? ''));

$daftarProduk = produkSemua();

if ($kataKunci !== '') {
    $daftarProduk = array_values(array_filter(
        $daftarProduk,
        static function (array $produk) use ($kataKunci): bool {
            $needle = mb_strtolower($kataKunci);
            $nama   = mb_strtolower((string) ($produk['nama'] ?? ''));
            $kode   = mb_strtolower((string) ($produk['kode'] ?? ''));

            return str_contains($nama, $needle) || str_contains($kode, $needle);
        }
    ));
}

if ($kategori !== '') {
    $daftarProduk = array_values(array_filter(
        $daftarProduk,
        static fn(array $produk): bool => ($produk['kategori'] ?? '') === $kategori
    ));
}

$totalNilai = 0;
foreach ($daftarProduk as $produk) {
    $totalNilai += (int) ($produk['harga'] ?? 0) * (int) ($produk['stok'] ?? 0);
}

function teksAman(?string $teks): string
{
    return htmlspecialchars((string) $teks, ENT_QUOTES, 'UTF-8');
}
?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Proyek 03 &mdash; CRUD Produk</title>
  <meta name="description" content="Proyek PHP 03: CRUD produk lengkap dengan lapisan data, validasi, pencarian, penyaringan, tambah, ubah, dan hapus.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
  <style>
    .crud-alat {
      display: flex;
      flex-wrap: wrap;
      gap: .5rem;
      align-items: center;
      margin-bottom: 1rem;
    }

    .crud-alat input[type="text"],
    .crud-alat select {
      padding: .45rem .6rem;
      border: 1px solid #cbd5e1;
      border-radius: 8px;
      font: inherit;
      font-size: .88rem;
    }

    .crud-alat input[type="text"] {
      flex: 1 1 220px;
      min-width: 0;
    }

    .crud-alat input:focus,
    .crud-alat select:focus {
      outline: 3px solid #bfdbfe;
      outline-offset: 1px;
      border-color: #2563eb;
    }

    .crud-alat button {
      padding: .45rem .85rem;
      border: 1px solid #2563eb;
      border-radius: 8px;
      background: #2563eb;
      color: #fff;
      font: inherit;
      font-size: .86rem;
      cursor: pointer;
    }

    .crud-alat button:hover { background: #1d4ed8; }

    .crud-form {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(14rem, 1fr));
      gap: .8rem;
      padding: 1rem;
      border: 1px solid #d9e2ec;
      border-radius: 10px;
      background: #f8fafc;
      margin-bottom: 1.2rem;
    }

    .crud-form .penuh { grid-column: 1 / -1; }

    .crud-form label {
      display: block;
      margin-bottom: .25rem;
      font-size: .84rem;
      font-weight: 600;
      color: #334155;
    }

    .crud-form input,
    .crud-form select,
    .crud-form textarea {
      width: 100%;
      padding: .5rem .65rem;
      border: 1px solid #cbd5e1;
      border-radius: 8px;
      font: inherit;
      font-size: .9rem;
      background: #fff;
    }

    .crud-form input:focus,
    .crud-form select:focus,
    .crud-form textarea:focus {
      outline: 3px solid #bfdbfe;
      outline-offset: 1px;
      border-color: #2563eb;
    }

    .crud-form .galat {
      margin: .25rem 0 0;
      font-size: .8rem;
      color: #b91c1c;
    }

    .crud-form textarea {
      min-height: 4.5rem;
      resize: vertical;
    }

    .crud-tombol {
      display: flex;
      gap: .5rem;
      align-items: center;
    }

    .crud-tombol button {
      padding: .5rem 1rem;
      border: 1px solid #2563eb;
      border-radius: 8px;
      background: #2563eb;
      color: #fff;
      font: inherit;
      font-size: .88rem;
      cursor: pointer;
    }

    .crud-tombol button:hover { background: #1d4ed8; }

    .crud-tombol button.secondary {
      background: #fff;
      color: #334155;
      border-color: #cbd5e1;
    }

    .crud-tombol button.secondary:hover { background: #e2e8f0; }

    .crud-tabel {
      width: 100%;
      border-collapse: collapse;
      font-size: .88rem;
    }

    .crud-tabel th,
    .crud-tabel td {
      padding: .55rem .6rem;
      border-bottom: 1px solid #e2e8f0;
      text-align: left;
      vertical-align: top;
    }

    .crud-tabel th {
      background: #f8fafc;
      font-size: .78rem;
      text-transform: uppercase;
      letter-spacing: .04em;
      color: #475569;
    }

    .crud-aksi {
      display: flex;
      gap: .35rem;
    }

    .crud-aksi a,
    .crud-aksi button {
      padding: .22rem .55rem;
      border: 1px solid #cbd5e1;
      border-radius: 6px;
      background: #fff;
      color: #334155;
      font: inherit;
      font-size: .78rem;
      cursor: pointer;
      text-decoration: none;
    }

    .crud-aksi a:hover { background: #f1f5f9; }

    .crud-aksi button.hapus {
      border-color: #fecaca;
      color: #b91c1c;
    }

    .crud-aksi button.hapus:hover { background: #fef2f2; }

    .crud-ringkas {
      display: flex;
      flex-wrap: wrap;
      gap: 1rem;
      margin: .8rem 0;
      font-size: .88rem;
      color: #475569;
    }

    .crud-ringkas strong { color: #0f172a; }
  </style>
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP &middot; 03_proyek &middot; Proyek 03</p>
    <h1>CRUD Produk</h1>
    <p class="ringkas">
      Proyek ini merangkum seluruh materi menjadi satu aplikasi
      manajemen produk: membuat, membaca, mengubah, dan menghapus data,
      lengkap dengan validasi, pencarian, dan penyaringan.
    </p>
    <ul class="meta">
      <li>Level: menengah</li>
      <li>Estimasi: 90 menit</li>
      <li>Prasyarat: materi 16 dan 17</li>
      <li>Butuh: PHP 8 + browser</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">Gambaran besar proyek</a></li>
      <li><a href="#bagian-2">Lapisan data</a></li>
      <li><a href="#bagian-3">Membaca daftar produk</a></li>
      <li><a href="#bagian-4">Mencari dan menyaring</a></li>
      <li><a href="#bagian-5">Menambah produk</a></li>
      <li><a href="#bagian-6">Mengubah produk</a></li>
      <li><a href="#bagian-7">Menghapus produk</a></li>
      <li><a href="#bagian-8">Merapikan kode</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Memisahkan lapisan data dari halaman.</li>
      <li>Membaca daftar produk beserta jumlah dan nilai persediaan.</li>
      <li>Mencari produk berdasarkan nama dan kode.</li>
      <li>Menambah produk dengan validasi isian.</li>
      <li>Mengubah dan menghapus produk berdasarkan id.</li>
      <li>Menyusun ulang kode supaya mudah dibaca dan dirawat.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> Gambaran besar proyek</h2>

    <p>
      CRUD adalah empat operasi dasar pada data: Create, Read, Update,
      dan Delete. Hampir semua aplikasi administration punya keempat
      operasi ini.
    </p>

    <table>
      <caption>Operasi CRUD pada proyek ini</caption>
      <thead>
        <tr>
          <th scope="col">Operasi</th>
          <th scope="col">Fungsi</th>
          <th scope="col">Layar</th>
        </tr>
      </thead>
      <tbody>
        <tr><td>Create</td><td><code>produkTambah()</code></td><td>Formulir tambah</td></tr>
        <tr><td>Read</td><td><code>produkSemua()</code>, <code>produkCari()</code></td><td>Tabel daftar</td></tr>
        <tr><td>Update</td><td><code>produkUbah()</code></td><td>Formulir ubah</td></tr>
        <tr><td>Delete</td><td><code>produkHapus()</code></td><td>Tombol hapus</td></tr>
      </tbody>
    </table>

    <p>
      Yang penting dipahami: seluruh akses data melewati fungsi-fungsi
      di bagian <a href="#bagian-2">lapisan data</a>. Halaman tidak
      pernah membaca berkas JSON secara langsung.
    </p>

    <aside class="catatan">
      <strong>Kenapa perlu lapisan data</strong>
      Dengan lapisan terpisah, mengganti penyimpanan dari berkas JSON
      ke MySQL hanya berarti mengganti isi fungsi di satu tempat.
      Halaman tetap sama.
    </aside>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> Lapisan data</h2>

    <div class="kode">
      <div class="kode-judul">lapisan.php</div>
<pre><code>&lt;?php
function produkSemua(): array
{
    $jalur = __DIR__ . '/data/produk.json';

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

function produkSimpan(array $daftar): bool
{
    $isi = json_encode(
        $daftar,
        JSON_PRETTY_PRINT | JSON_UNESCAPED_UNICODE | JSON_UNESCAPED_SLASHES
    );

    if ($isi === false) {
        return false;
    }

    return file_put_contents(__DIR__ . '/data/produk.json', $isi) !== false;
}</code></pre>
    </div>

    <p>
      Perhatikan setiap fungsi selalu mengembalikan larik, bukan
      <code>null</code>. Kalau berkasnya hilang atau isinya rusak,
      pemanggil tetap aman.
    </p>

    <aside class="tips">
      <strong>Kembalikan larik kosong, bukan null</strong>
      Larik kosong bisa langsung dipakai <code>foreach</code>.
      <code>null</code> membuat pemanggil wajib memeriksa dulu.
    </aside>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> Membaca daftar produk</h2>

    <p>
      Daftar produk dibaca sekali, lalu dihitung ringkasannya: jumlah
      produk dan total nilai persediaan.
    </p>

    <div class="kode">
      <div class="kode-judul">ringkasan.php</div>
<pre><code>&lt;?php
$daftarProduk = produkSemua();

$totalNilai = 0;
foreach ($daftarProduk as $produk) {
    $totalNilai += (int) $produk['harga'] * (int) $produk['stok'];
}</code></pre>
    </div>

    <p>
      Saat merender tabel, setiap nilai yang berasal dari data harus
      melewati <code>htmlspecialchars()</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">render-tabel.php</div>
<pre><code>&lt;?php
foreach ($daftarProduk as $produk): ?&gt;
    &lt;tr&gt;
        &lt;td&gt;&lt;?= (int) $produk['id'] ?&gt;&lt;/td&gt;
        &lt;td&gt;&lt;?= htmlspecialchars($produk['kode'], ENT_QUOTES, 'UTF-8') ?&gt;&lt;/td&gt;
        &lt;td&gt;&lt;?= htmlspecialchars($produk['nama'], ENT_QUOTES, 'UTF-8') ?&gt;&lt;/td&gt;
        &lt;td&gt;Rp &lt;?= number_format((int) $produk['harga'], 0, ',', '.') ?&gt;&lt;/td&gt;
    &lt;/tr&gt;
&lt;?php endforeach; ?&gt;</code></pre>
    </div>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Mencari dan menyaring</h2>

    <p>
      Pencarian memakai <code>str_contains()</code> pada nama dan kode
      produk. Penyaringan memakai perbandingan kategori yang persis.
    </p>

    <div class="kode">
      <div class="kode-judul">pencarian.php</div>
<pre><code>&lt;?php
$kataKunci = trim((string) ($_GET['cari'] ?? ''));

if ($kataKunci !== '') {
    $daftarProduk = array_values(array_filter(
        $daftarProduk,
        static function (array $produk) use ($kataKunci): bool {
            $needle = mb_strtolower($kataKunci);
            $nama   = mb_strtolower((string) $produk['nama']);
            $kode   = mb_strtolower((string) $produk['kode']);

            return str_contains($nama, $needle) || str_contains($kode, $needle);
        }
    ));
}</code></pre>
    </div>

    <p>
      Pencarian dilakukan di sisi server supaya hasilnya tetap sama
      untuk semua pengguna dan tidak bergantung pada JavaScript
      browser.
    </p>

    <aside class="catatan">
      <strong>Normalkan huruf besar kecil</strong>
      Pencarian tidak peduli huruf besar atau kecil, jadi kedua nilai
      perlu diubah ke huruf kecil sebelum dibandingkan.
    </aside>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Menambah produk</h2>

    <p>
      Validasi berjalan lebih dulu. Kalau ada galat, isian pengguna
      dikembalikan ke form supaya tidak perlu mengetik ulang.
    </p>

    <div class="kode">
      <div class="kode-judul">simpan.php</div>
<pre><code>&lt;?php
$data = [
    'kode'      =&gt; trim((string) ($_POST['kode'] ?? '')),
    'nama'      =&gt; trim((string) ($_POST['nama'] ?? '')),
    'kategori'  =&gt; trim((string) ($_POST['kategori'] ?? '')),
    'harga'     =&gt; filter_var($_POST['harga'] ?? null, FILTER_VALIDATE_INT) ?: 0,
    'stok'      =&gt; filter_var($_POST['stok'] ?? null, FILTER_VALIDATE_INT) ?: 0,
    'deskripsi' =&gt; trim((string) ($_POST['deskripsi'] ?? '')),
];

$galat = produkValidasi($data);

if ($galat === []) {
    produkTambah($data);
    header('Location: ' . basename(__FILE__));
    exit;
}</code></pre>
    </div>

    <p>
      Pola <code>header(...); exit;</code> dipakai agar setelah data
      tersimpan, halaman dimuat ulang tanpa mengulang proses simpan.
      Tanpa itu, pressing tombol tambah dua kali bisa menyimpan dua
      data.
    </p>

    <aside class="peringatan">
      <strong>Perhatikan operasi tambah</strong>
      Isian yang dikembalikan ke form tetap perlu di-escape saat
      ditampilkan ke atribut <code>value</code>.
    </aside>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> Mengubah produk</h2>

    <p>
      Mengubah memakai id yang sama dengan menambah. Yang berbeda
      hanya sumber id: dari tombol di tabel, bukan dari form.
    </p>

    <div class="kode">
      <div class="kode-judul">ubah.php</div>
<pre><code>&lt;?php
function produkUbah(int $id, array $data): bool
{
    $daftar = produkSemua();
    $ketemu = false;

    foreach ($daftar as $index =&gt; $produk) {
        if ((int) $produk['id'] === $id) {
            $data['id'] = $id;
            $daftar[$index] = $data;
            $ketemu = true;
            break;
        }
    }

    if (!$ketemu) {
        return false;
    }

    return produkSimpan($daftar);
}</code></pre>
    </div>

    <p>
      Saat memuat form ubah, produknya diambil berdasarkan id dari
      alamat.
    </p>

    <div class="kode">
      <div class="kode-judul">ambil-form.php</div>
<pre><code>&lt;?php
$idAksi = filter_input(INPUT_GET, 'id', FILTER_VALIDATE_INT);

if ($idAksi !== false &amp;&amp; $idAksi !== null) {
    $produk = produkCari((int) $idAksi);

    if ($produk !== null) {
        $formMode = 'ubah';
        $formData = $produk;
    }
}</code></pre>
    </div>
  </section>

  <!-- ===================== BAGIAN 7 ===================== -->
  <section class="bagian" id="bagian-7">
    <h2><span class="nomor">7</span> Menghapus produk</h2>

    <p>
      Menghapus adalah operasi paling berbahaya karena tidak bisa
      dibatalkan dengan mudah. Karena itu operasi ini memakai POST, bukan
      GET, dan meminta konfirmasi di browser.
    </p>

    <div class="kode">
      <div class="kode-judul">hapus.php</div>
<pre><code>&lt;?php
function produkHapus(int $id): bool
{
    $daftar = produkSemua();
    $hasil  = [];

    foreach ($daftar as $produk) {
        if ((int) $produk['id'] !== $id) {
            $hasil[] = $produk;
        }
    }

    if (count($hasil) === count($daftar)) {
        return false;
    }

    return produkSimpan($hasil);
}</code></pre>
    </div>

    <div class="kode">
      <div class="kode-judul">tombol-hapus.php</div>
<pre><code>&lt;form method="post" action=""
      onsubmit="return confirm('Hapus produk ini?')"&gt;
    &lt;input type="hidden" name="aksi" value="hapus"&gt;
    &lt;input type="hidden" name="id" value="&lt;?= (int) $produk['id'] ?&gt;"&gt;
    &lt;button type="submit" class="hapus"&gt;Hapus&lt;/button&gt;
&lt;/form&gt;</code></pre>
    </div>

    <aside class="catatan">
      <strong>Perbandingan jumlah sebagai alat deteksi</strong>
      Kalau jumlah baris sebelum dan sesudah tidak berubah, berarti
      tidak ada produk dengan id itu. Fungsi mengembalikan
      <code>false</code> supaya pemanggil bisa menampilkan pesan.
    </aside>
  </section>

  <!-- ===================== BAGIAN 8 ===================== -->
  <section class="bagian" id="bagian-8">
    <h2><span class="nomor">8</span> Merapikan kode</h2>

    <p>
      File yang sudah jadi bisa dirapikan dengan memindahkan bagian
      yang sering diubah ke atas dan bagian yang stabil ke bawah.
    </p>

    <ol>
      <li>Fungsi lapisan data paling atas, karena dipakai semua.</li>
      <li>Fungsi validasi.</li>
      <li>Pemrosesan permintaan (tambah, ubah, hapus).</li>
      <li>Pembacaan data untuk ditampilkan.</li>
      <li>Baris HTML.</li>
    </ol>

    <p>
      Selain itu, pemrosesan permintaan sebaiknya dipisah dari
      keluaran HTML. Kalau halaman makin panjang, pindahkan logika
      ke berkas terpisah, misalnya <code>produk-fungsi.php</code>,
      lalu <code>require</code> dari halaman.
    </p>

    <aside class="tips">
      <strong>Uji batasnya</strong>
      Coba ubah id di alamat menjadi angka yang tidak ada, lalu
      hapus produk yang tidak ada. Program harus memberi pesan yang
      jelas, bukan galat.
    </aside>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Simpan di folder terpisah, misalnya
      <code>PHP/latihan-21/</code>.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat fungsi <code>produkSemua()</code> dan
        <code>produkSimpan()</code> yang membaca dan menulis berkas
        JSON.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Tampilkan semua produk dalam tabel lengkap dengan harga dan
        jumlah stok.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat form tambah produk dengan validasi nama, kategori, harga,
        dan stok.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Tambahkan pencarian berdasarkan nama dan kode, serta penyaringan
        berdasarkan kategori.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Tambahkan form ubah yang isinya terisi otomatis, dan tombol
        hapus dengan konfirmasi.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Tambahkan halaman ringkasan per kategori: jumlah produk, total
        stok, dan nilai persediaan, dihitung dari data yang sudah
        difilter.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="20_proyek_login.php">Proyek 02: Login</a>
    <a href="22_proyek_blog.php">Proyek 04: Blog &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Proyek 03 &middot; CRUD Produk &middot; Kurikulum PHP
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

  <h3 id="form-produk">Formulir produk</h3>
  <form class="crud-form" method="post" action="">
    <input type="hidden" name="aksi" value="<?= $formMode === 'ubah' ? 'ubah' : 'tambah' ?>">
<?php if ($formMode === 'ubah'): ?>
    <input type="hidden" name="id" value="<?= (int) $formData['id'] ?>">
<?php endif; ?>

    <div>
      <label for="crud-kode">Kode</label>
      <input type="text" id="crud-kode" name="kode"
             value="<?= teksAman((string) $formData['kode']) ?>"
             placeholder="BRG-010">
    </div>

    <div>
      <label for="crud-nama">Nama produk</label>
      <input type="text" id="crud-nama" name="nama"
             value="<?= teksAman((string) $formData['nama']) ?>">
<?php if (isset($galat['nama'])): ?>
      <p class="galat"><?= teksAman($galat['nama']) ?></p>
<?php endif; ?>
    </div>

    <div>
      <label for="crud-kategori">Kategori</label>
      <select id="crud-kategori" name="kategori">
<?php foreach (['Aksesori', 'Layar', 'Perangkat', 'Audio'] as $pilihan): ?>
        <option value="<?= teksAman($pilihan) ?>"
          <?= ((string) $formData['kategori'] === $pilihan) ? 'selected' : '' ?>>
          <?= teksAman($pilihan) ?>
        </option>
<?php endforeach; ?>
      </select>
<?php if (isset($galat['kategori'])): ?>
      <p class="galat"><?= teksAman($galat['kategori']) ?></p>
<?php endif; ?>
    </div>

    <div>
      <label for="crud-harga">Harga</label>
      <input type="number" id="crud-harga" name="harga" min="0"
             value="<?= teksAman((string) $formData['harga']) ?>">
<?php if (isset($galat['harga'])): ?>
      <p class="galat"><?= teksAman($galat['harga']) ?></p>
<?php endif; ?>
    </div>

    <div>
      <label for="crud-stok">Stok</label>
      <input type="number" id="crud-stok" name="stok" min="0"
             value="<?= teksAman((string) $formData['stok']) ?>">
<?php if (isset($galat['stok'])): ?>
      <p class="galat"><?= teksAman($galat['stok']) ?></p>
<?php endif; ?>
    </div>

    <div class="penuh">
      <label for="crud-deskripsi">Deskripsi</label>
      <textarea id="crud-deskripsi" name="deskripsi"><?= teksAman((string) $formData['deskripsi']) ?></textarea>
    </div>

    <div class="penuh crud-tombol">
      <button type="submit"><?= $formMode === 'ubah' ? 'Simpan perubahan' : 'Tambah produk' ?></button>
      <a class="tombol" href="<?= basename(__FILE__) ?>">Bersihkan form</a>
    </div>
  </form>

  <h3>Daftar produk</h3>

  <form class="crud-alat" method="get" action="">
    <input type="text" name="cari" value="<?= teksAman($kataKunci) ?>"
           placeholder="Cari nama atau kode produk" aria-label="Kata kunci pencarian">
    <select name="kategori" aria-label="Saring kategori">
      <option value="">Semua kategori</option>
<?php foreach (['Aksesori', 'Layar', 'Perangkat', 'Audio'] as $pilihan): ?>
      <option value="<?= teksAman($pilihan) ?>"
        <?= $kategori === $pilihan ? 'selected' : '' ?>>
        <?= teksAman($pilihan) ?>
      </option>
<?php endforeach; ?>
    </select>
    <button type="submit">Tampilkan</button>
  </form>

  <div class="crud-ringkas">
    <span>Jumlah produk: <strong><?= count($daftarProduk) ?></strong></span>
    <span>Nilai persediaan: <strong>Rp <?= number_format($totalNilai, 0, ',', '.') ?></strong></span>
  </div>

  <table class="crud-tabel">
    <thead>
      <tr>
        <th scope="col">Id</th>
        <th scope="col">Kode</th>
        <th scope="col">Nama</th>
        <th scope="col">Kategori</th>
        <th scope="col">Harga</th>
        <th scope="col">Stok</th>
        <th scope="col">Aksi</th>
      </tr>
    </thead>
    <tbody>
<?php if ($daftarProduk === []): ?>
      <tr><td colspan="7">Tidak ada produk yang cocok.</td></tr>
<?php else: ?>
<?php foreach ($daftarProduk as $produk): ?>
      <tr>
        <td><?= (int) ($produk['id'] ?? 0) ?></td>
        <td><?= teksAman((string) ($produk['kode'] ?? '')) ?></td>
        <td><?= teksAman((string) ($produk['nama'] ?? '')) ?></td>
        <td><?= teksAman((string) ($produk['kategori'] ?? '')) ?></td>
        <td>Rp <?= number_format((int) ($produk['harga'] ?? 0), 0, ',', '.') ?></td>
        <td><?= (int) ($produk['stok'] ?? 0) ?></td>
        <td>
          <div class="crud-aksi">
            <a href="?aksi=ubah&amp;id=<?= (int) ($produk['id'] ?? 0) ?>#form-produk">Ubah</a>
            <form method="post" action=""
                  onsubmit="return confirm('Hapus produk ini?')">
              <input type="hidden" name="aksi" value="hapus">
              <input type="hidden" name="id" value="<?= (int) ($produk['id'] ?? 0) ?>">
              <button type="submit" class="hapus">Hapus</button>
            </form>
          </div>
        </td>
      </tr>
<?php endforeach; ?>
<?php endif; ?>
    </tbody>
  </table>
</section>

</body>
</html>
