<?php
declare(strict_types=1);
header('Content-Type: text/html; charset=utf-8');
/*
  =============================================================================
  MATERI 04 - PERCABANGAN
  =============================================================================

  PRASYARAT : materi 03 (operator)
  ESTIMASI  : 40 menit
  FILE      : 01_dasar/04_percabangan.php

  PETA BAGIAN:
    1. if: satu kondisi
    2. if ... elseif ... else
    3. switch: perbandingan nilai tetap
    4. Operator ?: dan ?? sebagai percabangan ringkas
    5.(match) ekspresi dan statement percabangan tanpa batas
    6. Menulis percabangan yang rapi dan aman
    +  Latihan

  CATATAN:
    Kurung kurawal wajib ditulis setelah if, elseif, dan else. Tanpa
    kurung kurawal, PHP hanya mengambil SATURNYA statement sebagai isi
    percabangan.
  =============================================================================
*/
?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Materi 04 &mdash; Percabangan</title>
  <meta name="description" content="Materi PHP 04: percabangan if, elseif, else, switch, match, operator ternary, null coalescing, dan penulisan percabangan yang aman.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP &middot; 01_dasar &middot; Materi 04</p>
    <h1>Percabangan</h1>
    <p class="ringkas">
      Percabangan membuat program mengambil keputusan. Materi ini
      membahas <code>if</code>, <code>elseif</code>, <code>else</code>,
      <code>switch</code>, dan ekspresi <code>match</code>, lengkap
      dengan demo yang benar-benar dijalankan server.
    </p>
    <ul class="meta">
      <li>Level: pemula</li>
      <li>Estimasi: 40 menit</li>
      <li>Prasyarat: materi 03</li>
      <li>Butuh: PHP 8 + browser</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">if: satu kondisi</a></li>
      <li><a href="#bagian-2">if, elseif, else</a></li>
      <li><a href="#bagian-3">switch</a></li>
      <li><a href="#bagian-4">Ternary &amp; null coalescing</a></li>
      <li><a href="#bagian-5">Ekspresi match</a></li>
      <li><a href="#bagian-6">Percabangan yang rapi &amp; aman</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Menulis percabangan <code>if</code> satu kondisi dengan benar.</li>
      <li>Menyusun rantai <code>if ... elseif ... else</code> dan memahami urutan evaluasi cabang.</li>
      <li>Menggunakan <code>switch</code> untuk membandingkan nilai tetap.</li>
      <li>Memilih antara <code>switch</code>, <code>match</code>, dan rangkaian <code>if</code> sesuai kasusnya.</li>
      <li>Menggunakan operator ternary dan <code>??</code> sebagai percabangan ringkas.</li>
      <li>Menghindari jebakan kurung kurawal dan kondisi yang selalu bernilai benar.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> <code>if</code>: satu kondisi</h2>

    <p>
      Bentuk paling dasar percabangan: jalankan blok kode hanya bila
      kondisi bernilai benar (<code>true</code>).
    </p>

    <div class="kode">
      <div class="kode-judul">if.php</div>
<pre><code>&lt;?php
$umur = 21;

if ($umur &gt;= 17) {
    echo 'Kamu boleh membuat SIM.';
}</code></pre>
    </div>

    <p>
      Demo di bawah dijalankan server. Nilainya bisa kamu ubah sendiri
      di blok kode, lalu muat ulang halaman untuk melihat hasilnya
      berubah.
    </p>

    <div class="demo">
      <p class="demo-label">Percabangan if dijalankan server</p>
<?php
      $umur = 21;
      echo '<p style="margin:.2rem 0">Input: <code>$umur = ' . (int) $umur . '</code></p>';
      if ($umur >= 17) {
          echo '<p style="margin:.2rem 0">Hasil: <strong>Kamu boleh membuat SIM.</strong></p>';
      } else {
          echo '<p style="margin:0">Hasil: <strong>Belum boleh.</strong></p>';
      }
?>
    </div>

    <h3>Kondisi yang bernilai apa saja</h3>
    <p>
      PHP hanya membedakan <code>true</code> dan <code>false</code> saat
      mengevaluasi kondisi. Angka nol, string kosong, <code>null</code>,
      dan array kosong otomatis dianggap <code>false</code>.
    </p>

    <div class="demo">
      <p class="demo-label">Nilai mana yang dianggap benar?</p>
<?php
      $kandidat = [
          '0 (nol)'            => 0,
          '0.0'                => 0.0,
          '"" (string kosong)' => '',
          '"0" (nol dalam teks)' => '0',
          '"0.0"'              => '0.0',
          '"halo"'             => 'halo',
          '[] (array kosong)'  => [],
          'null'               => null,
          'true'               => true,
      ];
      foreach ($kandidat as $label => $nilai) {
          echo '<p style="margin:.2rem 0">' . htmlspecialchars($label, ENT_QUOTES, 'UTF-8')
             . ' &rarr; kondisi bernilai <strong>'
             . ($nilai ? 'true' : 'false') . '</strong></p>';
      }
?>
    </div>

    <aside class="catatan">
      <strong>Kenapa <code>"0.0"</code> dianggap benar</strong>
      String <code>"0"</code> dianggap <code>false</code> karena bisa
      dibaca sebagai angka nol. Tapi <code>"0.0"</code> bukan nol
      bulat, jadi dianggap <code>true</code>. Ini nuansa yang jarang
      terasa sampai programmu menghasilkan hasil aneh.
    </aside>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> <code>if</code>, <code>elseif</code>, <code>else</code></h2>

    <p>
      Untuk banyak kemungkinan, kita memakai rantai
      <code>if ... elseif ... else</code>. Hanya satu cabang yang
      dijalankan: PHP memeriksa dari atas ke bawah dan berhenti di
      cabang pertama yang kondisinya benar.
    </p>

    <div class="kode">
      <div class="kode-judul">grade.php</div>
<pre><code>&lt;?php
$nilai = 82;

if ($nilai &gt;= 85) {
    $grade = 'A';
} elseif ($nilai &gt;= 75) {
    $grade = 'B';
} elseif ($nilai &gt;= 60) {
    $grade = 'C';
} else {
    $grade = 'D';
}

echo 'Nilai ' . $nilai . ' mendapat grade ' . $grade;</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Grade dari beberapa nilai</p>
<?php
      $daftarNilai = [95, 82, 67, 41];
      foreach ($daftarNilai as $nilai) {
          if ($nilai >= 85) {
              $grade = 'A';
          } elseif ($nilai >= 75) {
              $grade = 'B';
          } elseif ($nilai >= 60) {
              $grade = 'C';
          } else {
              $grade = 'D';
          }
          echo '<p style="margin:.2rem 0">Nilai <strong>' . (int) $nilai
             . '</strong> &rarr; grade <strong>' . htmlspecialchars($grade, ENT_QUOTES, 'UTF-8') . '</strong></p>';
      }
?>
    </div>

    <h3>Urutan cabang penting</h3>
    <p>
      Karena PHP berhenti di cabang pertama yang cocok, meletakkan
      rentang yang lebih umum di atas akan membuat rentang yang lebih
      spesifik tidak pernah tereksekusi.
    </p>

    <div class="demo">
      <p class="demo-label">Benar vs salah urutan</p>
<?php
      $nilai = 50;

      // salah: rentang umum lebih dulu
      if ($nilai >= 40) {
          $hasilSalah = 'Lolos';
      } elseif ($nilai >= 60) {
          $hasilSalah = 'Lolos bersyarat';
      } else {
          $hasilSalah = 'Tidak lolos';
      }

      // benar: rentang spesifik lebih dulu
      if ($nilai >= 60) {
          $hasilBenar = 'Lolos bersyarat';
      } elseif ($nilai >= 40) {
          $hasilBenar = 'Lolos';
      } else {
          $hasilBenar = 'Tidak lolos';
      }

      echo '<p style="margin:.2rem 0">Urutan salah &rarr; <strong>' . htmlspecialchars($hasilSalah, ENT_QUOTES, 'UTF-8') . '</strong></p>';
      echo '<p style="margin:0">Urutan benar &rarr; <strong>' . htmlspecialchars($hasilBenar, ENT_QUOTES, 'UTF-8') . '</strong></p>';
?>
    </div>

    <aside class="peringatan">
      <strong>Kurung kurawal itu wajib</strong>
      Tanpa kurung kurawal, PHP hanya menganggap satu statement
      sebagai isi percabangan. Baris setelahnya berjalan <em>selalu</em>,
      apa pun hasilnya.
    </aside>

    <div class="kode">
      <div class="kode-judul">jebakan kurung kurawal</div>
<pre><code>&lt;?php
$stok = 0;

// jebakan: hanya baris pertama yang jadi isi if
if ($stok &gt; 0)
    echo 'Barang tersedia';
    echo 'Selalu tampil!';   // di luar if

// aman: pakai kurung kurawal
if ($stok &gt; 0) {
    echo 'Barang tersedia';
}
echo 'Selalu tampil!';</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Bukti jebakan kurung kurawal</p>
<?php
      $stok = 0;
      echo '<p style="margin:.2rem 0"><code>$stok = 0</code>, lalu:</p>';
      if ($stok > 0)
          echo '<p style="margin:.2rem 0">Barang tersedia</p>';
      echo '<p style="margin:.2rem 0">Baris tanpa kurung kurawal: <strong>Selalu tampil!</strong></p>';
?>
    </div>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> <code>switch</code></h2>

    <p>
      <code>switch</code> cocok ketika kita membandingkan satu nilai
      dengan sekumpulan nilai tetap. Contoh klasik: memetakan kode
      status pesanan ke label.
    </p>

    <div class="kode">
      <div class="kode-judul">switch.php</div>
<pre><code>&lt;?php
$status = 'diproses';

switch ($status) {
    case 'baru':
        $pesan = 'Pesanan baru masuk.';
        break;
    case 'diproses':
        $pesan = 'Pesanan sedang dikemas.';
        break;
    case 'dikirim':
        $pesan = 'Pesanan sudah dalam perjalanan.';
        break;
    default:
        $pesan = 'Status tidak dikenal.';
}

echo $pesan;</code></pre>
    </div>

    <table>
      <caption>Peran setiap bagian switch</caption>
      <thead>
        <tr><th scope="col">Bagian</th><th scope="col">Fungsi</th></tr>
      </thead>
      <tbody>
        <tr><td><code>case</code></td><td>Nilai yang dibandingkan, satu per baris.</td></tr>
        <tr><td><code>break</code></td><td>Menghentikan eksekusi switch. Tanpa ini, semua case berikutnya ikut dijalankan (<em>fall-through</em>).</td></tr>
        <tr><td><code>default</code></td><td>Dijalankan bila tidak ada case yang cocok.</td></tr>
      </tbody>
    </table>

    <div class="demo">
      <p class="demo-label">Status pesanan dipetakan</p>
<?php
      $statuses = ['baru', 'diproses', 'dikirim', 'batal'];
      foreach ($statuses as $status) {
          switch ($status) {
              case 'baru':
                  $pesan = 'Pesanan baru masuk.';
                  break;
              case 'diproses':
                  $pesan = 'Pesanan sedang dikemas.';
                  break;
              case 'dikirim':
                  $pesan = 'Pesanan sudah dalam perjalanan.';
                  break;
              case 'batal':
                  $pesan = 'Pesanan dibatalkan pengguna.';
                  break;
              default:
                  $pesan = 'Status tidak dikenal.';
          }
          echo '<p style="margin:.2rem 0"><code>' . htmlspecialchars($status, ENT_QUOTES, 'UTF-8')
             . '</code> &rarr; <strong>' . htmlspecialchars($pesan, ENT_QUOTES, 'UTF-8') . '</strong></p>';
      }
?>
    </div>

    <h3>Fall-through tanpa <code>break</code></h3>
    <p>
      Tanpa <code>break</code>, PHP terus berjalan ke case berikutnya
      sampai ketemu <code>break</code> atau <code>default</code>.
      Kadang ini disengaja (menyusun daftar), kadang jadi bug.
    </p>

    <div class="demo">
      <p class="demo-label">Efek lupa menulis break</p>
<?php
      $angka = 2;
      echo '<p style="margin:.2rem 0">Dengan <code>break</code>:</p>';
      switch ($angka) {
          case 1:
              echo '<p style="margin:.2rem 0">satu</p>';
              break;
          case 2:
              echo '<p style="margin:.2rem 0">dua</p>';
              break;
          case 3:
              echo '<p style="margin:0">tiga</p>';
              break;
      }
      echo '<p style="margin:.6rem 0">Tanpa <code>break</code>:</p>';
      switch ($angka) {
          case 1:
              echo '<p style="margin:.2rem 0">satu</p>';
          case 2:
              echo '<p style="margin:.2rem 0">dua</p>';
          case 3:
              echo '<p style="margin:0">tiga</p>';
      }
?>
    </div>

    <aside class="tips">
      <strong>Alternatif yang lebih aman</strong>
      <code>match</code> (dibahas di bagian 5) menggantikan
      <code>switch</code> untuk perbandingan nilai: tidak ada
      fall-through, dan bisa mengembalikan nilai.
    </aside>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Ternary dan null coalescing sebagai percabangan</h2>

    <p>
      Untuk keputusan sederhana yang hanya menghasilkan satu nilai,
      operator ternary jauh lebih ringkas daripada <code>if</code>
      penuh.
    </p>

    <div class="kode">
      <div class="kode-judul">ringkas.php</div>
<pre><code>&lt;?php
$saldo = 15000;
$harga = 25000;

// panjang
if ($saldo &gt;= $harga) {
    $hasil = 'Bisa beli';
} else {
    $hasil = 'Uang tidak cukup';
}

// ringkas
$hasil = $saldo &gt;= $harga ? 'Bisa beli' : 'Uang tidak cukup';

// nilai bawaan kalau form belum diisi
$kota = $_POST['kota'] ?? 'Tidak diketahui';</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Ternary untuk status saldo</p>
<?php
      $saldo  = 15000;
      $harga  = 25000;
      $hasil  = $saldo >= $harga ? 'Bisa beli' : 'Uang tidak cukup';
      $kota   = null;
      $kotaBawaan = $kota ?? 'Tidak diketahui';

      echo '<p style="margin:.2rem 0">Saldo Rp ' . (int) $saldo . ', harga Rp ' . (int) $harga
         . ' &rarr; <strong>' . htmlspecialchars($hasil, ENT_QUOTES, 'UTF-8') . '</strong></p>';
      echo '<p style="margin:.2rem 0">Kota (nilai <code>null</code>) &rarr; <strong>'
         . htmlspecialchars($kotaBawaan, ENT_QUOTES, 'UTF-8') . '</strong></p>';
      echo '<p style="margin:0">Kota (nilai <code>""</code>) dengan <code>??</code> &rarr; <strong>'
         . htmlspecialchars(('' ?? 'Tidak diketahui'), ENT_QUOTES, 'UTF-8') . '</strong></p>';
?>
    </div>

    <aside class="catatan">
      <strong>Perhatikan <code>??</code> versus <code>?:</code></strong>
      Untuk nilai <code>""</code> (string kosong), <code>??</code>
      mempertahankan string kosong itu, sedangkan <code>?:</code>
      menggantinya dengan nilai bawaan. Untuk input form, <code>??</code>
      biasanya lebih sesuai karena string kosong memang jawaban
      pengguna.
    </aside>

    <h3>Ternary tanpa nilai ulang</h3>
    <p>
      Bentuk <code>$x ?: $y</code> berarti "pakai <code>$x</code> kalau
      tidak kosong, selain itu <code>$y</code>". Bentuk
      <code>$x ?? $y</code> berarti "pakai <code>$x</code> kalau bukan
      <code>null</code>, selain itu <code>$y</code>".
    </p>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Ekspresi <code>match</code></h2>

    <p>
      <code>match</code> diperkenalkan di PHP 8. Bentuknya mirip
      <code>switch</code>, tapi bekerja sebagai <em>ekspresi</em>:
      hasilnya bisa langsung dipakai, dan setiap cabang hanya boleh
      mengembalikan satu nilai.
    </p>

    <div class="kode">
      <div class="kode-judul">match.php</div>
<pre><code>&lt;?php
$status = 'diproses';

$pesan = match ($status) {
    'baru'      =&gt; 'Pesanan baru masuk.',
    'diproses'  =&gt; 'Pesanan sedang dikemas.',
    'dikirim'   =&gt; 'Pesanan sudah dalam perjalanan.',
    default     =&gt; 'Status tidak dikenal.',
};

echo $pesan;</code></pre>
    </div>

    <table>
      <caption>Perbedaan switch dan match</caption>
      <thead>
        <tr><th scope="col">Aspek</th><th scope="col">switch</th><th scope="col">match</th></tr>
      </thead>
      <tbody>
        <tr><td>Jenis</td><td>Statement</td><td>Ekspresi (menghasilkan nilai)</td></tr>
        <tr><td>Perbandingan</td><td>Longgar (<code>==</code>)</td><td>Ketat (<code>===</code>)</td></tr>
        <tr><td>Fall-through</td><td>Bisa, tanpa <code>break</code></td><td>Tidak pernah</td></tr>
        <tr><td>Tanpa <code>default</code></td><td>Tidak error</td><td>Error: <code>UnhandledMatchError</code></td></tr>
      </tbody>
    </table>

    <div class="demo">
      <p class="demo-label">match dan switch pada data yang sama</p>
<?php
      $kode = 'B';

      $hasilMatch = match ($kode) {
          'A' => 'Sangat baik',
          'B' => 'Baik',
          'C' => 'Cukup',
          default => 'Perlu perbaikan',
      };

      switch ($kode) {
          case 'A': $hasilSwitch = 'Sangat baik'; break;
          case 'B': $hasilSwitch = 'Baik'; break;
          case 'C': $hasilSwitch = 'Cukup'; break;
          default:  $hasilSwitch = 'Perlu perbaikan';
      }

      echo '<p style="margin:.2rem 0">Kode <code>' . htmlspecialchars($kode, ENT_QUOTES, 'UTF-8')
         . '</code> &rarr; match: <strong>' . htmlspecialchars($hasilMatch, ENT_QUOTES, 'UTF-8') . '</strong></p>';
      echo '<p style="margin:0">Kode <code>' . htmlspecialchars($kode, ENT_QUOTES, 'UTF-8')
         . '</code> &rarr; switch: <strong>' . htmlspecialchars($hasilSwitch, ENT_QUOTES, 'UTF-8') . '</strong></p>';
?>
    </div>

    <h3>match dengan beberapa kondisi</h3>
    <p>
      Karena <code>match</code> membandingkan dengan ketat, untuk
      rentang angka tetap gunakan <code>switch</code> atau rantai
      <code>if</code>. <code>match</code> unggul saat nilainya berupa
      daftar tetap.
    </p>

    <div class="demo">
      <p class="demo-label">match pada nilai yang tidak dikenali</p>
<?php
      $kode = 'Z';
      $hasil = match ($kode) {
          'A' => 'Sangat baik',
          'B' => 'Baik',
          default => 'Tidak dikenal: ' . $kode,
      };
      echo '<p style="margin:0">Hasil: <strong>' . htmlspecialchars($hasil, ENT_QUOTES, 'UTF-8') . '</strong></p>';
?>
    </div>

    <aside class="peringatan">
      <strong><code>match</code> tanpa <code>default</code> melempar error</strong>
      Berbeda dengan <code>switch</code>, <code>match</code> yang tidak
      menemukan kecocokan dan tidak punya <code>default</code> akan
      melempar <code>UnhandledMatchError</code>. Ini sebenarnya
      bagus: kondisi tak terduga langsung ketahuan.
    </aside>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> Menulis percabangan yang rapi dan aman</h2>

    <p>
      Beberapa aturan praktis yang dipakai konsisten di kurikulum ini.
    </p>

    <table>
      <caption>Checklist percabangan</caption>
      <thead>
        <tr><th scope="col">Aturan</th><th scope="col">Contoh</th></tr>
      </thead>
      <tbody>
        <tr><td>Selalu pakai kurung kurawal</td><td><code>if ($a &gt; 1) { ... }</code></td></tr>
        <tr><td>Pakai <code>===</code> saat membandingkan nilai</td><td><code>if ($status === 'baru')</code></td></tr>
        <tr><td>Jangan pakai <code>=</code> di dalam kondisi</td><td><code>$a == 5</code>, bukan <code>$a = 5</code></td></tr>
        <tr><td>Pakai <code>elseif</code> (bukan <code>else if</code>)</td><td><code>} elseif ($b) {</code></td></tr>
        <tr><td>Validasi input sebelum dipakai</td><td><code>isset($_POST['x']) &amp;&amp; $_POST['x'] !== ''</code></td></tr>
        <tr><td>Indentasi 4 spasi di dalam blok</td><td>Isi blok menjorok satu tingkat.</td></tr>
      </tbody>
    </table>

    <h3>Validasi sebelum memakai data</h3>
    <p>
      Data dari form selalu berupa string dan bisa kosong atau tidak
      dikirim sama sekali. Pola aman: cek keberadaan, cek kosong, baru
      pakai.
    </p>

    <div class="kode">
      <div class="kode-judul">validasi.php</div>
<pre><code>&lt;?php
$nama = trim((string) ($_POST['nama'] ?? ''));

if ($nama === '') {
    $pesan = 'Nama wajib diisi.';
} else {
    $pesan = 'Halo, ' . htmlspecialchars($nama, ENT_QUOTES, 'UTF-8');
}</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Berbagai kondisi input form</p>
<?php
      $simulasi = [
          'Tidak dikirim'      => null,
          'Kosong'            => '',
          'Hanya spasi'       => '   ',
          'Ada isinya'        => 'Sari',
      ];
      foreach ($simulasi as $label => $mentah) {
          $nama = trim((string) ($mentah ?? ''));
          if ($nama === '') {
              $pesan = 'Nama wajib diisi.';
          } else {
              $pesan = 'Halo, ' . $nama;
          }
          echo '<p style="margin:.2rem 0">' . htmlspecialchars($label, ENT_QUOTES, 'UTF-8')
             . ' &rarr; <strong>' . htmlspecialchars($pesan, ENT_QUOTES, 'UTF-8') . '</strong></p>';
      }
?>
    </div>

    <aside class="tips">
      <strong>Bedakan <code>elseif</code> dan <code>else if</code></strong>
      <code>elseif</code> adalah satu kata kunci: seluruh rantai
      dihitung sebagai satu percabangan. <code>else if</code> berarti
      <code>else</code> yang isinya <code>if</code> baru, dan
      perilakunya bisa berbeda saat ada operator <code>elseif</code>
      sesudahnya. Selalu tulis <code>elseif</code>.
    </aside>

    <aside class="catatan">
      <strong>Waspadai kondisi yang selalu benar</strong>
      <code>if ($nama = 'Sari')</code> akan selalu bernilai benar
      karena operator <code>=</code> menugaskan nilai.-if dengan
      penugasan adalah bug yang mahal karena sulit terlihat
      dari kode sekilas. Gunakan <code>===</code>.
    </aside>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Simpan di folder terpisah, misalnya
      <code>PHP/latihan-04/</code>.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat file yang memeriksa apakah sebuah angka genap atau ganjil.
        Tampilkan pesannya dengan <code>if</code> dan <code>else</code>.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Tuliskan program konversi nilai huruf <code>A</code>,
        <code>B</code>, <code>C</code> ke nilai angka memakai
        <code>switch</code>. Pastikan setiap case punya <code>break</code>.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Ubah program nilai huruf tadi ke <code>match</code>. Catat apa
        yang berubah ketika inputnya berupa angka, bukan huruf.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Buat program diskon bertingkat: pembelian di atas 500.000 mendapat
        20 persen, di atas 200.000 mendapat 10 persen, selain itu tanpa
        diskon. Gunakan rantai <code>if ... elseif ... else</code> dengan
        urutan yang benar.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Tulis program yang mencari angka terbesar dari sebuah array
        dengan <code>match</code> atau <code>if</code>, lalu tampilkan
        hasilnya bersama nilai kedua terbesar.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Bangun fungsi <code>statusPesanan(string $status): string</code>
        yang memakai <code>match</code> dan mengembalikan pesan berbeda
        untuk setiap status, termasuk status tak dikenal. Tambahkan
        validasi: status yang kosong harus mengembalikan pesan
        tersendiri sebelum masuk <code>match</code>.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="03_operator.php">Materi 03: Operator</a>
    <a href="05_perulangan.php">Materi 05: Perulangan &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Materi 04 &middot; Percabangan &middot; Kurikulum PHP
  </div>
</footer>

</body>
</html>
