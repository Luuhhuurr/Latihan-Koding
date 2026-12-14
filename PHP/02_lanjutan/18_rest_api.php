<?php
declare(strict_types=1);
header('Content-Type: text/html; charset=utf-8');
/*
  =============================================================================
  MATERI 18 - REST API DENGAN PHP
  =============================================================================

  PRASYARAT : materi 16 (validasi), materi 17 (database PDO)
  ESTIMASI  : 55 menit
  FILE      : 02_lanjutan/18_rest_api.php

  PETA BAGIAN:
    1. Apa itu REST
    2. Metode HTTP
    3. Membalas dengan JSON
    4. Kode status HTTP
    5. Membaca parameter
    6. Endpoint pertama
    7. Menjalankan endpoint
    8. Menganggil API dari browser
    +  Latihan

  CATATAN:
    Berkas pendukung di folder ini:
      18_rest_api_endpoint.php  -> endpoint JSON
      18_api_demo.html          -> halaman demo yang memanggil endpoint
      data/artikel.json         -> data contoh

    Jalankan server dari folder PHP/02_lanjutan:
      php -S localhost:8000
  =============================================================================
*/
?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Materi 18 &mdash; REST API dengan PHP</title>
  <meta name="description" content="Materi PHP 18: konsep REST, metode HTTP, membalas dengan JSON, kode status, membaca parameter, membuat endpoint REST sederhana, dan memanggil API dari browser.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP &middot; 02_lanjutan &middot; Materi 18</p>
    <h1>REST API dengan PHP</h1>
    <p class="ringkas">
      REST API adalah cara program lain mengambil data dari server
      dengan cara yang sederhana dan terstandar. Materi ini membangun
      endpoint JSON pertama dan mengujinya dari browser.
    </p>
    <ul class="meta">
      <li>Level: menengah</li>
      <li>Estimasi: 55 menit</li>
      <li>Prasyarat: materi 16 dan 17</li>
      <li>Butuh: PHP 8 + browser</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">Apa itu REST</a></li>
      <li><a href="#bagian-2">Metode HTTP</a></li>
      <li><a href="#bagian-3">Membalas dengan JSON</a></li>
      <li><a href="#bagian-4">Kode status HTTP</a></li>
      <li><a href="#bagian-5">Membaca parameter</a></li>
      <li><a href="#bagian-6">Endpoint pertama</a></li>
      <li><a href="#bagian-7">Menjalankan endpoint</a></li>
      <li><a href="#bagian-8">Menganggil API dari browser</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Menjelaskan ide dasar REST dan perannya di antar program.</li>
      <li>Memetakan metode HTTP ke maksud operasi.</li>
      <li>Membalas permintaan dengan JSON beserta header yang tepat.</li>
      <li>Memilih kode status HTTP yang sesuai.</li>
      <li>Membaca parameter dari query string dan badan permintaan.</li>
      <li>Membuat dan menguji endpoint REST sederhana.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> Apa itu REST</h2>

    <p>
      REST adalah gaya arsitektur untuk membangun layanan web. Prinsip
      utamanya sederhana: gunakan metode HTTP dan URL untuk menjelaskan
      operasi apa yang terjadi pada data.
    </p>

    <p>
      Data ditukar dalam format JSON, bukan HTML. Client tidak perlu
      tahu detail halaman web, hanya perlu tahu cara meminta dan cara
      membaca.
    </p>

    <table>
      <caption>Contoh penggunaan REST API</caption>
      <thead>
        <tr>
          <th scope="col">Pengguna</th>
          <th scope="col">REST API</th>
        </tr>
      </thead>
      <tbody>
        <tr><td>Aplikasi mobile mengambil daftar produk</td><td>GET ke alamat produk</td></tr>
        <tr><td>Website menampilkan artikel terbaru</td><td>GET ke alamat artikel</td></tr>
        <tr><td>Form mendaftarkan peserta baru</td><td>POST ke alamat peserta</td></tr>
        <tr><td>Panel admin mengubah data produk</td><td>PUT ke alamat produk tertentu</td></tr>
      </tbody>
    </table>

    <aside class="catatan">
      <strong>REST bukan protokol</strong>
      REST adalah gaya perancangan, bukan protokol seperti HTTP.
      Karena itu banyak tim membuat implementasi yang berbeda-beda.
    </aside>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> Metode HTTP</h2>

    <table>
      <caption>Metode HTTP dan maksudnya</caption>
      <thead>
        <tr>
          <th scope="col">Metode</th>
          <th scope="col">Maksud</th>
          <th scope="col">Idempoten</th>
        </tr>
      </thead>
      <tbody>
        <tr><td>GET</td><td>Membaca data, tidak mengubah apa pun.</td><td>Ya</td></tr>
        <tr><td>POST</td><td>Menambah data baru.</td><td>Tidak</td></tr>
        <tr><td>PUT</td><td>Mengganti data secara utuh.</td><td>Ya</td></tr>
        <tr><td>PATCH</td><td>Mengubah sebagian data.</td><td>Tidak</td></tr>
        <tr><td>DELETE</td><td>Menghapus data.</td><td>Ya</td></tr>
      </tbody>
    </table>

    <p>
      Istilah idempoten berarti perintah itu boleh dijalankan berkali-kali
      tanpa mengubah hasil akhir. Menghapus artikel yang sama dua kali
      tetap menghasilkan keadaan yang sama.
    </p>

    <div class="kode">
      <div class="kode-judul">cek-metode.php</div>
<pre><code>&lt;?php
$metode = strtoupper($_SERVER['REQUEST_METHOD'] ?? 'GET');

if ($metode === 'GET') {
    // Membaca data
} elseif ($metode === 'POST') {
    // Menambah data
} else {
    http_response_code(405);
    header('Allow: GET, POST');
    exit;
}</code></pre>
    </div>

    <aside class="peringatan">
      <strong>Jangan pakai GET untuk mengubah data</strong>
      Permintaan GET boleh disimpan di cache, di riwayat browser, dan
      di log server. Perubahan data harus memakai POST, PUT, PATCH,
      atau DELETE.
    </aside>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> Membalas dengan JSON</h2>

    <p>
      Server harus memberi tahu client format jawabannya lewat header
      <code>Content-Type</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">json.php</div>
<pre><code>&lt;?php
header('Content-Type: application/json; charset=utf-8');

$data = [
    'total' =&gt; 2,
    'data' =&gt; [
        ['id' =&gt; 1, 'judul' =&gt; 'Artikel pertama'],
        ['id' =&gt; 2, 'judul' =&gt; 'Artikel kedua'],
    ],
];

echo json_encode($data, JSON_PRETTY_PRINT | JSON_UNESCAPED_UNICODE);</code></pre>
    </div>

    <p>
      Ada beberapa flag <code>json_encode()</code> yang berguna:
    </p>

    <table>
      <caption>Flag json_encode yang sering dipakai</caption>
      <thead>
        <tr>
          <th scope="col">Flag</th>
          <th scope="col">Kegunaan</th>
        </tr>
      </thead>
      <tbody>
        <tr><td><code>JSON_PRETTY_PRINT</code></td><td>Format hasil dengan indentasi, enak dibaca manusia.</td></tr>
        <tr><td><code>JSON_UNESCAPED_UNICODE</code></td><td>Huruf non-ASCII ditulis apa adanya, tidak jadi <code>\uXXXX</code>.</td></tr>
        <tr><td><code>JSON_UNESCAPED_SLASHES</code></td><td>Tanda garis miring tidak di-escape.</td></tr>
        <tr><td><code>JSON_THROW_ON_ERROR</code></td><td>Melempar exception kalau encoding gagal.</td></tr>
      </tbody>
    </table>

    <p>
      Sebaiknya JSON dikirim sebagai satu objek pembungkus yang
      memuat data, bukan sebagai larik polos. Pembungkus ini memudahkan
      membuatmu mudah menambah metadata seperti jumlah total atau waktu server.
    </p>

    <div class="kode">
      <div class="kode-judul">pembungkus.php</div>
<pre><code>&lt;?php
echo json_encode([
    'success' =&gt; true,
    'message' =&gt; 'Data berhasil diambil',
    'total'   =&gt; count($data),
    'data'    =&gt; $data,
], JSON_PRETTY_PRINT | JSON_UNESCAPED_UNICODE);</code></pre>
    </div>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Kode status HTTP</h2>

    <p>
      Kode status memberi tahu client apa yang terjadi. Client sering
      mengambil keputusan berdasarkan kode ini, jadi pilih yang tepat.
    </p>

    <table>
      <caption>Kode status yang paling sering dipakai</caption>
      <thead>
        <tr>
          <th scope="col">Kode</th>
          <th scope="col">Arti</th>
        </tr>
      </thead>
      <tbody>
        <tr><td>200</td><td>Berhasil, ada data yang dikembalikan.</td></tr>
        <tr><td>201</td><td>Data baru berhasil dibuat.</td></tr>
        <tr><td>204</td><td>Berhasil, tapi tidak ada isi balasan.</td></tr>
        <tr><td>400</td><td>Permintaan tidak valid.</td></tr>
        <tr><td>401</td><td>Belum terautentikasi.</td></tr>
        <tr><td>403</td><td>Tidak punya izin.</td></tr>
        <tr><td>404</td><td>Data tidak ditemukan.</td></tr>
        <tr><td>405</td><td>Metode tidak diizinkan pada alamat ini.</td></tr>
        <tr><td>422</td><td>Format benar tapi isinya tidak memenuhi aturan.</td></tr>
        <tr><td>500</td><td>Ada kesalahan di sisi server.</td></tr>
      </tbody>
    </table>

    <div class="kode">
      <div class="kode-judul">status.php</div>
<pre><code>&lt;?php
function kirimJson(array $data, int $status = 200): never
{
    http_response_code($status);

    header('Content-Type: application/json; charset=utf-8');
    echo json_encode($data, JSON_PRETTY_PRINT | JSON_UNESCAPED_UNICODE);
    exit;
}

kirimJson(['error' =&gt; 'Artikel tidak ditemukan'], 404);</code></pre>
    </div>

    <aside class="catatan">
      <strong>Selalu kirim pesan galat</strong>
      Balasan galat sebaiknya memuat struktur yang sama dengan
      balasan sukses, lengkap dengan kunci <code>error</code>. Client
      jadi lebih mudah menangani kedua kasus.
    </aside>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Membaca parameter</h2>

    <p>
      Parameter GET dibaca dari query string, sedangkan parameter POST
      dibaca dari badan permintaan dalam format tertentu.
    </p>

    <div class="kode">
      <div class="kode-judul">parameter-get.php</div>
<pre><code>&lt;?php
// Alamat: endpoint.php?id=2&amp;kategori=teknologi
$id       = filter_input(INPUT_GET, 'id', FILTER_VALIDATE_INT);
$kategori = trim((string) ($_GET['kategori'] ?? ''));</code></pre>
    </div>

    <div class="kode">
      <div class="kode-judul">parameter-post.php</div>
<pre><code>&lt;?php
// Alamat: endpoint.php dengan badan JSON
$mentah = file_get_contents('php://input');
$data  = json_decode($mentah ?: '[]', true);

$judul = trim((string) ($data['judul'] ?? ''));</code></pre>
    </div>

    <p>
      Untuk menguji endpoint dengan badan JSON, <code>curl</code>
      adalah alat paling praktis.
    </p>

    <div class="kode">
      <div class="kode-judul">contoh-perintah</div>
<pre><code>curl -X POST http://localhost:8000/18_rest_api_endpoint.php \
     -H "Content-Type: application/json" \
     -d '{"judul":"Artikel baru","kategori":"belajar"}'</code></pre>
    </div>

    <aside class="tips">
      <strong>Selalu periksa hasil json_decode</strong>
      Kalau badan permintaan bukan JSON yang valid, hasilnya
      <code>null</code>. Arahkan ke nilai array kosong supaya
      program tidak berhenti mendadak.
    </aside>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> Endpoint pertama</h2>

    <p>
      Endpoint yang dipakai pada materi ini adalah
      <code>18_rest_api_endpoint.php</code>. Berikut alurnya:
    </p>

    <ol>
      <li>Membaca metode permintaan.</li>
      <li>Menolak metode selain GET dengan kode 405.</li>
      <li>Membaca data dari berkas JSON.</li>
      <li>Menyaring berdasarkan <code>id</code> atau <code>kategori</code>.</li>
      <li>Menjawab dengan JSON dan kode status yang sesuai.</li>
    </ol>

    <div class="kode">
      <div class="kode-judul">endpoint.php</div>
<pre><code>&lt;?php
header('Content-Type: application/json; charset=utf-8');

$metode = strtoupper($_SERVER['REQUEST_METHOD'] ?? 'GET');

if ($metode !== 'GET') {
    http_response_code(405);
    echo json_encode(['error' =&gt; 'Metode tidak diizinkan']);
    exit;
}

$artikel = bacaArtikel();
$id      = filter_input(INPUT_GET, 'id', FILTER_VALIDATE_INT);

if ($id !== false &amp;&amp; $id !== null) {
    $cocok = array_values(array_filter(
        $artikel,
        static fn(array $baris): bool =&gt; (int) $baris['id'] === $id
    ));

    if ($cocok === []) {
        http_response_code(404);
        echo json_encode(['error' =&gt; 'Artikel tidak ditemukan']);
        exit;
    }

    echo json_encode($cocok[0], JSON_PRETTY_PRINT);
    exit;
}

echo json_encode([
    'total' =&gt; count($artikel),
    'data'  =&gt; $artikel,
], JSON_PRETTY_PRINT | JSON_UNESCAPED_UNICODE);</code></pre>
    </div>

    <aside class="catatan">
      <strong>Arrow function satu baris</strong>
      <code>static fn(array $baris): bool =&gt; ...</code> adalah
      bentuk ringkas dari closure. Bentuk ini cocok dipakai di dalam
      <code>array_filter</code> dan pemetaan.
    </aside>
  </section>

  <!-- ===================== BAGIAN 7 ===================== -->
  <section class="bagian" id="bagian-7">
    <h2><span class="nomor">7</span> Menjalankan endpoint</h2>

    <p>
      Endpoint PHP harus dijalankan lewat server, bukan dibuka langsung
      dari berkas. Dari folder <code>PHP/02_lanjutan</code>, jalankan:
    </p>

    <div class="kode">
      <div class="kode-judul">perintah</div>
<pre><code>php -S localhost:8000</code></pre>
    </div>

    <p>
      Setelah server berjalan, buka alamat berikut di browser atau
      terminal.
    </p>

    <table>
      <caption>Alamat endpoint yang tersedia</caption>
      <thead>
        <tr>
          <th scope="col">Alamat</th>
          <th scope="col">Hasil</th>
        </tr>
      </thead>
      <tbody>
        <tr><td><code>18_rest_api_endpoint.php</code></td><td>Daftar ringkas semua artikel.</td></tr>
        <tr><td><code>18_rest_api_endpoint.php?id=2</code></td><td>Satu artikel.</td></tr>
        <tr><td><code>18_rest_api_endpoint.php?kategori=dasar</code></td><td>Artikel per kategori.</td></tr>
      </tbody>
    </table>

    <div class="demo">
      <p class="demo-label">Contoh jawaban dari endpoint</p>
<?php
      $jalurContoh = __DIR__ . '/data/artikel.json';
      $isiContoh   = is_file($jalurContoh) ? (string) file_get_contents($jalurContoh) : '[]';
      $dataContoh  = json_decode($isiContoh, true);
      $dataContoh  = is_array($dataContoh) ? $dataContoh : [];

      $ringkasContoh = array_map(
          static fn(array $baris): array => [
              'id' => (int) ($baris['id'] ?? 0),
              'judul' => (string) ($baris['judul'] ?? ''),
              'kategori' => (string) ($baris['kategori'] ?? ''),
          ],
          $dataContoh
      );

      $jawaban = [
          'total' => count($ringkasContoh),
          'data' => $ringkasContoh,
      ];
?>
      <pre class="kode" style="margin:0"><code><?= htmlspecialchars(
          (string) json_encode($jawaban, JSON_PRETTY_PRINT | JSON_UNESCAPED_UNICODE),
          ENT_QUOTES,
          'UTF-8'
      ) ?></code></pre>
    </div>
  </section>

  <!-- ===================== BAGIAN 8 ===================== -->
  <section class="bagian" id="bagian-8">
    <h2><span class="nomor">8</span> Menganggil API dari browser</h2>

    <p>
      Dari sisi JavaScript, memanggil API sama seperti memanggil
      halaman biasa, memakai <code>fetch</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">panggil.js</div>
<pre><code>async function ambilArtikel(kategori) {
  const url = '18_rest_api_endpoint.php?kategori=' + encodeURIComponent(kategori);
  const respons = await fetch(url);

  if (!respons.ok) {
    throw new Error('Server menjawab status ' + respons.status);
  }

  const data = await respons.json();
  return data.data;
}</code></pre>
    </div>

    <p>
      Halaman <code>18_api_demo.html</code> di folder ini adalah contoh
      lengkapnya. Buka halaman itu lewat server PHP, lalu klik tombolnya.
    </p>

    <aside class="peringatan">
      <strong>Masalah lintas origin</strong>
      Kalau halaman HTML berada di origin berbeda dari endpoint,
      browser akan memblokir permintaan. Pada materi ini keduanya
      dilayani dari <code>localhost:8000</code>, jadi aman.
    </aside>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Simpan di folder terpisah, misalnya
      <code>PHP/latihan-18/</code>.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat fungsi <code>kirimJson(array $data, int $status = 200): never</code>
        yang mengirim JSON dengan header dan kode status yang benar.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat endpoint <code>latihan-18/status.php</code> yang membalas
        JSON berisi waktu server dan versi API.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Tambahkan endpoint yang mengembalikan satu artikel berdasarkan
        <code>id</code>, dengan kode 404 kalau tidak ditemukan.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Tambahkan endpoint POST yang menambah artikel baru ke berkas
        JSON, dengan validasi judul dan kategori.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Tambahkan endpoint DELETE yang menghapus artikel berdasarkan
        <code>id</code>, dan kode 405 kalau method-nya bukan DELETE.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Bangun halaman HTML yang memakai <code>fetch</code> untuk
        menampilkan daftar artikel, dengan tombol filter kategori,
        penangan status loading, dan penangan galat yang informatif.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="17_database_pdo.php">Materi 17: Database PDO</a>
    <a href="../03_proyek/19_proyek_daftar_pendaftar.php">Materi 19: Proyek Pendaftaran &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Materi 18 &middot; REST API &middot; Kurikulum PHP
  </div>
</footer>

</body>
</html>
