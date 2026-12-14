<?php
declare(strict_types=1);
header('Content-Type: text/html; charset=utf-8');
/*
  =============================================================================
  MATERI 06 - FUNGSI
  =============================================================================

  PRASYARAT : materi 05 (perulangan)
  ESTIMASI  : 40 menit
  FILE      : 01_dasar/06_fungsi.php

  PETA BAGIAN:
    1. Mendefinisikan dan memanggil fungsi
    2. Parameter dan argument
    3. Nilai balik dengan return
    4. Tipe data pada parameter dan return
    5. Scope: variabel global dan lokal
    6. Closure, arrow function, dan fungsi bawaan
    +  Latihan

  CATATAN:
    Fungsi yang mengembalikan nilai harus selalu menulis return di
    setiap jalur. Kalau ada cabang tanpa return, fungsi itu bisa
    mengembalikan null diam-diam dan bugnya muncul jauh dari tempat
    salahnya.
  =============================================================================
*/
?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Materi 06 &mdash; Fungsi</title>
  <meta name="description" content="Materi PHP 06: mendefinisikan fungsi, parameter, argument, return, tipe data, scope, closure, arrow function, dan fungsi bawaan.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP &middot; 01_dasar &middot; Materi 06</p>
    <h1>Fungsi</h1>
    <p class="ringkas">
      Fungsi membungkus sekumpulan perintah menjadi satu blok yang bisa
      dipanggil berulang kali. Materi ini membahas cara mendefinisikan
      fungsi, mengirim parameter, mengembalikan nilai, hinderedbynya aturan
      scope, serta closure dan arrow function.
    </p>
    <ul class="meta">
      <li>Level: pemula</li>
      <li>Estimasi: 40 menit</li>
      <li>Prasyarat: materi 05</li>
      <li>Butuh: PHP 8 + browser</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">Mendefinisikan fungsi</a></li>
      <li><a href="#bagian-2">Parameter dan argument</a></li>
      <li><a href="#bagian-3">Nilai balik dengan return</a></li>
      <li><a href="#bagian-4">Tipe data parameter dan return</a></li>
      <li><a href="#bagian-5">Scope: global dan lokal</a></li>
      <li><a href="#bagian-6">Closure dan arrow function</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Mendefinisikan fungsi dengan sintaks <code>function</code> dan memanggilnya.</li>
      <li>Mengirim nilai ke fungsi lewat parameter dan membacanya sebagai argument.</li>
      <li>Mengembalikan hasil perhitungan dari fungsi memakai <code>return</code>.</li>
      <li>Menulis tipe data pada parameter dan nilai balik dengan strict types.</li>
      <li>Menjelaskan perbedaan variabel global dan variabel lokal di dalam fungsi.</li>
      <li>Menggunakan closure dan arrow function sebagai nilai yang bisa disimpan.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> Mendefinisikan dan memanggil fungsi</h2>

    <p>
      Fungsi adalah potongan kode yang diberi nama. Setelah didefinisikan,
      nama itu bisa dipanggil dari mana saja untuk menjalankan isi
      fungsinya. Gunanya jelas: menghindari pengulangan kode dan membuat
      program easier dibaca.
    </p>

    <div class="kode">
      <div class="kode-judul">fungsi-sederhana.php</div>
<pre><code>&lt;?php
function sapa($nama) {
    return 'Halo, ' . $nama . '!';
}

$hasil = sapa('Andi');
echo $hasil;</code></pre>
    </div>

    <p>
      Urutannya penting: fungsi harus <strong>didefinisikan sebelum
      dipanggil</strong>. PHP membaca file dari atas ke bawah. Kalau
      <code>sapa()</code> dipanggil sebelum definisinya, PHP tidak akan
      menemukannya dan program berhenti dengan galat.
    </p>

    <div class="demo">
      <p class="demo-label">Fungsi sederhana yang dipanggil dua kali</p>
<?php
      function ucapanSelamat(string $nama): string
      {
          return 'Halo, ' . $nama . '!';
      }

      $sapaan = ucapanSelamat('Andi');
      $sapaanLain = ucapanSelamat('Budi');

      echo '<p style="margin:.2rem 0">Panggilan 1: <strong>'
           . htmlspecialchars($sapaan, ENT_QUOTES, 'UTF-8') . '</strong></p>';
      echo '<p style="margin:0">Panggilan 2: <strong>'
           . htmlspecialchars($sapaanLain, ENT_QUOTES, 'UTF-8') . '</strong></p>';
?>
    </div>

    <h3>Fungsi tanpa nilai balik</h3>
    <p>
      Tidak semua fungsi perlu mengembalikan sesuatu. Fungsi yang hanya
      mencetak atau mengubah isi variabel boleh berhenti tanpa
      <code>return</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">fungsi-tanpa-return.php</div>
<pre><code>&lt;?php
function cetakJudul(string $judul): void
{
    echo '=== ' . $judul . ' ===' . PHP_EOL;
}

cetakJudul('Laporan Bulanan');</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Fungsi pencetak sederhana</p>
<?php
      function cetakJudul(string $judul): void
      {
          echo '<p style="margin:0"><code>'
               . htmlspecialchars('=== ' . $judul . ' ===', ENT_QUOTES, 'UTF-8')
               . '</code></p>';
      }

      cetakJudul('Laporan Bulanan');
      cetakJudul('Rekap Absensi');
?>
    </div>

    <aside class="catatan">
      <strong>Nama fungsi memakai huruf kecil dengan garis bawah</strong>
      Konvensi yang umum adalah <code>nama_fungsi()</code>, misalnya
      <code>hitung_total()</code>. Bedakan dengan kelas yang memakai
      huruf besar di awal (<code>HitungTotal</code>) dan variabel yang
      biasanya memakai <code>camelCase</code>.
    </aside>

    <aside class="peringatan">
      <strong>Fungsi dengan nama yang sama tidak boleh didefinisikan ulang</strong>
      PHP akan berhenti dengan galat <em>Cannot redeclare</em> kalau
      nama fungsi yang sama muncul dua kali di satu file. Beri nama
      berbeda, atau pakai <code>function_exists()</code> untuk mengecek
      lebih dulu.
    </aside>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> Parameter dan argument</h2>

    <p>
      Parameter adalah variabel yang dideklarasikan di dalam tanda kurung
      definisi fungsi. Argument adalah nilai nyata yang kamu kirim saat
      memanggil fungsi. Parameter menerima argument.
    </p>

    <table>
      <caption>Istilah yang sering tertukar</caption>
      <thead>
        <tr><th scope="col">Istilah</th><th scope="col">Tempatnya</th><th scope="col">Contoh</th></tr>
      </thead>
      <tbody>
        <tr>
          <td>Parameter</td>
          <td>Di dalam definisi fungsi</td>
          <td><code>function sapa($nama)</code></td>
        </tr>
        <tr>
          <td>Argument</td>
          <td>Di saat pemanggilan</td>
          <td><code>sapa('Andi')</code></td>
        </tr>
      </tbody>
    </table>

    <div class="kode">
      <div class="kode-judul">parameter.php</div>
<pre><code>&lt;?php
function luasPersegi(float $sisi): float
{
    return $sisi * $sisi;
}

$hasil = luasPersegi(4);   // argument 4
echo $hasil;</code></pre>
    </div>

    <h3>Banyak parameter</h3>
    <p>
      Fungsi boleh punya lebih dari satu parameter. Urutannya penting:
      argument pertama mengisi parameter pertama, dan seterusnya.
    </p>

    <div class="kode">
      <div class="kode-judul">banyak-parameter.php</div>
<pre><code>&lt;?php
function hitungDiskon(int $harga, int $persen): int
{
    return $harga - ($harga * $persen / 100);
}

echo hitungDiskon(50000, 20);   // 40000</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Memakai fungsi dengan dua parameter</p>
<?php
      function hitungDiskon(int $harga, int $persen): int
      {
          return (int) round($harga - ($harga * $persen / 100));
      }

      $harga = 50000;
      $diskon = hitungDiskon($harga, 20);

      echo '<table style="margin-bottom:0"><caption>Contoh hitungan diskon</caption>';
      echo '<thead><tr><th scope="col">Keterangan</th><th scope="col">Nilai</th></tr></thead><tbody>';
      echo '<tr><td>Harga awal</td><td>Rp ' . (int) $harga . '</td></tr>';
      echo '<tr><td>Diskon</td><td>' . (int) 20 . '%</td></tr>';
      echo '<tr><td>Harga akhir</td><td><strong>Rp ' . (int) $diskon . '</strong></td></tr>';
      echo '</tbody></table>';
?>
    </div>

    <h3>Argument berlabel</h3>
    <p>
      Mulai PHP 8, argument boleh ditulis dengan nama parameternya memakai
      titik dua dua. Ini berguna saat parameternya banyak atau nilainya
      tidak jelas.
    </p>

    <div class="kode">
      <div class="kode-judul">argument-berlabel.php</div>
<pre><code>&lt;?php
echo hitungDiskon(persen: 20, harga: 50000);   // 40000</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Argument berlabel versus posisional</p>
<?php
      function hargaAkhir(int $harga, int $persen): int
      {
          return (int) round($harga - ($harga * $persen / 100));
      }

      $posisional = hargaAkhir(50000, 20);
      $berlabel = hargaAkhir(persen: 20, harga: 50000);

      echo '<p style="margin:.2rem 0">Posisional: <strong>Rp ' . (int) $posisional . '</strong></p>';
      echo '<p style="margin:0">Berlabel: <strong>Rp ' . (int) $berlabel . '</strong></p>';
?>
    </div>

    <aside class="tips">
      <strong>Argument berlabel harus persis sama dengan nama parameter</strong>
      Penulisan yang tidak cocok, misalnya <code>harga: 50000</code> untuk
      parameter <code>$hargaRp</code>, akan menghasilkan galat
      <em>Unknown named parameter</em>.
    </aside>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> Nilai balik dengan return</h2>

    <p>
      <code>return</code> menghentikan fungsi dan mengirim satu nilai
      kembali ke tempat pemanggilan. Fungsi yang mengembalikan nilai
      selalu punya <code>return</code> di akhir jalur eksekusinya.
    </p>

    <div class="kode">
      <div class="kode-judul">return.php</div>
<pre><code>&lt;?php
function Bigger(int $a, int $b): int
{
    if ($a &gt; $b) {
        return $a;
    }
    return $b;
}

echo Bigger(7, 12);   // 12</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Fungsi mengembalikan nilai terbesar</p>
<?php
      function nilaiTerbesar(int $a, int $b): int
      {
          if ($a > $b) {
              return $a;
          }
          return $b;
      }

      echo '<p style="margin:0">Nilai terbesar dari 7 dan 12: <strong>'
           . (int) nilaiTerbesar(7, 12) . '</strong></p>';
?>
    </div>

    <h3>Return lebih dari satu nilai</h3>
    <p>
      PHP hanya bisa mengembalikan satu nilai. Kalau butuh lebih dari
      satu, kembalikan array.
    </p>

    <div class="kode">
      <div class="kode-judul">return-array.php</div>
<pre><code>&lt;?php
function hitungStatistik(array $angka): array
{
    return [
        'jumlah' =&gt; count($angka),
        'total'  =&gt; array_sum($angka),
        'rata'   =&gt; array_sum($angka) / count($angka),
    ];
}

$stat = hitungStatistik([80, 90, 70]);
echo $stat['rata'];</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Satu fungsi, beberapa nilai balik</p>
<?php
      function hitungStatistik(array $angka): array
      {
          $total = array_sum($angka);

          return [
              'jumlah' => count($angka),
              'total'  => $total,
              'rata'   => $total / count($angka),
          ];
      }

      $stat = hitungStatistik([80, 90, 70]);

      echo '<table style="margin-bottom:0"><caption>Statistik nilai</caption>';
      echo '<thead><tr><th scope="col">Keterangan</th><th scope="col">Nilai</th></tr></thead><tbody>';
      echo '<tr><td>Jumlah data</td><td>' . (int) $stat['jumlah'] . '</td></tr>';
      echo '<tr><td>Total</td><td>' . (int) $stat['total'] . '</td></tr>';
      echo '<tr><td>Rata-rata</td><td><strong>'
           . htmlspecialchars(number_format($stat['rata'], 1, ',', '.'), ENT_QUOTES, 'UTF-8')
           . '</strong></td></tr>';
      echo '</tbody></table>';
?>
    </div>

    <h3>Return awal untuk keluar lebih cepat</h3>
    <p>
     ,Ketika sebuah fungsi punya banyak cabang, wrote <code>return</code>
      di awal setiap cabang lebih rapi daripada membungkus semuanya
      dalam satu <code>if ... else</code> yang panjang.
    </p>

    <div class="kode">
      <div class="kode-judul">return-awal.php</div>
<pre><code>&lt;?php
function nilaiHuruf(int $nilai): string
{
    if ($nilai &lt; 0) {
        return 'invalid';
    }
    if ($nilai &gt;= 85) {
        return 'A';
    }
    if ($nilai &gt;= 75) {
        return 'B';
    }
    return 'C';
}</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Konversi nilai ke huruf</p>
<?php
      function nilaiHuruf(int $nilai): string
      {
          if ($nilai < 0) {
              return 'invalid';
          }
          if ($nilai >= 85) {
              return 'A';
          }
          if ($nilai >= 75) {
              return 'B';
          }
          return 'C';
      }

      $daftar = [95, 80, 70, -5];
      foreach ($daftar as $n) {
          echo '<p style="margin:.2rem 0">Nilai ' . (int) $n . ' &rarr; <strong>'
               . htmlspecialchars(nilaiHuruf($n), ENT_QUOTES, 'UTF-8') . '</strong></p>';
      }
      echo '<p style="margin:0">Catatan: nilai di bawah 0 tidak punya huruf.</p>';
?>
    </div>

    <aside class="peringatan">
      <strong>Return tanpa nilai pada fungsi bertipe nilai</strong>
      Kalau fungsi declares <code>: int</code> tetapi salah satu jalurnya
      berakhir tanpa <code>return</code>, PHP akan melempar galat
      <em>TypeError</em>. Setiap jalur harus mengembalikan nilai yang
      cocok dengan tipe yang ditulis.
    </aside>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Tipe data pada parameter dan return</h2>

    <p>
      Kita menulis <code>declare(strict_types=1);</code> di awal setiap
      file materi ini. Dengan mode strict, PHP memeriksa tipe nilai yang
      dikirim dan yang dikembalikan. Nilai yang salah tipe langsung
      ditolak, bukan diam-diam diubah.
    </p>

    <div class="kode">
      <div class="kode-judul">tipe-data.php</div>
<pre><code>&lt;?php
declare(strict_types=1);

function luasPersegi(float $sisi): float
{
    return $sisi * $sisi;
}

echo luasPersegi(5);      // 25.0, 5 coerced menjadi float</code></pre>
    </div>

    <p>
      Perhatikan bedanya dua hal berikut. Yang pertama memanggil fungsi
      dari file yang memakai strict types, yang kedua memanggilnya dari
      file yang tidak.
    </p>

    <table>
      <caption>Perilaku tipe dengan dan tanpa strict types</caption>
      <thead>
        <tr><th scope="col">Kondisi</th><th scope="col">Nilai dikirim</th><th scope="col">Yang diterima fungsi</th></tr>
      </thead>
      <tbody>
        <tr><td>Strict types aktif</td><td><code>5</code> ke parameter <code>float</code></td><td>Diterima, diubah jadi <code>5.0</code></td></tr>
        <tr><td>Strict types aktif</td><td><code>"abc"</code> ke parameter <code>int</code></td><td>Ditolak, galat <em>TypeError</em></td></tr>
        <tr><td>Tanpa strict types</td><td><code>"abc"</code> ke parameter <code>int</code></td><td>Diterima, jadi <code>0</code></td></tr>
      </tbody>
    </table>

    <div class="demo">
      <p class="demo-label">Pengecekan tipe oleh PHP</p>
<?php
      function panjang(string $teks): int
      {
          return strlen($teks);
      }

      echo '<p style="margin:.2rem 0">Panjang "Belajar": <strong>'
           . (int) panjang('Belajar') . '</strong></p>';
      echo '<p style="margin:.2rem 0">Panjang "": <strong>'
           . (int) panjang('') . '</strong></p>';
      echo '<p style="margin:0">Tipe nilai balik: <code>'
           . htmlspecialchars(gettype(panjang('abc')), ENT_QUOTES, 'UTF-8') . '</code></p>';
?>
    </div>

    <h3>Tipe union dan nilai nullable</h3>
    <p>
      Mulai PHP 8, satu parameter boleh menerima beberapa tipe dengan
      tanda <code>|</code>. Tanda <code>?</code> di depan tipe berarti
      nilainya boleh <code>null</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">union-nullable.php</div>
<pre><code>&lt;?php
function deskripsi(int|string $nilai): string
{
    return match (true) {
        is_int($nilai)  =&gt; 'Bilangan bulat ' . $nilai,
        default        =&gt; 'Teks: ' . $nilai,
    };
}

function namaLengkap(?string $nama): string
{
    return $nama ?? 'Tanpa nama';
}</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Tipe union dan nilai kosong</p>
<?php
      function deskripsi(int|string $nilai): string
      {
          if (is_int($nilai)) {
              return 'Bilangan bulat ' . $nilai;
          }
          return 'Teks: ' . $nilai;
      }

      function namaLengkap(?string $nama): string
      {
          return $nama ?? 'Tanpa nama';
      }

      echo '<p style="margin:.2rem 0">deskripsi(42): <strong>'
           . htmlspecialchars(deskripsi(42), ENT_QUOTES, 'UTF-8') . '</strong></p>';
      echo '<p style="margin:.2rem 0">deskripsi("halo"): <strong>'
           . htmlspecialchars(deskripsi('halo'), ENT_QUOTES, 'UTF-8') . '</strong></p>';
      echo '<p style="margin:0">namaLengkap(null): <strong>'
           . htmlspecialchars(namaLengkap(null), ENT_QUOTES, 'UTF-8') . '</strong></p>';
?>
    </div>

    <aside class="catatan">
      <strong>Strict types berlaku di file pemanggil</strong>
      Aturan ketatnya ditentukan oleh file yang memanggil fungsi, bukan
      file tempat fungsi itu didefinisikan. Kalau file A strict dan file B
      tidak, pemanggilan dari A tetap ketat.
    </aside>

    <aside class="tips">
      <strong>Jangan terlalu cepat memakai tipe gabungan</strong>
      Untuk beginners, tulis tipe yang jelas seperti <code>string</code>
      atau <code>int</code> dulu. Tipe union baru diperlukan saat
      pemanggil memang boleh mengirim beberapa bentuk nilai.
    </aside>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Scope: variabel global dan lokal</h2>

    <p>
      Variabel yang dibuat di dalam fungsi hanya hidup selama fungsi itu
      berjalan. Setelah fungsi selesai, variabel tersebut hilang. Ini
      disebut scope lokal, dan inilah yang membuat fungsi aman dipakai
      berulang kali.
    </p>

    <div class="kode">
      <div class="kode-judul">scope.php</div>
<pre><code>&lt;?php
$nilai = 100;              // global

function zeigtNilai(): void
{
    $nilai = 50;           // local, terpisah dari yang global
    echo $nilai . PHP_EOL; // 50
}

zeigtNilai();
echo $nilai . PHP_EOL;     // 100</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Variabel global dan lokal terpisah</p>
<?php
      $nilai = 100;

      function tunjukkanLokal(): void
      {
          $nilai = 50;
          echo '<p style="margin:0">Di dalam fungsi: <strong>' . (int) $nilai . '</strong></p>';
      }

      tunjukkanLokal();
      echo '<p style="margin:0">Di luar fungsi: <strong>' . (int) $nilai . '</strong></p>';
?>
    </div>

    <h3>Membaca variabel global dari dalam fungsi</h3>
    <p>
      Kata kunci <code>global</code> membuat variabel global bisa dibaca
      dan diubah di dalam fungsi. Ada juga <code>static</code> untuk
      mempertahankan nilai antar pemanggilan.
    </p>

    <div class="kode">
      <div class="kode-judul">global-dan-static.php</div>
<pre><code>&lt;?php
$total = 0;

function tambahTotal(int $n): void
{
    global $total;
    $total += $n;
}

tambahTotal(10);
tambahTotal(5);
echo $total;   // 15</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Counter dengan static</p>
<?php
      function hitungPanggilan(): int
      {
          static $jumlah = 0;
          $jumlah++;
          return $jumlah;
      }

      echo '<p style="margin:.2rem 0">Pemanggilan 1: <strong>' . (int) hitungPanggilan() . '</strong></p>';
      echo '<p style="margin:.2rem 0">Pemanggilan 2: <strong>' . (int) hitungPanggilan() . '</strong></p>';
      echo '<p style="margin:0">Pemanggilan 3: <strong>' . (int) hitungPanggilan() . '</strong></p>';
?>
    </div>

    <table>
      <caption>Macam variabel di dalam fungsi</caption>
      <thead>
        <tr><th scope="col">Kata kunci</th><th scope="col">Arti</th><th scope="col">Contoh</th></tr>
      </thead>
      <tbody>
        <tr><td>tidak ada</td><td>Variabel lokal, hilang setelah fungsi selesai.</td><td><code>$x = 1;</code></td></tr>
        <tr><td><code>global</code></td><td>Mengakses variabel global di luar fungsi.</td><td><code>global $x;</code></td></tr>
        <tr><td><code>static</code></td><td>Variabel lokal yang nilainya bertahan antar pemanggilan.</td><td><code>static $x = 0;</code></td></tr>
        <tr><td><code>$_GET</code> dan sejenisnya</td><td>Variabel bawaan PHP yang isinya datang dari permintaan pengguna.</td><td><code>$_GET['q']</code></td></tr>
      </tbody>
    </table>

    <aside class="peringatan">
      <strong>Hindari <code>global</code> sebisa mungkin</strong>
      Variabel global yang diubah dari banyak fungsi membuat program
      sulit dilacak: dari mana nilai itu berubah, sulit diketahui.
      Cara yang lebih aman adalah mengirim nilai sebagai parameter dan
      mengembalikan hasilnya.
    </aside>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> Closure, arrow function, dan fungsi bawaan</h2>

    <p>
      Closure adalah fungsi yang tidak punya nama dan bisa disimpan di
      variabel. Arrow function adalah bentuk penulisan yang lebih
      singkat untuk closure yang otomatis menangkap variabel dari
      lingkup di sekitarnya.
    </p>

    <div class="kode">
      <div class="kode-judul">closure.php</div>
<pre><code>&lt;?php
$duit = function (int $nilai) {
    return $nilai * 1000;
};

echo $duit(5);   // 5000</code></pre>
    </div>

    <div class="kode">
      <div class="kode-judul">arrow-function.php</div>
<pre><code>&lt;?php
$alas = 10;
$tinggi = 20;

$luas = fn (int $a, int $b): int =&gt; $a * $b;

echo $luas($alas, $tinggi);   // 200</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Closure dan arrow function dibandingkan</p>
<?php
      $tambahLima = function (int $x): int {
          return $x + 5;
      };

      $kaliDua = fn (int $x): int => $x * 2;

      echo '<table style="margin-bottom:0"><caption>Hasil dua bentuk fungsi</caption>';
      echo '<thead><tr><th scope="col">Fungsi</th><th scope="col">Argumen</th><th scope="col">Hasil</th></tr></thead><tbody>';
      echo '<tr><td>closure</td><td>10</td><td><strong>' . (int) $tambahLima(10) . '</strong></td></tr>';
      echo '<tr><td>arrow function</td><td>10</td><td><strong>' . (int) $kaliDua(10) . '</strong></td></tr>';
      echo '</tbody></table>';
?>
    </div>

    <h3>Closure sebagai nilai yang dikirim ke fungsi lain</h3>
    <p>
      Karena closure behave seperti nilai biasa, ia bisa dikirim sebagai
      parameter. Inilah cara kerja <code>array_map()</code>,
      <code>array_filter()</code>, dan <code>usort()</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">closure-sebagai-parameter.php</div>
<pre><code>&lt;?php
$angka = [1, 2, 3, 4, 5];

$hasil = array_map(fn (int $x): int =&gt; $x * $x, $angka);

print_r($hasil);   // [1, 4, 9, 16, 25]</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">array_map dengan arrow function</p>
<?php
      $angka = [1, 2, 3, 4, 5];
      $hasil = array_map(fn (int $x): int => $x * $x, $angka);

      echo '<p style="margin:.2rem 0">Asli: <code>'
           . htmlspecialchars(implode(', ', $angka), ENT_QUOTES, 'UTF-8') . '</code></p>';
      echo '<p style="margin:0">Kuadrat: <code>'
           . htmlspecialchars(implode(', ', $hasil), ENT_QUOTES, 'UTF-8') . '</code></p>';
?>
    </div>

    <h3>Fungsi bawaan yang paling sering dipakai</h3>
    <table>
      <caption>Daftar fungsi bawaan PHP</caption>
      <thead>
        <tr><th scope="col">Fungsi</th><th scope="col">Gunanya</th><th scope="col">Contoh hasil</th></tr>
      </thead>
      <tbody>
        <tr><td><code>count()</code></td><td>Menghitung jumlah elemen array.</td><td><code>count($a)</code></td></tr>
        <tr><td><code>array_sum()</code></td><td>Menjumlahkan seluruh nilai numerik.</td><td><code>array_sum($a)</code></td></tr>
        <tr><td><code>strlen()</code></td><td>Menghitung panjang string.</td><td><code>strlen($s)</code></td></tr>
        <tr><td><code>implode()</code></td><td>Menggabungkan elemen array jadi satu string.</td><td><code>implode(', ', $a)</code></td></tr>
        <tr><td><code>explode()</code></td><td>Memecah string jadi array.</td><td><code>explode(',', $s)</code></td></tr>
        <tr><td><code>number_format()</code></td><td>Memformat angka dengan pemisah ribuan.</td><td><code>number_format(1500)</code></td></tr>
        <tr><td><code>max()</code> / <code>min()</code></td><td>Mencari nilai terbesar dan terkecil.</td><td><code>max($a)</code></td></tr>
        <tr><td><code>in_array()</code></td><td>Mengecek apakah nilai ada di dalam array.</td><td><code>in_array('a', $a)</code></td></tr>
      </tbody>
    </table>

    <div class="demo">
      <p class="demo-label">Beberapa fungsi bawaan sekaligus</p>
<?php
      $harga = [15000, 32000, 8000, 27500];

      echo '<table style="margin-bottom:0"><caption>Ringkasan harga</caption>';
      echo '<thead><tr><th scope="col">Keterangan</th><th scope="col">Nilai</th></tr></thead><tbody>';
      echo '<tr><td>Jumlah item</td><td>' . (int) count($harga) . '</td></tr>';
      echo '<tr><td>Total</td><td>Rp ' . (int) array_sum($harga) . '</td></tr>';
      echo '<tr><td>Termurah</td><td>Rp ' . (int) min($harga) . '</td></tr>';
      echo '<tr><td>Termahal</td><td>Rp ' . (int) max($harga) . '</td></tr>';
      echo '<tr><td>Rata-rata</td><td>Rp ' . (int) round(array_sum($harga) / count($harga)) . '</td></tr>';
      echo '</tbody></table>';
?>
    </div>

    <aside class="catatan">
      <strong>Arrow function menangkap variabel secara otomatis</strong>
      Closure biasa harus menulis <code>use ($alas)</code> kalau mau
      memakai variabel luar. Arrow function (<code>fn</code>) capturing
      otomatis, jadi penulisan jauh lebih singkat.
    </aside>

    <aside class="tips">
      <strong>Fungsi kecil yang sering dipakai, buat sendiri</strong>
      Kalau menulis pola yang sama berulang kali, misalnya
      memotong teks atau memformat rupiah, jadikan fungsi.
     othelial Satu fungsi baik membuat file berikutnya lebih mudah
      ditulis.
    </aside>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Simpan di folder terpisah, misalnya
      <code>PHP/latihan-06/</code>.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat fungsi <code>sapaan(string $nama): string</code> yang
        mengembalikan sapaan lengkap, lalu panggil thrice untuk tiga
        nama berbeda.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat fungsi <code>luasSegitiga(float $alas, float $tinggi): float</code>
        dan <code>luasPersegi(float $sisi): float</code>, lalu tampilkan
        keduanya dalam bentuk tabel.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat fungsi berparameter <code>int $jumlah</code> yang
        mengembalikan teks seperti "3 barang" atau "1 barang" tanpa
        salah plural.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Buat fungsi <code>hitungDiskon(int $harga, int $persen): int</code>
        yang menolak persen di luar rentang 0 sampai 100 dengan
        <code>throw new InvalidArgumentException</code>.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Buat fungsi yang menerima callback closure, lalu pakai
        <code>array_map()</code> untuk mengubah array nama menjadi
        nama besar semua.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Buat fungsi <code>statistik(array $angka): array</code> yang
        mengembalikan jumlah, total, rata-rata, nilai terbesar, dan
        nilai terkecil sekaligus. Tangani array kosong dengan
        <code>throw new InvalidArgumentException</code>.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="05_perulangan.php">Materi 05: Perulangan</a>
    <a href="07_array.php">Materi 07: Array &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Materi 06 &middot; Fungsi &middot; Kurikulum PHP
  </div>
</footer>

</body>
</html>
