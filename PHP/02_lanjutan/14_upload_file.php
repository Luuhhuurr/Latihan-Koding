<?php
declare(strict_types=1);

header('Content-Type: text/html; charset=utf-8');

/*
  =============================================================================
  MATERI 14 - UPLOAD FILE
  =============================================================================

  PRASYARAT : materi 09 (form & superglobal), materi 13 (session & cookie)
  ESTIMASI  : 55 menit
  FILE      : 02_lanjutan/14_upload_file.php

  PETA BAGIAN:
    1. Anatomi form upload
    2. Membaca superglobal $_FILES
    3. Memeriksa kode galat upload
    4. Validasi ukuran file
    5. Memeriksa tipe file dengan finfo
    6. Membuat nama file yang aman
    7. Menyimpan file dengan move_uploaded_file
    8. Menampilkan daftar file yang terunggah
    +  Latihan

  CATATAN:
    Unggahan file adalah bagian yang paling sering gagal diam-diam. Server
    menerima file apa pun, jadi seluruh pemeriksaan harus dilakukan di sisi
    server, bukan hanya lewat atribut HTML.
  =============================================================================
*/

/**
 * Helper untuk menampilkan nilai yang berasal dari user.
 */
function e(string $teks): string
{
    return htmlspecialchars($teks, ENT_QUOTES, 'UTF-8');
}

// ---------------------------------------------------------------------------
// 1. Konfigurasi upload.
// ---------------------------------------------------------------------------

/** Folder tujuan upload. */
const UPLOAD_DIR = __DIR__ . '/uploads';

/** Batas ukuran file: 2 MB. */
const UKURAN_MAKS = 2 * 1024 * 1024;

/** Tipe MIME yang boleh diterima. */
const TIPE_DIIZINKAN = [
    'image/jpeg' => 'jpg',
    'image/png'  => 'png',
    'image/gif'  => 'gif',
    'application/pdf' => 'pdf',
    'text/plain' => 'txt',
];

/** Label bahasa Indonesia untuk setiap kode galat upload. */
const PESAN_GALAT = [
    UPLOAD_ERR_OK         => 'Berkas berhasil diunggah.',
    UPLOAD_ERR_INI_SIZE   => 'Ukuran berkas melebihi batas di php.ini.',
    UPLOAD_ERR_FORM_SIZE  => 'Ukuran berkas melebihi batas MAX_FILE_SIZE pada form.',
    UPLOAD_ERR_PARTIAL    => 'Berkas hanya terunggah sebagian.',
    UPLOAD_ERR_NO_FILE    => 'Tidak ada berkas yang dipilih.',
    UPLOAD_ERR_NO_TMP_DIR => 'Folder sementara tidak tersedia di server.',
    UPLOAD_ERR_CANT_WRITE => 'Server gagal menulis berkas ke disk.',
    UPLOAD_ERR_EXTENSION  => 'Pengunggahan dihentikan oleh ekstensi PHP.',
];

/**
 * Menghasilkan nama file acak yang aman.
 */
function namaAcak(string $ekstensi): string
{
    return bin2hex(random_bytes(16)) . '.' . $ekstensi;
}

/**
 * Memformat ukuran byte menjadi teks yang enak dibaca.
 */
function formatUkuran(int $byte): string
{
    if ($byte < 1024) {
        return $byte . ' B';
    }
    if ($byte < 1024 * 1024) {
        return round($byte / 1024, 1) . ' KB';
    }

    return round($byte / (1024 * 1024), 2) . ' MB';
}

// ---------------------------------------------------------------------------
// 2. Proses upload (POST).
// ---------------------------------------------------------------------------

$hasilUpload = null;
$daftarGalat = [];

if (($_SERVER['REQUEST_METHOD'] ?? '') === 'POST') {
    // Kalau $_FILES kosong, kemungkinan besar post_max_size terlampaui.
    if (!isset($_FILES['berkas'])) {
        $hasilUpload = [
            'berhasil' => false,
            'pesan'    => 'Tidak ada data berkas yang diterima. Ukuran POST mungkin melebihi post_max_size.',
        ];
    } else {
        $berkas = $_FILES['berkas'];

        // 2a. Periksa kode galat lebih dulu.
        $kodeGalat = (int)($berkas['error'] ?? UPLOAD_ERR_NO_FILE);

        if ($kodeGalat !== UPLOAD_ERR_OK) {
            $hasilUpload = [
                'berhasil' => false,
                'pesan'    => PESAN_GALAT[$kodeGalat] ?? 'Upload gagal dengan kode tidak dikenal.',
            ];
        } else {
            // 2b. Periksa ukuran.
            $ukuran = (int)($berkas['size'] ?? 0);

            if ($ukuran <= 0) {
                $hasilUpload = [
                    'berhasil' => false,
                    'pesan'    => 'Berkas kosong atau tidak terbaca.',
                ];
            } elseif ($ukuran > UKURAN_MAKS) {
                $hasilUpload = [
                    'berhasil' => false,
                    'pesan'    => 'Ukuran berkas ' . formatUkuran($ukuran)
                                  . ' melebihi batas ' . formatUkuran(UKURAN_MAKS) . '.',
                ];
            } else {
                // 2c. Periksa tipe asli berkas lewat finfo.
                $tipeAsli = 'application/octet-stream';

                if (function_exists('finfo_open')) {
                    $finfo = finfo_open(FILEINFO_MIME_TYPE);
                    if ($finfo !== false) {
                        $ditemukan = finfo_file($finfo, (string)$berkas['tmp_name']);
                        finfo_close($finfo);
                        if ($ditemukan !== false) {
                            $tipeAsli = $ditemukan;
                        }
                    }
                }

                if (!isset(TIPE_DIIZINKAN[$tipeAsli])) {
                    $hasilUpload = [
                        'berhasil' => false,
                        'pesan'    => 'Tipe berkas tidak diizinkan (' . $tipeAsli . ').',
                    ];
                } else {
                    // 2d. Susun nama file baru dan pindahkan berkasnya.
                    $ekstensi = TIPE_DIIZINKAN[$tipeAsli];
                    $namaBaru = namaAcak($ekstensi);
                    $tujuan = UPLOAD_DIR . DIRECTORY_SEPARATOR . $namaBaru;

                    if (!is_dir(UPLOAD_DIR)) {
                        @mkdir(UPLOAD_DIR, 0755, true);
                    }

                    if (move_uploaded_file((string)$berkas['tmp_name'], $tujuan)) {
                        $hasilUpload = [
                            'berhasil'   => true,
                            'pesan'      => 'Berkas tersimpan.',
                            'namaAsli'   => (string)$berkas['name'],
                            'namaBaru'   => $namaBaru,
                            'ukuran'     => $ukuran,
                            'tipe'       => $tipeAsli,
                        ];
                    } else {
                        $hasilUpload = [
                            'berhasil' => false,
                            'pesan'    => 'Gagal memindahkan berkas ke folder tujuan.',
                        ];
                    }
                }
            }
        }
    }
}

// ---------------------------------------------------------------------------
// 3. Daftar berkas yang sudah ada di folder upload.
// ---------------------------------------------------------------------------

$daftarBerkas = [];

if (is_dir(UPLOAD_DIR)) {
    $isi = scandir(UPLOAD_DIR);
    if ($isi !== false) {
        foreach ($isi as $nama) {
            if ($nama === '.' || $nama === '..' || $nama === '.gitkeep') {
                continue;
            }
            $jalur = UPLOAD_DIR . DIRECTORY_SEPARATOR . $nama;
            if (!is_file($jalur)) {
                continue;
            }
            $daftarBerkas[] = [
                'nama'   => $nama,
                'ukuran' => (int)filesize($jalur),
                'waktu'  => (int)filemtime($jalur),
            ];
        }
    }
}

usort($daftarBerkas, static fn(array $a, array $b): int => $b['waktu'] <=> $a['waktu']);

// Batas konfigurasi PHP yang sedang berlaku, untuk ditampilkan di demo.
$batasUploadPhp = ini_get('upload_max_filesize');
$batasPostPhp = ini_get('post_max_size');
$ukuranMaksHtml = (string)ini_get('max_file_size');

?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Materi 14 &mdash; Upload File</title>
  <meta name="description" content="Materi PHP 02: upload file aman, validasi ukuran, pemeriksaan tipe dengan finfo, nama file acak, dan move_uploaded_file.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP · 02_lanjutan · Materi 14</p>
    <h1>Upload File</h1>
    <p class="ringkas">
      Unggahan file selalu perlu dibersihkan dari sisi server: ukuran harus
      dibatasi, tipe harus dibaca dari isi berkasnya sendiri, dan nama file
      tidak boleh berasal dari pengguna. Di sini kita bangun proses upload
      yang lengkap, dari form sampai berkas tersimpan.
    </p>
    <ul class="meta">
      <li>Level: menengah</li>
      <li>Estimasi: 55 menit</li>
      <li>Prasyarat: materi 09, materi 13</li>
      <li>Butuh: PHP 8+ + terminal</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">Anatomi form upload</a></li>
      <li><a href="#bagian-2">Membaca <code>$_FILES</code></a></li>
      <li><a href="#bagian-3">Memeriksa kode galat upload</a></li>
      <li><a href="#bagian-4">Validasi ukuran file</a></li>
      <li><a href="#bagian-5">Memeriksa tipe file dengan finfo</a></li>
      <li><a href="#bagian-6">Membuat nama file yang aman</a></li>
      <li><a href="#bagian-7">Menyimpan file</a></li>
      <li><a href="#bagian-8">Daftar file terunggah</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Menyusun form upload dengan atribut yang benar.</li>
      <li>Menbaca struktur <code>$_FILES</code> beserta isinya.</li>
      <li>Menangani setiap kode galat upload dengan pesan yang jelas.</li>
      <li>Membatasi ukuran berkas dari sisi server.</li>
      <li>Memeriksa tipe berkas memakai <code>finfo</code>, bukan
        atribut dari pengguna.</li>
      <li>Membuat nama file acak yang tidak bisa ditebak.</li>
      <li>Menyimpan berkas dengan <code>move_uploaded_file</code>.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> Anatomi form upload</h2>

    <p>
      Form biasa mengirim data sebagai teks. Untuk mengirim berkas, form
      wajib dua hal tambahan: atribut
      <code>enctype="multipart/form-data"</code> dan sebuah input bertipe
      <code>file</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">form_upload.html</div>
<pre><code>&lt;form method="post"
      enctype="multipart/form-data"
      action="14_upload_file.php"&gt;

  &lt;input type="file" name="berkas" required&gt;

  &lt;button type="submit"&gt;Unggah&lt;/button&gt;
&lt;/form&gt;</code></pre>
    </div>

    <table>
      <caption>Atribut wajib pada form upload</caption>
      <thead>
        <tr>
          <th scope="col">Atribut</th>
          <th scope="col">Isi</th>
          <th scope="col">Alasan</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td><code>enctype</code></td>
          <td><code>multipart/form-data</code></td>
          <td>Memberi tahu server bahwa isi form berisi berkas</td>
        </tr>
        <tr>
          <td><code>method</code></td>
          <td><code>post</code></td>
          <td>Data besar tidak boleh dikirim lewat URL</td>
        </tr>
        <tr>
          <td><code>type="file"</code></td>
          <td>Pada input</td>
          <td>Memunculkan tombol pilih berkas</td>
        </tr>
        <tr>
          <td><code>name</code></td>
          <td>Pada input</td>
          <td>Menentukan kunci di dalam <code>$_FILES</code></td>
        </tr>
        <tr>
          <td><code>accept</code></td>
          <td>Contoh: <code>image/*</code></td>
          <td>Hanya petunjuk untuk browser, bukan pengaman</td>
        </tr>
      </tbody>
    </table>

    <aside class="peringatan">
      <strong>Atribut HTML bukan pengaman</strong>
      Atribut <code>accept</code> dan <code>required</code> hanya bekerja di
      browser. Orang bisa mengirim form tanpa browser, jadi pemeriksaan
      wajib diulang di server.
    </aside>

    <div class="demo">
      <p class="demo-label">Demo — form upload minimal</p>
      <p style="margin-top:0">
        Form di bagian 7 memakai pola yang sama. Perhatikan atribut
        <code>enctype</code> dan <code>accept</code> pada input berkas di
        sana.
      </p>
      <p style="margin-bottom:0">
        Aturan tambahan milik browser, misalnya
        <code>accept="image/*"</code> atau
        <code>maxlength</code>, tidak akan diperiksa oleh server.
      </p>
    </div>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> Membaca superglobal <code>$_FILES</code></h2>

    <p>
      Setiap input berkas menghasilkan satu elemen di
      <code>$_FILES</code>. Elemen itu sendiri berupa array dengan lima
      kunci tetap.
    </p>

    <div class="kode">
      <div class="kode-judul">struktur_files.php</div>
<pre><code>&lt;?php
// $_FILES['berkas']['name']     -&gt; nama asli dari browser
// $_FILES['berkas']['type']     -&gt; tipe yang dikirim browser (tidak dipercaya)
// $_FILES['berkas']['tmp_name'] -&gt; lokasi sementara di server
// $_FILES['berkas']['error']    -&gt; kode galat, 0 berarti sukses
// $_FILES['berkas']['size']     -&gt; ukuran dalam byte

$berkas = $_FILES['berkas'] ?? null;

if ($berkas === null) {
    echo 'Tidak ada berkas yang diunggah.';
}</code></pre>
    </div>

    <table>
      <caption>Isi array <code>$_FILES['berkas']</code></caption>
      <thead>
        <tr>
          <th scope="col">Kunci</th>
          <th scope="col">Contoh</th>
          <th scope="col">Kepercayaan</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td><code>name</code></td>
          <td><code>foto profil.jpg</code></td>
          <td>Tidak aman, berasal dari browser</td>
        </tr>
        <tr>
          <td><code>type</code></td>
          <td><code>image/jpeg</code></td>
          <td>Tidak aman, bisa dipalsukan</td>
        </tr>
        <tr>
          <td><code>tmp_name</code></td>
          <td><code>/tmp/phpAB12cd</code></td>
          <td>Diberikan server</td>
        </tr>
        <tr>
          <td><code>error</code></td>
          <td><code>0</code></td>
          <td>Diberikan server, bisa dipercaya</td>
        </tr>
        <tr>
          <td><code>size</code></td>
          <td><code>284512</code></td>
          <td>Diberikan server, bisa dipercaya</td>
        </tr>
      </tbody>
    </table>

    <aside class="catatan">
      <strong>Kenapa <code>type</code> tidak bisa dipercaya?</strong>
      Nilai <code>type</code> berasal dari nilai <code>Content-Type</code>
      yang dikirim browser, dan nilai itu bisa diganti bebas oleh siapa saja.
     ekor United States-check. Intinya: tipe asli harus dibaca dari isi
      berkasnya.
    </aside>

    <p>
      Untuk beberapa berkas sekaligus, <code>$_FILES</code> berisi array
      di dalam array. Pola <>
      pemeriksaannya sama, tinggal diulang per berkas.
    </p>

    <div class="kode">
      <div class="kode-judul">multi_upload.php</div>
<pre><code>$semua = $_FILES['berkas'] ?? [];
$jumlah = is_array($semua['name'] ?? null) ? count($semua['name']) : 0;

for ($i = 0; $i &lt; $jumlah; $i++) {
    echo $semua['name'][$i] . ' - ' . $semua['size'][$i] . ' byte' . PHP_EOL;
}</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Demo — isi <code>$_FILES</code> saat ini</p>
      <p style="margin-top:0">
        Belum ada berkas pada permintaan ini, jadi
        <code>$_FILES</code> masih kosong:
      </p>
      <p style="margin-bottom:0">
        Isi <code>$_FILES</code>:
        <code><?= e(json_encode($_FILES, JSON_UNESCAPED_UNICODE)) ?></code>
      </p>
    </div>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> Memeriksa kode galat upload</h2>

    <p>
      Langkah pertama setelah membaca <code>$_FILES</code> selalu sama:
      periksa <code>error</code>. Nilai <code>0</code> berarti berhasil,
      selain itu berarti ada masalah yang perlu dijelaskan ke pengguna.
    </p>

    <table>
      <caption>Daftar konstanta galat upload</caption>
      <thead>
        <tr>
          <th scope="col">Konstante</th>
          <th scope="col">Nilai</th>
          <th scope="col">Arti</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td><code>UPLOAD_ERR_OK</code></td>
          <td>0</td>
          <td>Berkas diterima server</td>
        </tr>
        <tr>
          <td><code>UPLOAD_ERR_INI_SIZE</code></td>
          <td>1</td>
          <td>Melebihi <code>upload_max_filesize</code></td>
        </tr>
        <tr>
          <td><code>UPLOAD_ERR_FORM_SIZE</code></td>
          <td>2</td>
          <td>Melebihi <code>MAX_FILE_SIZE</code> di form</td>
        </tr>
        <tr>
          <td><code>UPLOAD_ERR_PARTIAL</code></td>
          <td>3</td>
          <td>Hanya sebagian berkas yang masuk</td>
        </tr>
        <tr>
          <td><code>UPLOAD_ERR_NO_FILE</code></td>
          <td>4</td>
          <td>Tidak ada berkas yang dipilih</td>
        </tr>
        <tr>
          <td><code>UPLOAD_ERR_NO_TMP_DIR</code></td>
          <td>6</td>
          <td>Folder sementara tidak ada</td>
        </tr>
        <tr>
          <td><code>UPLOAD_ERR_CANT_WRITE</code></td>
          <td>7</td>
          <td>Gagal menulis ke disk</td>
        </tr>
        <tr>
          <td><code>UPLOAD_ERR_EXTENSION</code></td>
          <td>8</td>
          <td>Dihentikan oleh ekstensi PHP</td>
        </tr>
      </tbody>
    </table>

    <div class="kode">
      <div class="kode-judul">cek_galat.php</div>
<pre><code>$kode = (int)($_FILES['berkas']['error'] ?? UPLOAD_ERR_NO_FILE);

if ($kode !== UPLOAD_ERR_OK) {
    $pesan = match ($kode) {
        UPLOAD_ERR_INI_SIZE  =&gt; 'Berkas terlalu besar untuk server.',
        UPLOAD_ERR_PARTIAL   =&gt; 'Berkas tidak lengkap.',
        UPLOAD_ERR_NO_FILE   =&gt; 'Pilih berkas terlebih dahulu.',
        UPLOAD_ERR_CANT_WRITE =&gt; 'Server gagal menyimpan berkas.',
        default              =&gt; 'Upload gagal.',
    };
    // Tampilkan pesan, jangan lanjut memproses.
}</code></pre>
    </div>

    <aside class="tips">
      <strong>Pakai <code>match</code> untuk kode galat</strong>
     lebih rapi daripada rangkaian <code>if</code>. <code>match</code>
      mengembalikan nilai dan memastikan dua cabang tidak bisa jatuh ke
      nilai yang sama.
    </aside>

    <div class="demo">
      <p class="demo-label">Demo — kode galat yang mungkin muncul</p>
      <p style="margin-top:0">
        Nama konstanta kode galat yang dipakai skrip ini:
      </p>
      <p style="margin-bottom:0">
        <code><?= e(implode(', ', array_keys(PESAN_GALAT))) ?></code>
      </p>
    </div>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Validasi ukuran file</h2>

    <p>
      Ada dua batas yang bekerja berlapis. Yang pertama di server, yaitu
      <code>upload_max_filesize</code> dan <code>post_max_size</code> di
      <code>php.ini</code>. Yang kedua batas aplikasi, yaitu nilai yang
      kita tentukan sendiri.
    </p>

    <table>
      <caption>Perbandingan batas ukuran</caption>
      <thead>
        <tr>
          <th scope="col">Batas</th>
          <th scope="col">Tempat</th>
          <th scope="col">Efek</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td><code>upload_max_filesize</code></td>
          <td>php.ini</td>
          <td>Server menolak berkas yang lebih besar</td>
        </tr>
        <tr>
          <td><code>post_max_size</code></td>
          <td>php.ini</td>
          <td>Seluruh POST ditolak, termasuk <code>$_POST</code></td>
        </tr>
        <tr>
          <td><code>MAX_FILE_SIZE</code></td>
          <td>Form HTML</td>
          <td>Browser memberi tahu pengguna lebih awal</td>
        </tr>
        <tr>
          <td>Batas aplikasi</td>
          <td>Kode PHP</td>
          <td>Keputusan akhir milik server</td>
        </tr>
      </tbody>
    </table>

    <div class="kode">
      <div class="kode-judul">validasi_ukuran.php</div>
<pre><code>const UKURAN_MAKS = 2 * 1024 * 1024;   // 2 MB

$ukuran = (int)($_FILES['berkas']['size'] ?? 0);

if ($ukuran &lt;= 0) {
    // Berkas kosong atau tidak terbaca.
} elseif ($ukuran &gt; UKURAN_MAKS) {
    // Berkas terlalu besar, tolak sebelum dipindahkan.
}</code></pre>
    </div>

    <aside class="peringatan">
      <strong>Kalau <code>post_max_size</code> terlampaui,
        <code>$_POST</code> ikut kosong</strong>
      Karena itu jangan hanya mengandalkan <code>$_POST</code> untuk
      memeriksa sebuah penanda. Periksa <code>$_FILES</code> langsung.
    </aside>

    <div class="demo">
      <p class="demo-label">Demo — batas ukuran yang berlaku sekarang</p>
      <p style="margin-top:0">
        Batas aplikasi pada materi ini:
        <strong><?= e(formatUkuran(UKURAN_MAKS)) ?></strong>.
      </p>
      <p style="margin-bottom:0">
        <code>upload_max_filesize</code> =
        <strong><?= e((string)$batasUploadPhp) ?></strong>,
        <code>post_max_size</code> =
        <strong><?= e((string)$batasPostPhp) ?></strong>,
        <code>max_file_size</code> =
        <strong><?= e($ukuranMaksHtml !== '' ? $ukuranMaksHtml : '0 (tak terbatas)') ?></strong>.
      </p>
    </div>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Memeriksa tipe file dengan finfo</h2>

    <p>
      Ekstensi <code>.jpg</code> tidak menjamin isinya gambar. Orang bisa
      mengganti nama <code>berkas.php</code> menjadi
      <code>berkas.jpg</code>. Jawaban yang benar: baca magic number berkas
      lewat pustaka <code>fileinfo</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">cek_tipe.php</div>
<pre><code>$finfo = finfo_open(FILEINFO_MIME_TYPE);
$tipe  = finfo_file($finfo, $_FILES['berkas']['tmp_name']);
finfo_close($finfo);

// Contoh hasil: image/jpeg, image/png, application/pdf, text/plain</code></pre>
    </div>

    <p>
      Hasil <code>finfo</code> tidak cocok dengan ekstensi. Jadi jangan
      mempercayai salah satu, tapi <strong>dua-duanya</strong>: tipe asli
      menentukan boleh atau tidak, dan ekstensi asli menentukan nama file
      akhir.
    </p>

    <div class="kode">
      <div class="kode-judul">daftar_tipe.php</div>
<pre><code>const TIPE_DIIZINKAN = [
    'image/jpeg'       =&gt; 'jpg',
    'image/png'        =&gt; 'png',
    'image/gif'        =&gt; 'gif',
    'application/pdf'  =&gt; 'pdf',
    'text/plain'       =&gt; 'txt',
];

if (!isset(TIPE_DIIZINKAN[$tipe])) {
    // Tipe tidak dikenal, tolak.
    exit;
}

// Ekstensi diambil dari peta, bukan dari nama berkas milik pengguna.
$ekstensi = TIPE_DIIZINKAN[$tipe];</code></pre>
    </div>

    <aside class="catatan">
      <strong>Kenapa ekstensi diambil dari daftar sendiri?</strong>
      Kalau nama berkas asli ikut dipakai, orang bisa menuliskan
      <code>../../index.php</code> atau
      <code>data.php.jpg</code>. Dengan mengambil ekstensi dari peta
      tipe, nama berkas asli sama sekali tidak dipakai untuk menentukan
      lokasi penyimpanan.
    </aside>

    <div class="demo">
      <p class="demo-label">Demo — peta tipe yang diizinkan</p>
      <p style="margin-top:0">
        Tipe MIME yang diterima skrip ini beserta ekstensi hasilnya:
      </p>
      <p style="margin-bottom:0">
        <code><?= e(json_encode(TIPE_DIIZINKAN, JSON_UNESCAPED_UNICODE | JSON_PRETTY_PRINT)) ?></code>
      </p>
    </div>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> Membuat nama file yang aman</h2>

    <p>
      Nama file asli punya dua masalah. Pertama, bisa memuat path seperti
      <code>../../</code> sehingga berkas tersimpan di luar folder tujuan.
      Kedua, nama file asli bisa saja sama dengan nama berkas lain yang
      sudah ada, sehingga menimpa.
    </p>

    <p>
      Solusinya: abaikan nama asli sepenuhnya dan buat nama baru dari
      bilangan acak yang kuat.
    </p>

    <div class="kode">
      <div class="kode-judul">nama_aman.php</div>
<pre><code>function namaAcak(string $ekstensi): string
{
    return bin2hex(random_bytes(16)) . '.' . $ekstensi;
}

// Contoh keluaran: 9f3a7c1e4b5d2086fa10c3e5b7d9a241.png
// 32 karakter hex = 16 byte acak = 128 bit entropi.</code></pre>
    </div>

    <table>
      <caption>Perbandingan sumber nama file</caption>
      <thead>
        <tr>
          <th scope="col">Sumber</th>
          <th scope="col">Contoh</th>
          <th scope="col">Risiko</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td>Nama asli pengguna</td>
          <td><code>foto saya.png</code></td>
          <td>Path traversal, nama bentrok</td>
        </tr>
        <tr>
          <td>Waktu upload</td>
          <td><code>1734012000.png</code></td>
          <td>Bisa ditebak, mudah menebak</td>
        </tr>
        <tr>
          <td><code>random_bytes</code></td>
          <td><code>9f3a7c1e...png</code></td>
          <td>Tidak bisa ditebak</td>
        </tr>
      </tbody>
    </table>

    <aside class="tips">
      <strong><code>random_bytes</code> bukan <code>rand</code></strong>
      <code>random_bytes</code> menghasilkan angka acak yang aman secara
      kriptografi dan dipakai untuk token, salt, serta nama file. Untuk
      hal yang tidak sensitif, <code>rand</code> cukup.
    </aside>

    <div class="demo">
      <p class="demo-label">Demo — hasil nama acak</p>
      <p style="margin-top:0">
        Tiga nama acak yang baru dibuat skrip ini:
      </p>
      <p style="margin-bottom:0">
        <code><?= e(namaAcak('png')) ?></code>,
        <code><?= e(namaAcak('pdf')) ?></code>,
        <code><?= e(namaAcak('txt')) ?></code>
      </p>
    </div>
  </section>

  <!-- ===================== BAGIAN 7 ===================== -->
  <section class="bagian" id="bagian-7">
    <h2><span class="nomor">7</span> Menyimpan file dengan
      <code>move_uploaded_file</code></h2>

    <p>
      Setelah semua pemeriksaan lolos, berkas dipindahkan dari folder
      sementara ke folder tujuan. Fungsi yang dipakai adalah
      <code>move_uploaded_file</code>, bukan
      <code>rename</code> atau <code>copy</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">simpan.php</div>
<pre><code>$sumber = (string)$_FILES['berkas']['tmp_name'];
$tujuan = __DIR__ . '/uploads/' . $namaBaru;

if (is_uploaded_file($sumber) &amp;&amp; move_uploaded_file($sumber, $tujuan)) {
    echo 'Tersimpan di ' . $tujuan;
} else {
    echo 'Gagal menyimpan berkas.';
}</code></pre>
    </div>

    <p>
      <code>move_uploaded_file</code> hanya mau memindahkan berkas yang
      benar-benar hasil upload HTTP pada permintaan ini. Berkas sembari
      yang misalnya dikirim lewat FTP tidak bisa dipindah dengan fungsi ini.
    </p>

    <aside class="peringatan">
      <strong>Jangan pernah pakai <code>rename</code> untuk berkas upload</strong>
      <code>rename</code> bisa memindahkan berkas mana pun yangReadable oleh
      proses PHP. Kalau nama tujuan bisa dikendalikan pengguna, celah
      Local File Inclusion terbuka.
    </aside>

    <h3>Urutan pemeriksaannya penting</h3>

    <div class="kode">
      <div class="kode-judul">urutan_benar.php</div>
<pre><code>// 1. Cek kode galat.
// 2. Cek ukuran.
// 3. Cek tipe lewat finfo.
// 4. Susun nama acak.
// 5. Pastikan folder tujuan ada.
// 6. Pindahkan berkas.
// 7. Simpan nama berkas ke database.</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Demo — unggah berkas sungguhan</p>

      <?php if ($hasilUpload !== null): ?>
        <p style="margin-top:0">
          <strong><?= e($hasilUpload['pesan']) ?></strong>
        </p>
        <?php if ($hasilUpload['berhasil']): ?>
          <p>
            Nama asli: <code><?= e($hasilUpload['namaAsli']) ?></code><br>
            Nama tersimpan: <code><?= e($hasilUpload['namaBaru']) ?></code><br>
            Ukuran: <strong><?= e(formatUkuran($hasilUpload['ukuran'])) ?></strong>
            &middot; tipe: <code><?= e($hasilUpload['tipe']) ?></code>
          </p>
        <?php endif; ?>
      <?php endif; ?>

      <form method="post" enctype="multipart/form-data" style="margin-top:0">
        <p>
          <label>Berkas<br>
            <input type="file" name="berkas" required
                   accept="image/jpeg,image/png,image/gif,application/pdf,text/plain">
          </label>
        </p>
        <p>
          <input type="hidden" name="MAX_FILE_SIZE" value="<?= e((string)UKURAN_MAKS) ?>">
        </p>
        <p style="margin-bottom:0">
          <button type="submit">Unggah</button>
        </p>
      </form>
    </div>
  </section>

  <!-- ===================== BAGIAN 8 ===================== -->
  <section class="bagian" id="bagian-8">
    <h2><span class="nomor">8</span> Menampilkan daftar file terunggah</h2>

    <p>
      Setelah berkas tersimpan, database cukup menyimpan <em>nama</em>
      berkasnya. Nama itu nanti dipakai untuk membangun jalur saat file
      wanted diambil ulang.
    </p>

    <div class="kode">
      <div class="kode-judul">ambil_ulang.php</div>
<pre><code>$nama = (string)($_GET['berkas'] ?? '');

// 1. Tolak karakter di luar whitelist.
if (!preg_match('/^[a-f0-9]{32}\.[a-z0-9]{2,5}$/', $nama)) {
    exit('Nama berkas tidak valid.');
}

// 2. Susun jalur di dalam folder tujuan.
$jalur = __DIR__ . '/uploads/' . $nama;

if (is_file($jalur)) {
    readfile($jalur);
    exit;
}</code></pre>
    </div>

    <aside class="catatan">
      <strong>Pakai whitelist untuk nama berkas saat diambil ulang</strong>
      Pola di atas hanya menerima nama berbentuk 32 karakter hex diikuti
      ekstensi pendek. Kalau nama berkas diambil langsung dari
      <code>$_GET</code> tanpa pemeriksaan, orang bisa meminta
      <code>../../index.php</code>.
    </aside>

    <div class="demo">
      <p class="demo-label">Demo — isi folder upload saat ini</p>
      <p style="margin-top:0">
        Folder tujuan: <code><?= e(UPLOAD_DIR) ?></code>.
        Ada <strong><?= e((string)count($daftarBerkas)) ?></strong> berkas
        hasil upload (selain <code>.gitkeep</code>).
      </p>

      <?php if (count($daftarBerkas) > 0): ?>
        <table>
          <caption>Berkas yang sudah terunggah</caption>
          <thead>
            <tr>
              <th scope="col">Nama tersimpan</th>
              <th scope="col">Ukuran</th>
              <th scope="col">Waktu</th>
            </tr>
          </thead>
          <tbody>
            <?php foreach ($daftarBerkas as $baris): ?>
              <tr>
                <td><code><?= e($baris['nama']) ?></code></td>
                <td><?= e(formatUkuran($baris['ukuran'])) ?></td>
                <td><?= e(date('d/m/Y H:i', $baris['waktu'])) ?></td>
              </tr>
            <?php endforeach; ?>
          </tbody>
        </table>
      <?php else: ?>
        <p style="margin-bottom:0">
          Folder masih kosong. Unggah berkas lewat form di bagian 7, lalu
          muat ulang halaman ini.
        </p>
      <?php endif; ?>
    </div>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Simpan jawabannya di folder
      <code>latihan-14/</code>, bukan di file materi ini.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat form upload berkas teks dengan <code>enctype</code> yang benar,
        lalu tampilkan nama berkas, ukurannya, dan kode galatnya tanpa
        memindahkan berkas ke mana pun.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Tambahkan pemeriksaan ukuran maksimal 500 KB. Tampilkan pesan yang
        berbeda untuk berkas kosong dan berkas yang terlalu besar.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat fungsi <code>namaAcak()</code> versi milikmu sendiri, lalu
        panggil sebanyak tiga kali dan tunjukkan bahwa hasilnya selalu
        berbeda.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Buat fungsi <code>tipeAsli(string $jalur): string</code> yang memakai
        <code>finfo</code>, lalu gunakan fungsi itu untuk hanya menerima
        berkas gambar.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Bangun alur lengkap: validasi, simpan ke folder
        <code>uploads/</code>, lalu catat nama berkasnya ke dalam array
        pada session. Halaman berikutnya membaca daftar itu dari session.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Buat endpoint yang mengambil berkas lagi dari
        <code>$_GET['berkas']</code>. Validasi nama berkas dengan pola
        <code>^[a-f0-9]{32}\.[a-z0-9]{2,5}$</code> sebelum
        <code>readfile</code>, dan uji dengan mencoba meminta berkas di luar
        folder upload.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="13_session_cookie.php">Materi 13: Session &amp; Cookie</a>
    <a href="15_keamanan.php">Materi 15: Keamanan &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Materi 14 · Upload File · Kurikulum PHP
  </div>
</footer>

</body>
</html>
