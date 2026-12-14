<?php
declare(strict_types=1);
header('Content-Type: text/html; charset=utf-8');
/*
  =============================================================================
  MATERI 02 - VARIABEL & TIPE DATA
  =============================================================================

  PRASYARAT : materi 01 (mengenal PHP, cara menjalankan)
  ESTIMASI  : 35 menit
  FILE      : 01_dasar/02_variabel_tipe_data.php

  PETA BAGIAN:
    1. Variabel: penamaan, tanda $
    2. Konstanta: const dan define
    3. Tipe data dasar: int, float, string, bool
    4. Tipe khusus: null, array, object
    5. Melihat tipe: var_dump, gettype, cast
    6. Cek keberadaan: isset, empty, null coalescing
    +  Latihan

  CATATAN:
    declare(strict_types=1) di baris pertama mengubah cara PHP memperlakukan
    tipe:Operasi antar tipe tidak lagi diam-diam dikonversi. Ini juicy
   .good, tapi mengubahnya jadi TypeError yang harus dibaca.
  =============================================================================
*/
?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Materi 02 &mdash; Variabel &amp; Tipe Data</title>
  <meta name="description" content="Materi PHP 02: variabel, konstanta, tipe data dasar, null, array, object, var_dump, gettype, cast, isset, dan null coalescing.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP &middot; 01_dasar &middot; Materi 02</p>
    <h1>Variabel &amp; Tipe Data</h1>
    <p class="ringkas">
      Setiap nilai di PHP punya tipe, dan setiap nilai yang bisa berubah
      disimpan dalam variabel. Materi ini membahas cara menamai variabel,
      menyimpan konstanta, mengenali tipe data, serta membedakan nilai
      yang ada dari nilai yang <code>null</code>.
    </p>
    <ul class="meta">
      <li>Level: pemula</li>
      <li>Estimasi: 35 menit</li>
      <li>Prasyarat: materi 01</li>
      <li>Butuh: PHP 8 + browser</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">Variabel</a></li>
      <li><a href="#bagian-2">Konstanta</a></li>
      <li><a href="#bagian-3">Tipe data dasar</a></li>
      <li><a href="#bagian-4">Null, array, object</a></li>
      <li><a href="#bagian-5">Melihat tipe &amp; cast</a></li>
      <li><a href="#bagian-6">isset, empty, null coalescing</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Menyimpan dan mengambil nilai dalam variabel dengan aturan penamaan yang benar.</li>
      <li>Membuat konstanta dengan <code>const</code> dan <code>define()</code>.</li>
      <li>Membedakan tipe <code>int</code>, <code>float</code>, <code>string</code>, dan <code>bool</code>.</li>
      <li>Memeriksa tipe data menggunakan <code>var_dump()</code> dan <code>gettype()</code>.</li>
      <li>Mengubah tipe secara eksplisit dengan operator cast.</li>
      <li>Menggunakan <code>isset()</code>, <code>empty()</code>, dan <code>??</code> untuk menangani nilai yang mungkin tidak ada.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> Variabel: penamaan, tanda <code>$</code></h2>

    <p>
      Variabel adalah "kotak berlabel" untuk menyimpan nilai. Di PHP, nama
      variabel selalu diawali tanda dolar <code>$</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">variabel.php</div>
<pre><code>&lt;?php
$nama  = 'Sari';
$umur  = 21;
$aktif = true;

echo $nama;
echo ' berumur ' . $umur . ' tahun';</code></pre>
    </div>

    <p>
      Baris <code>$nama = 'Sari';</code> berarti: buat variabel bernama
      <code>nama</code> yang isinya teks <code>Sari</code>. Tanda
      <code>=</code> di sini adalah
      <strong>operator assignment</strong>, bukan tanda matematika.
    </p>

    <h3>Aturan penamaan</h3>
    <table>
      <caption>Aturan nama variabel PHP</caption>
      <thead>
        <tr><th scope="col">Aturan</th><th scope="col">Boleh</th><th scope="col">Tidak boleh</th></tr>
      </thead>
      <tbody>
        <tr>
          <td>Harus diawali <code>$</code></td>
          <td><code>$total</code></td>
          <td><code>total</code></td>
        </tr>
        <tr>
          <td>Huruf, angka, dan <code>_</code></td>
          <td><code>$total_harga2</code></td>
          <td><code>$total-harga</code>, <code>$2total</code></td>
        </tr>
        <tr>
          <td>Case-sensitive (huruf besar-kecil dibeda)</td>
          <td><code>$Total</code> &ne; <code>$total</code></td>
          <td>Menyebutnya sama padahal berbeda</td>
        </tr>
        <tr>
          <td>Tidak boleh diawali <code>__</code></td>
          <td><code>$__nilai</code> (dihindari)</td>
          <td><code>$__nilai</code> (reserved)</td>
        </tr>
      </tbody>
    </table>

    <p>
      Nama variabel dalam PHP boleh mengandung byte non-ASCII, tapi ada
      jebakan di dalamnya: bisa muncul di satu tempat dan hilang di tempat lain
      karena perbedaan encoding editor. Pakai nama Latin sederhana.
    </p>

    <aside class="tips">
      <strong>Konvensi penamaan</strong>
      <code>camelCase</code> untuk variabel (<code>$totalHarga</code>),
      <code>UPPER_SNAKE</code> untuk konstanta (<code>MAX_ITEM</code>).
      Konsisten dari file pertama, DEBUG-mu jadi jauh lebih mudah.
    </aside>

    <h3>Mengubah nilai</h3>
    <p>
      Variabel bisa diganti isinya kapan saja. Tanda <code>=</code> selalu
      menimpa nilai sebelumnya.
    </p>

    <div class="demo">
      <p class="demo-label">Nilai variabel yang berubah</p>
<?php
      $stok = 10;
      echo '<p style="margin:.2rem 0">Awal: <strong>' . (int) $stok . '</strong></p>';
      $stok = $stok - 3;
      echo '<p style="margin:.2rem 0">Setelah dikurangi 3: <strong>' . (int) $stok . '</strong></p>';
      $stok += 5;
      echo '<p style="margin:0">Setelah ditambah 5: <strong>' . (int) $stok . '</strong></p>';
?>
    </div>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> Konstanta</h2>

    <p>
      Konstanta adalah nilai yang <strong>tidak boleh diubah</strong> selama
      program berjalan. Dipakai untuk nilai tetap seperti URL database,
      batas maksimum, atau versi aplikasi.
    </p>

    <table>
      <caption>Dua cara membuat konstanta</caption>
      <thead>
        <tr><th scope="col">Cara</th><th scope="col">Contoh</th><th scope="col">Catatan</th></tr>
      </thead>
      <tbody>
        <tr>
          <td><code>const</code></td>
          <td><code>const MAX_ITEM = 10;</code></td>
          <td>Perkompilasi waktu, yang recommended. Failing ada <code>const</code> di dalam fungsi.</td>
        </tr>
        <tr>
          <td><code>define()</code></td>
          <td><code>define('MAX_ITEM', 10);</code></td>
          <td>Wajib di dalam fungsi atau di dalam array. Nilai bisa berupa ekspresi.</td>
        </tr>
      </tbody>
    </table>

    <div class="kode">
      <div class="kode-judul">konstanta.php</div>
<pre><code>&lt;?php
const APP_NAME    = 'Toko Sederhana';
const PAJAK       = 0.11;
const VERSI       = '1.0.0';

define('MAX_ITEM', 50);

echo APP_NAME;              // Toko Sederhana
echo MAX_ITEM;              // 50
echo number_format(1000 * (1 + PAJAK), 0, ',', '.');</code></pre>
    </div>

    <p>
      Perhatikan konstanta tidak pakai tanda <code>$</code>. Mengaksesnya
      cukup menyebut namanya langsung.
    </p>

    <div class="demo">
      <p class="demo-label">Konstanta yang benar-benar dipakai server</p>
<?php
      const APP_NAME = 'Toko Sederhana';
      const PAJAK    = 0.11;
      define('MAX_ITEM', 50);
      $harga = 1000;
      echo '<p style="margin:.2rem 0">Aplikasi: <strong>' . htmlspecialchars(APP_NAME, ENT_QUOTES, 'UTF-8') . '</strong></p>';
      echo '<p style="margin:.2rem 0">Pajak: <strong>' . (int) (PAJAK * 100) . '%</strong></p>';
      echo '<p style="margin:.2rem 0">Harga + pajak: <strong>Rp ' . number_format($harga * (1 + PAJAK), 0, ',', '.') . '</strong></p>';
      echo '<p style="margin:0">Batas item per order: <strong>' . (int) MAX_ITEM . '</strong></p>';
?>
    </div>

    <aside class="peringatan">
      <strong>Mencoba mengubah konstanta</strong>
      PHP versi modern melempar <code>Error: Cannot modify constant</code>.
      Ini memang bagus: bug akibat mengubah "nilai tetap" langsung ketahuan
      di baris mana.
    </aside>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> Tipe data dasar</h2>

    <p>
      PHP punya empat tipe data dasar yang paling sering dipakai. Nilai
      menentukan tipe, dan PHP bisa mengubahnya sendiri saat operasi.
    </p>

    <table>
      <caption>Tipe data dasar PHP</caption>
      <thead>
        <tr>
          <th scope="col">Tipe</th>
          <th scope="col">Contoh nilai</th>
          <th scope="col">Keterangan</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td><code>int</code></td>
          <td><code>42</code>, <code>-7</code></td>
          <td>Bilangan bulat, tanpa titik desimal.</td>
        </tr>
        <tr>
          <td><code>float</code></td>
          <td><code>3.14</code>, <code>-0.5</code></td>
          <td>Bilangan pecahan (double precision).</td>
        </tr>
        <tr>
          <td><code>string</code></td>
          <td><code>'Halo'</code>, <code>"Halo"</code></td>
          <td>Teks. Penutupan <code>'</code> atau <code>"</code> wajib.</td>
        </tr>
        <tr>
          <td><code>bool</code></td>
          <td><code>true</code>, <code>false</code></td>
          <td>Dua nilai: ya atau tidak.</td>
        </tr>
      </tbody>
    </table>

    <h3>Aturan tanda kutip</h3>
    <ul>
      <li>Tanda kutip <strong>s Tunggal</strong>: apa pun di dalamnya literal.
        <code>$nama</code> tidak berubah, teksnya tampil persis.</li>
      <li>Tanda kutip <strong>ganda</strong>: bisa menyisipkan variabel.
        <code>"Halo $nama"</code> menampilkan nilainya.</li>
      <li>Karakter <code>$</code> di dalam string perlu ditulis
        <code>\$</code> agar tidak dianggap variabel.</li>
    </ul>

    <div class="kode">
      <div class="kode-judul">beda kutip tunggal dan ganda</div>
<pre><code>&lt;?php
$nama = 'Sari';

// salah kutip tunggal: variabel tidak dihitung
echo 'Halo $nama';     // Hasil: Halo $nama

// kutip ganda: variabel dihitung
echo "Halo $nama";     // Hasil: Halo Sari

// dua-duanya bisa pakai variabel lewat konkurensi
echo 'Halo ' . $nama;  // Hasil: Halo Sari</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Hasil perbandingan bentuk penulisan</p>
<?php
      $nama = 'Sari';
      echo '<p style="margin:.2rem 0"><code>\'Halo $nama\'</code> &rarr; <strong>' . htmlspecialchars('Halo $nama', ENT_QUOTES, 'UTF-8') . '</strong></p>';
      echo '<p style="margin:.2rem 0"><code>"Halo $nama"</code> &rarr; <strong>' . htmlspecialchars("Halo $nama", ENT_QUOTES, 'UTF-8') . '</strong></p>';
      echo '<p style="margin:0"><code>\'Halo \' . $nama</code> &rarr; <strong>' . htmlspecialchars('Halo ' . $nama, ENT_QUOTES, 'UTF-8') . '</strong></p>';
?>
    </div>

    <aside class="catatan">
      <strong>Kenapa ada dua bentuk kutip</strong>
      Bentuk dengan <code>.</code> (konkurensi) paling aman untuk nilai
      dinamis karena tidak pernah salahartikan karakter khusus. Bentuk
      <code>"$var"</code> lebih enak dibaca, tapi hati-hati kalau teksnya
      mengandung tanda kutip pengguna.
    </aside>

    <h3>Boolean</h3>
    <p>
      Boolean hanya punya dua nilai, tapi PHP_rbanyak nilai lain yang
      otomatis dianggap <code>false</code> saat dipakai sebagai kondisi:
    </p>

    <div class="kode">
      <div class="kode-judul">nilai yang dianggap FALSE</div>
<pre><code>false, 0, 0.0, "", "0", [], null</code></pre>
    </div>

    <p>
      Perhatikan <code>"0"</code> (nol dalam teks) juga dianggap false, tapi
      <code>"0.0"</code> dan <code>"00"</code> dianggap true. Nuansa seperti
      ini yang sering bikin bug.
    </p>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Null, array, object</h2>

    <p>
      Selain empat tipe dasar, ada tiga tipe lain yang wajib dikenali sejak
      awal.
    </p>

    <div class="grid-3">
      <div class="kartu">
        <h3><code>null</code></h3>
        <p>Nilai "tidak ada". Variabel yang belum diisi bernilai
          <code>null</code>.</p>
      </div>
      <div class="kartu">
        <h3><code>array</code></h3>
        <p>Kumpulan nilai berurutan atau berpasangan. Materi 07 khusus
          membahas ini.</p>
      </div>
      <div class="kartu">
        <h3><code>object</code></h3>
        <p>Kumpulan nilai bernama. Diperkenalkan di materi 11 (kelas OOP).</p>
      </div>
    </div>

    <p>
      Variabel yang dideklarasikan tanpa nilai otomatis bertipe
      <code>null</code>. <code>null</code> juga dipakai untuk menandai
      "tidak ditemukan" saat mencari data.
    </p>

    <div class="demo">
      <p class="demo-label">Variable yang belum diisi</p>
<?php
      $belumDiisi;
      $sudahDiisi = null;
      $tipe1 = gettype($belumDiisi);
      $tipe2 = gettype($sudahDiisi);
      echo '<p style="margin:.2rem 0"><code>$belumDiisi</code> &rarr; tipe <strong>' . htmlspecialchars((string) $tipe1, ENT_QUOTES, 'UTF-8') . '</strong>, <code>var_dump</code>: <strong>' . htmlspecialchars(var_export($belumDiisi, true), ENT_QUOTES, 'UTF-8') . '</strong></p>';
      echo '<p style="margin:0"><code>$sudahDiisi = null</code> &rarr; tipe <strong>' . htmlspecialchars((string) $tipe2, ENT_QUOTES, 'UTF-8') . '</strong></p>';
?>
    </div>

    <aside class="tips">
      <strong>Bedakan "kosong" dan "nol"</strong>
      <code>null</code> berarti tidak ada nilai sama sekali.
      <code>0</code> berarti ada nilainya, tapi nol. Untuk uang, lebih aman
      pakai <code>null</code> daripada <code>0</code> sebagai tanda "belum
      diisi", supaya tidak tercampur dengan diskon nol.
    </aside>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Melihat tipe &amp; mengubah tipe (cast)</h2>

    <p>
      Saat debugging, cara paling cepat memahami sebuah nilai adalah
      melihat tipe dan nilainya sekaligus. <code>var_dump()</code>
      keduanya.
    </p>

    <table>
      <caption>Fungsi diagnostik</caption>
      <thead>
        <tr><th scope="col">Fungsi</th><th scope="col">Kegunaan</th></tr>
      </thead>
      <tbody>
        <tr><td><code>var_dump($v)</code></td><td>Tampilkan tipe + nilai + panjang string.</td></tr>
        <tr><td><code>gettype($v)</code></td><td>Kembalikan nama tipe sebagai string.</td></tr>
        <tr><td><code>var_export($v)</code></td><td>Tampilkan nilai dalam format kode PHP.</td></tr>
        <tr><td><code>get_debug_type($v)</code></td><td>Versi modern dari <code>gettype</code>, lebih deskriptif.</td></tr>
      </tbody>
    </table>

    <div class="kode">
      <div class="kode-judul">diagnostik.php</div>
<pre><code>&lt;?php
$angka   = 42;
$desimal = 3.14;
$teks    = 'Halo';
$status  = true;

var_dump($angka);
var_dump($desimal);
var_dump($teks);
var_dump($status);

echo gettype($angka);   // integer</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">var_dump untuk beberapa tipe</p>
      <pre style="margin:0;white-space:pre-wrap"><code>&lt;?php
$angka   = 42;
$desimal = 3.14;
$teks    = 'Halo';
$status  = true;
$kosong  = null;

var_dump($angka);
var_dump($desimal);
var_dump($teks);
var_dump($status);
var_dump($kosong);</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Hasil var_dump-nya (dijalankan server)</p>
      <pre style="margin:0;white-space:pre-wrap"><code><?php
      $angka   = 42;
      $desimal = 3.14;
      $teks    = 'Halo';
      $status  = true;
      $kosong  = null;
      echo htmlspecialchars(var_export($angka, true), ENT_QUOTES, 'UTF-8') . "\n";
      echo htmlspecialchars(var_export($desimal, true), ENT_QUOTES, 'UTF-8') . "\n";
      echo htmlspecialchars(var_export($teks, true), ENT_QUOTES, 'UTF-8') . "\n";
      echo htmlspecialchars(var_export($status, true), ENT_QUOTES, 'UTF-8') . "\n";
      echo htmlspecialchars(var_export($kosong, true), ENT_QUOTES, 'UTF-8') . "\n";
?></code></pre>
    </div>

    <h3>Mengubah tipe secara eksplisit (cast)</h3>
    <p>
      Cast ditulis di depan nilai, dipaling tanda kurung. Contoh:
      <code>(int) $teks</code>, <code>(string) $angka</code>,
      <code>(float) $angka</code>, <code>(bool) $angka</code>.
    </p>

    <table>
      <caption>Hasil cast dari string <code>"42"</code></caption>
      <thead>
        <tr><th scope="col">Cast</th><th scope="col">Hasil</th><th scope="col">Catatan</th></tr>
      </thead>
      <tbody>
        <tr><td><code>(int)</code></td><td><code>42</code></td><td>Angka desimal jadi dipotong, bukan dibulatkan.</td></tr>
        <tr><td><code>(float)</code></td><td><code>42.0</code></td><td>Selalu ada bagian desimal.</td></tr>
        <tr><td><code>(string)</code></td><td><code>"42"</code></td><td>Angka jadi teks.</td></tr>
        <tr><td><code>(bool)</code></td><td><code>true</code></td><td>Angka nol jadi <code>false</code>.</td></tr>
      </tbody>
    </table>

    <div class="demo">
      <p class="demo-label">Contoh cast pada data dari form</p>
<?php
      $inputTeks = '  25 ';
      $inputAngka = '25';
      echo '<p style="margin:.2rem 0">Input mentah: <code>' . htmlspecialchars($inputTeks, ENT_QUOTES, 'UTF-8') . '</code></p>';
      echo '<p style="margin:.2rem 0">(int) &rarr; <strong>' . (int) $inputTeks . '</strong> (tipe ' . htmlspecialchars(get_debug_type((int) $inputTeks), ENT_QUOTES, 'UTF-8') . ')</p>';
      echo '<p style="margin:.2rem 0">(float) &rarr; <strong>' . (float) $inputTeks . '</strong></p>';
      echo '<p style="margin:.2rem 0">(string) &rarr; <strong>' . htmlspecialchars((string) $inputAngka, ENT_QUOTES, 'UTF-8') . '</strong></p>';
      echo '<p style="margin:0">(int) dari <code>"3.7"</code> &rarr; <strong>' . (int) '3.7' . '</strong> (bukan 4)</p>';
?>
    </div>

    <aside class="peringatan">
      <strong>Perhatikan tanda kutip</strong>
      <code>(int) "42"</code> menghasilkan <code>42</code>, dan
      <code>(int) "42abc"</code> juga menghasilkan <code>42</code> tanpa
      error. Karena itu meng-cast input pengguna tanpa validasi bisa
      menghasilkan angka yang tidak kamu maksud. Validasi dulu, baru cast.
    </aside>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> isset, empty, dan null coalescing</h2>

    <p>
      Sebelum memakai nilai dari form, array, atau database, kamu perlu tahu
      apakah nilainya benar-benar ada. PHP punya beberapa alat untuk itu.
    </p>

    <table>
      <caption>Perbandingan alat pemeriksaan nilai</caption>
      <thead>
        <tr>
          <th scope="col">Alat</th>
          <th scope="col">Arti</th>
          <th scope="col">Catatan</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td><code>isset($v)</code></td>
          <td>Ada dan bukan <code>null</code></td>
          <td>Tidak error kalau variabel belum dideklarasikan.</td>
        </tr>
        <tr>
          <td><code>empty($v)</code></td>
          <td>Kosong: <code>null</code>, <code>0</code>, <code>""</code>,
            <code>"0"</code>, <code>[]</code>, <code>false</code></td>
          <td>Kebalikan dari isset, tapi sedikit lebih longgar.</td>
        </tr>
        <tr>
          <td><code>??</code></td>
          <td>Nilai bawaan bila <code>null</code></td>
          <td>Operator, bukan fungsi. Bentuknya: <code>$a ?? $b</code>.</td>
        </tr>
        <tr>
          <td><code>??=</code></td>
          <td>Assign bila <code>null</code></td>
          <td>VersiOperator dari <code>??</code>.</td>
        </tr>
      </tbody>
    </table>

    <div class="kode">
      <div class="kode-judul">pemeriksaan nilai</div>
<pre><code>&lt;?php
$harga = null;

if (isset($harga)) {
    echo 'Harga ada: ' . $harga;
} else {
    echo 'Harga belum diisi';
}

// bentuk singkat dengan operator null coalescing
echo $harga ?? 'Harga belum diisi';

// bentuk singkat dengan ?: (elvis)
echo $harga ?: 'Harga belum diisi';</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Berbagai kondisi nilai</p>
<?php
      $data = [
          'nama'  => 'Sari',
          'umur'  => 0,
          'email' => null,
      ];

      $cek = function (string $label, mixed $nilai): void {
          echo '<p style="margin:.2rem 0">' . htmlspecialchars($label, ENT_QUOTES, 'UTF-8')
             . ' &rarr; isset: <strong>' . (isset($nilai) ? 'ya' : 'tidak')
             . '</strong>, empty: <strong>' . (empty($nilai) ? 'ya' : 'tidak')
             . '</strong>, ?? : <strong>'
             . htmlspecialchars((string) ($nilai ?? 'nilai bawaan'), ENT_QUOTES, 'UTF-8')
             . '</strong></p>';
      };
      $cek('$data["nama"]', $data['nama']);
      $cek('$data["umur"]', $data['umur']);
      $cek('$data["email"]', $data['email']);
      $cek('$data["alamat"]', $data['alamat'] ?? null);
?>
    </div>

    <p>
      Perhatikan <code>$data['alamat']</code>: indeks itu tidak ada sama
      sekali. Akses langsung <code>$data['alamat']</code> tanpa
      <code>isset</code> atau <code>??</code> akan memicu warning
      <code>Undefined array key</code>.
    </p>

    <aside class="catatan">
      <strong>isset vs empty</strong>
      <code>isset</code> hanya menanyakan "apakah ada". <code>empty</code>
      menanyakan "apakah nilai ini dianggap kosong". Untuk nilai
      <code>0</code> atau <code>"0"</code>, keduanya berbeda jawaban.
      Kalau hanya ingin tahu "ada atau tidak", pakai <code>isset</code>.
    </aside>

    <aside class="tips">
      <strong>strict_types=1</strong>
      Di file ini, <code>declare(strict_types=1);</code> aktif. Artinya
      <code>"5" + 5</code> tidak lagi jadi <code>10</code>, melainkan
      melempar <code>TypeError</code>. Ini memangdesired: lebih baik error
      daripada menghasilkan angka yang salah diam-diam.
    </aside>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Letakkan file latihan di folder terpisah, misalnya
      <code>PHP/latihan-02/</code>.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat variabel <code>$nama</code>, <code>$umur</code>, dan
        <code>$kota</code>. Tampilkan ketiganya dengan <code>echo</code> dan
        <code>&lt;?= ?&gt;</code> di dalam HTML.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat konstanta <code>const PAJAK = 0.11;</code> dan hitung harga
        akhir dari harga 25000. Tampilkan hasilnya dengan
        <code>number_format()</code>.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Pointolehngan dengan <code>var_dump()</code> terhadap lima nilai:
        <code>7</code>, <code>7.5</code>, <code>"7"</code>, <code>true</code>,
        <code>null</code>. Tuliskan tipe masing-masing di bawah output.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Ambil nilai <code>"3.9"</code>, <code>"8abc"</code>, dan
        <code>""</code>. Gunakan <code>(int)</code> pada ketiganya lalu
        jelaskan hasilnya dengan kalimatmu sendiri.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Buat array asosiatif berisi data produk (nama, harga, stok) dengan
        dua produk. Gunakan <code>isset()</code> dan <code>??</code> saat
        menampilkan harga, sehingga tidak ada warning ketika satu produk
        belum punya harga.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Tulis fungsi kecil <code>ringkasan(array $produk): string</code>
        yang mengembalikan ringkasan seperti "2 produk, total Rp 375.000".
        Gunakan <code>count()</code>, <code>array_sum()</code>, dan
        <code>array_column()</code>.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="01_mengenal_php.php">Materi 01: Mengenal PHP</a>
    <a href="03_operator.php">Materi 03: Operator &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Materi 02 &middot; Variabel &amp; Tipe Data &middot; Kurikulum PHP
  </div>
</footer>

</body>
</html>
