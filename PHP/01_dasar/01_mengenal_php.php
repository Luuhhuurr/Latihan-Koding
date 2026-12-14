<?php
declare(strict_types=1);
header('Content-Type: text/html; charset=utf-8');
/*
  =============================================================================
  MATERI 01 - MENGENAL PHP
  =============================================================================

  PRASYARAT : tidak ada (titik awal kurikulum PHP)
  ESTIMASI  : 30 menit
  FILE      : 01_dasar/01_mengenal_php.php

  PETA BAGIAN:
    1. PHP itu apa (dan bukan apa)
    2. Cara kerja PHP: server-side, request sampai HTML
    3. Tag PHP: tag pembuka, tag penutup, dan tag singkat
    4. Menjalankan PHP: php -S localhost:8000
    5. Hello World, statement, dan echo
    6. Aturan menulis kode PHP yang rapi
    +  Latihan

  CATATAN:
    PHP hanya jalan kalau ada server. Membuka file .php langsung dari disk
    (file://) biasanya menampilkan kode sumbernya, bukan hasil eksekusi.
    Karena itu seluruh kurikulum ini dijalankan lewat: php -S localhost:8000
  =============================================================================
*/
?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Materi 01 &mdash; Mengenal PHP</title>
  <meta name="description" content="Materi PHP 01: apa itu PHP, cara kerja server-side, tag PHP, menjalankan php -S localhost:8000, dan statement echo.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP &middot; 01_dasar &middot; Materi 01</p>
    <h1>Mengenal PHP</h1>
    <p class="ringkas">
      PHP adalah bahasa pemrograman yang berjalan di server. Browser meminta
      halaman, server PHP menghitung, lalu hasilnya dikirim sebagai
      HTML. Materi ini menutup fondasi: apa itu PHP dan cara menjalankannya.
    </p>
    <ul class="meta">
      <li>Level: pemula</li>
      <li>Estimasi: 30 menit</li>
      <li>Prasyarat: tidak ada</li>
      <li>Butuh: PHP 8 + browser</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">PHP itu apa?</a></li>
      <li><a href="#bagian-2">Cara kerja PHP (server-side)</a></li>
      <li><a href="#bagian-3">Tag PHP</a></li>
      <li><a href="#bagian-4">Menjalankan PHP lokal</a></li>
      <li><a href="#bagian-5">Hello World &amp; statement</a></li>
      <li><a href="#bagian-6">Menulis kode yang rapi</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Menjelaskan posisi PHP dalam alur web (server, bukan browser).</li>
      <li>Membedakan peran PHP, HTML, CSS, dan JavaScript.</li>
      <li>Menulis file PHP pertama dengan <code>&lt;?php</code> dan <code>echo</code>.</li>
      <li>Menjalankan PHP lewat server bawaan <code>php -S localhost:8000</code>.</li>
      <li>Menjelaskan kenapa file .php tidak bisa dibuka langsung dari disk.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> PHP itu apa (dan bukan apa)</h2>

    <p>
      <strong>PHP</strong> adalah singkatan dari <em>PHP: Hypertext
      Preprocessor</em>. Secara praktis: bahasa pemrograman yang dipakai di
      <strong>sisi server</strong> untuk membuat HTML yang berbeda untuk
      setiap pengunjung.
    </p>

    <p>
      Bedakan dengan JavaScript. Keduanya punya nama mirip, tapi tempatnya
      berlawanan:
    </p>

    <table>
      <caption>JavaScript vs PHP</caption>
      <thead>
        <tr>
          <th scope="col">Aspek</th>
          <th scope="col">JavaScript</th>
          <th scope="col">PHP</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td>Berjalan di</td>
          <td>Browser (client)</td>
          <td>Server</td>
        </tr>
        <tr>
          <td>Kode dilihat user?</td>
          <td>Bisa (Ctrl+U)</td>
          <td>Tidak (server tidak mengirim kode)</td>
        </tr>
        <tr>
          <td>Bisa akses database?</td>
          <td>Tidak langsung</td>
          <td>Ya</td>
        </tr>
        <tr>
          <td>Contoh file</td>
          <td><code>app.js</code></td>
          <td><code>index.php</code></td>
        </tr>
      </tbody>
    </table>

    <div class="grid-3">
      <div class="kartu">
        <h3>HTML</h3>
        <p><strong>Struktur &amp; makna.</strong> Judul, paragraf, tabel, form.</p>
      </div>
      <div class="kartu">
        <h3>CSS</h3>
        <p><strong>Tampilan.</strong> Warna, ukuran, tata letak.</p>
      </div>
      <div class="kartu">
        <h3>PHP</h3>
        <p><strong>Logika server.</strong> Hitung, ambil data, susun HTML.</p>
      </div>
    </div>

    <aside class="catatan">
      <strong>PHP bukan satu-satunya pilihan</strong>
      Python, Ruby, Node.js, dan Java juga bisa jadi server. PHP tetap
      dipakai luas karena mudah dipasang (XAMPP), dokumentasinya lengkap,
      dan hosting murah biasanya sudah mendukungnya.
    </aside>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> Cara kerja PHP (server-side)</h2>

    <p>
      Saat kamu membuka <code>http://localhost:8000/01_mengenal_php.php</code>,
      yang terjadi bukan browser membaca file lalu menampilkan. Ada beberapa
      langkah di belakang layar.
    </p>

    <div class="demo">
      <p class="demo-label">Alur request &rarr; response</p>
      <ol style="margin-bottom:0">
        <li>Browser mengirim <strong>request</strong> ke server untuk file
          <code>01_mengenal_php.php</code>.</li>
        <li>Server PHP <strong>membaca</strong> file dan menjalankan kode di
          dalamnya.</li>
        <li>Hasil <code>echo</code> disisipkan ke dalam HTML.</li>
        <li>Server mengirim <strong>response</strong>: HTML murni, tanpa
          kode PHP.</li>
        <li>Browser merender HTML tersebut.</li>
      </ol>
    </div>

    <p>
      Konsekuensi paling penting: <strong>kode PHP tidak pernah sampai ke
      browser</strong>. Browser hanya melihat hasil akhirnya. Ini alasan
      password, kunci API, dan koneksi database boleh ditulis di PHP.
    </p>

    <div class="kode">
      <div class="kode-judul">01_mengenal_php.php &mdash; bentuk paling sederhana</div>
<pre><code>&lt;?php
$namaPengguna = 'Rina';
?&gt;
&lt;!DOCTYPE html&gt;
&lt;html lang="id"&gt;
&lt;head&gt;&lt;title&gt;Halo&lt;/title&gt;&lt;/head&gt;
&lt;body&gt;
  &lt;h1&gt;Halo, &lt;?= $namaPengguna ?&gt;!&lt;/h1&gt;
&lt;/body&gt;
&lt;/html&gt;</code></pre>
    </div>

    <p>
      Yang dikirim ke browser hanya ini:
    </p>

    <div class="demo">
      <p class="demo-label">Isi HTML yang diterima browser</p>
      <pre style="margin:0;white-space:pre-wrap"><code>&lt;!DOCTYPE html&gt;
&lt;html lang="id"&gt;
&lt;head&gt;&lt;title&gt;Halo&lt;/title&gt;&lt;/head&gt;
&lt;body&gt;
  &lt;h1&gt;Halo, Rina!&lt;/h1&gt;
&lt;/body&gt;
&lt;/html&gt;</code></pre>
    </div>

    <aside class="tips">
      <strong>Cek buktinya sendiri</strong>
      Tekan <kbd>Ctrl</kbd> + <kbd>U</kbd> di halaman ini. Kamu akan melihat
      HTML hasil eksekusi, bukan kode PHP. Itu bukti bahwa PHP
      berjalan di server, bukan di browser.
    </aside>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> Tag PHP</h2>

    <p>
      PHP menandai awal dan akhir blok kode dengan tag khusus. Semua yang di
      luar tag PHP dianggap HTML biasa dan dikirim apa adanya.
    </p>

    <table>
      <caption>Bentuk penulisan blok PHP</caption>
      <thead>
        <tr><th scope="col">Bentuk</th><th scope="col">Contoh</th><th scope="col">Kapan dipakai</th></tr>
      </thead>
      <tbody>
        <tr>
          <td>Tag lengkap</td>
          <td><code>&lt;?php ... ?&gt;</code></td>
          <td>Selalu aman; pakai ini sebagai default.</td>
        </tr>
        <tr>
          <td>Tag pendek</td>
          <td><code>&lt;?= ... ?&gt;</code></td>
          <td>Menyisipkan satu nilai ke HTML (echo singkat).</td>
        </tr>
        <tr>
          <td>Penutup opsional</td>
          <td><code>&lt;?php ... (tanpa ?&gt;)</code></td>
          <td>Hanya kalau seluruh file adalah PHP.</td>
        </tr>
      </tbody>
    </table>

    <p>
      Tag pendek <code>&lt;?= ?&gt;</code> adalah <code>echo</code> yang
      dipendekkan. Dua baris berikut menghasilkan output identik:
    </p>

    <div class="kode">
      <div class="kode-judul">dua cara yang sama</div>
<pre><code>&lt;?php
echo 'Total: ' . $total;
?&gt;

&lt;?= 'Total: ' . $total ?&gt;</code></pre>
    </div>

    <p>
      Aturan praktis dari kurikulum ini:
    </p>
    <ul>
      <li>Satu file boleh campur blok PHP dan HTML sesuka hati.</li>
      <li>Kalau file <strong>penuh</strong> PHP (tidak ada HTML sama sekali),
        penutup <code>?&gt;</code> boleh dihilangkan.</li>
      <li>Kalau <strong>ada</strong> HTML di file itu, tutup setiap blok
        PHP dengan <code>?&gt;</code>.</li>
    </ul>

    <aside class="peringatan">
      <strong>Jangan pakai tag short <code>&lt;% %&gt;</code></strong>
      Tag gaya ASP itu tidak aktif di PHP 8. Semua materi di kurikulum ini
      memakai <code>&lt;?php</code> dan <code>&lt;?= ?&gt;</code>.
    </aside>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Menjalankan PHP lokal</h2>

    <p>
      PHP hanya hidup di dalam server. Dua cara umum menjalankannya di
      komputer sendiri:
    </p>

    <div class="grid-2">
      <div class="kartu baik">
        <h3>Server bawaan PHP</h3>
        <p><code>php -S localhost:8000</code> dari folder kurikulum. Ringan,
          tanpa konfigurasi, cocok untuk belajar.</p>
      </div>
      <div class="kartu buruk">
        <h3>XAMPP / Laragon</h3>
        <p>Server Apache + MySQL siap pakai. Lebih banyak komponen, tapi
          berguna nanti saat belajar database.</p>
      </div>
    </div>

    <h3>Cara menjalankan dengan server bawaan</h3>

    <ol>
      <li>Buka terminal (PowerShell di Windows, Terminal di macOS/Linux).</li>
      <li>Masuk ke folder <code>PHP/</code> di repo ini.</li>
      <li>Jalankan perintah berikut.</li>
      <li>Buka <code>http://localhost:8000</code> di browser.</li>
    </ol>

    <div class="kode">
      <div class="kode-judul">terminal &mdash; dari folder PHP/</div>
<pre><code>cd "b:\Data\Latihan Koding\PHP"
php -S localhost:8000</code></pre>
    </div>

    <p>
      Kalau PHP tidak ada di <code>PATH</code>, panggil executable-nya
      langsung. Di XAMPP, file binarynya ada di
      <code>C:\xampp\php\php.exe</code>:
    </p>

    <div class="kode">
      <div class="kode-judul">terminal &mdash; Windows tanpa PATH</div>
<pre><code>cd "b:\Data\Latihan Koding\PHP"
C:\xampp\php\php.exe -S localhost:8000</code></pre>
    </div>

    <p>
      Hentikan server dengan menekan <kbd>Ctrl</kbd> + <kbd>C</kbd> di terminal.
      Selama server hidup, setiap file <code>.php</code> di dalam folder
      tersebut bisa dibuka lewat
      <code>http://localhost:8000/nama-file.php</code>.
    </p>

    <aside class="catatan">
      <strong>Kenapa harus lewat server</strong>
      Kalau kamu klik dua kali file <code>.php</code> di Windows, browser
      membukanya dengan alamat <code>file:///B:/...</code>. Tidak ada server
      yang menjalankan PHP, jadi yang tampil adalah kode sumber mentah atau
      unduhan. Mulailah selalu dari <code>php -S</code>.
    </aside>

    <div class="demo">
      <p class="demo-label">Status server yang sedang memproses halaman ini</p>
      <p style="margin:.2rem 0">
        Versi PHP yang dipakai: <strong><?= htmlspecialchars(PHP_VERSION, ENT_QUOTES, 'UTF-8') ?></strong>
      </p>
      <p style="margin:.2rem 0">
        Opcode cache: <strong><?= htmlspecialchars((string) ini_get('opcache.enable'), ENT_QUOTES, 'UTF-8') ?></strong>
      </p>
      <p style="margin:.2rem 0">
        Zona waktu: <strong><?= htmlspecialchars(date_default_timezone_get(), ENT_QUOTES, 'UTF-8') ?></strong>
      </p>
      <p style="margin:0">
        Waktu server saat ini:
        <strong><?= htmlspecialchars(date('d-m-Y H:i:s'), ENT_QUOTES, 'UTF-8') ?></strong>
      </p>
    </div>

    <aside class="tips">
      <strong>Kalau tampil error</strong>
      Halaman putih kosong biasanya berarti <code>php -S</code> belum jalan.
      Cek terminalnya: harus ada baris
      <code>PHP 8.x.x Development Server (http://localhost:8000) started</code>.
      Kalau ada <em>port in use</em>, ganti portnya:
      <code>php -S localhost:8080</code>.
    </aside>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Hello World, statement, dan echo</h2>

    <p>
      Program paling kecil yang berguna punya tiga hal: variabel, statement
      (perintah), dan keluaran. Di PHP, variabel ditulis dengan awalan
      <code>$</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">hello.php</div>
<pre><code>&lt;?php
// Statement: memberi nilai ke variabel
$nama  = 'Sari';
$umur = 21;

// Statement: menampilkan ke layar
echo 'Halo, ' . $nama . '!';
echo PHP_EOL;
echo 'Umur: ' . $umur . ' tahun';</code></pre>
    </div>

    <p>
      Contoh di atas benar-benar dijalankan oleh server. Hasilnya:
    </p>

    <div class="demo">
      <p class="demo-label">Hasil di browser</p>
<?php
      $demoNama  = 'Sari';
      $demoUmur = 21;
      echo '<p style="margin:.2rem 0">Halo, ' . htmlspecialchars($demoNama, ENT_QUOTES, 'UTF-8') . '!</p>';
      echo '<p style="margin:.2rem 0">Umur: ' . (int) $demoUmur . ' tahun</p>';
      echo '<p style="margin:0">Hari ini: ' . htmlspecialchars(date('l, d F Y'), ENT_QUOTES, 'UTF-8') . '</p>';
?>
    </div>

    <h3>Statement diakhiri titik koma</h3>
    <p>
      Setiap statement PHP diakhiri <code>;</code> (titik koma). Kalau lupa,
      PHP biasanya memberi error “unexpected end of file”. Ini salah satu
      kesalahan paling sering terjadi pada pemula.
    </p>

    <div class="kode">
      <div class="kode-judul">salah vs benar</div>
<pre><code>// salah: lupa titik koma
echo 'Halo'
echo 'Dunia'

// benar
echo 'Halo';
echo 'Dunia';</code></pre>
    </div>

    <h3>Menyisipkan nilai ke dalam HTML</h3>
    <p>
      Kalau nilainya perlu berada di tengah HTML, gunakan tag pendek
      <code>&lt;?= ?&gt;</code>. Nilai yang ditampilkan selalu ikut
      di-escape dengan <code>htmlspecialchars()</code> supaya karakter
      khusus tidak merusak HTML.
    </p>

    <div class="demo">
      <p class="demo-label">Nilai yang disisipkan ke dalam HTML</p>
<?php
      $produk    = 'Kaos <Premium> & "Merdeka"';
      $harga    = 89000;
      $stok     = 12;
?>
      <table style="margin-bottom:0">
        <caption>Contoh data produk</caption>
        <thead>
          <tr>
            <th scope="col">Produk</th>
            <th scope="col">Harga</th>
            <th scope="col">Stok</th>
          </tr>
        </thead>
        <tbody>
          <tr>
            <td><?= htmlspecialchars($produk, ENT_QUOTES, 'UTF-8') ?></td>
            <td>Rp <?= number_format((float) $harga, 0, ',', '.') ?></td>
            <td><?= (int) $stok ?></td>
          </tr>
        </tbody>
      </table>
    </div>

    <p>
      Perhatikan nilai mentah produknya:
      <code>Kaos &lt;Premium&gt; &amp; "Merdeka"</code>. Kalau ditulis tanpa
      <code>htmlspecialchars()</code>, tag <code>&lt;Premium&gt;</code> akan
      dianggap HTML dan hilang dari tampilan.
    </p>

    <aside class="peringatan">
      <strong>Kesalahan nomor satu pemula</strong>
      Menulis <code>echo $nama</code> di dalam HTML dan mengira aman.
      Jika <code>$nama</code> berasal dari input pengguna, jemand bisa
      menyisipkan JavaScript (XSS). Selalu bungkus nilai dinamis dengan
      <code>htmlspecialchars($nilai, ENT_QUOTES, 'UTF-8')</code>.
    </aside>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> Menulis kode PHP yang rapi</h2>

    <p>
      Kovensi kecil ini dipakai konsisten di seluruh kurikulum PHP. Ikuti
      sejak awal supaya semua materi berikutnya konsisten.
    </p>

    <table>
      <caption>Konvensi kode kurikulum PHP</caption>
      <thead>
        <tr><th scope="col">Aturan</th><th scope="col">Contoh</th></tr>
      </thead>
      <tbody>
        <tr>
          <td>Awalan <code>&lt;?php</code> tanpa spasi</td>
          <td><code>&lt;?php</code></td>
        </tr>
        <tr>
          <td>Aktifkan strict types</td>
          <td><code>declare(strict_types=1);</code></td>
        </tr>
        <tr>
          <td>Kirim header charset dari PHP</td>
          <td><code>header('Content-Type: text/html; charset=utf-8');</code></td>
        </tr>
        <tr>
          <td>Indentasi 4 spasi</td>
          <td><code>&nbsp;&nbsp;&nbsp;&nbsp;echo 'hi';</code></td>
        </tr>
        <tr>
          <td>Namakan variabel jelas</td>
          <td><code>$totalHarga</code>, bukan <code>$x</code></td>
        </tr>
        <tr>
          <td>Gunakan <code>&lt;?= ?&gt;</code> untuk nilai di dalam HTML</td>
          <td><code>&lt;?= $totalHarga ?&gt;</code></td>
        </tr>
        <tr>
          <td>Escape nilai dinamis</td>
          <td><code>&lt;?= htmlspecialchars($v, ENT_QUOTES, 'UTF-8') ?&gt;</code></td>
        </tr>
      </tbody>
    </table>

    <div class="kode">
      <div class="kode-judul">kerangka file PHP di kurikulum ini</div>
<pre><code>&lt;?php
declare(strict_types=1);
header('Content-Type: text/html; charset=utf-8');

/*
  banner komentar
*/
?&gt;
&lt;!DOCTYPE html&gt;
&lt;html lang="id"&gt;
&lt;head&gt;
  &lt;meta charset="utf-8"&gt;
  &lt;title&gt;Judul&lt;/title&gt;
  &lt;link rel="stylesheet" href="../assets/materi.css"&gt;
&lt;/head&gt;
&lt;body&gt;
  ...
&lt;/body&gt;
&lt;/html&gt;</code></pre>
    </div>

    <p>
      Kenapa <code>declare(strict_types=1);</code>? Tanpa itu, PHP diam-diam
      mengubah tipe: string <code>"10"</code> yang dijumlahkan dengan angka
      <code>5</code> dianggap <code>15</code>. Dengan strict types, kesalahan
      tipe langsung jadi error dan kamu tahu lebih cepat. Detailnya ada di
      materi 02.
    </p>

    <aside class="tips">
      <strong>Cara cepat memeriksa error</strong>
      Jalankan <code>php -l nama-file.php</code> (Huruf L kecil) untuk
      mengecek sintaks tanpa membuka server. Contoh:
      <code>php -l 01_mengenal_php.php</code>. Kalau ada salah, baris dan
      nomornya disebut.
    </aside>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Simpan jawaban di folder latihan sendiri, jangan
      menimpa file materi.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Jalankan <code>php -S localhost:8000</code> dari folder
        <code>PHP/</code>, lalu buka <code>http://localhost:8000/01_dasar/01_mengenal_php.php</code>.
        Catat versi PHP yang dipakai.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat file <code>latihan-01/hello.php</code> yang menampilkan
        <code>Halo, dunia!</code> memakai <code>echo</code>. Buka lewat
        server, lalu tekan <kbd>Ctrl</kbd>+<kbd>U</kbd> untuk membuktikan
        kodenya tidak terlihat di browser.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat file <code>latihan-01/variabel.php</code> dengan dua variabel
        (nama dan umur), lalu tampilkan keduanya sekaligus memakai
        <code>&lt;?= ?&gt;</code> di dalam HTML.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Ubah file sebelumnya agar isinya berupa <em>tag HTML</em>
        (misalnya <code>&lt;b&gt;tebal&lt;/b&gt;</code>). Tampilkan sekali
        tanpa <code>htmlspecialchars()</code> dan sekali dengannya.
        Jelaskan bedanya pada kalimatmu.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Jalankan <code>php -l</code> pada file yang sengaja kamu buat error
        (misalnya lupa titik koma). Catat pesan error yang muncul, lalu
        perbaiki dan jalankan lagi.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Tulis 5 kalimat yang menjelaskan alur dari browser menekan Enter
        sampai halaman HTML muncul, dengan menyebutkan posisi PHP,
          HTML, dan JavaScript di dalamnya.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="02_variabel_tipe_data.php">Materi 02: Variabel &amp; Tipe Data &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Materi 01 &middot; Mengenal PHP &middot; Kurikulum PHP
  </div>
</footer>

</body>
</html>
