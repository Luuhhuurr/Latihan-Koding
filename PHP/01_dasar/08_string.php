<?php
declare(strict_types=1);
header('Content-Type: text/html; charset=utf-8');
/*
  =============================================================================
  MATERI 08 - STRING
  =============================================================================

  PRASYARAT : materi 07 (array)
  ESTIMASI  : 45 menit
  FILE      : 01_dasar/08_string.php

  PETA BAGIAN:
    1. String adalah array karakter
    2. Mengakses karakter dan panjang string
    3. Fungsi yang sering dipakai
    4. Pencarian dan penggantian
    5. Memotong dan memecah string
    6. Mengubah kapital dan spasi
    7. String safely untuk HTML
    +  Latihan

  CATATAN:
    Fungsi string di PHP punya dua keluarga: yang kenarinya
    konsisten (str_replace, str_contains) dan yang hanya
    mengambil bagian pertama kemunculan (strpos, substr).
    Jangan tertukar keduanya.
  =============================================================================
*/
?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Materi 08 &mdash; String</title>
  <meta name="description" content="Materi PHP 08: string sebagai array karakter, akses karakter, fungsi string bawaan, pencarian dan penggantian, pemotongan, manipulasi kapital, dan escape untuk HTML.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP &middot; 01_dasar &middot; Materi 08</p>
    <h1>String</h1>
    <p class="ringkas">
      String adalah tipe data yang paling sering dipakai di PHP. Materi ini
      membahas cara membaca bagian-bagian string, mencari dan mengganti
      teks, memotong serta memecah string, sampai escaped output supaya
      aman ditampilkan di halaman web.
    </p>
    <ul class="meta">
      <li>Level: pemula</li>
      <li>Estimasi: 45 menit</li>
      <li>Prasyarat: materi 07</li>
      <li>Butuh: PHP 8 + browser</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">String adalah array karakter</a></li>
      <li><a href="#bagian-2">Mengakses karakter dan panjang string</a></li>
      <li><a href="#bagian-3">Fungsi string yang sering dipakai</a></li>
      <li><a href="#bagian-4">Pencarian dan penggantian</a></li>
      <li><a href="#bagian-5">Memotong dan memecah string</a></li>
      <li><a href="#bagian-6">Mengubah kapital dan spasi</a></li>
      <li><a href="#bagian-7">Menampilkan string dengan aman</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Menjelaskan bahwa string dapat diperlakukan sebagai array karakter.</li>
      <li>Mengakses karakter dan menghitung panjang string.</li>
      <li>Memakai fungsi bawaan PHP untuk memproses teks.</li>
      <li>Mencari kemunculan teks dan menggantinya dengan aman.</li>
      <li>Memotong dan memecah string menjadi bagian-bagian kecil.</li>
      <li>Melindungi data sebelum menampilkannya di halaman HTML.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> String adalah array karakter</h2>

    <p>
      Di PHP, string adalah tipe data primitive yang menyimpan rangkaian
      karakter. Karena itu string punya indeks seperti array, dimulai dari
      nol.
    </p>

    <div class="kode">
      <div class="kode-judul">string-dasar.php</div>
<pre><code>&lt;?php
$nama = 'Andi';

echo $nama[0];   // A
echo $nama[1];   // n
echo $nama[2];   // d

echo $nama;      // Andi</code></pre>
    </div>

    <p>
      String bisa ditulis dengan tanda kutip tunggal atau ganda. Bedanya
      ada pada perlakuan variabel di dalamnya.
    </p>

    <table>
      <caption>Perbedaan tanda kutip</caption>
      <thead>
        <tr>
          <th scope="col">Aspek</th>
          <th scope="col">Kutip tunggal</th>
          <th scope="col">Kutip ganda</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td>Variabel di dalamnya</td>
          <td>Tidak diproses</td>
          <td>Diproses sebagai PHP</td>
        </tr>
        <tr>
          <td>Contoh</td>
          <td><code>'$nama'</code></td>
          <td><code>"$nama"</code></td>
        </tr>
        <tr>
          <td>Karakter <code>\</code></td>
          <td>Hanya untuk <code>\'</code> dan <code>\\</code></td>
          <td>Menjadi escape sequence</td>
        </tr>
      </tbody>
    </table>

    <aside class="catatan">
      <strong>Pilih kutip tunggal secara bawaan</strong>
      Dengan kutip tunggal, isi string tidak pernah ditafsirkan sebagai
      kode PHP. Ini mengurangi risiko ketika teks berisi tanda kutip atau
      karakter dolar.
    </aside>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> Mengakses karakter dan panjang string</h2>

    <p>
      Untuk mengetahui panjang string, gunakan <code>strlen()</code>.
      Fungsi ini menghitung jumlah byte, dan untuk teks ASCII nilainya
      sama dengan jumlah karakter.
    </p>

    <div class="kode">
      <div class="kode-judul">panjang.php</div>
<pre><code>&lt;?php
$teks = 'Belajar PHP';

echo strlen($teks);              // 12
echo $teks[0];                   // B
echo $teks[strlen($teks) - 1];   // P — karakter terakhir</code></pre>
    </div>

    <p>
      Untuk teks multibyte seperti huruf beraksara atau emoji,
      <code>strlen()</code> akan menghitung lebih dari satu per karakter.
      Gunakan <code>mb_strlen()</code> supaya hasilnya benar.
    </p>

    <div class="kode">
      <div class="kode-judul">multibyte.php</div>
<pre><code>&lt;?php
$teks = 'Nuansa';

echo strlen($teks);          // 6 byte
echo mb_strlen($teks);       // 5 karakter</code></pre>
    </div>

    <aside class="tips">
      <strong>Extension multibyte</strong>
      Fungsi <code>mb_*</code> butuh extension <code>mbstring</code>.
      Di XAMPP biasanya sudah aktif. Cek dengan
      <code>php -m</code> dari terminal.
    </aside>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> Fungsi string yang sering dipakai</h2>

    <table>
      <caption>Sekumpulan fungsi yang sering dipakai</caption>
      <thead>
        <tr>
          <th scope="col">Fungsi</th>
          <th scope="col">Kegunaan</th>
        </tr>
      </thead>
      <tbody>
        <tr><td><code>trim()</code></td><td>Menghapus spasi di awal dan akhir.</td></tr>
        <tr><td><code>ltrim()</code>, <code>rtrim()</code></td><td>Menghapus spasi hanya di satu sisi.</td></tr>
        <tr><td><code>strtolower()</code>, <code>strtoupper()</code></td><td>Mengubah kapital.</td></tr>
        <tr><td><code>ucfirst()</code>, <code>ucwords()</code></td><td>Mengubah huruf awal menjadi besar.</td></tr>
        <tr><td><code>strrev()</code></td><td> Membalik urutan karakter.</td></tr>
        <tr><td><code>str_repeat()</code></td><td>Mengulang string sebanyak N kali.</td></tr>
        <tr><td><code>number_format()</code></td><td>Memformat angka dengan pemisah ribuan.</td></tr>
        <tr><td><code>sprintf()</code></td><td>Menyisipkan nilai ke dalam string berformat.</td></tr>
      </tbody>
    </table>

    <div class="kode">
      <div class="kode-judul">fungsi-string.php</div>
<pre><code>&lt;?php
$teks = '  belajar php  ';

echo trim($teks);                       // "belajar php"
echo strtoupper('php');                 // "PHP"
echo ucfirst('belajar php');             // "Belajar php"
echo str_repeat('ab', 3);                // "ababab"
echo strrev('PHP');                     // "PHP"

echo number_format(1250000, 0, ',', '.'); // "1.250.000"
echo sprintf('%s punya %d poin', 'Andi', 90);  // "Andi punya 90 poin"</code></pre>
    </div>

    <p>
      <code>sprintf()</code> sangat berguna untuk membuat teks yang
      rapi, karena pem.format-nya dipisahkan dari nilainya.
    </p>

    <div class="kode">
      <div class="kode-judul">sprintf.php</div>
<pre><code>&lt;?php
$produk  = 'Kopi Arabika';
$harga   = 45000;
$jumlah  = 3;

echo sprintf(
    "Produk: %s\nHarga: Rp %s\nSubtotal: Rp %s",
    $produk,
    number_format($harga, 0, ',', '.'),
    number_format($harga * $jumlah, 0, ',', '.')
);</code></pre>
    </div>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Pencarian dan penggantian</h2>

    <p>
      Untuk mengecek apakah sebuah teks muncul di dalam string, gunakan
      <code>str_contains()</code>. Untuk mengetahui posisinya, gunakan
      <code>strpos()</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">cari.php</div>
<pre><code>&lt;?php
$artikel = 'Belajar PHP itu menyenangkan';

var_dump(str_contains($artikel, 'PHP'));   // bool(true)
var_dump(str_contains($artikel, 'Java'));  // bool(false)

echo strpos($artikel, 'PHP');       // 8
echo strpos($artikel, 'Java');      // false</code></pre>
    </div>

    <p>
      Perhatikan <code>strpos()</code> mengembalikan <code>false</code>
      kalau tidak ditemukan, bukan <code>-1</code>. Dan nilai
      <code>0</code> adalah posisi yang valid, jadi periksa dengan
      <code>!== false</code>, bukan dengan <code>if ($pos)</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">cek-posisi.php</div>
<pre><code>&lt;?php
$artikel = 'Belajar PHP itu menyenangkan';
$posisi = strpos($artikel, 'PHP');

if ($posisi !== false) {
    echo 'Teks ditemukan pada posisi ' . $posisi;
}</code></pre>
    </div>

    <h3>Mengganti teks</h3>

    <div class="kode">
      <div class="kode-judul">ganti.php</div>
<pre><code>&lt;?php
$teks = 'Harga: 100000';

echo str_replace('100000', '150.000', $teks);
// "Harga: 150.000"

echo str_ireplace('harga', 'Harga', $teks);
// "Harga: 100000" — tidak membedakan huruf besar kecil</code></pre>
    </div>

    <p>
      <code>str_replace()</code> mengganti semua kemunculan sekaligus.
      <code>str_ireplace()</code> melakukan hal yang sama, tapi
      mengabaikan perbedaan huruf besar dan kecil.
    </p>

    <aside class="catatan">
      <strong>Dua fungsi yang mirip tapi berbeda</strong>
      <code>str_replace()</code> mengganti semua kemunculan sekaligus.
      <code>preg_replace()</code> mengganti dengan pola regular
      expression, dan hasilnya berupa larik berisi teks sebelum
      dan sesudah setiap penggantian.
    </aside>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Memotong dan memecah string</h2>

    <p>
      Untuk mengambil sebagian string, gunakan <code>substr()</code>.
      Parameter kedua adalah posisi awal, parameter ketiga adalah panjang
      bagian yang diambil.
    </p>

    <div class="kode">
      <div class="kode-judul">substr.php</div>
<pre><code>&lt;?php
$teks = 'Belajar PHP';

echo substr($teks, 0, 7);    // "Belajar"
echo substr($teks, 8);       // "PHP"
echo substr($teks, -3);      // "PHP" — tiga karakter terakhir
echo substr($teks, 0, -4);   // "Belajar" — tanpa empat karakter terakhir</code></pre>
    </div>

    <p>
      Untuk memecah string menjadi larik potongan, gunakan
      <code>explode()</code>. Sebaliknya, <code>implode()</code>
      menggabungkan larik potongan menjadi string.
    </p>

    <div class="kode">
      <div class="kode-judul">explode-implode.php</div>
<pre><code>&lt;?php
$bulat = 'Apel,Pisang,Jeruk';
$buah = explode(',', $bulat);

print_r($buah);
// Array ( [0] =&gt; Apel [1] =&gt; Pisang [2] =&gt; Jeruk )

echo implode(' - ', $buah);
// "Apel - Pisang - Jeruk"</code></pre>
    </div>

    <p>
      Kalau pemisah bisa lebih dari satu karakter, gunakan
      <code>preg_split()</code>. Untuk memecah string menjadi baris
      berdasarkan enter, gunakan <code>preg_split()</code> dengan pola
      <code>\r\n|\n|\r</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">baris.php</div>
<pre><code>&lt;?php
$teks = "Baris pertama\nBaris kedua\nBaris ketiga";

$baris = preg_split('/\r\n|\n|\r/', $teks);

foreach ($baris as $nomor =&gt; $isi) {
    echo ($nomor + 1) . '. ' . $isi . "\n";
}</code></pre>
    </div>

    <aside class="peringatan">
      <strong>Hati-hati dengan pemisah kosong</strong>
      Kalau pemisah yang dipakai <code>explode()</code> adalah string
      kosong, hasilnya akan berisi satu karakter per elemen. Pastikan
      pemisahnya benar-benar ada di dalam teks.
    </aside>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> Mengubah kapital dan spasi</h2>

    <p>
      Pengubahan kapital punya beberapa tingkat. Pilih yang paling sesuai
      dengan kebutuhan tampilan.
    </p>

    <div class="kode">
      <div class="kode-judul">kapital.php</div>
<pre><code>&lt;?php
$judul = 'belajar php di rumah';

echo ucfirst($judul);    // "Belajar php di rumah"
echo ucwords($judul);    // "Belajar Php Di Rumah"
echo strtoupper($judul); // "BELAJAR PHP DI RUMAH"
echo strtolower($judul); // "belajar php di rumah"</code></pre>
    </div>

    <p>
      Untuk merapikan teks yang datang dari pengguna, gabungkan beberapa
      fungsi sekaligus.
    </p>

    <div class="kode">
      <div class="kode-judul">rapikan.php</div>
<pre><code>&lt;?php
function rapikanJudul(string $teks): string
{
    $teks = trim($teks);
    $teks = preg_replace('/\s+/', ' ', $teks);

    return ucwords(strtolower($teks));
}

echo rapikanJudul('  belajar   PHP  di RUMAH ');
// "Belajar Php Di Rumah"</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Rapi dan amankan teks</p>
<?php
      $contoh = [
          '  belajar   PHP  di RUMAH ',
          'Materi 08: String & Teks',
          'php adalah bahasa pemrograman',
      ];

      echo '<table style="margin-bottom:0"><caption>Contoh sebelum dan sesudah dirapikan</caption>';
      echo '<thead><tr><th scope="col">Sebelum</th><th scope="col">Sesudah</th></tr></thead><tbody>';
      foreach ($contoh as $baris) {
          $sebelum = htmlspecialchars($baris, ENT_QUOTES, 'UTF-8');
          $sesudah = htmlspecialchars(
              preg_replace('/\s+/', ' ', trim($baris)),
              ENT_QUOTES,
              'UTF-8'
          );
          echo '<tr><td><code>' . $sebelum . '</code></td><td><code>' . $sesudah . '</code></td></tr>';
      }
      echo '</tbody></table>';
?>
    </div>
  </section>

  <!-- ===================== BAGIAN 7 ===================== -->
  <section class="bagian" id="bagian-7">
    <h2><span class="nomor">7</span> Menampilkan string dengan aman</h2>

    <p>
      Kalau string berasal dari pengguna, isinya bisa mengandung tanda
      kurung sudut, kutip, atau skrip berbahaya. echoing nilai mentah
      secara langsung membuka celah XSS.
    </p>

    <div class="kode">
      <div class="kode-judul">xss.php</div>
<pre><code>&lt;?php
// Jangan begini:
echo $_POST['nama'];

// Buat begini:
echo htmlspecialchars($_POST['nama'], ENT_QUOTES, 'UTF-8');</code></pre>
    </div>

    <p>
      <code>htmlspecialchars()</code> mengubah karakter khusus HTML
      menjadi bentuk entities-nya, sehingga tidak dibaca sebagai tag.
    </p>

    <table>
      <caption>Yang diubah htmlspecialchars</caption>
      <thead>
        <tr>
          <th scope="col">Karakter</th>
          <th scope="col">Hasil setelah di-escape</th>
        </tr>
      </thead>
      <tbody>
        <tr><td><code>&amp;</code></td><td><code>&amp;amp;</code></td></tr>
        <tr><td><code>&lt;</code></td><td><code>&amp;lt;</code></td></tr>
        <tr><td><code>&gt;</code></td><td><code>&amp;gt;</code></td></tr>
        <tr><td><code>"</code></td><td><code>&amp;quot;</code></td></tr>
        <tr><td><code>'</code></td><td><code>&amp;#039;</code></td></tr>
      </tbody>
    </table>

    <div class="kode">
      <div class="kode-judul">escape-lengkap.php</div>
<pre><code>&lt;?php
$nama = '&lt;script&gt;alert("halo")&lt;/script&gt;';

echo htmlspecialchars($nama, ENT_QUOTES, 'UTF-8');
// &amp;lt;script&amp;gt;alert(&amp;quot;halo&amp;quot;)&amp;lt;/script&amp;gt;</code></pre>
    </div>

    <aside class="catatan">
      <strong>Aturan sederhana</strong>
      Setiap nilai yang berasal dari luar program harus melewati
      <code>htmlspecialchars()</code> sebelum masuk ke HTML. Nilai
      yang sudah berasal dari kode boleh langsung dicetak.
    </aside>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Simpan di folder terpisah, misalnya
      <code>PHP/latihan-08/</code>.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Tulis program yang menampilkan panjang string dan huruf pertama
        dari sebuah nama yang dimasukkan lewat <code>$_GET</code>.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat fungsi <code>rapikan(string $teks): string</code> yang
        menghapus spasi berlebih di tengah dan mengubah huruf awal setiap
        kata menjadi besar.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Pecah teks berisi nama-nama siswa yang dipisahkan koma menjadi
        larik, lalu tampilkan bersama nomor urut.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Tulis fungsi <code>potongKalimat(string $teks, int $maks): string</code>
        yang memotong kalimat di batas kata dan menambahkan elipsis
        kalau teksnya terlalu panjang.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Buat fungsi <code>hitungKemunculan(string $teks, string $kata): int</code>
        yang menghitung berapa kali sebuah kata muncul, dengan mengabaikan
        huruf besar kecil.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Bangun generator tautan aman: fungsi yang menerima judul dan
        tautan, mengembalikan HTML siap pakai, dan menolak tautan yang
        tidak diawali <code>http://</code> atau <code>https://</code>.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="07_array.php">Materi 07: Array</a>
    <a href="09_form_superglobal.php">Materi 09: Form &amp; Superglobal &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Materi 08 &middot; String &middot; Kurikulum PHP
  </div>
</footer>

</body>
</html>
