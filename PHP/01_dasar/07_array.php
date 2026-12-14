<?php
declare(strict_types=1);
header('Content-Type: text/html; charset=utf-8');
/*
  =============================================================================
  MATERI 07 - ARRAY
  =============================================================================

  PRASYARAT : materi 06 (fungsi)
  ESTIMASI  : 45 menit
  FILE      : 01_dasar/07_array.php

  PETA BAGIAN:
    1. Array indeks dan array asosiatif
    2. Menambah, mengubah, dan menghapus elemen
    3. Menelusuri array dengan foreach
    4. Fungsi bawaan array yang sering dipakai
    5. Pencarian, filter, dan pemetaan
    6. Array dua dimensi dan pengelompokan nilai
    +  Latihan

  CATATAN:
    Array di PHP bisa menyimpan nilai dengan kunci angka maupun kunci
    teks. Karena itu satu variabel bisa punya dua bentuk berbeda, dan
    kesalahan paling sering muncul saat mencampur keduanya tanpa
    sengaja.
  =============================================================================
*/
?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Materi 07 &mdash; Array</title>
  <meta name="description" content="Materi PHP 07: array indeks dan asosiatif, menambah dan menghapus elemen, foreach, fungsi bawaan array, pencarian, filter, pemetaan, dan array dua dimensi.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP &middot; 01_dasar &middot; Materi 07</p>
    <h1>Array</h1>
    <p class="ringkas">
      Array adalah satu variabel yang menampung banyak nilai sekaligus.
      Materi ini membahas array berindeks dan array asosiatif, cara
      menambah serta menghapus elemen, penelusuran dengan
      <code>foreach</code>, kumpulan fungsi bawaan array, sampai
      array dua dimensi.
    </p>
    <ul class="meta">
      <li>Level: pemula</li>
      <li>Estimasi: 45 menit</li>
      <li>Prasyarat: materi 06</li>
      <li>Butuh: PHP 8 + browser</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">Array indeks dan array asosiatif</a></li>
      <li><a href="#bagian-2">Menambah dan menghapus elemen</a></li>
      <li><a href="#bagian-3">Menelusuri array dengan foreach</a></li>
      <li><a href="#bagian-4">Fungsi bawaan array</a></li>
      <li><a href="#bagian-5">Pencarian, filter, dan pemetaan</a></li>
      <li><a href="#bagian-6">Array dua dimensi</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Membuat array berindeks dan array asosiatif, serta membaca elemennya.</li>
      <li>Menambah, mengubah, dan menghapus elemen array dengan aman.</li>
      <li>Menelusuri isi array memakai <code>foreach</code> beserta kuncinya.</li>
      <li>Memakai fungsi bawaan array untuk menghitung dan menggabungkan data.</li>
      <li>Mencari, menyaring, dan memetakan nilai dengan <code>in_array()</code>, <code>array_filter()</code>, dan <code>array_map()</code>.</li>
      <li>Menyusun array dua dimensi untuk data bertingkat.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> Array indeks dan array asosiatif</h2>

    <p>
      Variabel biasa hanya menyimpan satu nilai. Array menyimpan
      banyak nilai dalam satu variabel, dan setiap nilai punya kunci
      supaya bisa diambil kembali.
    </p>

    <div class="kode">
      <div class="kode-judul">array-indeks.php</div>
<pre><code>&lt;?php
$buah = ['Apel', 'Pisang', 'Jeruk'];

echo $buah[0];   // Apel
echo $buah[1];   // Pisang
echo $buah[2];   // Jeruk</code></pre>
    </div>

    <p>
      Bentuk penulisan singkat <code>[]</code> disebut sintaks
      singkat. Bentuk lama <code>array()</code> masih berfungsi dan
      hasilnya sama persis.
    </p>

    <div class="kode">
      <div class="kode-judul">array-asosiatif.php</div>
<pre><code>&lt;?php
$harga = [
    'Apel'  =&gt; 12000,
    'Pisang' =&gt; 8000,
    'Jeruk' =&gt; 15000,
];

echo $harga['Apel'];   // 12000</code></pre>
    </div>

    <table>
      <caption>Perbandingan dua jenis array</caption>
      <thead>
        <tr>
          <th scope="col">Aspek</th>
          <th scope="col">Array indeks</th>
          <th scope="col">Array asosiatif</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td>Kunci</td>
          <td>Nomor urut mulai dari nol</td>
          <td>Teks yang kamu tentukan sendiri</td>
        </tr>
        <tr>
          <td>Contoh</td>
          <td><code>$a[0]</code></td>
          <td><code>$a['nama']</code></td>
        </tr>
        <tr>
          <td>Urutan</td>
          <td>Selalu berurutan</td>
          <td>Mengikuti urutan penulisan</td>
        </tr>
        <tr>
          <td>Cocok untuk</td>
          <td>Daftar, antrean, hasil perhitungan</td>
          <td>Data punya nama kolom</td>
        </tr>
      </tbody>
    </table>

    <div class="demo">
      <p class="demo-label">Dua bentuk array dalam satu program</p>
<?php
      $buah = ['Apel', 'Pisang', 'Jeruk'];
      $harga = [
          'Apel'   => 12000,
          'Pisang' => 8000,
          'Jeruk'  => 15000,
      ];

      echo '<table style="margin-bottom:0"><caption>Daftar buah dan harganya</caption>';
      echo '<thead><tr><th scope="col">No</th><th scope="col">Buah</th><th scope="col">Harga</th></tr></thead><tbody>';
      foreach ($buah as $no => $namaBuah) {
          echo '<tr>';
          echo '<td>' . (int) $no . '</td>';
          echo '<td>' . htmlspecialchars($namaBuah, ENT_QUOTES, 'UTF-8') . '</td>';
          echo '<td>Rp ' . (int) $harga[$namaBuah] . '</td>';
          echo '</tr>';
      }
      echo '</tbody></table>';
?>
    </div>

    <h3>Mengakses elemen yang tidak ada</h3>
    <p>
      Mengambil kunci yang tidak ada akan memunculkan peringatan
      <em>Undefined array key</em> dan menghasilkan <code>null</code>.
      Selalu periksa dulu dengan <code>isset()</code> atau
      <code>array_key_exists()</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">cek-kunci.php</div>
<pre><code>&lt;?php
$harga = ['Apel' =&gt; 12000];

if (isset($harga['Apel'])) {
    echo $harga['Apel'];
}

if (!isset($harga['Mangga'])) {
    echo 'Mangga tidak ada di daftar';
}</code></pre>
    </div>

    <aside class="catatan">
      <strong>Angka dan teks adalah kunci yang berbeda</strong>
      Kunci <code>0</code> dan kunci <code>'0'</code> dianggap sama
      oleh PHP. Tapi kunci <code>'0'</code> dan kunci <code>'nama'`
      jelas berbeda. Mulai PHP 8, <code>isset()</code> mengembalikan
      <code>false</code> kalau nilainya <code>null</code>, sedangkan
      <code>array_key_exists()</code> tetap <code>true</code>.
    </aside>

    <aside class="peringatan">
      <strong>Kunci yang sama akan ditimpa</strong>
      Kalau menulis kunci yang sama dua kali dalam satu array, nilai
      kedua menggantikan nilai pertama dan tidak muncul galat.
    </aside>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> Menambah, mengubah, dan menghapus elemen</h2>

    <p>
      Elemen array bisa ditambah kapan saja, tidak harus ditulis
      seluruhnya di awal. Nilai baru cukup dimasukkan lewat tanda
      kurung siku.
    </p>

    <div class="kode">
      <div class="kode-judul">tambah.php</div>
<pre><code>&lt;?php
$buah = ['Apel', 'Pisang'];

$buah[] = 'Jeruk';                 // menambah di akhir
$buah[5] = 'Mangga';               // menambah pada indeks tertentu

$buah[0] = 'Apel Hijau';           // mengubah isi indeks 0</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Menambah dan mengubah elemen</p>
<?php
      $buah = ['Apel', 'Pisang'];

      $buah[] = 'Jeruk';
      $buah[5] = 'Mangga';
      $buah[0] = 'Apel Hijau';

      echo '<p style="margin:.2rem 0">Jumlah elemen: <strong>' . (int) count($buah) . '</strong></p>';
      echo '<p style="margin:.2rem 0">Isi array: <code>'
           . htmlspecialchars(implode(', ', $buah), ENT_QUOTES, 'UTF-8') . '</code></p>';
      echo '<p style="margin:0">Perhatikan indeks 3 dan 4 kosong setelah penambahan pada indeks 5.</p>';
?>
    </div>

    <h3>Menghapus elemen</h3>
    <p>
      Untuk menghapus elemen ada dua jalan. <code>unset()</code>
      menghapus elemen pada kunci tertentu dan menyisakan celah
      pada indeks angka. <code>array_splice()</code> menghapus lalu
      menyusun ulang indeks supaya rapat kembali.
    </p>

    <div class="kode">
      <div class="kode-judul">hapus.php</div>
<pre><code>&lt;?php
$buah = ['Apel', 'Pisang', 'Jeruk', 'Mangga'];

unset($buah[1]);                  // tombol indeks 1
// hasil: [0 =&gt; Apel, 2 =&gt; Jeruk, 3 =&gt; Mangga]

array_splice($buah, 1, 1);        // hapus 1 elemen mulai indeks 1
// hasil: [0 =&gt; Apel, 1 =&gt; Jeruk, 2 =&gt; Mangga]</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Perbedaan unset dan array_splice</p>
<?php
      $asal = ['Apel', 'Pisang', 'Jeruk', 'Mangga'];

      $tanpaUnset = $asal;
      unset($tanpaUnset[1]);

      $tanpaSplice = $asal;
      array_splice($tanpaSplice, 1, 1);

      echo '<table style="margin-bottom:0"><caption>Hasil penghapusan</caption>';
      echo '<thead><tr><th scope="col">Cara</th><th scope="col">Isi array</th><th scope="col">Jumlah</th></tr></thead><tbody>';
      echo '<tr><td><code>unset()</code></td><td><code>'
           . htmlspecialchars(json_encode($tanpaUnset), ENT_QUOTES, 'UTF-8')
           . '</code></td><td>' . (int) count($tanpaUnset) . '</td></tr>';
      echo '<tr><td><code>array_splice()</code></td><td><code>'
           . htmlspecialchars(json_encode($tanpaSplice), ENT_QUOTES, 'UTF-8')
           . '</code></td><td>' . (int) count($tanpaSplice) . '</td></tr>';
      echo '</tbody></table>';
?>
    </div>

    <aside class="tips">
      <strong>Gunakan array_push untuk menambah beberapa elemen sekaligus</strong>
      <code>$buah[] = 'Jeruk';</code> menambah satu elemen.
      <code>array_push($buah, 'Jeruk', 'Mangga');</code> menambah beberapa
      elemen sekaligus.
    </aside>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> Menelusuri array dengan foreach</h2>

    <p>
      <code>foreach</code> berguna untuk membaca isi array satu per
      satu. Pada array asosiatif, bentuk kedua <code>foreach</code>
      ikut membawa kuncinya.
    </p>

    <div class="kode">
      <div class="kode-judul">foreach.php</div>
<pre><code>&lt;?php
$buah = ['Apel', 'Pisang', 'Jeruk'];

foreach ($buah as $nama) {
    echo $nama . PHP_EOL;
}

$harga = ['Apel' =&gt; 12000, 'Pisang' =&gt; 8000];

foreach ($harga as $nama =&gt; $hargaSatuan) {
    echo $nama . ' = ' . $hargaSatuan . PHP_EOL;
}</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Menelusuri dua jenis array</p>
<?php
      $buah = ['Apel', 'Pisang', 'Jeruk'];
      $harga = [
          'Apel'   => 12000,
          'Pisang' => 8000,
          'Jeruk'  => 15000,
      ];

      echo '<p style="margin:.2rem 0">Buah tersedia:</p>';
      foreach ($buah as $nama) {
          echo '<p style="margin:.1rem 0">&bull; ' . htmlspecialchars($nama, ENT_QUOTES, 'UTF-8') . '</p>';
      }

      echo '<p style="margin:.6rem 0 .2rem 0">Harga satuan:</p>';
      foreach ($harga as $nama => $nilai) {
          echo '<p style="margin:.1rem 0">&bull; '
               . htmlspecialchars($nama, ENT_QUOTES, 'UTF-8')
               . ' &rarr; Rp ' . (int) $nilai . '</p>';
      }
?>
    </div>

    <h3>Menyusun ulang nomor urut</h3>
    <p>
      Setelah elemen dihapus, nomor urutnya menjadi bolong. Kalau
      nomor urut penting, <code>array_values()</code> membuat array
      baru dengan indeks mulai dari nol dan berurutan.
    </p>

    <div class="kode">
      <div class="kode-judul">array-values.php</div>
<pre><code>&lt;?php
$buah = ['Apel', 'Pisang', 'Jeruk'];
unset($buah[1]);

$rapih = array_values($buah);
// $rapih: [0 =&gt; Apel, 1 =&gt; Jeruk]</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Nomor urut sebelum dan sesudah dirapikan</p>
<?php
      $buah = ['Apel', 'Pisang', 'Jeruk'];
      unset($buah[1]);

      echo '<p style="margin:.2rem 0">Sebelum dirapikan: <code>'
           . htmlspecialchars(json_encode($buah), ENT_QUOTES, 'UTF-8') . '</code></p>';
      echo '<p style="margin:0">Sesudah dirapikan: <code>'
           . htmlspecialchars(json_encode(array_values($buah)), ENT_QUOTES, 'UTF-8') . '</code></p>';
?>
    </div>

    <aside class="peringatan">
      <strong>Ubah array saat penelusuran bisa membuat hasil aneh</strong>
      Kalau menambah elemen di dalam <code>foreach</code>, PHP bisa
      menelusuri elemen yang baru ditambahkan juga. Kalau memang
      perlu, simpan dulu elemen yang mau dihapus ke array terpisah,
      lalu hapus setelah penelusuran selesai.
    </aside>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Fungsi bawaan array</h2>

    <p>
      PHP punya banyak fungsi bawaan untuk mengolah array tanpa
      menulis perulangan sendiri. Fungsi yang paling sering dipakai
      ada di tabel berikut.
    </p>

    <table>
      <caption>Fungsi array yang sering dipakai</caption>
      <thead>
        <tr>
          <th scope="col">Fungsi</th>
          <th scope="col">Gunanya</th>
          <th scope="col">Contoh</th>
        </tr>
      </thead>
      <tbody>
        <tr><td><code>count()</code></td><td>Jumlah elemen array.</td><td><code>count($a)</code></td></tr>
        <tr><td><code>array_sum()</code></td><td>Jumlah seluruh nilai angka.</td><td><code>array_sum($a)</code></td></tr>
        <tr><td><code>array_keys()</code></td><td>Daftar semua kunci.</td><td><code>array_keys($a)</code></td></tr>
        <tr><td><code>array_values()</code></td><td>Daftar semua nilai.</td><td><code>array_values($a)</code></td></tr>
        <tr><td><code>in_array()</code></td><td>Apakah nilai ada di dalam array.</td><td><code>in_array('a', $a)</code></td></tr>
        <tr><td><code>array_search()</code></td><td>Kunci dari sebuah nilai.</td><td><code>array_search('a', $a)</code></td></tr>
        <tr><td><code>array_merge()</code></td><td>Gabungkan dua array.</td><td><code>array_merge($a, $b)</code></td></tr>
        <tr><td><code>array_slice()</code></td><td>Ambil sebagian array.</td><td><code>array_slice($a, 0, 2)</code></td></tr>
        <tr><td><code>array_reverse()</code></td><td>Balik urutan array.</td><td><code>array_reverse($a)</code></td></tr>
        <tr><td><code>array_unique()</code></td><td>Buang nilai yang sama.</td><td><code>array_unique($a)</code></td></tr>
        <tr><td><code>sort()</code></td><td>Urutkan nilai secara menaik.</td><td><code>sort($a)</code></td></tr>
        <tr><td><code>rsort()</code></td><td>Urutkan nilai secara menurun.</td><td><code>rsort($a)</code></td></tr>
        <tr><td><code>implode()</code></td><td>Gabungkan elemen jadi satu teks.</td><td><code>implode(', ', $a)</code></td></tr>
      </tbody>
    </table>

    <div class="demo">
      <p class="demo-label">Menerapkan beberapa fungsi array</p>
<?php
      $angka = [12, 5, 9, 5, 20, 12];

      $unik = array_values(array_unique($angka));
      $urut  = $angka;
      sort($urut);

      echo '<table style="margin-bottom:0"><caption>Hasil pemrosesan array</caption>';
      echo '<thead><tr><th scope="col">Operasi</th><th scope="col">Hasil</th></tr></thead><tbody>';
      echo '<tr><td><code>count()</code></td><td>' . (int) count($angka) . ' elemen</td></tr>';
      echo '<tr><td><code>array_sum()</code></td><td>' . (int) array_sum($angka) . '</td></tr>';
      echo '<tr><td><code>array_unique()</code></td><td><code>'
           . htmlspecialchars(implode(', ', $unik), ENT_QUOTES, 'UTF-8') . '</code></td></tr>';
      echo '<tr><td><code>sort()</code></td><td><code>'
           . htmlspecialchars(implode(', ', $urut), ENT_QUOTES, 'UTF-8') . '</code></td></tr>';
      echo '<tr><td><code>array_reverse()</code></td><td><code>'
           . htmlspecialchars(implode(', ', array_reverse($angka)), ENT_QUOTES, 'UTF-8') . '</code></td></tr>';
      echo '<tr><td><code>implode()</code></td><td><code>'
           . htmlspecialchars(implode(' - ', $angka), ENT_QUOTES, 'UTF-8') . '</code></td></tr>';
      echo '</tbody></table>';
?>
    </div>

    <h3>Menggabungkan dan mengambil sebagian</h3>
    <div class="kode">
      <div class="kode-judul">merge-slice.php</div>
<pre><code>&lt;?php
$a = ['Apel', 'Pisang'];
$b = ['Jeruk', 'Mangga'];

$gabung = array_merge($a, $b);
// [Apel, Pisang, Jeruk, Mangga]

$sebagian = array_slice($gabung, 1, 2);
// [Pisang, Jeruk]</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Menggabungkan dan mengambil sebagian array</p>
<?php
      $a = ['Apel', 'Pisang'];
      $b = ['Jeruk', 'Mangga'];

      $gabung    = array_merge($a, $b);
      $sebagian  = array_slice($gabung, 1, 2);
      $terbalik  = array_reverse($gabung);

      echo '<p style="margin:.2rem 0">Gabungan: <code>'
           . htmlspecialchars(implode(', ', $gabung), ENT_QUOTES, 'UTF-8') . '</code></p>';
      echo '<p style="margin:.2rem 0">Dua elemen dari indeks 1: <code>'
           . htmlspecialchars(implode(', ', $sebagian), ENT_QUOTES, 'UTF-8') . '</code></p>';
      echo '<p style="margin:0">Terbalik: <code>'
           . htmlspecialchars(implode(', ', $terbalik), ENT_QUOTES, 'UTF-8') . '</code></p>';
?>
    </div>

    <aside class="catatan">
      <strong><code>sort()</code> mengubah array aslinya</strong>
      Fungsi <code>sort()</code>, <code>rsort()</code>, dan
      <code>shuffle()</code> mengubah array yang menjadi argumennya.
      Kalau array itu masih dipakai di tempat lain, salin dulu dengan
      <code>$salinan = $asli;</code>.
    </aside>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Pencarian, filter, dan pemetaan</h2>

    <p>
      Tiga fungsi ini sering dipakai bersama dan mengubah cara kita
      mengolah sekumpulan data: <code>in_array()</code> untuk mencari,
      <code>array_filter()</code> untuk menyaring, dan
      <code>array_map()</code> untuk memetakan nilai baru.
    </p>

    <div class="kode">
      <div class="kode-judul">cari-filter-peta.php</div>
<pre><code>&lt;?php
$harga = [12000, 8000, 15000, 25000, 7000];

$ada = in_array(15000, $harga);                 // true

$murah = array_filter($harga, fn ($h) =&gt; $h &lt; 10000);

$diskon = array_map(fn ($h) =&gt; $h - 1000, $harga);</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Cari, saring, dan petakan</p>
<?php
      $harga = [12000, 8000, 15000, 25000, 7000];

      $ada   = in_array(15000, $harga);
      $murah = array_values(array_filter($harga, fn (int $h): bool => $h < 10000));
      $diskon = array_map(fn (int $h): int => $h - 1000, $harga);

      echo '<table style="margin-bottom:0"><caption>Hasil tiga operasi</caption>';
      echo '<thead><tr><th scope="col">Operasi</th><th scope="col">Hasil</th></tr></thead><tbody>';
      echo '<tr><td><code>in_array(15000, ...)</code></td><td>'
           . ($ada ? 'ditemukan' : 'tidak ditemukan') . '</td></tr>';
      echo '<tr><td><code>array_filter()</code></td><td><code>'
           . htmlspecialchars(implode(', ', $murah), ENT_QUOTES, 'UTF-8') . '</code></td></tr>';
      echo '<tr><td><code>array_map()</code></td><td><code>'
           . htmlspecialchars(implode(', ', $diskon), ENT_QUOTES, 'UTF-8') . '</code></td></tr>';
      echo '</tbody></table>';
?>
    </div>

    <h3>Memakai kunci sebagai sumber Closure</h3>
    <p>
      <code>array_filter()</code> menerima Closure yang menerima dua
      parameter: nilai dan kuncinya. Ini berguna saat penyaringan
      bergantung pada kunci, bukan pada nilainya.
    </p>

    <div class="kode">
      <div class="kode-judul">filter-dengan-kunci.php</div>
<pre><code>&lt;?php
$data = [
    'nama'    =&gt; 'Andi',
    'umur'    =&gt; 20,
    'kota'    =&gt; 'Bandung',
];

$yangPunyaUmur = array_filter(
    $data,
    fn ($nilai, $kunci) =&gt; $kunci === 'umur'
);</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Penyaringan berdasarkan kunci</p>
<?php
      $data = [
          'nama' => 'Andi',
          'umur' => 20,
          'kota' => 'Bandung',
      ];

      $yangPunyaUmur = array_filter(
          $data,
          fn ($nilai, $kunci): bool => $kunci === 'umur'
      );

      echo '<p style="margin:.2rem 0">Data awal: <code>'
           . htmlspecialchars(json_encode($data), ENT_QUOTES, 'UTF-8') . '</code></p>';
      echo '<p style="margin:0">Hasil penyaringan: <code>'
           . htmlspecialchars(json_encode($yangPunyaUmur), ENT_QUOTES, 'UTF-8') . '</code></p>';
?>
    </div>

    <aside class="peringatan">
      <strong><code>in_array()</code> membandingkan longgar secara bawaan</strong>
      Dengan <code>in_array('1abc', [1])</code> hasilnya <code>true</code>
      karena perbandingan dianggap longgar. Tambahkan parameter ketiga
      <code>true</code> supaya pencocokan tipe juga dianggap: <code>in_array('1abc', [1], true)</code>.
    </aside>

    <aside class="tips">
      <strong>Urutkan data dengan <code>usort()</code></strong>
      <code>usort()</code> mengurutkan ulang array berdasarkan hasil
      perbandingan yang kamu berikan. Contohnya
      <code>usort($produk, fn ($a, $b) =&gt; $a['harga'] &lt;=&gt; $b['harga']);</code>
      mengurutkan dari harga termurah.
    </aside>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> Array dua dimensi</h2>

    <p>
      Array dua dimensi adalah array yang isinya berupa array lagi.
      Bentuk ini dipakai untuk menyimpan data bertingkat, misalnya
      daftar produk yang tiap produk punya beberapa atribut.
    </p>

    <div class="kode">
      <div class="kode-judul">dua-dimensi.php</div>
<pre><code>&lt;?php
$produk = [
    [
        'nama'  =&gt; 'Kopi',
        'harga' =&gt; 15000,
    ],
    [
        'nama'  =&gt; 'Teh',
        'harga' =&gt; 8000,
    ],
];

echo $produk[0]['nama'];   // Kopi</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Menampilkan data dari array dua dimensi</p>
<?php
      $produk = [
          ['nama' => 'Kopi', 'harga' => 15000, 'stok' => 12],
          ['nama' => 'Teh',  'harga' => 8000,  'stok' => 30],
          ['nama' => 'Susu', 'harga' => 12000, 'stok' => 8],
      ];

      echo '<table style="margin-bottom:0"><caption>Daftar produk</caption>';
      echo '<thead><tr><th scope="col">Produk</th><th scope="col">Harga</th><th scope="col">Stok</th><th scope="col">Nilai stok</th></tr></thead><tbody>';
      foreach ($produk as $baris) {
          echo '<tr>';
          echo '<td>' . htmlspecialchars($baris['nama'], ENT_QUOTES, 'UTF-8') . '</td>';
          echo '<td>Rp ' . (int) $baris['harga'] . '</td>';
          echo '<td>' . (int) $baris['stok'] . '</td>';
          echo '<td>Rp ' . (int) ($baris['harga'] * $baris['stok']) . '</td>';
          echo '</tr>';
      }
      echo '</tbody></table>';
?>
    </div>

    <h3>Mencari satu baris tertentu</h3>
    <p>
      Untuk mencari baris yang memenuhi syarat, gunakan
      <code>array_filter()</code> lalu ambil baris pertama dari
      hasilnya dengan <code>array_values()[0]</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">cari-baris.php</div>
<pre><code>&lt;?php
$produk = [
    ['nama' =&gt; 'Kopi', 'harga' =&gt; 15000],
    ['nama' =&gt; 'Teh',  'harga' =&gt; 8000],
];

$cocok = array_values(array_filter(
    $produk,
    fn ($p) =&gt; $p['nama'] === 'Teh'
));

if ($cocok !== []) {
    echo $cocok[0]['harga'];
}</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Mencari produk dengan stok paling sedikit</p>
<?php
      $produk = [
          ['nama' => 'Kopi', 'harga' => 15000, 'stok' => 12],
          ['nama' => 'Teh',  'harga' => 8000,  'stok' => 30],
          ['nama' => 'Susu', 'harga' => 12000, 'stok' => 8],
      ];

      $cocok = array_values(array_filter(
          $produk,
          fn (array $p): bool => $p['stok'] <= 12
      ));

      echo '<p style="margin:.2rem 0">Produk dengan stok paling banyak: <strong>'
           . htmlspecialchars($cocok[0]['nama'], ENT_QUOTES, 'UTF-8') . '</strong></p>';
      echo '<p style="margin:.2rem 0">Jumlah produk yang cocok: <strong>'
           . (int) count($cocok) . '</strong></p>';
      echo '<p style="margin:0">Stok produk tersebut: <strong>'
           . (int) $cocok[0]['stok'] . '</strong></p>';
?>
    </div>

    <h3>Mengelompokkan data</h3>
    <p>
      Data dua dimensi sering dikelompokkan berdasarkan satu kolom,
      misalnya daftar pesanan dikelompokkan berdasarkan nama
      pelanggan. Kelompok bisa dibuat dengan array biasa dan
      perulangan.
    </p>

    <div class="kode">
      <div class="kode-judul">kelompokkan.php</div>
<pre><code>&lt;?php
$pesanan = [
    ['pelanggan' =&gt; 'Andi', 'menu' =&gt; 'Kopi'],
    ['pelanggan' =&gt; 'Budi', 'menu' =&gt; 'Teh'],
    ['pelanggan' =&gt; 'Andi', 'menu' =&gt; 'Roti'],
];

$kelompok = [];
foreach ($pesanan as $p) {
    $kelompok[$p['pelanggan']][] = $p['menu'];
}</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Pesanan yang dikelompokkan per pelanggan</p>
<?php
      $pesanan = [
          ['pelanggan' => 'Andi', 'menu' => 'Kopi'],
          ['pelanggan' => 'Budi', 'menu' => 'Teh'],
          ['pelanggan' => 'Andi', 'menu' => 'Roti'],
      ];

      $kelompok = [];
      foreach ($pesanan as $p) {
          $kelompok[$p['pelanggan']][] = $p['menu'];
      }

      echo '<table style="margin-bottom:0"><caption>Pesanan per pelanggan</caption>';
      echo '<thead><tr><th scope="col">Pelanggan</th><th scope="col">Pesanan</th></tr></thead><tbody>';
      foreach ($kelompok as $nama => $menu) {
          echo '<tr>';
          echo '<td>' . htmlspecialchars((string) $nama, ENT_QUOTES, 'UTF-8') . '</td>';
          echo '<td>' . htmlspecialchars(implode(', ', $menu), ENT_QUOTES, 'UTF-8') . '</td>';
          echo '</tr>';
      }
      echo '</tbody></table>';
?>
    </div>

    <aside class="catatan">
      <strong>Periksa dulu sebelum mengambil elemen</strong>
      Baris hasil pencarian bisa saja tidak ada. Selalu periksa
      dengan <code>if ($cocok !== [])</code> sebelum memakai
      <code>$cocok[0]</code>.
    </aside>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Simpan di folder terpisah, misalnya
      <code>PHP/latihan-07/</code>.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat array berindeks berisi lima nama buah, lalu tampilkan
        seluruh isinya dengan <code>foreach</code>.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat array asosiatif berisi lima nama siswa dan nilai
       RAPOR, lalu hitung nilai rata-ratanya.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Tulis program yang menambahkan elemen baru ke array, menghapus
        elemen terakhir dengan <code>array_pop()</code>, lalu
        menampilkan isi array terakhir.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Buat fungsi <code>cariNilai(array $daftar, int $cari): ?int</code>
        yang mengembalikan posisi nilai yang dicari, atau
        <code>null</code> kalau tidak ditemukan.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Dari array harga barang, buat array baru yang isinya hanya
        harga di atas 10000, lalu urutkan hasilnya secara menaik
        memakai <code>sort()</code>.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Buat array dua dimensi berisi data penjualan dengan kolom
        nama barang, kuantitas, dan harga. Tampilkan tabel penjualan,
        hitung total omzet, lalu kelompokkan omzet per nama barang
        dengan array asosiatif.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="06_fungsi.php">Materi 06: Fungsi</a>
    <a href="08_string.php">Materi 08: String &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Materi 07 &middot; Array &middot; Kurikulum PHP
  </div>
</footer>

</body>
</html>
