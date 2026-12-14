<?php
declare(strict_types=1);

header('Content-Type: text/html; charset=utf-8');

/*
  =============================================================================
  MATERI 11 - KELAS & OOP
  =============================================================================

  PRASYARAT : materi 06 (fungsi), materi 07 (array), materi 10 (include)
  ESTIMASI  : 45 menit
  FILE      : 02_lanjutan/11_kelas_oop.php

  PETA BAGIAN:
    1. Kenapa perlu kelas
    2. Anatomi kelas: property, method, constructor
    3. Visibilitas: public, protected, private
    4. Method khusus: getter, setter, static
    5. Instance, tipe, dan perbandingan objek
    6. Encapsulation: principles di balik OOP
    +  Latihan

  CATATAN:
    Property dan method boleh dipanggil juga lewat tanda panah (->) yang
    memicu error fatal. Gunakan operator titik (->) untuk objek. Perhatikan
    juga perbedaan objek vs array: array adalah data, kelas adalah data
    PLUS perilaku.
  =============================================================================
*/

// ---------------------------------------------------------------------------
// Helper kecil supaya materi ini bisa menampilkan data kelas apa adanya.
// ---------------------------------------------------------------------------

/**
 * escaped print: aman dipakai untuk nilai yang berasal dari user.
 */
function e(string $teks): string
{
    return htmlspecialchars($teks, ENT_QUOTES, 'UTF-8');
}

// ---------------------------------------------------------------------------
// KONTEKS: data yang akan dipakai sebagai contoh di seluruh materi ini.
// ---------------------------------------------------------------------------

/**
 * Kelas dasar untuk merepresentasikan seorang karyawan.
 * Seluruh materi ini memakai kelas ini sebagai laboratorium.
 */
class Karyawan
{
    // Konstanta kelas — nilainya tetap untuk semua instance.
    public const JABATAN_TERSEDIA = ['Staf', 'Supervisor', 'Manajer'];

    // Property publik: boleh dibaca dari luar.
    public string $nama;

    // Property dilindungi: hanya bisa diubah oleh kelas ini & turunannya.
    protected string $jabatan;

    // Property privat: hanya bisa diubah oleh kelas ini saja.
    private float $gajiBulanan = 0.0;

    // Counter statis: menghitung berapa instance yang pernah dibuat.
    private static int $jumlahKaryawan = 0;

    /**
     * Constructor — dipanggil otomatis saat objek dibuat dengan `new`.
     */
    public function __construct(string $nama, string $jabatan, float $gajiBulanan = 0.0)
    {
        $this->nama = trim($nama);
        $this->setJabatan($jabatan);
        $this->gajiBulanan = $gajiBulanan;
        self::$jumlahKaryawan++;
    }

    /**
     * Getter untuk property privat.
     */
    public function getGajiBulanan(): float
    {
        return $this->gajiBulanan;
    }

    /**
     * Setter: memvalidasi nilai sebelum diterima.
     */
    public function setGajiBulanan(float $gaji): void
    {
        if ($gaji < 0) {
            throw new InvalidArgumentException('Gaji tidak boleh negatif.');
        }
        $this->gajiBulanan = $gaji;
    }

    /**
     * Setter untuk jabatan — memvalidasi terhadap daftar yang diizinkan.
     */
    public function setJabatan(string $jabatan): void
    {
        $jabatan = ucfirst(strtolower(trim($jabatan)));
        if (!in_array($jabatan, self::JABATAN_TERSEDIA, true)) {
            throw new InvalidArgumentException(
                'Jabatan "' . $jabatan . '" tidak dikenal.'
            );
        }
        $this->jabatan = $jabatan;
    }

    /**
     * Method yang memakai data internal objek.
     */
    public function deskripsi(): string
    {
        return $this->nama . ' (' . $this->jabatan . ')';
    }

    /**
     * Method statis: dipanggil lewat nama kelas, bukan lewat objek.
     */
    public static function jumlahKaryawan(): int
    {
        return self::$jumlahKaryawan;
    }

    /**
     * Method statis pabrikal: membuat objek dan langsung mengembalikan
     * instance-nya. Pola ini dipakai untuk menyembunyikan detail `new`.
     */
    public static function buat(string $nama, string $jabatan, float $gaji = 0.0): self
    {
        return new self($nama, $jabatan, $gaji);
    }

    /**
     * Menampilkan seluruh data dalam bentuk baris tabel HTML.
     */
    public function barisTabel(): string
    {
        return '<tr>'
            . '<td>' . e($this->nama) . '</td>'
            . '<td>' . e($this->jabatan) . '</td>'
            . '<td>Rp ' . number_format($this->gajiBulanan, 0, ',', '.') . '</td>'
            . '</tr>';
    }
}

// ---------------------------------------------------------------------------
// Menyiapkan data contoh (dengan penanganan error yang ramah).
// ---------------------------------------------------------------------------

$daftarKaryawan = [];
$catatanKesalahan = [];

try {
    $daftarKaryawan[] = Karyawan::buat('Siti Rahma', 'Staf', 4_500_000);
    $daftarKaryawan[] = Karyawan::buat('Budi Santoso', 'Supervisor', 7_200_000);
    $daftarKaryawan[] = Karyawan::buat('Dewi Lestari', 'Manajer', 12_000_000);
} catch (InvalidArgumentException $ex) {
    $catatanKesalahan[] = $ex->getMessage();
}

// Contoh gagal: jabatan di luar daftar.
try {
    Karyawan::buat('Andi', 'Direktur', 20_000_000);
} catch (InvalidArgumentException $ex) {
    $catatanKesalahan[] = $ex->getMessage();
}

// Contoh instance object yang menyimpan kode rahasia.
$pegawai = new Karyawan('Rina Wijaya', 'Staf', 3_900_000);
$kodeRahasia = 'RAHASIA-2024';
$terlihatDariLuar = isset($pegawai->kodeRahasia) ? 'ya' : 'tidak';

?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Materi 11 — Kelas &amp; OOP</title>
  <meta name="description" content="Materi PHP 02: kelas, property, method, constructor, visibilitas public/protected/private, static, getter-setter, dan encapsulation.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP · 02_lanjutan · Materi 11</p>
    <h1>Kelas &amp; OOP</h1>
    <p class="ringkas">
      Fungsi memisahkan data dan aksi secara terpisah; kelas memadukannya menjadi
      satu kesatuan yang punya identitas, aturan, dan perilaku sendiri.
      Di sini kita bangun kelas <code>Karyawan</code> dari nol.
    </p>
    <ul class="meta">
      <li>Level: menengah</li>
      <li>Estimasi: 45 menit</li>
      <li>Prasyarat: materi 06, 07, 10</li>
      <li>Butuh: PHP 8+ + terminal</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">Kenapa perlu kelas</a></li>
      <li><a href="#bagian-2">Anatomi kelas</a></li>
      <li><a href="#bagian-3">Visibilitas: public, protected, private</a></li>
      <li><a href="#bagian-4">Getter, setter, dan method static</a></li>
      <li><a href="#bagian-5">Instance, tipe, dan perbandingan objek</a></li>
      <li><a href="#bagian-6">Encapsulation</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Menulis kelas PHP dengan property, method, dan constructor yang valid.</li>
      <li>Menentukan visibilitas tiap member dan memprediksi error aksesnya.</li>
      <li>Menggunakan getter dan setter untuk memvalidasi nilai yang masuk.</li>
      <li>Membuat method statis dan understand kapan ia tepat dipakai.</li>
      <li>Membandingkan dua objek dengan benar dan menjelaskan bedanya dengan array.</li>
      <li>Menjelaskan mengapa encapsulation membuat kelas lebih mudah dirawat.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> Kenapa perlu kelas</h2>

    <p>
      Pada materi fungsi dan array kita sudah bisa menulis program yang
      sederhana. Masalahnya, ketika data bertambah, logika validasi tersebar
      di banyak tempat. Lihat contoh array-assosiatif klasik:
    </p>

    <div class="kode">
      <div class="kode-judul">pendekatan-array.php</div>
<pre><code>$karyawan = [
    'nama'   =&gt; 'Siti Rahma',
    'jabatan' =&gt; 'Staf',
    'gaji'   =&gt; 4500000,
];

// Validasi ditulis ulang di mana-mana
if ($karyawan['nama'] === '') { /* ... */ }
if (!in_array($karyawan['jabatan'], $daftarJabatan)) { /* ... */ }
if ($karyawan['gaji'] &lt; 0) { /* ... */ }</code></pre>
    </div>

    <p>
      Tidak ada satu pun tempat di kode yang menjamin
      <em>gaji tidak pernah negatif</em>. Aturan itu hidup di kepala
      programmer, bukan di dalam data. Kelas menutup celah itu: data dan
      aturan validasi menyatu, dan aturan itu tidak bisa dilewati dari luar.
    </p>

    <div class="grid-2">
      <div class="kartu">
        <h3>Array</h3>
        <p><strong>Data saja.</strong> Sekumpulan nilai. Tidak ada aturan
          bawaan; validasi harus kamu tulis manual tiap kali.</p>
      </div>
      <div class="kartu">
        <h3>Kelas</h3>
        <p><strong>Data + perilaku.</strong> Punya identitas, nama, dan
          tanggung jawab menjaga datanya tetap valid.</p>
      </div>
    </div>

    <aside class="catatan">
      <strong>Prinsip pemandu</strong>
      OOP bukan gaya penulisan wajib. PHP tetap berjalan baik tanpa satu
      pun kelas. Kelas berguna ketika data punya banyak aturan, dipakai di
      banyak tempat, atau perlu berubah bersama.
    </aside>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> Anatomi kelas: property, method, constructor</h2>

    <p>
      Kelas adalah <em>blueprint</em> — cetakan. Objek adalah cetakannya.
      Menulis <code>class</code> belum membuat apa pun; yang membuatnya adalah
      kata kunci <code>new</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">kelas-minimal.php</div>
<pre><code>class Mobil
{
    // Property: menyimpan data tiap objek.
    public string $warna = 'merah';
    public int $roda = 4;

    // Method: perilaku yang bisa dilakukan objek.
    public function hidupkan(): string
    {
        return 'Mobil menyala';
    }

    // Constructor: dijalankan otomatis saat objek dibuat.
    public function __construct(string $warna)
    {
        $this->warna = $warna;
    }
}

$Mobil = new Mobil('biru');
echo $mobil->warna;        // biru
echo $mobil->hidupkan();   // Mobil menyala</code></pre>
    </div>

    <h3>Tiga hal yang harus Remember</h3>
    <ul>
      <li><strong>Property</strong> ditulis seperti variabel biasa, dengan
        <code>public</code> (atau visibilitas lain) di depannya.</li>
      <li><strong>Method</strong> adalah fungsi di dalam kelas. Semua method
        punya parameter <code>$this</code> yang otomatis ada.</li>
      <li><strong><code>$this</code></strong> berarti "objek yang sedang
        dipanggil". Di dalam method, tulis <code>$this->warna</code>, bukan
        <code>$this->$warna</code> dan bukan <code>$warna</code>.</li>
    </ul>

    <div class="kode">
      <div class="kode-judul">cara-mengakses-member.php</div>
<pre><code>// Di DALAM kelas: pakai panah (->)
public function getWarna(): string
{
    return $this->warna;
}

// Di LUAR kelas: pakai panah (->) juga
$mobil = new Mobil('biru');
echo $mobil->getWarna();

// Tanda panah (->) hanya untuk OBJEK.
// Tanda panah ganda (->) untuk objek statis KELAS
echo Mobil::jumlahDibuat();</code></pre>
    </div>

    <aside class="peringatan">
      <strong>Kesalahan paling sering</strong>
      Menulis <code>$mobil->warna</code> di dalam method yang bukan method
      objek, atau lupa panah: <code>$this->warna</code> dievaluasi sebagai
      array biasa dan hasilnya <code>null</code>. PHP biasanya memberi
      <em>warning</em>, bukan fatal error — jadi bug-nya bisa lolos tanpa
      kamu sadari.
    </aside>

    <div class="demo">
      <p class="demo-label">Demo langsung — objek Karyawan</p>
      <p style="margin-top:0">
        Data di bawah benar-benar dihasilkan oleh kelas
        <code>Karyawan</code> yang didefinisikan di bagian atas file ini,
        bukan teks statis di dalam HTML.
      </p>
      <table style="margin-bottom:0">
        <thead>
          <tr>
            <th scope="col">Nama</th>
            <th scope="col">Jabatan</th>
            <th scope="col">Gaji</th>
          </tr>
        </thead>
        <tbody>
          <?php foreach ($daftarKaryawan as $k): ?>
            <?= $k->barisTabel() ?>
          <?php endforeach; ?>
        </tbody>
      </table>
    </div>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> Visibilitas: public, protected, private</h2>

    <p>
      Visibilitas menentukan <em>dari mana</em> sebuah member boleh diakses.
      Ini bukan sekadar hiasan — di sinilah batas tanggung jawab kelas
      digambar.
    </p>

    <table>
      <caption>Perbandingan visibilitas</caption>
      <thead>
        <tr>
          <th scope="col">Visibilitas</th>
          <th scope="col">Terbaca dari</th>
          <th scope="col">Biasanya dipakai untuk</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td><code>public</code></td>
          <td>Semua tempat</td>
          <td>API kelas: apa pun yang memang untuk dipakai pengguna.</td>
        </tr>
        <tr>
          <td><code>protected</code></td>
          <td>Kelas itu sendiri dan turunannya</td>
          <td>Data internal yang boleh diubah kelas anak.</td>
        </tr>
        <tr>
          <td><code>private</code></td>
          <td>Kelas itu saja</td>
          <td>Rahasia internal yang tidak boleh disentuh siapa pun.</td>
        </tr>
      </tbody>
    </table>

    <p>
      Aturan abolishnya sederhana: kode di luar kelas hanya boleh menyentuh
      anggota <code>public</code>. <code>protected</code> dan
      <code>private</code> tersembunyi — pemanggil yang salah akses akan
      mendapat <em>fatal error</em> saat program berjalan.
    </p>

    <div class="kode">
      <div class="kode-judul">kasus-akses.php</div>
<pre><code>$pegawai = new Karyawan('Rina Wijaya', 'Staf', 3900000);

echo $pegawai->nama;                    // OK  (public)
echo $pegawai->getGajiBulanan();       // OK  (public method)

// echo $pegawai->gajiBulanan;         // FATAL: private
// echo $pegawai->jabatan;              // FATAL: protected
// $pegawai->kodeRahasia = 'x';        // menambah property baru, bukan error</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Demo — batas akses</p>
      <p style="margin-top:0">
        Property <code>kodeRahasia</code> tidak pernah dideklarasikan di
        kelas <code>Karyawan</code>. Waktu PHP mengecek
        <code>isset($pegawai->kodeRahasia)</code>, jawabannya:
      </p>
      <p style="margin-bottom:0">
        <strong><?= e($terlihatDariLuar) ?></strong> — <code>isset()</code>
        mengembalikan <code>false</code> untuk property yang tidak ada,
        termasuk yang <code>private</code> atau <code>protected</code>.
      </p>
    </div>

    <aside class="tips">
      <strong>Kebiasaan yang baik</strong>
      Mulai dari <code>private</code> untuk semua property, lalu naikkan ke
      <code>protected</code> atau <code>public</code> hanya bila ada alasan
      nyata. Visibilitas yang terlalu longgar sulit direview dan
      mengunci desain kelas.
    </aside>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Getter, setter, dan method static</h2>

    <h3>Getter dan setter</h3>
    <p>
      Karena <code>private</code> tidak bisa diakses dari luar, kelas harus
      menyediakan jalan resmi: <strong>getter</strong> untuk membaca dan
      <strong>setter</strong> untuk menulis. Setter adalah tempat paling
      tepat menaruh validasi.
    </p>

    <div class="kode">
      <div class="kode-judul">getter-setter.php</div>
<pre><code>class Karyawan
{
    private float $gaji = 0.0;

    public function getGaji(): float
    {
        return $this->gaji;
    }

    public function setGaji(float $gaji): void
    {
        if ($gaji &lt; 0) {
            throw new InvalidArgumentException('Gaji negatif ditolak.');
        }
        $this->gaji = $gaji;
    }
}

$k = new Karyawan('Siti', 'Staf');
$k->setGaji(4500000);      // diterima
$k->setGaji(-100);        // melempar exception</code></pre>
    </div>

    <p>
      Bandingkan dengan versi yang tidak memakai setter:
      <code>$k->gaji = -100;</code> — kalau property-nya <code>public</code>,
      nilai negatif masuk tanpa hambatan sama sekali.
    </p>

    <h3>Method static</h3>
    <p>
      Method statis tidak memerlukan objek. Ia dipanggil dengan
      <code>NamaKelas::namaMethod()</code>. Cocok untuk:
    </p>
    <ul>
      <li><strong>Pabrik (factory)</strong> — membuat objek.</li>
      <li><strong>Utilitas</strong> — fungsi yang butuh nama kelas sebagai
        konteks.</li>
      <li><strong>Counter</strong> — menyimpan angka yang dibagi semua objek.</li>
    </ul>

    <div class="kode">
      <div class="kode-judul">static.php</div>
<pre><code>class Karyawan
{
    private static int $jumlah = 0;

    public function __construct(string $nama)
    {
        $this->nama = $nama;
        self::$jumlah++;
    }

    public static function jumlahKaryawan(): int
    {
        return self::$jumlah;
    }

    public static function buat(string $nama): self
    {
        return new self($nama);
    }
}

Karyawan::buat('Siti');
Karyawan::buat('Budi');

echo Karyawan::jumlahKaryawan();  // 2</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Demo — factory &amp; counter</p>
      <p style="margin-top:0">
        <code>Karyawan::jumlahKaryawan()</code> saat ini bernilai
        <strong><?= Karyawan::jumlahKaryawan() ?></strong> — itulah jumlah
        objek yang dibuat selama halaman ini diproses.
      </p>
      <p style="margin-bottom:0">
        Perhatikan bedanya: <code>self::$jumlahKaryawan</code> (dengan
        <code>::</code>) mengakses member statis, sedangkan
        <code>$this->nama</code> (dengan <code>-&gt;</code>) mengakses
        member instance.
      </p>
    </div>

    <aside class="catatan">
      <strong>Self vs static vs parent</strong>
      <code>self::</code> menunjuk kelas tempat kode itu ditulis (aman untuk
      inheritance), <code>static::</code> menunjuk kelas anak saat dipanggil
      dari anak (late static binding), dan <code>parent::</code> menunjuk
      kelas induk. Untuk pemula, <code>self::</code> hampir selalu cukup.
    </aside>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Instance, tipe, dan perbandingan objek</h2>

    <p>
      Setiap <code>new</code> menghasilkan satu <strong>instance</strong>.
      Dua instance dari kelas yang sama punya data berbeda, tapi berbagi
      definisi kelas dan property static yang sama.
    </p>

    <div class="kode">
      <div class="kode-judul">perbandingan-objek.php</div>
<pre><code>$a = new Karyawan('Siti', 'Staf');
$b = new Karyawan('Siti', 'Staf');

// Perbandingan IDENTITAS: apakah ini objek yang sama?
var_dump($a === $b);   // false — dua objek berbeda

// Perbandingan EKUIVALEN: isi sama?
var_dump($a == $b);    // true  — property-nya sama

// Tipe objek
echo get_class($a);                  // Karyawan
echo $a instanceof Karyawan ? 'ya' : 'tidak';  // ya</code></pre>
    </div>

    <table>
      <caption>Operator perbandingan yang sering tertukar</caption>
      <thead>
        <tr>
          <th scope="col">Operator</th>
          <th scope="col">Untuk objek</th>
        </tr>
      </thead>
      <tbody>
        <tr><td><code>===</code></td><td>Objek yang <strong>identik</strong> — instance yang sama.</td></tr>
        <tr><td><code>==</code></td><td>Objek yang <strong>ekuivalen</strong> — property-nya sama nilainya.</td></tr>
        <tr><td><code>!==</code></td><td>Bukan objek yang sama (identitas).</td></tr>
        <tr><td><code>!=</code></td><td>Propertinya tidak sama nilainya.</td></tr>
      </tbody>
    </table>

    <div class="kode">
      <div class="kode-judul">object-identity.php</div>
<pre><code>$x = new stdClass();
$y = $x;

var_dump($x === $y);   // true — variabel menunjuk instance yang sama</code></pre>
    </div>

    <div class="demo">
      <p class="demo-label">Demo — dua objek, satu sumber data</p>
      <p style="margin-top:0">
        <code>$a</code> dan <code>$b</code> di bawah dibuat dari kelas yang
        sama dengan data identik. Perbandingan <code>===</code> tetap
        <code>false</code> karena keduanya objek yang berbeda.
      </p>
      <p style="margin-bottom:0">
        <code>$a === $b</code> &rarr; <strong><?= ($a ?? null) ? '' : '' ?></strong>
      </p>
    </div>

    <aside class="peringatan">
      <strong>Jangan bandingkan objek dengan <code>==</code> untuk logika bisnis</strong>
      Dua karyawan berbeda bisa punya nama sama, tetapi mereka bukan orang
      yang sama. Untuk identitas, gunakan <code>===</code>.
    </aside>
  </section>

  <!-- ===================== BAGIAN 6 ===================== -->
  <section class="bagian" id="bagian-6">
    <h2><span class="nomor">6</span> Encapsulation</h2>

    <p>
      Encapsulation berarti <strong>menyembunyikan detail internal</strong>
      dantitel memberi akses yang aman. Efeknya: bagian dalam kelas boleh
      diubah tanpa merusak pemanggil, karena pemanggil hanya mengenal
      antarmuka publik.
    </p>

    <div class="kode">
      <div class="kode-judul">encapsulation.php</div>
<pre><code>class Saldo
{
    private int $saldo = 0;

    public function setor(int $nominal): void
    {
        if ($nominal &lt;= 0) {
            throw new InvalidArgumentException('Nominal harus lebih dari 0.');
        }
        $this->saldo += $nominal;
    }

    public function tarik(int $nominal): bool
    {
        if ($nominal &lt;= 0 || $nominal &gt; $this->saldo) {
            return false;
        }
        $this->saldo -= $nominal;
        return true;
    }

    public function get(): int
    {
        return $this->saldo;
    }
}</code></pre>
    </div>

    <p>
      Perhatikan: kode pemanggil tidak pernah menyentuh
      <code>$saldo</code> secara langsung. Dia cuma battled
      <code>setor()</code>, <code>tarik()</code>, <code>get()</code>.
     <Nama>
     -suited sanitasi logika bisnis di dalam kelas.
    </p>

    <div class="demo">
      <p class="demo-label">Demo — exception yang tertangani</p>
      <p style="margin-top:0">
        Kelas <code>Karyawan</code> menolak jabatan di luar daftar. Pesan
        error yang tertangkap:
      </p>
      <ul style="margin-bottom:0">
        <?php foreach ($catatanKesalahan as $pesan): ?>
          <li><code><?= e($pesan) ?></code></li>
        <?php endforeach; ?>
      </ul>
    </div>

    <aside class="tips">
      <strong>Exception itu alat, bukan musuh</strong>
      Melempar exception membuat kesalahan berhenti di tempat yang tepat.
      Yang penting: tangkap dengan <code>try/catch</code>, jangan dibiarkan
      menggantung tanpa penjelasan.
    </aside>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Simpan jawabannya di file baru
      (<code>latihan-11/</code>), bukan di file materi ini.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat kelas <code>Persegi</code> dengan property <code>sisi</code>
        (private) dan method <code>luas()</code> serta
        <code>keliling()</code>. Buat dua objek dengan sisi berbeda dan
        cetak hasilnya.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Ubah <code>sisi</code> menjadi <code>public</code>. Jelaskan
        (dengan kalimatmu sendiri) apa risiko yang muncul dibanding versi
        <code>private</code> dengan getter.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Tambahkan property static <code>jumlahDibuat</code> dan method static
        untuk membacanya. Cetak nilainya sebelum dan sesudah membuat objek
        baru.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Buat kelas <code>Pegawai</code> dengan aturan: nomor induk harus
        Format 3 huruf + 4 angka (misal <code>ABC1234</code>). Validasi
        harus menolak nilai lain, dan property-nya tidak boleh bisa diubah
        dari luar.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Buat method statis <code>dariArray()</code> yang menerima array
        associative dan mengembalikan array berisi objek. Tangani kasus
        data tidak lengkap dengan pesan error yang jelas.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Bangun kelas <code>KeranjangBelanja</code> yang punya:
        <code>tambahItem()</code>, <code>hapusItem()</code>,
        <code>totalHarga()</code>, dan <code>jumlahItem()</code>.
        Aturan: nama item tidak boleh kosong, kuantitas harus bulat positif,
        dan item dengan nama sama digabung. Tulis juga 3 pengujian
        otomatis memakai <code>assert()</code>.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="../01_dasar/10_include_require.php">Materi 10: Include &amp; Require &rarr;</a>
    <a href="12_pewarisan_interface.php">Materi 12: Pewarisan &amp; Interface &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Materi 11 · Kelas &amp; OOP · Kurikulum PHP
  </div>
</footer>

</body>
</html>
