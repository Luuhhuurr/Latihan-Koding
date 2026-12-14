<?php
declare(strict_types=1);
header('Content-Type: text/html; charset=utf-8');
/*
  =============================================================================
  MATERI 17 - DATABASE DENGAN PDO
  =============================================================================

  PRASYARAT : materi 07 (array), materi 15 (keamanan)
  ESTIMASI  : 70 menit
  FILE      : 02_lanjutan/17_database_pdo.php

  PETA BAGIAN:
    1. Kenapa perlu database
    2. Mengenal PDO
    3. Menyiapkan database
    4. Membuka koneksi
    5. Membaca data
    6. Menulis data
    7. Transaksi
    8. Mode cadangan tanpa MySQL
    +  Latihan

  CATATAN:
    Materi ini memakai MySQL dari XAMPP. Supaya tetap bisa
    dijalankan tanpa MySQL, tersedia mode cadangan yang
    menyimpan data di berkas JSON pada folder data/.

    Cara menjalankan mode cadangan:
      1. Buat folder PHP/02_lanjutan/data/ kalau belum ada.
      2. Buka 17_database_pdo.php lewat server PHP.
      3. Pilih "Mode cadangan (tanpa MySQL)" pada bagian demo.
  =============================================================================
*/
?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Materi 17 &mdash; Database dengan PDO</title>
  <meta name="description" content="Materi PHP 17: memakai PDO, menyiapkan database MySQL, membuka koneksi, membaca dan menulis data, transaksi, serta mode cadangan tanpa MySQL.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
  <style>
    .status-koneksi {
      display: inline-flex;
      align-items: center;
      gap: .45rem;
      padding: .3rem .7rem;
      border-radius: 999px;
      font-size: .84rem;
      font-weight: 600;
    }

    .status-aktif {
      background: #ecfdf5;
      color: #047857;
      border: 1px solid #a7f3d0;
    }

    .status-nonaktif {
      background: #fef2f2;
      color: #b91c1c;
      border: 1px solid #fecaca;
    }

    .titik-status {
      width: .55rem;
      height: .55rem;
      border-radius: 50%;
      background: currentColor;
    }
  </style>
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP &middot; 02_lanjutan &middot; Materi 17</p>
    <h1>Database dengan PDO</h1>
    <p class="ringkas">
      PDO adalah lapisan database bawaan PHP yang menyatukan banyak
      sistem database dalam satu antarmuka. Materi ini membahas
      koneksi, prepared statement, transaksi, dan cara menjalankan
      semua contoh tanpa MySQL.
    </p>
    <ul class="meta">
      <li>Level: menengah</li>
      <li>Estimasi: 70 menit</li>
      <li>Prasyarat: materi 07 dan 15</li>
      <li>Butuh: PHP 8 + browser, MySQL opsional</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">Kenapa perlu database</a></li>
      <li><a href="#bagian-2">Mengenal PDO</a></li>
      <li><a href="#bagian-3">Menyiapkan database</a></li>
      <li><a href="#bagian-4">Membuka koneksi</a></li>
      <li><a href="#bagian-5">Membaca data</a></li>
      <li><a href="#bagian-6">Menulis data</a></li>
      <li><a href="#bagian-7">Transaksi</a></li>
      <li><a href="#bagian-8">Mode cadangan tanpa MySQL</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Menjelaskan peran database dibanding penyimpanan berkas.</li>
      <li>Mengenal PDO dan prepared statement bawaannya.</li>
      <li>Menyiapkan tabel dan mengisi data awal di MySQL.</li>
      <li>Terbuka koneksi PDO dengan penanganan error yang rapi.</li>
      <li>Membaca dan menulis data memakai prepared statement.</li>
      <li>Menggunakan transaksi untuk menjaga konsistensi data.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> Kenapa perlu database</h2>

    <p>
      Pada materi sebelumnya, data disimpan di berkas JSON. Cara itu
      cukup untuk belajar, tapi akan bermasalah begitu datanya bertambah.
    </p>

    <ul>
      <li>Mencari satu baris di berkas besar require membaca seluruh berkas.</li>
      <li>Beberapa pengguna yang menulis bersamaan bisa saling menimpa.</li>
      <li>Tidak ada aturan yang menjaga kolom selalu terisi atau sesuai tipe.</li>
      <li>Menambah, mengubah, dan menghapus data jadi rumit.</li>
    </ul>

    <p>
      Database menyediakan jawaban untuk keempat hal itu: indeks untuk
      pencarian, transaksi untuk penulisan bersamaan, skema untuk menjaga
      bentuk data, dan bahasa query untuk operasi yang lengkap.
    </p>

    <table>
      <caption>Berkas JSON dibanding database</caption>
      <thead>
        <tr>
          <th scope="col">Aspek</th>
          <th scope="col">Berkas JSON</th>
          <th scope="col">Database</th>
        </tr>
      </thead>
      <tbody>
        <tr><td>Pencarian</td><td>Baca semua berkas</td><td>Pakai indeks</td></tr>
        <tr><td>Penulisan bersamaan</td><td>Rawan menimpa</td><td>Ada locking</td></tr>
        <tr><td>Aturan data</td><td>Di tangan program</td><td>Di skema</td></tr>
        <tr><td>Cocok untuk</td><td>Belajar, data kecil</td><td>Aplikasi sungguhan</td></tr>
      </tbody>
    </table>

    <aside class="catatan">
      <strong>Mode cadangan tetap berguna</strong>
      Mode berkas JSON pada materi ini bukan pengganti database. Ia
      dipakai supaya semua contoh tetap bisa dijalankan di komputer
      yang belum menyiapkan MySQL.
    </aside>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> Mengenal PDO</h2>

    <p>
      PDO singkatan dari PHP Data Objects. Kelebihannya:
    </p>

    <ul>
      <li>Satu sintaks query untuk banyak jenis database.</li>
      <li>Prepared statement bawaan yang aman dari SQL injection.</li>
      <li>Dukungan error handler yang bisa diatur sendiri.</li>
      <li>Object Oriented API yang konsisten.</li>
    </ul>

    <table>
      <caption>Perbandingan ekstensi database</caption>
      <thead>
        <tr>
          <th scope="col">Ekstensi</th>
          <th scope="col">Catatan</th>
        </tr>
      </thead>
      <tbody>
        <tr><td><code>PDO</code></td><td>Standar baru, mendukung banyak database, punya prepared statement.</td></tr>
        <tr><td><code>mysqli</code></td><td>Khusus MySQL, lebih cepat di beberapa kasus, tapi prepared statement tetap tersedia.</td></tr>
        <tr><td><code>mysql_*</code></td><td>Sudah dihapus, jangan dipakai lagi.</td></tr>
      </tbody>
    </table>

    <aside class="tips">
      <strong>Pilih PDO</strong>
      Untuk kode baru, PDO adalah pilihan paling aman dan paling
      mudah dipindahkan antar database.
    </aside>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> Menyiapkan database</h2>

    <p>
      Siapkan database dan tabelnya lewat phpMyAdmin yang sudah
      disediakan XAMPP. Buka <code>http://localhost/phpmyadmin</code>,
      lalu jalankan SQL berikut.
    </p>

    <div class="kode">
      <div class="kode-judul">sql</div>
<pre><code>CREATE DATABASE IF NOT EXISTS kurikulum_php
    CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

USE kurikulum_php;

CREATE TABLE IF NOT EXISTS artikel (
    id       INT AUTO_INCREMENT PRIMARY KEY,
    judul    VARCHAR(150) NOT NULL,
    kategori VARCHAR(50)  NOT NULL,
    ringkas  TEXT         NULL,
    dibuat   DATETIME     NOT NULL DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

INSERT INTO artikel (judul, kategori, ringkas) VALUES
('Mengenal PDO', 'teknologi', 'PDO menyatukan banyak sistem database.'),
('Transaksi database', 'teknologi', 'Transaksi menjaga data tetap konsisten.'),
('Menyusun skema yang rapi', 'belajar', 'Skema yang rapi memudahkan perubahan.');</code></pre>
    </div>

    <p>
      Perhatikan tipe datanya. <code>VARCHAR(150)</code> membatasi
      panjang teks, <code>NOT NULL</code> melarang nilai kosong, dan
      <code>AUTO_INCREMENT</code> membuat nomor urut otomatis.
    </p>

    <aside class="catatan">
      <strong>Charset utf8mb4</strong>
      Pakai <code>utf8mb4</code> supaya semua jenis karakter, termasuk
      emoji, tersimpan dengan benar.
    </aside>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Membuka koneksi</h2>

    <div class="kode">
      <div class="kode-judul">koneksi.php</div>
<pre><code>&lt;?php
declare(strict_types=1);

function pdoKoneksi(): PDO
{
    $dsn = 'mysql:host=localhost;dbname=kurikulum_php;charset=utf8mb4';

    try {
        return new PDO($dsn, 'root', '', [
            PDO::ATTR_ERRMODE            =&gt; PDO::ERRMODE_EXCEPTION,
            PDO::ATTR_DEFAULT_FETCH_MODE =&gt; PDO::FETCH_ASSOC,
            PDO::ATTR_EMULATE_PREPARES   =&gt; false,
        ]);
    } catch (PDOException $e) {
        throw new RuntimeException('Koneksi database gagal', 0, $e);
    }
}</code></pre>
    </div>

    <table>
      <caption>Arti setiap opsi koneksi</caption>
      <thead>
        <tr>
          <th scope="col">Opsi</th>
          <th scope="col">Kegunaan</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td><code>ATTR_ERRMODE</code></td>
          <td>Menjadikan error database dilempar sebagai exception.</td>
        </tr>
        <tr>
          <td><code>ATTR_DEFAULT_FETCH_MODE</code></td>
          <td>Hasil query otomatis berbentuk array asosiatif.</td>
        </tr>
        <tr>
          <td><code>ATTR_EMULATE_PREPARES</code></td>
          <td>Menyuruh server benar-benar menyiapkan query, bukan disimulasikan.</td>
        </tr>
      </tbody>
    </table>

    <p>
      Kredensial sebaiknya tidak ditulis langsung di kode. Simpan di
      variabel lingkungan atau berkas konfigurasi di luar folder publik.
    </p>

    <div class="kode">
      <div class="kode-judul">koneksi-aman.php</div>
<pre><code>&lt;?php
$host   = getenv('DB_HOST') ?: 'localhost';
$namaDb = getenv('DB_NAME') ?: 'kurikulum_php';
$user   = getenv('DB_USER') ?: 'root';
$sandi   = getenv('DB_PASS') ?: '';

$dsn = sprintf('mysql:host=%s;dbname=%s;charset=utf8mb4', $host, $namaDb);</code></pre>
    </div>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Membaca data</h2>

    <p>
      Untuk mengambil semua baris, pakai <code>query()</code> dengan
      prepared statement.
    </p>

    <div class="kode">
      <div class="kode-judul">baca.php</div>
<pre><code>&lt;?php
$pdo = pdoKoneksi();

$stmt = $pdo-&gt;prepare(
    'SELECT id, judul, kategori FROM artikel WHERE kategori = :kategori ORDER BY id DESC'
);
$stmt-&gt;execute(['kategori' =&gt; 'teknologi']);

$baris = $stmt-&gt;fetchAll();

foreach ($baris as $barisArtikel) {
    echo $barisArtikel['judul'] . "\n";
}</code></pre>
    </div>

    <p>
      Untuk mengambil satu baris saja, gunakan
      <code>fetch()</code>. Kalau barisnya tidak ada, hasilnya
      <code>false</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">baca-satu.php</div>
<pre><code>&lt;?php
$stmt = $pdo-&gt;prepare('SELECT * FROM artikel WHERE id = :id');
$stmt-&gt;execute(['id' =&gt; $id]);

$artikel = $stmt-&gt;fetch();

if ($artikel === false) {
    echo 'Artikel tidak ditemukan';
    exit;
}

echo $artikel['judul'];</code></pre>
    </div>

    <table>
      <caption>Method pengambilan hasil</caption>
      <thead>
        <tr>
          <th scope="col">Method</th>
          <th scope="col">Hasil</th>
        </tr>
      </thead>
      <tbody>
        <tr><td><code>fetch()</code></td><td>Satu baris, atau <code>false</code> kalau tidak ada.</td></tr>
        <tr><td><code>fetchAll()</code></td><td>Larik berisi semua baris.</td></tr>
        <tr><td><code>fetchColumn()</code></td><td>Nilai satu kolom dari baris pertama.</td></tr>
      </tbody>
    </table>

    <aside class="peringatan">
      <strong>Jangan lupa cek hasilnya</strong>
      <code>fetch()</code> mengembalikan <code>false</code> saat tidak
      ada baris. Mengakses kunci dari <code>false</code> akan
      memunculkan galat.
    </aside>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> Menulis data</h2>

    <p>
      Untuk menambah data, gunakan <code>prepare()</code>,
      <code>execute()</code>, lalu ambil nomor baris baru dengan
      <code>lastInsertId()</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">tambah.php</div>
<pre><code>&lt;?php
$stmt = $pdo-&gt;prepare(
    'INSERT INTO artikel (judul, kategori, ringkas)
     VALUES (:judul, :kategori, :ringkas)'
);
$stmt-&gt;execute([
    'judul'    =&gt; $judul,
    'kategori' =&gt; $kategori,
    'ringkas'  =&gt; $ringkas,
]);

$idBaru = (int) $pdo-&gt;lastInsertId();</code></pre>
    </div>

    <p>
      Untuk mengubah dan menghapus, gunakan query dengan klausa
      <code>WHERE</code> yang selalu memakai parameter.
    </p>

    <div class="kode">
      <div class="kode-judul">ubah-hapus.php</div>
<pre><code>&lt;?php
// Mengubah
$stmt = $pdo-&gt;prepare('UPDATE artikel SET judul = :judul WHERE id = :id');
$stmt-&gt;execute(['judul' =&gt; $judulBaru, 'id' =&gt; $id]);
$jumlahDiubah = $stmt-&gt;rowCount();

// Menghapus
$stmt = $pdo-&gt;prepare('DELETE FROM artikel WHERE id = :id');
$stmt-&gt;execute(['id' =&gt; $id]);
$jumlahDihapus = $stmt-&gt;rowCount();</code></pre>
    </div>

    <aside class="catatan">
      <strong>rowCount memberi informasi</strong>
      Kalau <code>rowCount()</code> mengembalikan nol, berarti tidak
      ada baris yang cocok dengan id tersebut. Ini berguna untuk
      menampilkan pesan "data tidak ditemukan".
    </aside>
  </section>

  <!-- ===================== BAGIAN 7 ===================== -->
  <section class="bagian" id="bagian-7">
    <h2><span class="nomor">7</span> Transaksi</h2>

    <p>
      Transaksi mengelompokkan beberapa operasi menjadi satu kesatuan.
      Kalau salah satu operasi gagal, semua perubahan dibatalkan.
    </p>

    <div class="kode">
      <div class="kode-judul">transaksi.php</div>
<pre><code>&lt;?php
$pdo-&gt;beginTransaction();

try {
    $stmt = $pdo-&gt;prepare(
        'INSERT INTO artikel (judul, kategori) VALUES (:judul, :kategori)'
    );
    $stmt-&gt;execute(['judul' =&gt; $judul, 'kategori' =&gt; $kategori]);

    $stmt = $pdo-&gt;prepare(
        'INSERT INTO log_aktivitas (pesan) VALUES (:pesan)'
    );
    $stmt-&gt;execute(['pesan' =&gt; 'Artikel baru dibuat: ' . $judul]);

    $pdo-&gt;commit();
} catch (Throwable $e) {
    $pdo-&gt;rollBack();
    throw $e;
}</code></pre>
    </div>

    <p>
      Contoh paling nyata: memindahkan uang dari satu rekening ke
      rekening lain. Kalau hanya sisi pengurang yang berhasil,
      uangnya hilang.
    </p>

    <div class="kode">
      <div class="kode-judul">transfer.php</div>
<pre><code>&lt;?php
$pdo-&gt;beginTransaction();

try {
    $stmt = $pdo-&gt;prepare('UPDATE rekening SET saldo = saldo - :nominal WHERE id = :dari');
    $stmt-&gt;execute(['nominal' =&gt; $nominal, 'dari' =&gt; $dari]);

    if ($stmt-&gt;rowCount() === 0) {
        throw new RuntimeException('Saldo tidak cukup');
    }

    $stmt = $pdo-&gt;prepare('UPDATE rekening SET saldo = saldo + :nominal WHERE id = :ke');
    $stmt-&gt;execute(['nominal' =&gt; $nominal, 'ke' =&gt; $ke]);

    $pdo-&gt;commit();
} catch (Throwable $e) {
    $pdo-&gt;rollBack();
    echo $e-&gt;getMessage();
}</code></pre>
    </div>

    <aside class="tips">
      <strong>Tutup transaksi dengan benar</strong>
      Kalau exception terjadi sebelum <code>commit()</code>, transaksi
      menggantung. Karena itu selalu letakkan <code>rollBack()</code>
      di blok catch.
    </aside>
  </section>

  <!-- ===================== BAGIAN 8 ===================== -->
  <section class="bagian" id="bagian-8">
    <h2><span class="nomor">8</span> Mode cadangan tanpa MySQL</h2>

    <p>
      Supaya materi ini tetap bisa dijalankan di komputer yang belum
      punya MySQL, tersedia mode cadangan yang menyimpan data di
      berkas JSON. Fungsi yang dipakai punya nama yang sama dengan
      versi database, jadi contoh kodenya hampir sama.
    </p>

    <div class="kode">
      <div class="kode-judul">cadangan.php</div>
<pre><code>&lt;?php
function artikelAmbil(?string $kategori = null): array
{
    $jalur = __DIR__ . '/data/artikel.json';
    $isi   = is_file($jalur) ? file_get_contents($jalur) : '[]';
    $data  = json_decode($isi, true) ?: [];

    if ($kategori === null) {
        return $data;
    }

    return array_values(array_filter($data, function ($artikel) use ($kategori) {
        return ($artikel['kategori'] ?? '') === $kategori;
    }));
}

function artikelTambah(array $artikel): int
{
    $jalur = __DIR__ . '/data/artikel.json';
    $isi   = is_file($jalur) ? file_get_contents($jalur) : '[]';
    $data  = json_decode($isi, true) ?: [];

    $artikel['id']     = $data === [] ? 1 : max(array_column($data, 'id')) + 1;
    $artikel['dibuat'] = date('Y-m-d H:i:s');
    $data[]            = $artikel;

    file_put_contents($jalur, json_encode($data, JSON_PRETTY_PRINT | JSON_UNESCAPED_UNICODE));

    return (int) $artikel['id'];
}</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Coba query-nya</p>
<?php
      $folderData = __DIR__ . '/data';
      $jalurData  = $folderData . '/artikel.json';

      if (!is_dir($folderData)) {
          mkdir($folderData, 0775, true);
      }

      $pdo = null;
      $pesanKoneksi = '';
      $galatKoneksi  = '';

      try {
          $dsn = 'mysql:host=localhost;dbname=kurikulum_php;charset=utf8mb4';
          $pdo = new PDO($dsn, 'root', '', [
              PDO::ATTR_ERRMODE            => PDO::ERRMODE_EXCEPTION,
              PDO::ATTR_DEFAULT_FETCH_MODE => PDO::FETCH_ASSOC,
          ]);
          $pesanKoneksi = 'Terhubung ke MySQL kurikulum_php';
      } catch (Throwable $e) {
          $galatKoneksi  = $e->getMessage();
          $pesanKoneksi = 'MySQL tidak tersedia, memakai mode berkas JSON';
      }

      $mode = $_GET['mode'] ?? 'auto';
      $pakaiMysql = $pdo !== null && $mode !== 'cadangan';

      if ($pakaiMysql) {
          try {
              $pdo->exec(
                  'CREATE TABLE IF NOT EXISTS artikel (
                      id       INT AUTO_INCREMENT PRIMARY KEY,
                      judul    VARCHAR(150) NOT NULL,
                      kategori VARCHAR(50)  NOT NULL,
                      ringkas  TEXT NULL,
                      dibuat   DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
                  ) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4'
              );
              $jumlah = (int) $pdo->query('SELECT COUNT(*) FROM artikel')->fetchColumn();
              if ($jumlah === 0) {
                  $stmt = $pdo->prepare(
                      'INSERT INTO artikel (judul, kategori, ringkas) VALUES (:judul, :kategori, :ringkas)'
                  );
                  $contoh = [
                      ['judul' => 'Mengenal PDO', 'kategori' => 'teknologi', 'ringkas' => 'PDO menyatukan banyak sistem database.'],
                      ['judul' => 'Transaksi database', 'kategori' => 'teknologi', 'ringkas' => 'Transaksi menjaga data tetap konsisten.'],
                      ['judul' => 'Menyusun skema yang rapi', 'kategori' => 'belajar', 'ringkas' => 'Skema yang rapi memudahkan perubahan.'],
                  ];
                  foreach ($contoh as $baris) {
                      $stmt->execute($baris);
                  }
              }
          } catch (Throwable $e) {
              $galatKoneksi  = $e->getMessage();
              $pakaiMysql    = false;
              $pesanKoneksi  = 'Gagal menyiapkan tabel, memakai mode berkas JSON';
          }
      }

      $daftarArtikel = [];

      if ($pakaiMysql && $pdo instanceof PDO) {
          $stmt = $pdo->query('SELECT id, judul, kategori, ringkas FROM artikel ORDER BY id DESC');
          $daftarArtikel = $stmt->fetchAll();
      } else {
          $isi  = is_file($jalurData) ? (string) file_get_contents($jalurData) : '[]';
          $data = json_decode($isi, true);
          $daftarArtikel = is_array($data) ? $data : [];
      }
?>
      <p>
        <span class="status-koneksi <?= $pakaiMysql ? 'status-aktif' : 'status-nonaktif' ?>">
          <span class="titik-status"></span>
          <?= htmlspecialchars($pesanKoneksi, ENT_QUOTES, 'UTF-8') ?>
        </span>
      </p>

<?php if ($galatKoneksi !== ''): ?>
      <p class="catatan">
        <strong>Catatan:</strong>
        <?= htmlspecialchars($galatKoneksi, ENT_QUOTES, 'UTF-8') ?>
      </p>
<?php endif; ?>

      <p>
        <a class="tombol" href="?mode=mysql">Pakai MySQL</a>
        <a class="tombol" href="?mode=cadangan">Mode cadangan (tanpa MySQL)</a>
      </p>

      <table>
        <caption>Isi tabel artikel</caption>
        <thead>
          <tr>
            <th scope="col">Id</th>
            <th scope="col">Judul</th>
            <th scope="col">Kategori</th>
            <th scope="col">Ringkasan</th>
          </tr>
        </thead>
        <tbody>
<?php if ($daftarArtikel === []): ?>
          <tr><td colspan="4">Belum ada data.</td></tr>
<?php else: ?>
<?php foreach ($daftarArtikel as $artikel): ?>
          <tr>
            <td><?= (int) ($artikel['id'] ?? 0) ?></td>
            <td><?= htmlspecialchars((string) ($artikel['judul'] ?? ''), ENT_QUOTES, 'UTF-8') ?></td>
            <td><?= htmlspecialchars((string) ($artikel['kategori'] ?? ''), ENT_QUOTES, 'UTF-8') ?></td>
            <td><?= htmlspecialchars((string) ($artikel['ringkas'] ?? ''), ENT_QUOTES, 'UTF-8') ?></td>
          </tr>
<?php endforeach; ?>
<?php endif; ?>
        </tbody>
      </table>
    </div>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Simpan di folder terpisah, misalnya
      <code>PHP/latihan-17/</code>.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat fungsi <code>pdoKoneksi(): PDO</code> dengan pengaturan
        error mode exception dan fetch mode assoc.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat tabel <code>produk</code> di MySQL lengkap dengan data
        contoh, lalu tulis program untuk menampilkan semua produk.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Tulis program yang menambahkan satu produk baru memakai
        prepared statement, lalu tampilkan nomor id yang dibuat.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Tulis program yang mengubah harga produk berdasarkan id, dan
        menampilkan pesan kalau produknya tidak ditemukan.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Tulis program yang menghapus produk berdasarkan id memakai
        <code>rowCount()</code> untuk memeriksa hasilnya.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Bangun fungsi <code>transferSaldo</code> memakai transaksi
        yang memindahkan nominal antar rekening, dan menolak transaksi
        kalau saldonya kurang atau rekening tujuan tidak ada.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="16_validasi.php">Materi 16: Validasi Input</a>
    <a href="18_rest_api.php">Materi 18: REST API &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Materi 17 &middot; Database dengan PDO &middot; Kurikulum PHP
  </div>
</footer>

</body>
</html>
