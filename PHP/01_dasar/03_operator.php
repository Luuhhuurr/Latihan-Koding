<?php
declare(strict_types=1);
header('Content-Type: text/html; charset=utf-8');
/*
  =============================================================================
  MATERI 03 - OPERATOR
  =============================================================================

  PRASYARAT : materi 02 (variabel & tipe data)
  ESTIMASI  : 35 menit
  FILE      : 01_dasar/03_operator.php

  PETA BAGIAN:
    1. Operator aritmetika
    2. Operator perbandingan
    3. Operator logika
    4. Operator penugasan dan increment/decrement
    5. Operator string, ternary, dan null coalescing
    6. Operator bitwise dan urutan prioritas
    +  Latihan

  CATATAN:
    Dua operator yang paling sering menipu: pembagian "/" yang selalu
    menghasilkan float, dan perbandingan "==" yang melonggarkan tipe.
  =============================================================================
*/
?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Materi 03 &mdash; Operator</title>
  <meta name="description" content="Materi PHP 03: operator aritmetika, perbandingan, logika, penugasan, increment, string, ternary, null coalescing, bitwise, dan prioritas operator.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP &middot; 01_dasar &middot; Materi 03</p>
    <h1>Operator</h1>
    <p class="ringkas">
      Operator adalah simbol yang mengubah atau membandingkan nilai.
      Materi ini mengurutkan semua operator yang paling sering dipakai
      dalam PHP: hitung-hitungan, perbandingan, logika, penugasan,
      hingga prioritas dan urutan evaluasi.
    </p>
    <ul class="meta">
      <li>Level: pemula</li>
      <li>Estimasi: 35 menit</li>
      <li>Prasyarat: materi 02</li>
      <li>Butuh: PHP 8 + browser</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">Operator aritmetika</a></li>
      <li><a href="#bagian-2">Operator perbandingan</a></li>
      <li><a href="#bagian-3">Operator logika</a></li>
      <li><a href="#bagian-4">Penugasan &amp; increment</a></li>
      <li><a href="#bagian-5">String, ternary, null coalescing</a></li>
      <li><a href="#bagian-6">Bitwise &amp; prioritas</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Menggunakan operator aritmetika untuk menghitung nilai numerik.</li>
      <li>Membedakan <code>==</code>, <code>===</code>, <code>!=</code>, dan <code>!==</code> saat membandingkan.</li>
      <li>Menyusun kondisi dengan operator logika <code>&amp;&amp;</code>, <code>||</code>, dan <code>!</code>.</li>
      <li>Memakai operator penugasan gabungan dan increment/decrement dengan benar.</li>
      <li>Menulis kondisi ringkas memakai operator ternary <code>?:</code> dan <code>??</code>.</li>
      <li>Menentukan hasil ekspresi berdasarkan urutan prioritas operator.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> Operator aritmetika</h2>

    <p>
      Operator aritmetika bekerja pada angka. Kalau operand-nya bukan
      angka, PHP akan melakukan konversi — kecuali file ini memakai
      <code>declare(strict_types=1)</code>, yang membuat ketegangan tipe
      muncul sebagai error.
    </p>

    <table>
      <caption>Operator aritmetika PHP</caption>
      <thead>
        <tr><th scope="col">Operator</th><th scope="col">Nama</th><th scope="col">Contoh</th><th scope="col">Hasil</th></tr>
      </thead>
      <tbody>
        <tr><td><code>+</code></td><td>Penjumlahan</td><td><code>7 + 3</code></td><td><code>10</code></td></tr>
        <tr><td><code>-</code></td><td>Pengurangan</td><td><code>7 - 3</code></td><td><code>4</code></td></tr>
        <tr><td><code>*</code></td><td>Perkalian</td><td><code>7 * 3</code></td><td><code>21</code></td></tr>
        <tr><td><code>/</code></td><td>Pembagian</td><td><code>7 / 3</code></td><td><code>2.3333</code></td></tr>
        <tr><td><code>%</code></td><td>Modulo (sisa bagi)</td><td><code>7 % 3</code></td><td><code>1</code></td></tr>
        <tr><td><code>**</code></td><td>Pangkat</td><td><code>2 ** 10</code></td><td><code>1024</code></td></tr>
      </tbody>
    </table>

    <div class="kode">
      <div class="kode-judul">aritmetika.php</div>
<pre><code>&lt;?php
$a = 17;
$b = 5;

echo $a + $b;   // 22
echo $a - $b;   // 12
echo $a * $b;   // 85
echo $a / $b;   // 3.4  (selalu float!)
echo $a % $b;   // 2
echo $a ** 2;   // 289</code></pre>
    </div>

    <p>
      Contoh di atas dijalankan server sungguhan. Perhatikan hasilnya:
    </p>

    <div class="demo">
      <p class="demo-label">Hasil operator aritmetika</p>
<?php
      $a = 17;
      $b = 5;
      $hasil = [
          'a + b'          => $a + $b,
          'a - b'          => $a - $b,
          'a * b'          => $a * $b,
          'a / b'          => $a / $b,
          'a % b'          => $a % $b,
          'a ** 2'         => $a ** 2,
      ];
      foreach ($hasil as $ekspresi => $nilai) {
          echo '<p style="margin:.2rem 0"><code>' . htmlspecialchars($ekspresi, ENT_QUOTES, 'UTF-8')
             . '</code> = <strong>' . htmlspecialchars((string) $nilai, ENT_QUOTES, 'UTF-8')
             . '</strong> <span style="opacity:.7">(tipe: '
             . htmlspecialchars(get_debug_type($nilai), ENT_QUOTES, 'UTF-8') . ')</span></p>';
      }
?>
    </div>

    <aside class="peringatan">
      <strong>Pembagian selalu menghasilkan float</strong>
      <code>7 / 3</code> tidak menghasilkan <code>2</code>, tetapi
      <code>2.3333333333333</code>. Kalau kamu butuh angka bulat,
      gunakan <code>intdiv(7, 3)</code> (hasilnya <code>2</code>) atau
      <code>(int) (7 / 3)</code>. Sebaliknya, pembagian yang hasilnya
      bulat tetap float: <code>6 / 3</code> menghasilkan
      <code>2.0</code>.
    </aside>

    <h3>Modulo untuk sisa dan kelipatan</h3>
    <p>
      <code>%</code> mengembalikan sisa pembagian. Berguna untuk cek
      bilangan genap/ganjil, atau menjaga index agar tetap dalam rentang
      array.
    </p>

    <div class="demo">
      <p class="demo-label">Modulo dalam penggunaan praktis</p>
<?php
      $angka = [10, 11, 12, 13];
      foreach ($angka as $n) {
          $keterangan = ($n % 2 === 0) ? 'genap' : 'ganjil';
          echo '<p style="margin:.2rem 0">' . (int) $n . ' % 2 = <strong>' . (int) ($n % 2)
             . '</strong> &rarr; bilangan ' . $keterangan . '</p>';
      }
      $index = 7;
      $jumlah = 3;
      echo '<p style="margin:0">Index ' . (int) $index . ' pada array 3 elemen &rarr; posisi <strong>'
         . (int) ($index % $jumlah) . '</strong></p>';
?>
    </div>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> Operator perbandingan</h2>

    <p>
      Perbandingan menghasilkan <code>bool</code>: <code>true</code> atau
      <code>false</code>. Bedakan dua kelompoknya: yang longgar
      (membandingkan nilai) dan yang ketat (membandingkan nilai <em>dan</em>
      tipe).
    </p>

    <table>
      <caption>Operator perbandingan</caption>
      <thead>
        <tr><th scope="col">Operator</th><th scope="col">Arti</th><th scope="col">Contoh</th><th scope="col">Hasil</th></tr>
      </thead>
      <tbody>
        <tr><td><code>==</code></td><td>Sama (longgar)</td><td><code>"10" == 10</code></td><td><code>true</code></td></tr>
        <tr><td><code>===</code></td><td>Sama persis (tipe ikut)</td><td><code>"10" === 10</code></td><td><code>false</code></td></tr>
        <tr><td><code>!=</code></td><td>Tidak sama (longgar)</td><td><code>"10" != 10</code></td><td><code>false</code></td></tr>
        <tr><td><code>!==</code></td><td>Tidak sama persis</td><td><code>"10" !== 10</code></td><td><code>true</code></td></tr>
        <tr><td><code>&lt;</code></td><td>Lebih kecil</td><td><code>3 &lt; 5</code></td><td><code>true</code></td></tr>
        <tr><td><code>&gt;</code></td><td>Lebih besar</td><td><code>3 &gt; 5</code></td><td><code>false</code></td></tr>
        <tr><td><code>&lt;=</code></td><td>Lebih kecil atau sama</td><td><code>5 &lt;= 5</code></td><td><code>true</code></td></tr>
        <tr><td><code>&gt;=</code></td><td>Lebih besar atau sama</td><td><code>5 &gt;= 5</code></td><td><code>true</code></td></tr>
      </tbody>
    </table>

    <div class="kode">
      <div class="kode-judul">longgar vs ketat</div>
<pre><code>&lt;?php
$umur = 21;
$input = "21";

// longgar: tipe diabaikan, nilainya sama
var_dump($input == $umur);   // bool(true)

// ketat: tipe harus sama juga
var_dump($input === $umur);  // bool(false)</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Perbandingan yang dijalankan server</p>
<?php
      $pasangan = [
          ['"21" == 21',        "21" == 21],
          ['"21" === 21',       "21" === 21],
          ['"21" != 21',        "21" != 21],
          ['"21" !== 21',       "21" !== 21],
          ['0 == false',        0 == false],
          ['0 === false',       0 === false],
          ['"" == null',        "" == null],
          ['"" === null',       "" === null],
      ];
      foreach ($pasangan as $baris) {
          echo '<p style="margin:.2rem 0"><code>' . htmlspecialchars($baris[0], ENT_QUOTES, 'UTF-8')
             . '</code> &rarr; <strong>' . htmlspecialchars(var_export($baris[1], true), ENT_QUOTES, 'UTF-8')
             . '</strong></p>';
      }
?>
    </div>

    <aside class="catatan">
      <strong>Kenapa wajib pakai <code>===</code></strong>
      Karena <code>"21"</code> datang dari input form, sedangkan
      <code>21</code> yang kamu tulis di kode adalah integer. Dengan
      <code>==</code> keduanya dianggap sama, padahal bentuk
      datanya berbeda. Dengan <code>===</code>, keduanya dibedakan.
      Aturan praktis: pakai <code>===</code> kecuali kamu memang ingin
      konversi tipe otomatis.
    </aside>

    <h3>Perbandingan string</h3>
    <p>
      String dibandingkan berdasarkan karakter, bukan berdasarkan panjang
      saja. Huruf besar dianggap lebih besar dari huruf kecil, mengikuti
      urutan kode ASCII.
    </p>

    <div class="demo">
      <p class="demo-label">Perbandingan string</p>
<?php
      $teks = ['Apple', 'apple', 'Aprikot', 'Banana'];
      foreach ($teks as $t) {
          echo '<p style="margin:.2rem 0"><code>' . htmlspecialchars($t, ENT_QUOTES, 'UTF-8')
             . '</code> &rarr; panjang ' . strlen($t)
             . ', nilai ASCII &rarr; <strong>' . htmlspecialchars((string) (int) $t[0], ENT_QUOTES, 'UTF-8') . '</strong></p>';
      }
      echo '<p style="margin:0"><code>"Apple" == "apple"</code> &rarr; <strong>'
         . htmlspecialchars(var_export('Apple' == 'apple', true), ENT_QUOTES, 'UTF-8') . '</strong></p>';
?>
    </div>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> Operator logika</h2>

    <p>
      Operator logika menggabungkan beberapa kondisi menjadi satu
      keputusan. PHP punya tiga operator logika utama.
    </p>

    <table>
      <caption>Operator logika PHP</caption>
      <thead>
        <tr><th scope="col">Operator</th><th scope="col">Nama</th><th scope="col">Contoh</th><th scope="col">Arti</th></tr>
      </thead>
      <tbody>
        <tr><td><code>&amp;&amp;</code></td><td>AND</td><td><code>$a &amp;&amp; $b</code></td><td>Kedua sisi harus benar.</td></tr>
        <tr><td><code>||</code></td><td>OR</td><td><code>$a || $b</code></td><td>Salah satu sisi cukup benar.</td></tr>
        <tr><td><code>!</code></td><td>NOT</td><td><code>!$a</code></td><td>Membalik nilai boolean.</td></tr>
        <tr><td><code>xor</code></td><td>XOR</td><td><code>$a xor $b</code></td><td>Tepat satu sisi yang benar.</td></tr>
      </tbody>
    </table>

    <p>
      <code>and</code>, <code>or</code>, dan <code>xor</code> juga bisa
      ditulis, tapi prioritasnya lebih rendah daripada <code>=</code>.
      Karena itu dalam kurikulum ini selalu dipakai bentuk simbol:
      <code>&amp;&amp;</code> dan <code>||</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">kondisi.php</div>
<pre><code>&lt;?php
$umur    = 21;
$punyaId = true;

if ($umur &gt;= 17 &amp;&amp; $punyaId) {
    echo 'Boleh masuk';
} elseif ($umur &gt;= 12) {
    echo 'Remaja, perlu pendampingan';
} else {
    echo 'Belum boleh';
}</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Kombinasi kondisi (tabel kebenaran)</p>
<?php
      $nilai = [true, false];
      echo '<table style="margin-bottom:0"><caption>Hasil &amp;&amp; dan ||</caption>';
      echo '<thead><tr><th scope="col">a</th><th scope="col">b</th><th scope="col">a &amp;&amp; b</th><th scope="col">a || b</th><th scope="col">!a</th></tr></thead><tbody>';
      foreach ($nilai as $a) {
          foreach ($nilai as $b) {
              echo '<tr>';
              echo '<td>' . htmlspecialchars(var_export($a, true), ENT_QUOTES, 'UTF-8') . '</td>';
              echo '<td>' . htmlspecialchars(var_export($b, true), ENT_QUOTES, 'UTF-8') . '</td>';
              echo '<td>' . htmlspecialchars(var_export($a && $b, true), ENT_QUOTES, 'UTF-8') . '</td>';
              echo '<td>' . htmlspecialchars(var_export($a || $b, true), ENT_QUOTES, 'UTF-8') . '</td>';
              echo '<td>' . htmlspecialchars(var_export(!$a, true), ENT_QUOTES, 'UTF-8') . '</td>';
              echo '</tr>';
          }
      }
      echo '</tbody></table>';
?>
    </div>

    <aside class="tips">
      <strong>Short-circuit</strong>
      PHP tidak mengevaluasi seluruh rangkaian kondisi. Pada
      <code>$a &amp;&amp; $b</code>, kalau <code>$a</code> sudah
      <code>false</code>, maka <code>$b</code> <strong>tidak</strong>
      dievaluasi. Ini berguna untuk pengecekan aman, misalnya
      <code>isset($baris['nama']) &amp;&amp; $baris['nama'] !== ''</code>.
    </aside>

    <h3>Menggabungkan perbandingan dengan logika</h3>
    <p>
      Karena <code>&amp;&amp;</code> dan <code>||</code> bekerja dengan
      boolean, kamu bisa menulis beberapa perbandingan dalam satu
      kondisi.
    </p>

    <div class="demo">
      <p class="demo-label">Contoh kondisi gabungan</p>
<?php
      $nilaiSiswa = 82;
      $hadir      = true;
      $terbuka    = true;

      $lolos = $nilaiSiswa >= 75 && $hadir;
      $bolehMasuk = $terbuka && ($nilaiSiswa >= 60 || $hadir === false);

      echo '<p style="margin:.2rem 0">Lolos: <code>$nilaiSiswa >= 75 &amp;&amp; $hadir</code> &rarr; <strong>'
         . htmlspecialchars(var_export($lolos, true), ENT_QUOTES, 'UTF-8') . '</strong></p>';
      echo '<p style="margin:0">Boleh masuk: <code>$terbuka &amp;&amp; (...)</code> &rarr; <strong>'
         . htmlspecialchars(var_export($bolehMasuk, true), ENT_QUOTES, 'UTF-8') . '</strong></p>';
?>
    </div>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Operator penugasan dan increment</h2>

    <p>
      Operator penugasan <code>=</code> memberi nilai ke variabel.
      Selain itu ada versi gabungan yang menggabungkan penugasan dengan
      operasi lain, sehingga kode lebih ringkas.
    </p>

    <table>
      <caption>Operator penugasan gabungan</caption>
      <thead>
        <tr><th scope="col">Bentuk panjang</th><th scope="col">Bentuk singkat</th><th scope="col">Arti</th></tr>
      </thead>
      <tbody>
        <tr><td><code>$x = $x + 5</code></td><td><code>$x += 5</code></td><td>Tambah 5</td></tr>
        <tr><td><code>$x = $x - 5</code></td><td><code>$x -= 5</code></td><td>Kurangi 5</td></tr>
        <tr><td><code>$x = $x * 5</code></td><td><code>$x *= 5</code></td><td>Kali 5</td></tr>
        <tr><td><code>$x = $x / 5</code></td><td><code>$x /= 5</code></td><td>Bagi 5</td></tr>
        <tr><td><code>$x = $x % 5</code></td><td><code>$x %= 5</code></td><td>Sisa bagi 5</td></tr>
        <tr><td><code>$x = $x ** 5</code></td><td><code>$x **= 5</code></td><td>Pangkat 5</td></tr>
        <tr><td><code>$x = $x . 'teks'</code></td><td><code>$x .= 'teks'</code></td><td>Gabungkan string</td></tr>
      </tbody>
    </table>

    <h3>Increment dan decrement</h3>
    <p>
      <code>++</code> menambah 1, <code>--</code> mengurangi 1. Yang
      perlu diperhatikan adalah <strong>posisi</strong> operatornya,
      karena menentukan kapan nilai lama dipakai.
    </p>

    <div class="kode">
      <div class="kode-judul">prefix vs postfix</div>
<pre><code>&lt;?php
$angka = 5;

$prefix  = ++$angka;  // $angka jadi 6, $prefix = 6
$angka   = 5;
$postfix = $angka++;  // $postfix = 5, $angka jadi 6</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Prefix vs postfix (dijalankan server)</p>
<?php
      $angka = 5;
      $prefix = ++$angka;
      $setelahPrefix = $angka;

      $angka = 5;
      $postfix = $angka++;
      $setelahPostfix = $angka;

      echo '<p style="margin:.2rem 0"><code>$prefix = ++$angka</code> &rarr; prefix = <strong>' . (int) $prefix
         . '</strong>, angka setelahnya = <strong>' . (int) $setelahPrefix . '</strong></p>';
      echo '<p style="margin:0"><code>$postfix = $angka++</code> &rarr; postfix = <strong>' . (int) $postfix
         . '</strong>, angka setelahnya = <strong>' . (int) $setelahPostfix . '</strong></p>';
?>
    </div>

    <aside class="peringatan">
      <strong>Jangan pakai <code>++</code> di dalam ekspresi</strong>
      <code>echo $a++ + $a++;</code> hasilnya sulit ditebak dan
      berbeda antar versi PHP. Untuk beginner, pakai satu baris satu
      operasi: <code>$a++;</code> terpisah dari pemakaian
      <code>$a</code>.
    </aside>

    <div class="demo">
      <p class="demo-label">Penugasan gabungan pada data nyata</p>
<?php
      $keranjang = ['Kaos' => 3, 'Topi' => 2];
      $totalItem = array_sum($keranjang);
      echo '<p style="margin:.2rem 0">Total item: <strong>' . (int) $totalItem . '</strong></p>';
      $keranjang['Kaos'] += 2;
      $keranjang['Topi']  *= 3;
      echo '<p style="margin:.2rem 0">Setelah <code>+= 2</code> dan <code>*= 3</code>: <strong>'
         . htmlspecialchars(json_encode($keranjang, JSON_UNESCAPED_UNICODE), ENT_QUOTES, 'UTF-8') . '</strong></p>';
      $diskon = 5000;
      $totalItem += $diskon;
      echo '<p style="margin:0">Total item + diskon Rp ' . (int) $diskon . ' = <strong>' . (int) $totalItem . '</strong></p>';
?>
    </div>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Operator string, ternary, dan null coalescing</h2>

    <h3>Operator titik untuk menyambung string</h3>
    <p>
      <code>.</code> menggabungkan string. Awas: titik ini berbeda dari
      titik desimal. <code>'Total: ' . 100</code> menghasilkan string
      <code>"Total: 100"</code>, sedangkan <code>1 . 5</code> menghasilkan
      <code>"15"</code>, bukan <code>1.5</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">gabung-string.php</div>
<pre><code>&lt;?php
$nama = 'Sari';
$umur = 21;

echo 'Halo ' . $nama . ', umur ' . $umur . ' tahun';
echo '&lt;br&gt;';
echo "Halo $nama, umur $umur tahun";</code></pre>
    </div>

    <h3>Operator ternary</h3>
    <p>
      Ternary adalah cara singkat menulis <code>if ... else</code> yang
      menghasilkan nilai.
    </p>

    <div class="kode">
      <div class="kode-judul">ternary.php</div>
<pre><code>&lt;?php
$stok = 3;

// panjang
if ($stok &gt; 0) {
    $status = 'Tersedia';
} else {
    $status = 'Habis';
}

// singkat
$status = $stok &gt; 0 ? 'Tersedia' : 'Habis';

// versi "elvis": nilai bawaan bila var kosong
$catatan = $catatan ?: 'Belum ada catatan';</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Ternary dipakai untuk menentukan teks</p>
<?php
      $stok = 3;
      $status = $stok > 0 ? 'Tersedia' : 'Habis';
      $catatan = null;
      $catatanElvis = $catatan ?: 'Belum ada catatan';
      $catatanCoalesce = $catatan ?? 'Belum ada catatan (??)';

      echo '<p style="margin:.2rem 0">Status stok: <strong>' . htmlspecialchars($status, ENT_QUOTES, 'UTF-8') . '</strong></p>';
      echo '<p style="margin:.2rem 0">Elvis <code>?:</code>: <strong>' . htmlspecialchars($catatanElvis, ENT_QUOTES, 'UTF-8') . '</strong></p>';
      echo '<p style="margin:0">Null coalescing <code>??</code>: <strong>' . htmlspecialchars($catatanCoalesce, ENT_QUOTES, 'UTF-8') . '</strong></p>';
?>
    </div>

    <aside class="catatan">
      <strong><code>?:</code> vs <code>??</code></strong>
      <code>?:</code> memakai nilai bawaan kalau nilai itu
      <em>kosong</em> (termasuk <code>0</code>, <code>""</code>,
      <code>false</code>). <code>??</code> hanya memakai nilai bawaan
      kalau nilainya benar-benar <code>null</code> atau tidak ada. Untuk
      data form, biasanya <code>??</code> lebih aman karena
      <code>"0"</code> yang sah tidak ikut hilang.
    </aside>

    <h3>Operator lainnya</h3>
    <p>
      Selain itu ada operator penanda tipe: <code>instanceof</code> untuk
      cek apakah nilai adalah objek dari kelas tertentu. Bahasan lengkap
      tentang kelas ada di materi 11.
    </p>

    <div class="kode">
      <div class="kode-judul">instanceof.php</div>
<pre><code>&lt;?php
$tanggal = new DateTime();
var_dump($tanggal instanceof DateTime);
var_dump($tanggal instanceof DateTimeInterface);</code></pre>
    </div>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> Operator bitwise dan urutan prioritas</h2>

    <p>
      Operator bitwise bekerja pada bit biner. jarang dipakai sehari-hari,
      tapi berguna untuk masking flag dan cek permission.
    </p>

    <table>
      <caption>Operator bitwise</caption>
      <thead>
        <tr><th scope="col">Operator</th><th scope="col">Nama</th><th scope="col">Contoh</th><th scope="col">Hasil</th></tr>
      </thead>
      <tbody>
        <tr><td><code>&amp;</code></td><td>AND</td><td><code>12 &amp; 10</code></td><td><code>8</code></td></tr>
        <tr><td><code>|</code></td><td>OR</td><td><code>12 | 10</code></td><td><code>14</code></td></tr>
        <tr><td><code>^</code></td><td>XOR</td><td><code>12 ^ 10</code></td><td><code>6</code></td></tr>
        <tr><td><code>~</code></td><td>NOT</td><td><code>~12</code></td><td><code>-13</code></td></tr>
        <tr><td><code>&lt;&lt;</code></td><td>Shift kiri</td><td><code>1 &lt;&lt; 4</code></td><td><code>16</code></td></tr>
        <tr><td><code>&gt;&gt;</code></td><td>Shift kanan</td><td><code>32 &gt;&gt; 2</code></td><td><code>8</code></td></tr>
      </tbody>
    </table>

    <div class="demo">
      <p class="demo-label">Contoh bitwise</p>
<?php
      $a = 12;
      $b = 10;
      echo '<p style="margin:.2rem 0">12 &amp; 10 = <strong>' . (int) ($a & $b) . '</strong></p>';
      echo '<p style="margin:.2rem 0">12 | 10 = <strong>' . (int) ($a | $b) . '</strong></p>';
      echo '<p style="margin:.2rem 0">12 ^ 10 = <strong>' . (int) ($a ^ $b) . '</strong></p>';
      echo '<p style="margin:.2rem 0">1 &lt;&lt; 4 = <strong>' . (int) (1 << 4) . '</strong></p>';
      echo '<p style="margin:0">32 &gt;&gt; 2 = <strong>' . (int) (32 >> 2) . '</strong></p>';
?>
    </div>

    <h3>Prioritas operator</h3>
    <p>
      Urutan dari yang paling tinggi (dihitung lebih dulu) ke yang
      paling rendah. Saat prioritas sama, operator dievaluasi dari
      kiri ke kanan.
    </p>

    <table>
      <caption>Prioritas operator (dari tinggi ke rendah)</caption>
      <thead>
        <tr><th scope="col">Prioritas</th><th scope="col">Operator</th><th scope="col">Contoh</th></tr>
      </thead>
      <tbody>
        <tr><td>1 (tertinggi)</td><td><code>**</code></td><td><code>2 ** 3 ** 2</code></td></tr>
        <tr><td>2</td><td><code>++</code> <code>--</code> <code>~</code> <code>(int)</code> <code>(string)</code></td><td><code>(int) $x</code></td></tr>
        <tr><td>3</td><td><code>*</code> <code>/</code> <code>%</code></td><td><code>$a * $b</code></td></tr>
        <tr><td>4</td><td><code>+</code> <code>-</code> <code>.</code></td><td><code>$a + $b</code></td></tr>
        <tr><td>5</td><td><code>&lt;&lt;</code> <code>&gt;&gt;</code></td><td><code>$a &lt;&lt; 2</code></td></tr>
        <tr><td>6</td><td><code>&lt;</code> <code>&gt;</code> <code>&lt;=</code> <code>&gt;=</code></td><td><code>$a &lt; $b</code></td></tr>
        <tr><td>7</td><td><code>==</code> <code>!=</code> <code>===</code> <code>!==</code></td><td><code>$a == $b</code></td></tr>
        <tr><td>8</td><td><code>&amp;&amp;</code></td><td><code>$a &amp;&amp; $b</code></td></tr>
        <tr><td>9</td><td><code>||</code></td><td><code>$a || $b</code></td></tr>
        <tr><td>10</td><td><code>=</code> <code>+=</code> <code>.=</code> dll.</td><td><code>$a = 5</code></td></tr>
        <tr><td>11 (terendah)</td><td><code>and</code> <code>or</code> <code>xor</code></td><td><code>$a and $b</code></td></tr>
      </tbody>
    </table>

    <div class="kode">
      <div class="kode-judul">efek prioritas</div>
<pre><code>&lt;?php
echo 2 + 3 * 4;        // 14  (kali dulu)
echo (2 + 3) * 4;      // 20  (tanda kurung dulu)
echo 2 ** 3 ** 2;      // 512 (associativity kanan)

$total = 5;
echo $total . 10 + 5;  // "515"  (penyambungan lebih tinggi dari +)
echo 5 + 10 . 5;      // "155"</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Hasil ekspresi dengan prioritas berbeda</p>
<?php
      echo '<p style="margin:.2rem 0"><code>2 + 3 * 4</code> = <strong>' . (2 + 3 * 4) . '</strong></p>';
      echo '<p style="margin:.2rem 0"><code>(2 + 3) * 4</code> = <strong>' . ((2 + 3) * 4) . '</strong></p>';
      echo '<p style="margin:.2rem 0"><code>2 ** 3 ** 2</code> = <strong>' . (2 ** 3 ** 2) . '</strong></p>';
      echo '<p style="margin:.2rem 0"><code>2 + 3 . "4"</code> = <strong>' . htmlspecialchars((string) (2 + 3 . '4'), ENT_QUOTES, 'UTF-8') . '</strong></p>';
      echo '<p style="margin:0"><code>(2 + 3) . "4"</code> = <strong>' . htmlspecialchars((string) ((2 + 3) . '4'), ENT_QUOTES, 'UTF-8') . '</strong></p>';
?>
    </div>

    <aside class="tips">
      <strong>Berani pakai tanda kurung</strong>
      Prioritas operator di PHP cukup banyak dan urutannya kadang
      tidak sesuai intuisi. Menulis <code>($a + $b) * $c</code> jauh
      lebih aman daripada mengandalkan hafalan tabel prioritas.
    </aside>

    <aside class="peringatan">
      <strong>Kesalahan operator yang fatal</strong>
      Menulis <code>if ($nilai = 5)</code> adalah <em>penugasan</em>,
      bukan perbandingan. Nilainya selalu dianggap benar, sehingga
      kondisi selalu dijalankan. Ingin memeriksa kesamaan? Tulis
      <code>==</code> atau <code>===</code>.
    </aside>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Simpan di folder terpisah, misalnya
      <code>PHP/latihan-03/</code>.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat file yang menghitung luas dan keliling persegi dari sisi
        yang diinput lewat variabel. Gunakan <code>*</code> dan
        <code>+</code>.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Tampilkan hasil <code>10 / 4</code> dan <code>10 % 4</code>.
        Jelaskan dengan kalimatmu apa bedanya pembagian dan modulo.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Bandingkan <code>"5" == 5</code> dan <code>"5" === 5</code>.
        Cetak keduanya dengan <code>var_export()</code> dan jelaskan
        hasilnya.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Buat variabel <code>$nilai</code> berisi angka 72. Tulis kondisi
        yang menghasilkan <em>lolos</em> bila nilai minimal 75, atau
        <em>perlu remedial</em> bila di atas 60, selain itu <em>belum
        boleh</em>. Ucapkan dengan operator ternary.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Tulis fungsi sederhana yang menerima dua angka dan mengembalikan
        nilai terbesar, tanpa memakai <code>if</code>. Bandingkan hasilnya
        dengan versi yang memakai <code>if</code>.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Buat program kasir sederhana: harga barang, jumlah, dan diskon
        persen. Gunakan penugasan gabungan (<code>+=</code>, <code>*=</code>)
        dan tampilkan total akhir dengan <code>number_format()</code>.
        Tuliskan urutan prioritas operator yang kamu pakai.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="02_variabel_tipe_data.php">Materi 02: Variabel &amp; Tipe Data</a>
    <a href="04_percabangan.php">Materi 04: Percabangan &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Materi 03 &middot; Operator &middot; Kurikulum PHP
  </div>
</footer>

</body>
</html>
