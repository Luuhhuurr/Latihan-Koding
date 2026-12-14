<?php
declare(strict_types=1);
header('Content-Type: text/html; charset=utf-8');
/*
  =============================================================================
  MATERI 05 - PERULANGAN
  =============================================================================

  PRASYARAT : materi 04 (percabangan)
  ESTIMASI  : 40 menit
  FILE      : 01_dasar/05_perulangan.php

  PETA BAGIAN:
    1. for: mengulang dengan hitungan tertentu
    2. while: mengulang selama kondisi benar
    3. foreach: mengulang isi array atau objek
    4. do ... while: minimal satu kali jalan
    5. Menghentikan dan melewati perulangan
    6. Perulangan bersarang dan perhitungan
    +  Latihan

  CATATAN:
    Perulangan tak terbatas (while true, for tanpa batas) wajib punya
    jalan keluar: break, return, atau throw. Kalau tidak, programmu
    berjalan selamanya dan server kehabisan memori.
  =============================================================================
*/
?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Materi 05 &mdash; Perulangan</title>
  <meta name="description" content="Materi PHP 05: perulangan for, while, foreach, do while, break, continue, perulangan bersarang, dan perhitungan vanilla.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP &middot; 01_dasar &middot; Materi 05</p>
    <h1>Perulangan</h1>
    <p class="ringkas">
      Perulangan menjalankan satu blok kode berkali-kali. Materi ini
     Membahas keempat bentuk perulangan di PHP, cara menghentikan atau
      melewati iterasi, serta kapan memakai masing-masing bentuk.
    </p>
    <ul class="meta">
      <li>Level: pemula</li>
      <li>Estimasi: 40 menit</li>
      <li>Prasyarat: materi 04</li>
      <li>Butuh: PHP 8 + browser</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">Perulangan for</a></li>
      <li><a href="#bagian-2">Perulangan while</a></li>
      <li><a href="#bagian-3">Perulangan foreach</a></li>
      <li><a href="#bagian-4">do ... while</a></li>
      <li><a href="#bagian-5">break &amp; continue</a></li>
      <li><a href="#bagian-6">Perulangan bersarang</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Menulis perulangan <code>for</code> dengan batas awal, batas akhir, dan langkah.</li>
      <li>Menulis perulangan <code>while</code> yang berhenti pada kondisi tertentu.</li>
      <li>Mengiterasi array dengan <code>foreach</code> beserta nilai kuncinya.</li>
      <li>Membedakan <code>while</code> dan <code>do ... while</code> dari sisi urutan pemeriksaan kondisi.</li>
      <li>Menghentikan iterasi dengan <code>break</code> dan melewatinya dengan <code>continue</code>.</li>
      <li>Menghindari perulangan tak terbatas yang menguras memori server.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> Perulangan <code>for</code></h2>

    <p>
      <code>for</code> dipakai ketika kamu tahu berapa kali perulangan
      harus berjalan. Tiga bagiannya: inisialisasi, kondisi, dan
      penambah.
    </p>

    <div class="kode">
      <div class="kode-judul">for.php</div>
<pre><code>&lt;?php
for ($i = 1; $i &lt;= 5; $i++) {
    echo 'Perulangan ke-' . $i . PHP_EOL;
}</code></pre>
    </div>

    <p>
      Urutan eksekusinya: <code>$i = 1</code> (sekali), lalu cek
      <code>$i &lt;= 5</code>; kalau benar, jalankan blok; lalu
      <code>$i++</code>; lalu cek lagi.
    </p>

    <div class="demo">
      <p class="demo-label">for dari 1 sampai 5</p>
<?php
      for ($i = 1; $i <= 5; $i++) {
          echo '<p style="margin:.2rem 0">Perulangan ke-<strong>' . (int) $i . '</strong></p>';
      }
?>
    </div>

    <h3>Hitungan mundur</h3>
    <p>
      Arah langkah bisa dibalik. Dengan <code>$i--</code> atau
      <code>$i -= 2</code>, perulangan berjalan dari angka besar ke
      kecil.
    </p>

    <div class="demo">
      <p class="demo-label">Hitung mundur dari 10, langkah 3</p>
<?php
      $langkah = [];
      for ($i = 10; $i > 0; $i -= 3) {
          $langkah[] = $i;
      }
      echo '<p style="margin:0"><code>' . htmlspecialchars(implode(', ', $langkah), ENT_QUOTES, 'UTF-8')
         . '</code></p>';
?>
    </div>

    <h3>Mencetak angka genap 1 sampai 20</h3>
    <div class="demo">
      <p class="demo-label">Dengan continue (bagian 5)</p>
<?php
      $genap = [];
      for ($i = 1; $i <= 20; $i++) {
          if ($i % 2 !== 0) {
              continue;
          }
          $genap[] = $i;
      }
      echo '<p style="margin:0">' . htmlspecialchars(implode(', ', $genap), ENT_QUOTES, 'UTF-8') . '</p>';
?>
    </div>

    <aside class="catatan">
      <strong>Hindari batas atas yang berubah di tengah loop</strong>
      Menulis <code>$i &lt;= count($data)</code> di dalam kondisi
      berulang memanggil <code>count()</code> tiap iterasi. Simpan
      jumlahnya di variabel sebelum loop
      (<code>$jumlah = count($data);</code>) lalu pakai
      <code>$i &lt; $jumlah</code>.
    </aside>

    <aside class="peringatan">
      <strong>Perulangan tak terbatas</strong>
      <code>for ($i = 0; $i &gt;= 0; $i++)</code> tidak pernah berhenti
      karena <code>$i</code> selalu bertambah. Kalau memang ingin
      perulangan tak terbatas, tulis <code>while (true)</code> agar
      jelas disengaja, dan pastikan ada <code>break</code> di dalamnya.
    </aside>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> Perulangan <code>while</code></h2>

    <p>
      <code>while</code> mengulang selama kondisinya benar. Cocok saat
      jumlah perulangan tidak diketahui di awal, misalnya menunggu
      sampai input pengguna valid.
    </p>

    <div class="kode">
      <div class="kode-judul">while.php</div>
<pre><code>&lt;?php
$stok = 5;

while ($stok &gt; 0) {
    echo 'Mengambil barang, sisa ' . $stok . PHP_EOL;
    $stok--;
}

echo 'Stok habis';</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">while mengurangi stok</p>
<?php
      $stok = 5;
      while ($stok > 0) {
          echo '<p style="margin:.2rem 0">Mengambil barang, sisa <strong>' . (int) $stok . '</strong></p>';
          $stok--;
      }
      echo '<p style="margin:0"><strong>Stok habis</strong></p>';
?>
    </div>

    <h3>Variabel penghitung harus ada</h3>
    <p>
      Kalau kondisi tidak pernah berubah, <code>while</code> berjalan
      selamanya. Pastikan ada baris yang memperbarui nilai penghitung
      di dalam blok.
    </p>

    <div class="kode">
      <div class="kode-judul">dua versi while</div>
<pre><code>&lt;?php
// benar: penghitung bertambah
$i = 0;
while ($i &lt; 3) {
    echo $i;
    $i++;
}

// salah: $i tidak pernah berubah -&gt; loop tak terbatas
$i = 0;
while ($i &lt; 3) {
    echo $i;
}</code></pre>
    </div>

    <aside class="tips">
      <strong>Cara aman menghentikan program yang macet</strong>
      Kalau halaman kamu tidak mau selesai saat server dijalankan
      dari command line, tekan <kbd>Ctrl</kbd> + <kbd>C</kbd> di
      terminal untuk menghentikan eksekusi.
    </aside>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> Perulangan <code>foreach</code></h2>

    <p>
      <code>foreach</code> mengiterasi isi array atau objek. Ini bentuk
      yang paling sering dipakai di PHP karena aman, jelas, dan tidak
      perlu mengelola index secara manual.
    </p>

    <div class="kode">
      <div class="kode-judul">foreach.php</div>
<pre><code>&lt;?php
$buah = ['Apel', 'Jeruk', 'Mangga'];

foreach ($buah as $nama) {
    echo $nama . PHP_EOL;
}

// dengan kunci
$umur = ['Andi' =&gt; 20, 'Budi' =&gt; 25];

foreach ($umur as $nama =&gt; $nilai) {
    echo $nama . ' berumur ' . $nilai . PHP_EOL;
}</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">foreach pada array berindeks</p>
<?php
      $buah = ['Apel', 'Jeruk', 'Mangga'];
      foreach ($buah as $nama) {
          echo '<p style="margin:.2rem 0">Buah: <strong>' . htmlspecialchars($nama, ENT_QUOTES, 'UTF-8') . '</strong></p>';
      }
?>
    </div>

    <div class="demo">
      <p class="demo-label">foreach pada array asosiatif</p>
<?php
      $siswa = [
          'Andi' => 20,
          'Budi' => 25,
          'Citra' => 23,
      ];
      echo '<table style="margin-bottom:0"><caption>Data siswa</caption>';
      echo '<thead><tr><th scope="col">Nama</th><th scope="col">Umur</th></tr></thead><tbody>';
      foreach ($siswa as $nama => $umur) {
          echo '<tr><td>' . htmlspecialchars($nama, ENT_QUOTES, 'UTF-8') . '</td>'
             . '<td>' . (int) $umur . '</td></tr>';
      }
      echo '</tbody></table>';
?>
    </div>

    <h3>Key dan value terpisah</h3>
    <p>
      Bentuk <code>foreach ($array as $key =&gt; $value)</code> memberi
      keduanya. Bentuk <code>foreach ($array as $value)</code> hanya
      memberi nilainya.
    </p>

    <div class="demo">
      <p class="demo-label">Key dan value</p>
<?php
      $stok = ['Kaos' => 5, 'Topi' => 12, 'Tas' => 3];
      foreach ($stok as $barang => $jumlah) {
          echo '<p style="margin:.2rem 0"><code>' . htmlspecialchars($barang, ENT_QUOTES, 'UTF-8')
             . '</code> &rarr; <strong>' . (int) $jumlah . '</strong> unit</p>';
      }
      echo '<p style="margin:0">Total unit: <strong>' . (int) array_sum($stok) . '</strong></p>';
?>
    </div>

    <aside class="catatan">
      <strong>Struktur data lain</strong>
      selain array, <code>foreach</code> juga bisa mengiterasi
      objek (<code>Traversable</code>) dan hasil dari fungsi seperti
      <code>glob()</code> atau <code>scandir()</code>.
    </aside>

    <aside class="peringatan">
      <strong>Jangan ubah array saat diiterasi</strong>
      Menambah atau menghapus elemen di dalam <code>foreach</code>
      membuat hasilnya tidak terduga. Kalau memang perlu memfilter,
      buat array baru di luar loop lalu iterasi array baru itu.
    </aside>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Perulangan <code>do ... while</code></h2>

    <p>
      <code>do ... while</code> menjalankan blok <strong>minimal satu
      kali</strong>, baru memeriksa kondisinya. Berbeda dengan
      <code>while</code> yang mengecek kondisi lebih dulu.
    </p>

    <div class="kode">
      <div class="kode-judul">do-while.php</div>
<pre><code>&lt;?php
$percobaan = 0;

do {
    $percobaan++;
    echo 'Percobaan ke-' . $percobaan . PHP_EOL;
} while ($percobaan &lt; 3);</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">do while: minimal satu kali jalan</p>
<?php
      $percobaan = 0;
      do {
          $percobaan++;
          echo '<p style="margin:.2rem 0">Percobaan ke-<strong>' . (int) $percobaan . '</strong></p>';
      } while ($percobaan < 3);
?>
    </div>

    <h3>Perbandingan while dan do while</h3>
    <p>
      Dengan kondisi yang langsung salah, hasilnya berbeda total.
    </p>

    <div class="demo">
      <p class="demo-label">Kondisi langsung salah: 0 &lt; 0</p>
<?php
      $nilaiWhile = 0;
      while ($nilaiWhile < 0) {
          $nilaiWhile++;
      }
      $jumlahWhile = $nilaiWhile;

      $nilaiDo = 0;
      $jumlahDo = 0;
      do {
          $nilaiDo++;
          $jumlahDo++;
      } while ($nilaiDo < 0);

      echo '<p style="margin:.2rem 0"><code>while</code> &rarr; blok dijalankan <strong>' . (int) $jumlahWhile . ' kali</strong></p>';
      echo '<p style="margin:0"><code>do while</code> &rarr; blok dijalankan <strong>' . (int) $jumlahDo . ' kali</strong></p>';
?>
    </div>

    <aside class="tips">
      <strong>Kapan memakai <code>do while</code></strong>
      Kasus klasik: memvalidasi input pengguna. Minimal satu
      pertanyaan harus diajukan, baru program boleh berhenti saat
      jawaban sudah benar.
    </aside>

    <div class="kode">
      <div class="kode-judul">simulasi validasi input</div>
<pre><code>&lt;?php
$jawaban = '';
$percobaan = 0;

do {
    $percobaan++;
    // di aplikasi nyata, nilai ini berasal dari form
    $jawaban = ['salah', 'salah', 'benar'][$percobaan - 1] ?? 'benar';
} while ($jawaban !== 'benar' &amp;&amp; $percobaan &lt; 5);</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Simulasi perulangan validasi</p>
<?php
      $jawaban = '';
      $percobaan = 0;
      do {
          $percobaan++;
          $jawaban = ['salah', 'salah', 'benar'][$percobaan - 1] ?? 'benar';
          echo '<p style="margin:.2rem 0">Percobaan ' . (int) $percobaan . ': <strong>'
             . htmlspecialchars($jawaban, ENT_QUOTES, 'UTF-8') . '</strong></p>';
      } while ($jawaban !== 'benar' && $percobaan < 5);
?>
    </div>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Menghentikan dan melewati perulangan</h2>

    <p>
      Dua kata kunci ini mengatur alur di dalam loop.
      <code>break</code> menghentikan seluruh perulangan,
      <code>continue</code> melewati sisanya dan lanjut ke iterasi
      berikutnya.
    </p>

    <table>
      <caption>Perbedaan break dan continue</caption>
      <thead>
        <tr><th scope="col">Kata kunci</th><th scope="col">Efek</th><th scope="col">Dipakai untuk</th></tr>
      </thead>
      <tbody>
        <tr><td><code>break</code></td><td>Keluar dari perulangan sepenuhnya.</td><td>Menemukan hasil yang dicari, keluar dari loop.</td></tr>
        <tr><td><code>continue</code></td><td>Lompat ke iterasi berikutnya.</td><td>Melewati data yang tidak relevan.</td></tr>
        <tr><td><code>return</code></td><td>Keluar dari fungsi.</td><td>Menghentikan pencarian dan mengembalikan nilai.</td></tr>
      </tbody>
    </table>

    <div class="kode">
      <div class="kode-judul">break-dan-continue.php</div>
<pre><code>&lt;?php
// break: berhenti saat menemukan target
$data = [3, 7, 11, 15, 21];
$target = 15;

foreach ($data as $angka) {
    if ($angka === $target) {
        echo 'Target ditemukan' . PHP_EOL;
        break;
    }
}

// continue: lewati angka ganjil
for ($i = 1; $i &lt;= 10; $i++) {
    if ($i % 2 !== 0) {
        continue;
    }
    echo $i . ' ';
}</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">break: mencari target</p>
<?php
      $data = [3, 7, 11, 15, 21];
      $target = 15;
      foreach ($data as $angka) {
          if ($angka === $target) {
              echo '<p style="margin:0">Target <strong>' . (int) $target . '</strong> ditemukan.</p>';
              break;
          }
      }
?>
    </div>

    <div class="demo">
      <p class="demo-label">continue: hanya angka genap 1 sampai 10</p>
<?php
      $hasil = [];
      for ($i = 1; $i <= 10; $i++) {
          if ($i % 2 !== 0) {
              continue;
          }
          $hasil[] = $i;
      }
      echo '<p style="margin:0">' . htmlspecialchars(implode(', ', $hasil), ENT_QUOTES, 'UTF-8') . '</p>';
?>
    </div>

    <aside class="catatan">
      <strong><code>continue</code> versi PHP 7.3+</strong>
      <code>continue 2;</code> berarti lanjut ke perulangan di luar
      level kedua. Ini berguna untuk perulangan bersarang, tapi
      menulisnya membuat alur sulit dilacak. Untuk pemula, pakai
      <code>continue</code> polos saja.
    </aside>

    <div class="demo">
      <p class="demo-label">Mencari nilai terbesar lalu berhenti</p>
<?php
      $angka = [12, 45, 7, 88, 23];
      $terbesar = $angka[0];
      foreach ($angka as $nilai) {
          if ($nilai > $terbesar) {
              $terbesar = $nilai;
          }
      }
      echo '<p style="margin:0">Nilai terbesar: <strong>' . (int) $terbesar . '</strong></p>';
?>
    </div>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> Perulangan bersarang</h2>

    <p>
      Perulangan di dalam perulangan dipakai untuk memproses data
      dua dimensi, seperti tabel atau daftar bersarang.
    </p>

    <div class="kode">
      <div class="kode-judul">nested.php</div>
<pre><code>&lt;?php
$tabel = [
    ['Andi', 20, 'Jakarta'],
    ['Budi', 25, 'Bandung'],
    ['Citra', 23, 'Surabaya'],
];

foreach ($tabel as $baris) {
    echo $baris[0] . ' berumur ' . $baris[1] . PHP_EOL;
}</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Isi tabel yang ditampilkan lewat foreach</p>
<?php
      $tabel = [
          ['Andi', 20, 'Jakarta'],
          ['Budi', 25, 'Bandung'],
          ['Citra', 23, 'Surabaya'],
      ];
      echo '<table style="margin-bottom:0"><caption>Daftar siswa</caption>';
      echo '<thead><tr><th scope="col">Nama</th><th scope="col">Umur</th><th scope="col">Kota</th></tr></thead><tbody>';
      foreach ($tabel as $baris) {
          echo '<tr><td>' . htmlspecialchars($baris[0], ENT_QUOTES, 'UTF-8') . '</td>'
             . '<td>' . (int) $baris[1] . '</td>'
             . '<td>' . htmlspecialchars($baris[2], ENT_QUOTES, 'UTF-8') . '</td></tr>';
      }
      echo '</tbody></table>';
?>
    </div>

    <h3>Membuat tabel HTML dari data</h3>
    <p>
      Ini pola yang sangat sering dipakai: data dari database atau
      array, lalu di-loop menjadi baris tabel.
    </p>

    <div class="demo">
      <p class="demo-label">Perulangan di dalam perulangan (tabel)</p>
<?php
      $bulan = [1, 2, 3];
      $hariKerja = [20, 22, 19];

      echo '<table style="margin-bottom:0"><caption>Rekap absensi</caption>';
      echo '<thead><tr><th scope="col">Bulan</th><th scope="col">Hari kerja</th></tr></thead><tbody>';
      foreach ($bulan as $index => $nilaiBulan) {
          echo '<tr><td>Bulan ' . (int) $nilaiBulan . '</td>'
             . '<td>' . (int) $hariKerja[$index] . ' hari</td></tr>';
      }
      echo '</tbody></table>';
?>
    </div>

    <aside class="peringatan">
      <strong>Hati-hati dengan indeks</strong>
      Mengakses <code>$hariKerja[$index]</code> aman selama kedua
      array punya panjang sama dan urutan sama. Kalau data bisa
      berbeda panjang, cek dulu
      (<code>isset($hariKerja[$index])</code>) atau gunakan
      <code>??</code>.
    </aside>

    <h3>Menjumlahkan dengan perulangan</h3>
    <div class="demo">
      <p class="demo-label">Total nilai dan rata-rata</p>
<?php
      $nilai = [78, 85, 90, 66];
      $total = 0;
      foreach ($nilai as $n) {
          $total += $n;
      }
      $rata = $total / count($nilai);
      echo '<p style="margin:.2rem 0">Total: <strong>' . (int) $total . '</strong></p>';
      echo '<p style="margin:.2rem 0">Jumlah data: <strong>' . (int) count($nilai) . '</strong></p>';
      echo '<p style="margin:0">Rata-rata: <strong>' . htmlspecialchars(number_format($rata, 1, ',', '.'), ENT_QUOTES, 'UTF-8') . '</strong></p>';
?>
    </div>

    <aside class="tips">
      <strong>Pilih bentuk perulangan dengan kriteria jelas</strong>
      <code>foreach</code> untuk array, <code>for</code> untuk hitungan
      diketahui, <code>while</code> untuk kondisi yang bergantung pada
      data. Kalau ragu, <code>foreach</code> hampir selalu pilihan
      teraman.
    </aside>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Simpan di folder terpisah, misalnya
      <code>PHP/latihan-05/</code>.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Cetak angka 1 sampai 10 dengan <code>for</code>, masing-masing
        di baris berbeda.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Cetak angka genap dari 2 sampai 20 dengan <code>for</code> dan
        <code>continue</code>.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat array berisi lima nama, lalu cetak semuanya dengan
        <code>foreach</code>. Tambahkan nomor urut di depan setiap nama.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Buat program yang menghitung faktorial (5! = 120) dengan
        <code>while</code> atau <code>for</code>.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Dari array harga barang, cari harga termurah dan termahal dengan
        <code>foreach</code> dan <code>break</code> ketika sudah yakin.
        Tampilkan selisihnya.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Buat program kasir: daftar barang (kode, nama, harga) disimpan
        sebagai array asosiatif bersarang. Perulangan luar untuk setiap
        barang, perulangan dalam untuk memproses barang yang dibeli.
        Hitung total belanja dan tampilkan struk.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="04_percabangan.php">Materi 04: Percabangan</a>
    <a href="06_fungsi.php">Materi 06: Fungsi &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Materi 05 &middot; Perulangan &middot; Kurikulum PHP
  </div>
</footer>

</body>
</html>
