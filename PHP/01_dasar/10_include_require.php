<?php
declare(strict_types=1);
header('Content-Type: text/html; charset=utf-8');
/*
  =============================================================================
  MATERI 10 - INCLUDE & REQUIRE
  =============================================================================

  PRASYARAT : materi 06 (fungsi), materi 09 (form)
  ESTIMASI  : 45 menit
  FILE      : 01_dasar/10_include_require.php

  PETA BAGIAN:
    1. Kenapa kode perlu dipisah
    2. include dan require
    3. include_once dan require_once
    4. Jalur relatif dan __DIR__
    5. Mengambil nilai balik dari include
    6. Variabel di dalam berkas yang diinclude
    7. include untuk template halaman
    +  Latihan

  CATATAN:
    Halaman ini memakai partial/header.php dan partial/footer.php
    dari folder partial/. Buka lewat server statis atau PHP
    built-in server supaya include bekerja.
  =============================================================================
*/

/* Nilai yang dipakai oleh partial/header.php */
$judulMateri = 'Include & Require';
$deskripsi   = 'Materi PHP 10: memecah kode menjadi beberapa berkas, perbedaan include dan require, jalur relatif yang aman, dan memakai partial untuk template halaman.';
$jalurAssets = '../assets';
$kicker      = 'PHP &middot; 01_dasar &middot; Materi 10';
$ringkas     = 'Include dan require membuat satu program bisa disusun dari beberapa berkas. Materi ini membahas kapan memakai yang mana, cara menulis jalur yang aman, dan cara memakai partial supaya halaman tidak berulang.';
$daftarMeta  = [
    'Level: pemula',
    'Estimasi: 45 menit',
    'Prasyarat: materi 06 dan 09',
    'Butuh: PHP 8 + browser',
];

/* Isi halaman ini */
$navBawah = [
    ['href' => '../index.html', 'label' => 'Daftar materi', 'panah' => '&larr;'],
    ['href' => '09_form_superglobal.php', 'label' => 'Materi 09: Form & Superglobal'],
    ['href' => '../02_lanjutan/11_kelas_oop.php', 'label' => 'Materi 11: Class & OOP', 'panah' => '&rarr;'],
];

require __DIR__ . '/partial/header.php';
?>
  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">Kenapa kode perlu dipisah</a></li>
      <li><a href="#bagian-2">Include dan require</a></li>
      <li><a href="#bagian-3">include_once dan require_once</a></li>
      <li><a href="#bagian-4">Jalur relatif dan __DIR__</a></li>
      <li><a href="#bagian-5">Mengambil nilai balik dari include</a></li>
      <li><a href="#bagian-6">Variabel di dalam berkas yang diinclude</a></li>
      <li><a href="#bagian-7">Include untuk template halaman</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Menjelaskan alasan program besar dipecah menjadi beberapa berkas.</li>
      <li>Memilih antara <code>include</code> dan <code>require</code>.</li>
      <li>Menggunakan varian <code>once</code> agar berkas tidak dimuat dua kali.</li>
      <li>Menulis jalur berkas yang aman dari mana pun halaman dipanggil.</li>
      <li>Mengambil nilai dari berkas yang diinclude.</li>
      <li>Menyusun template halaman memakai partial.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> Kenapa kode perlu dipisah</h2>

    <p>
      Program yang ditulis dalam satu berkas cepat menjadi sulit dirawat.
      Saat baris saling berpotongan, perubahan satu bagian bisa
      merusak bagian lain tanpa disadari.
    </p>

    <p>
      Memecah kode ke beberapa berkas memberi beberapa keuntungan:
    </p>

    <ul>
      <li>Bagian yang sama bisa dipakai di banyak halaman tanpa disalin.</li>
      <li>Setiap berkas punya satu tanggung jawab yang jelas.</li>
      <li>Perubahan pada satu bagian tidak menyentuh bagian lain.</li>
      <li>Berkas bisa dibaca sendiri tanpa membuka seluruh program.</li>
    </ul>

    <div class="kode">
      <div class="kode-judul">struktur-berkas.php</div>
<pre><code>├── config.php          // pengaturan umum
├── functions.php       // fungsi-fungsi pembantu
├── partial/
│   ├── header.php      // kerangka atas halaman
│   └── footer.php      // kerangka bawah halaman
├── index.php           // halaman utama
└── profil.php          // halaman profil</code></pre>
    </div>

    <aside class="catatan">
      <strong>Perhatikan folder partial</strong>
      Berkas yang hanya berisi potongan halaman, bukan program utuh,
      biasanya dikumpulkan dalam satu folder supaya mudah dibedakan.
    </aside>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> Include dan require</h2>

    <p>
      <code>include</code> memasukkan isi berkas lain ke dalam program
      pada saat baris itu dijalankan. <code>require</code> bekerja
      sama, tapi berhenti dan melempar error fatal kalau berkasnya
      tidak ditemukan.
    </p>

    <div class="kode">
      <div class="kode-judul">dasar.php</div>
<pre><code>&lt;?php
// Kalau berkas tidak ada: program lanjut dengan peringatan
include 'fungsi-helper.php';

// Kalau berkas tidak ada: program berhenti total
require 'config.php';</code></pre>
    </div>

    <table>
      <caption>Perbedaan include dan require</caption>
      <thead>
        <tr>
          <th scope="col">Berkas tidak ditemukan</th>
          <th scope="col">include</th>
          <th scope="col">require</th>
        </tr>
      </thead>
      <tbody>
        <tr><td>Keluhan</td><td>Peringatan</td><td>Error fatal</td></tr>
        <tr><td>Program lanjut</td><td>Ya</td><td>Tidak</td></tr>
        <tr><td>Cocok untuk</td><td>Template opsional</td><td>Berkas wajib</td></tr>
      </tbody>
    </table>

    <p>
      Aturan praktisnya: pakai <code>require</code> untuk berkas yang
      memang harus ada, misalnya konfigurasi dan kelas inti. Pakai
      <code>include</code> untuk berkas yang sifatnya opsional, misalnya
      potongan tampilan yang mungkin tidak dipakai.
    </p>

    <aside class="tips">
      <strong>Sebaiknya pakai require</strong>
      Hampir semua berkas memang wajib ada. <code>include</code>
      yang diam-diam gagal membuat bug yang sulit dilacak.
    </aside>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> include_once dan require_once</h2>

    <p>
      Tanpa <code>once</code>, berkas yang diinclude dua kali akan
      dieksekusi dua kali. Kalau berkas itu mendefinisikan fungsi,
      PHP akan memunculkan kesalahan <em>Cannot redeclare</em>.
    </p>

    <div class="kode">
      <div class="kode-judul">sekali.php</div>
<pre><code>&lt;?php
// include_once: dimuat satu kali kalau belum pernah dimuat
include_once 'functions.php';
include_once 'functions.php';   // diabaikan

// require_once: sama, tapi error fatal kalau tidak ada
require_once 'config.php';
require_once 'config.php';      // diabaikan</code></pre>
    </div>

    <p>
      Varian <code>once</code> mengingat berkas yang sudah dimuat
      berdasarkan jalurnya. Dua jalur berbeda ke berkas yang sama,
      misalnya <code>./config.php</code> dan
      <code>config.php</code>, tetap dihitung berbeda.
    </p>

    <div class="kode">
      <div class="kode-judul">fungsi-bertabel.php</div>
<pre><code>&lt;?php
// functions.php
function sapa(string $nama): string
{
    return 'Halo, ' . $nama;
}

// config.php
const APP_NAME = 'Kurikulum PHP';</code></pre>
    </div>

    <aside class="peringatan">
      <strong>Fungsi sebaiknya ada di satu berkas</strong>
      Simpan seluruh definisi fungsi di satu berkas, lalu muat berkas
      itu sekali dengan <code>require_once</code>. Jangan menulis
      fungsi yang sama di beberapa berkas.
    </aside>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Jalur relatif dan __DIR__</h2>

    <p>
      Jalur relatif dihitung dari direktori tempat berkas yang memanggil
      berada, bukan dari direktori tempat browser berada. Kalau halaman
      dipanggil dari folder berbeda, jalur relatif bisa gagal.
    </p>

    <div class="kode">
      <div class="kode-judul">jalur-rawan.php</div>
<pre><code>&lt;?php
// Berisiko: bergantung pada direktori kerja saat program dijalankan
require 'config.php';
require './partial/header.php';</code></pre>
    </div>

    <p>
      <code>__DIR__</code> berisi lokasi absolut folder berkas yang
      sedang berjalan. Menggabungkannya dengan pemisah folder
      menghasilkan jalur yang selalu benar.
    </p>

    <div class="kode">
      <div class="kode-judul">jalur-aman.php</div>
<pre><code>&lt;?php
$folderPartial = __DIR__ . DIRECTORY_SEPARATOR . 'partial';

require $folderPartial . DIRECTORY_SEPARATOR . 'header.php';
require __DIR__ . '/partial/footer.php';</code></pre>
    </div>

    <table>
      <caption>Konstanta yang berguna</caption>
      <thead>
        <tr>
          <th scope="col">Konstanta</th>
          <th scope="col">Isi</th>
        </tr>
      </thead>
      <tbody>
        <tr><td><code>__DIR__</code></td><td>Folder absolut dari berkas yang berjalan.</td></tr>
        <tr><td><code>__FILE__</code></td><td>Jalur absolut lengkap berkas yang berjalan.</td></tr>
        <tr><td><code>DIRECTORY_SEPARATOR</code></td><td>Pemisah folder sesuai sistem operasi.</td></tr>
      </tbody>
    </table>

    <aside class="catatan">
      <strong>Contoh di halaman ini</strong>
      Halaman ini memakai
      <code>require __DIR__ . '/partial/header.php';</code>,
      sehingga tetap jalan apa pun direktori kerja program.
    </aside>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Mengambil nilai balik dari include</h2>

    <p>
     <code>include</code> mengembalikan <code>1</code> kalau
      berkasnya berhasil dimuat, dan <code>false</code> kalau gagal.
      <code>require</code> mengembalikan <code>1</code> kalau berhasil.
    </p>

    <div class="kode">
      <div class="kode-judul">cek-hasil.php</div>
<pre><code>&lt;?php
$hasil = include 'opsional.php';

if ($hasil === false) {
    echo 'Berkas tidak bisa dimuat';
} else {
    echo 'Berkas berhasil dimuat';
}</code></pre>
    </div>

    <p>
      Yang lebih berguna, berkas yang diinclude bisa mengembalikan
      nilai apa pun memakai <code>return</code>. Ini cara yang rapi
      untuk memuat data konfigurasi.
    </p>

    <div class="kode">
      <div class="kode-judul">config.php</div>
<pre><code>&lt;?php
return [
    'nama'    =&gt; 'Kurikulum PHP',
    'versi'   =&gt; '1.0.0',
    'debug'   =&gt; false,
];</code></pre>
    </div>

    <div class="kode">
      <div class="kode-judul">pakai-config.php</div>
<pre><code>&lt;?php
$config = require __DIR__ . '/config.php';

echo $config['nama'];
echo $config['debug'] ? 'mode debug' : 'mode produksi';</code></pre>
    </div>

    <aside class="tips">
      <strong>Pola ini mudah diuji</strong>
      Karena config hanya mengembalikan array, mudah diuji dengan
      program kecil yang memanggil berkasnya secara langsung.
    </aside>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> Variabel di dalam berkas yang diinclude</h2>

    <p>
      Berkas yang diinclude berjalan di lingkup variabel yang sama
      dengan berkas pemanggil. Semua variabel di dalamnya bisa dibaca
      dan diubah oleh pemanggil.
    </p>

    <div class="kode">
      <div class="kode-judul">lingkup.php</div>
<pre><code>&lt;?php
$nilai = 'dari pemanggil';

function panggilBerkas(): void
{
    include 'isi-berkas.php';
}

panggilBerkas();

echo $nilai;   // "diubah di dalam berkas"</code></pre>
    </div>

    <div class="kode">
      <div class="kode-judul">isi-berkas.php</div>
<pre><code>&lt;?php
$nilai = 'diubah di dalam berkas';
echo 'Berkas sudah dimuat';</code></pre>
    </div>

    <p>
      Pola ini memang praktis, tapi membuat asal-usul sebuah variabel
      sulit dilacak. Untuk kode yang lebih besar, lebih baik memakai
      fungsi yang mengembalikan nilai, seperti pada bagian
      sebelumnya.
    </p>

    <aside class="peringatan">
      <strong>Hindari variabel global yang tidak jelas</strong>
      Kalau banyak berkas menulis ke variabel yang sama, satu bug
      bisa muncul jauh dari tempat penyebabnya.
    </aside>
  </section>

  <!-- ===================== BAGIAN 7 ===================== -->
  <section class="bagian" id="bagian-7">
    <h2><span class="nomor">7</span> Include untuk template halaman</h2>

    <p>
      Pola yang paling sering dipakai: satu berkas_partial berisi
      kerangka atas dan bawah halaman, sedangkan berkas halaman hanya
      mengisi bagian tengahnya.
    </p>

    <div class="kode">
      <div class="kode-judul">halaman.php</div>
<pre><code>&lt;?php
$judulMateri = 'Judul Halaman';
$ringkas     = 'Ringkasan singkat halaman ini.';

require __DIR__ . '/partial/header.php';
?&gt;
  &lt;p&gt;Isi halaman berada di sini.&lt;/p&gt;
&lt;?php
require __DIR__ . '/partial/footer.php';</code></pre>
    </div>

    <p>
      Dengan pola ini, kerangka halaman cukup diubah satu kali dan
      semua halaman ikut berubah.
    </p>

    <div class="demo">
      <p class="demo-label">Bagian yang diambil dari partial</p>
<?php

      echo '<table style="margin-bottom:0"><caption>Isi folder partial</caption>';
      echo '<thead><tr><th scope="col">Berkas</th><th scope="col">Jumlah baris</th><th scope="col">Peran</th></tr></thead><tbody>';
      foreach (['header.php', 'footer.php'] as $namaBerkas) {
          $jalur = __DIR__ . '/partial/' . $namaBerkas;
          $isi   = is_file($jalur) ? (string) file_get_contents($jalur) : '';
          $baris = substr_count($isi, "\n");
          $peran = $namaBerkas === 'header.php' ? 'Pembuka dokumen HTML' : 'Penutup dokumen HTML';
          echo '<tr>';
          echo '<td><code>' . htmlspecialchars($namaBerkas, ENT_QUOTES, 'UTF-8') . '</code></td>';
          echo '<td>' . $baris . '</td>';
          echo '<td>' . htmlspecialchars($peran, ENT_QUOTES, 'UTF-8') . '</td>';
          echo '</tr>';
      }
      echo '</tbody></table>';
?>
    </div>

    <aside class="catatan">
      <strong>Perhatikan halaman ini</strong>
      Bagian atas dan bawah halaman ini bukan ditulis langsung di
      berkas ini, melainkan diambil dari
      <code>partial/header.php</code> dan
      <code>partial/footer.php</code>.
    </aside>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Simpan di folder terpisah, misalnya
      <code>PHP/latihan-10/</code>.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat berkas <code>fungsi.php</code> berisi dua fungsi, lalu
        panggil keduanya dari <code>index.php</code> memakai
        <code>require_once</code>.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat folder <code>partial/</code> berisi <code>header.php</code>
        dan <code>footer.php</code>, lalu pakai keduanya di dua halaman
        berbeda.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat berkas <code>config.php</code> yang mengembalikan array
        konfigurasi, lalu baca nilainya memakai <code>require</code>.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Buat fungsi <code>memuat(string $jalur): array</code> yang
        memuat berkas JSON dari folder <code>data/</code> dan
        mengembalikan array, dengan pesan galat yang jelas kalau
        berkasnya tidak ada.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Pisahkan halaman menjadi tiga partial: <code>navigasi</code>,
        <code>isi</code>, dan <code>sisi</code>. Gunakan
        <code>__DIR__</code> supaya jalurnya aman.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Bangun sistem tema sederhana: <code>partial/header.php</code>
        membaca nilai <code>$_SESSION['tema']</code> dan menambahkan
        kelas CSS yang sesuai, lalu <code>partial/tema.php</code>
        menyediakan tombol pengalih tema yang menyimpan pilihan
        pengguna ke session.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
<?php foreach ($navBawah as $itemNav): ?>
    <a href="<?= htmlspecialchars((string) $itemNav['href'], ENT_QUOTES, 'UTF-8') ?>">
      <?php if (!empty($itemNav['panah'])): ?><?= $itemNav['panah'] ?><?php endif; ?>
      <?= htmlspecialchars((string) $itemNav['label'], ENT_QUOTES, 'UTF-8') ?>
    </a>
<?php endforeach; ?>
  </nav>

<?php
$teksFooter = 'Materi 10 &middot; Include & Require &middot; Kurikulum PHP';
require __DIR__ . '/partial/footer.php';
?>
