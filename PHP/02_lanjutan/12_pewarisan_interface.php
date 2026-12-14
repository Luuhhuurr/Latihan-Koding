<?php
declare(strict_types=1);

header('Content-Type: text/html; charset=utf-8');

/*
  =============================================================================
  MATERI 12 - PEWARISAN & INTERFACE
  =============================================================================

  PRASYARAT : materi 11 (kelas & OOP)
  ESTIMASI  : 50 menit
  FILE      : 02_lanjutan/12_pewarisan_interface.php

  PETA BAGIAN:
    1. Pewarisan: keyword extends
    2. Abstract class dan method abstrak
    3. Interface: kontrak antar kelas
    4. Trait: meny_tempel perilaku
    5. Memilih cara extending yang tepat
    +  Latihan

  CATATAN:
    Warisan itu BUKAN "salin-tempel kode". Iaartinya "kelas ini adalah
    turunan yang sah dari kelas itu", sehingga semua kode yang humiliating
    pada tipe induk bisa diperlakukan sebagai tipe anak tanpa cek manual.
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
// KONTEKS: satu hierarki produk untuk empat materi sekaligus.
// ---------------------------------------------------------------------------

/**
 * Abstract class: kelas dasar yang TIDAK bisa dibuat langsung.
 * Hanya turunannya yang boleh diinstansiasi.
 */
abstract class Produk
{
    protected string $nama;
    protected float $harga;
    protected int $stok;

    public function __construct(string $nama, float $harga, int $stok)
    {
        $this->nama = trim($nama);
        $this->harga = $harga;
        $this->stok = $stok;
    }

    /**
     * Method abstrak: Wajib diisi setiap kelas anak.
     */
    abstract public function label(): string;

    /**
     * Method biasa di kelas induk. Anak boleh mengganti (override).
     */
    public function hargaFinal(): float
    {
        return $this->harga;
    }

    public function stokTersedia(): bool
    {
        return $this->stok > 0;
    }

    public function nama(): string
    {
        return $this->nama;
    }

    public function __toString(): string
    {
        return $this->label() . ' - Rp ' . number_format($this->harga, 0, ',', '.');
    }
}

/**
 * Interface: kontrak yang harus dipenuhi kelas mana pun,
 * tanpa perlu hubungan turunan.
 */
interface BisaDiskon
{
    public function hitungDiskon(float $persen): float;

    public function deskripsiSingkat(): string;
}

/**
 * Trait: potongan perilaku yang bisa dipakai kelas mana pun.
 */
trait LogAktivitas
{
    /** @var array<int, string> */
    protected array $catatan = [];

    public function catat(string $pesan): void
    {
        $this->catatan[] = $pesan;
    }

    /** @return array<int, string> */
    public function catatan(): array
    {
        return $this->catatan;
    }
}

/**
 * Buku: turunan Produk + implementasi BisaDiskon + memakai trait.
 */
class Buku extends Produk implements BisaDiskon
{
    use LogAktivitas;

    private int $halaman;

    public function __construct(string $nama, float $harga, int $stok, int $halaman)
    {
        parent::__construct($nama, $harga, $stok);
        $this->halaman = $halaman;
        $this->catat('Buku "' . $nama . '" dibuat.');
    }

    public function label(): string
    {
        return 'Buku: ' . $this->nama . ' (' . $this->halaman . ' halaman)';
    }

    public function hitungDiskon(float $persen): float
    {
        return $this->harga * (1 - ($persen / 100));
    }

    public function deskripsiSingkat(): string
    {
        return $this->nama . ' - ' . $this->halaman . ' halaman';
    }
}

/**
 * Kursus: turunan Produk, punya aturan harga sendiri (override).
 */
class Kursus extends Produk implements BisaDiskon
{
    use LogAktivitas;

    private int $durasiMenit;

    public function __construct(string $nama, float $harga, int $stok, int $durasiMenit)
    {
        parent::__construct($nama, $harga, $stok);
        $this->durasiMenit = $durasiMenit;
        $this->catat('Kursus "' . $nama . '" dibuat.');
    }

    public function label(): string
    {
        return 'Kursus: ' . $this->nama . ' (' . $this->durasiMenit . ' menit)';
    }

    /**
     * Override: harga kursus sudah termasuk biaya admin.
     * parent:: dipakai untuk memanggil versimethod dari kelas induk.
     */
    public function hargaFinal(): float
    {
        return parent::hargaFinal() + 25000.0;
    }

    public function hitungDiskon(float $persen): float
    {
        return $this->hargaFinal() * (1 - ($persen / 100));
    }

    public function deskripsiSingkat(): string
    {
        return $this->nama . ' - ' . $this->durasiMenit . ' menit video';
    }
}

/**
 * Voucher: TIDAK turunan Produk, tapi tetap bisa berdiskon
 * karena ia memenuhi interface BisaDiskon.
 */
class Voucher implements BisaDiskon
{
    use LogAktivitas;

    private string $kode;
    private float $nilai;

    public function __construct(string $kode, float $nilai)
    {
        $this->kode = $kode;
        $this->nilai = $nilai;
        $this->catat('Voucher ' . $kode . ' dibuat.');
    }

    public function hitungDiskon(float $persen): float
    {
        return $this->nilai * (1 - ($persen / 100));
    }

    public function deskripsiSingkat(): string
    {
        return 'Voucher ' . $this->kode . ' (' . number_format($this->nilai, 0, ',', '.') . ')';
    }
}

// ---------------------------------------------------------------------------
// Menyiapkan data contoh.
// ---------------------------------------------------------------------------

$daftarProduk = [
    new Buku('Clean Code', 120000.0, 15, 464),
    new Buku('Refactoring', 150000.0, 8, 448),
    new Kursus('PHP Fundamentals', 350000.0, 100, 240),
    new Kursus('REST API dengan PHP', 450000.0, 50, 360),
];

$daftarBonus = [
    new Voucher('HEMAT50', 50000.0),
    new Voucher('GRATIS25', 25000.0),
];

$barisTabel = [];

foreach ($daftarProduk as $produk) {
    $barisTabel[] = [
        'label' => $produk->label(),
        'harga' => number_format($produk->hargaFinal(), 0, ',', '.'),
        'diskon' => number_format($produk->hitungDiskon(10), 0, ',', '.'),
        'stok' => $produk->stokTersedia() ? 'Tersedia' : 'Habis',
    ];
}

// Contoh nyata: satu variabel bisa berisi dua bentuk berbeda.
$item = $daftarProduk[0];
$apakahProduk = $item instanceof Produk;
$apakahDiskon = $item instanceof BisaDiskon;

// Contoh trait dipakai tanpa warisan.
$tanpaWarisan = new class implements BisaDiskon {
    use LogAktivitas;

    public function hitungDiskon(float $persen): float
    {
        return 10000.0 * (1 - ($persen / 100));
    }

    public function deskripsiSingkat(): string
    {
        return 'Kelas anonim (tanpa nama, tanpa warisan)';
    }
};
$tanpaWarisan->catat('Dibuat langsung dengan syntax new class.');

?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Materi 12 &mdash; Pewarisan &amp; Interface</title>
  <meta name="description" content="Materi PHP 02: pewarisan class dengan extends, abstract class, interface, trait, override, parent, dan choosing the right extension strategy.">
  <link rel="icon" href="../assets/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="../assets/materi.css">
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker">PHP · 02_lanjutan · Materi 12</p>
    <h1>Pewarisan &amp; Interface</h1>
    <p class="ringkas">
      Kelas anak mewarisi perilaku kelas induk dengan <code>extends</code>.
      Abstract class mewajibkan bentuk, interface mewajibkan isi, dan trait
      menempelkan perilaku tanpa hubungan turunana. Kita bedakan keempatnya
      memakai satu hierarki produk yang nyata.
    </p>
    <ul class="meta">
      <li>Level: menengah</li>
      <li>Estimasi: 50 menit</li>
      <li>Prasyarat: materi 11</li>
      <li>Butuh: PHP 8+ + terminal</li>
    </ul>
  </div>
</header>

<main class="wrap">

  <nav class="toc" aria-label="Daftar isi">
    <h2>Daftar isi</h2>
    <ol>
      <li><a href="#bagian-1">Pewarisan: keyword <code>extends</code></a></li>
      <li><a href="#bagian-2">Abstract class dan method abstrak</a></li>
      <li><a href="#bagian-3">Interface: kontrak antar kelas</a></li>
      <li><a href="#bagian-4">Trait: menempelkan perilaku</a></li>
      <li><a href="#bagian-5">Memilih cara extending yang tepat</a></li>
      <li><a href="#latihan">Latihan</a></li>
    </ol>
  </nav>

  <section class="tujuan">
    <h2>Tujuan belajar</h2>
    <ul>
      <li>Menulis kelas anak dengan <code>extends</code> dan memanggil <code>parent::</code>.</li>
      <li>Mengubah method kelas induk dengan override tanpa merusak versi induk.</li>
      <li>Menyusun abstract class yang memaksa turunan mengisi method wajib.</li>
      <li>Membuat interface dan memastikan kelas benar-benar memenuhi kontraknya.</li>
      <li>Menyisipkan trait ke beberapa kelas tanpa menduplikasi kode.</li>
      <li>Memilih antara warisan, abstraksi, interface, dan trait untuk tiap masalah.</li>
    </ul>
  </section>

  <!-- ===================== BAGIAN 1 ===================== -->
  <section class="bagian" id="bagian-1">
    <h2><span class="nomor">1</span> Pewarisan: keyword <code>extends</code></h2>

    <p>
      Warisan berarti: <strong>kelas anak adalah turunan yang sah dari kelas
      induk</strong>, sehingga semua yang bisa dilakukan pada induk bisa
      dilakukan pada anak
      tanpa cek tipe manual. Itulah gunanya <code>instanceof</code> dan
      polymorphism.
    </p>

    <div class="kode">
      <div class="kode-judul">extends.php</div>
<pre><code>class Produk
{
    protected string $nama;
    protected float $harga;

    public function __construct(string $nama, float $harga)
    {
        $this->nama = $nama;
        $this->harga = $harga;
    }

    public function hargaFinal(): float
    {
        return $this->harga;
    }
}

class Buku extends Produk
{
    private int $halaman;

    public function __construct(string $nama, float $harga, int $halaman)
    {
        // Panggil constructor induk dulu.
        parent::__construct($nama, $harga);
        $this->halaman = $halaman;
    }

    // Method baru milik anak.
    public function jumlahHalaman(): int
    {
        return $this->halaman;
    }
}

$buku = new Buku('Clean Code', 120000, 464);
echo $buku->hargaFinal();   // 120000  (method milik induk)
echo $buku->jumlahHalaman(); // 464      (method milik anak)</code></pre>
    </div>

    <p>
      Perhatikan kata <code>parent</code>. Di dalam kelas anak,
      <code>parent::</code> berarti "kelas induk saya". Itu cara resmi
      memanggil method induk, terutama saat method itu di-override.
    </p>

    <h3>Override: mengganti perilaku, bukan menambah</h3>

    <p>
      Method dengan nama dan signature sama di kelas anak akan
      <strong>menggantikan</strong> method induk. Method induk tetap bisa
      dipanggil lewat <code>parent::</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">override.php</div>
<pre><code>class Kursus extends Produk
{
    public function hargaFinal(): float
    {
        // Harga kursus sudah termasuk biaya admin 25.000.
        return parent::hargaFinal() + 25000.0;
    }
}

$kursus = new Kursus('PHP Fundamentals', 350000);
echo $kursus->hargaFinal();  // 375000</code></pre>
    </div>

    <aside class="catatan">
      <strong>Visibilitas hanya bisa dilonggarkan</strong>
      Method <code>protected</code> di induk boleh diubah menjadi
      <code>public</code> di anak. Sebaliknya tidak boleh: <code>public</code>
      di induk tidak bisa menjadi <code>protected</code> di anak, karena itu
      akan merusak akses pemanggil luar yang sudah relies pada method publik.
    </aside>

    <div class="demo">
      <p class="demo-label">Demo — method induk vs anak</p>
      <p style="margin-top:0">
        Baris <code> Buku</code> memakai <code>hargaFinal()</code> milik induk.
        Baris <code>Kursus</code> memakai versi override yang memanggil
        <code>parent::hargaFinal()</code> lalu menambah biaya admin.
      </p>
      <table style="margin-bottom:0">
        <thead>
          <tr>
            <th scope="col">Produk</th>
            <th scope="col">Harga final</th>
            <th scope="col">Diskon 10%</th>
            <th scope="col">Stok</th>
          </tr>
        </thead>
        <tbody>
          <?php foreach ($barisTabel as $baris): ?>
            <tr>
              <td><?= e($baris['label']) ?></td>
              <td><?= e($baris['harga']) ?></td>
              <td><?= e($baris['diskon']) ?></td>
              <td><?= e($baris['stok']) ?></td>
            </tr>
          <?php endforeach; ?>
        </tbody>
      </table>
    </div>
  </section>

  <!-- ===================== BAGIAN 2 ===================== -->
  <section class="bagian" id="bagian-2">
    <h2><span class="nomor">2</span> Abstract class dan method abstrak</h2>

    <p>
      Abstract class adalah kelas yang <strong>dirancang untuk diwarisi</strong>,
      bukan untuk dipakai langsung. Ia wajib ditulis <code>abstract</code> dan
      tidak bisa diinstansiasi.
    </p>

    <div class="kode">
      <div class="kode-judul">abstract.php</div>
<pre><code>abstract class Produk
{
    protected string $nama;
    protected float $harga;

    public function __construct(string $nama, float $harga)
    {
        $this->nama = $nama;
        $this->harga = $harga;
    }

    // Wajib diisi oleh setiap kelas anak.
    abstract public function label(): string;

    // Method biasa: boleh dipakai atau di-override anak.
    public function stokTersedia(): bool
    {
        return $this->stok &gt; 0;
    }
}

//new Produk('x', 1000);   // FATAL: Cannot instantiate abstract class</code></pre>
    </div>

    <p>
      Keuntungan abstract class: ada <strong>bagian yang wajib</strong> dan ada
      <strong>bagian yang bebas</strong>. Turunan <em>harus</em> mengisi
      <code>label()</code>, tapi boleh memakai <code>stokTersedia()</code> apa
      adanya. Abstract class juga boleh punya property dan method
      <code>private</code> yang tidak boleh disentuh turunan.
    </p>

    <aside class="peringatan">
      <strong>Abstract bukan berarti "kosong"</strong>
      Abstract class tetap boleh berisi logika lengkap, bahkan banyak sekali.
      Yang membuatnya abstract hanya satu aturan: ia tidak boleh
      diinstansiasi dan boleh punya method abstrak.
    </aside>

    <div class="kode">
      <div class="kode-judul">abstract-bertingkat.php</div>
<pre><code>abstract class ProdukDigital extends Produk
{
    protected int $ukuranMb;

    public function __construct(string $nama, float $harga, int $ukuranMb)
    {
        parent::__construct($nama, $harga);
        $this->ukuranMb = $ukuranMb;
    }

    public function label(): string
    {
        return 'Digital: ' . $this->nama . ' (' . $this->ukuranMb . ' MB)';
    }
}

class Epub extends ProdukDigital
{
    // Tidak perlu menulis label() lagi: sudah diisi di ProdukDigital.
}</code></pre>
    </div>
  </section>

  <!-- ===================== BAGIAN 3 ===================== -->
  <section class="bagian" id="bagian-3">
    <h2><span class="nomor">3</span> Interface: kontrak antar kelas</h2>

    <p>
      Interface menjawab pertanyaan berbeda: <strong>"apa kemampuan yang harus
      dimiliki kelas ini?"</strong> — bukan "dari mana asalnya?". Kelas yang
      mengimplementasikan interface boleh turunan dari kelas apa saja, atau
      tidak punya induk sama sekali.
    </p>

    <div class="kode">
      <div class="kode-judul">interface.php</div>
<pre><code>interface BisaDiskon
{
    public function hitungDiskon(float $persen): float;
    public function deskripsiSingkat(): string;
}

class Voucher implements BisaDiskon
{
    private string $kode;
    private float $nilai;

    public function __construct(string $kode, float $nilai)
    {
        $this->kode = $kode;
        $this->nilai = $nilai;
    }

    public function hitungDiskon(float $persen): float
    {
        return $this->nilai * (1 - ($persen / 100));
    }

    public function deskripsiSingkat(): string
    {
        return 'Voucher ' . $this->kode;
    }
}</code></pre>
    </div>

    <p>
      Perhatikan: <code>Voucher</code> tidak <code>extends</code> apa pun.
      Tetap saja, kode yang menangani diskon bisa menerima <code>Buku</code>,
      <code>Kursus</code>, maupun <code>Voucher</code> selama semuanya
      <code>implements BisaDiskon</code>.
    </p>

    <div class="kode">
      <div class="kode-judul">polimorfisme.php</div>
<pre><code>/**
 * Parameter bertipe interface: semua kelas yang implementasinya
 * sama-sama bisa diterima.
 */
function totalDiskon(array $item: array, float $persen): float
{
    $total = 0.0;
    foreach ($item as $barang) {
        $total += $barang-&gt;hitungDiskon($persen);
    }
    return $total;
}

echo totalDiskon([new Buku('A', 100000, 200), new Voucher('B', 50000)], 10);</code></pre>
    </div>

    <h3>Kontrak yang ditegakkan PHP</h3>

    <table>
      <caption>Yang boleh dan tidak boleh pada interface</caption>
      <thead>
        <tr>
          <th scope="col">Aturan</th>
          <th scope="col">Penjelasan</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td>Semua method wajib diimplementasikan</td>
          <td>Kalau satu method hilang, PHP <em>fatal error</em> saat kelas
            dideklarasikan.</td>
        </tr>
        <tr>
          <td>Visibilitas mengikuti interface</td>
          <td>Umumnya <code>public</code>. Menulis <code>protected</code>
            di interface akan ditolak.</td>
        </tr>
        <tr>
          <td>Tidak boleh punya property</td>
          <td>Interface hanya boleh method dan konstanta.</td>
        </tr>
        <tr>
          <td>Boleh punya konstanta</td>
          <td>Umumnya dipakai untuk nilai baku bersama.</td>
        </tr>
      </tbody>
    </table>

    <div class="demo">
      <p class="demo-label">Demo — dua bentuk, satu kontrak</p>
      <p style="margin-top:0">
        <code>$item</code> di bawah adalah objek <code>Buku</code>. Dia
        sekaligus <code>instanceof Produk</code> dan
        <code>instanceof BisaDiskon</code> — dua Relational berbeda yang
        sama-sama terpenuhi.
      </p>
      <p style="margin-bottom:0">
        <code>instanceof Produk</code> &rarr;
        <strong><?= $apakahProduk ? 'true' : 'false' ?></strong>,
        <code>instanceof BisaDiskon</code> &rarr;
        <strong><?= $apakahDiskon ? 'true' : 'false' ?></strong>.
        Deskripsinya: <code><?= e($item->deskripsiSingkat()) ?></code>.
      </p>
    </div>

    <aside class="tips">
      <strong>Tip praktis</strong>
      Kalau sebuah parameter hanya butuh satu kemampuan (misal
      <code>hitungDiskon()</code>), tulis tipenya sebagai interface, bukan
      sebagai kelas konkret. Dengan begitu siapa pun bisa ikut dipakai.
    </aside>
  </section>

  <!-- ===================== BAGIAN 4 ===================== -->
  <section class="bagian" id="bagian-4">
    <h2><span class="nomor">4</span> Trait: menempelkan perilaku</h2>

    <p>
      PHP hanya mengizinkan satu kelas induk. Kalau kamu butuh menyalin
     Potongan kode ke beberapa kelas yang tidak punya hubungan turunan, trait
      adalah jawabannya. Trait bukan kelas: tidak bisa diinstansiasi, tidak
      punya induk, tapi method-nya bisa dipakai di dalam kelas.
    </p>

    <div class="kode">
      <div class="kode-judul">trait.php</div>
<pre><code>trait LogAktivitas
{
    protected array $catatan = [];

    public function catat(string $pesan): void
    {
        $this->catatan[] = $pesan;
    }

    public function catatan(): array
    {
        return $this->catatan;
    }
}

class Buku extends Produk implements BisaDiskon
{
    use LogAktivitas;   // tempelkan trait ke dalam kelas
}

class Voucher implements BisaDiskon
{
    use LogAktivitas;   // sama persis, tanpa harus extends Buku
}</code></pre>
    </div>

    <p>
      Perhatikan bahwa <code>Buku</code> dan <code>Voucher</code> memakai trait
      yang sama, padahal keduanya tidak punya hubungan turunan sama sekali.
      Itulah inti trait: <strong>komposisi perilaku</strong>, bukan
      pewarisan.
    </p>

    <aside class="catatan">
      <strong>Trait bukan magical</strong>
      Secara teknis PHP menyalin isi trait ke dalam kelas saat kompilasi.
      Effect-nya seperti copy-paste, tapi tidak perlu diulang di tiap file dan
      perubahannya otomatis merambat ke semua pemakai.
    </aside>

    <h3>Mengatasi keterbatasan "satu induk"</h3>

    <p>
      Kombinasi <code>extends</code> + <code>implements</code> + <code>use</code>
      (trait) memberi fleksibilitas hampir tanpa batas, tapi juga bisa membuat
      kelas sulit dibaca. Karena itu, pakai trait hanya untuk perilaku yang
      benar-benar ortogonal (orthogonal) terhadap hierarki.
    </p>

    <div class="demo">
      <p class="demo-label">Demo — trait tanpa warisan</p>
      <p style="margin-top:0">
        Objek di bawah dibuat dengan <code>new class</code> — kelas anonim
        yang langsung mengimplementasikan interface dan menempelkan trait,
        tanpa nama kelas pun.
      </p>
      <p style="margin-bottom:0">
        Deskripsi: <code><?= e($tanpaWarisan->deskripsiSingkat()) ?></code>.
        Catatan aktivitasnya:
        <code><?= e(implode(' | ', $tanpaWarisan->catatan())) ?></code>.
      </p>
    </div>
  </section>

  <!-- ===================== BAGIAN 5 ===================== -->
  <section class="bagian" id="bagian-5">
    <h2><span class="nomor">5</span> Memilih cara extending yang tepat</h2>

    <p>
      Empat mekanisme ini sering dicampur. following tabel adalah peta
      decisinya.
    </p>

    <table>
      <caption>Pilih mekanisme berdasarkan hubungan yang dibutuhkan</caption>
      <thead>
        <tr>
          <th scope="col">Mekanisme</th>
          <th scope="col">Hubungan</th>
          <th scope="col">Contoh tepat</th>
          <th scope="col">Contoh salah</th>
        </tr>
      </thead>
      <tbody>
        <tr>
          <td><code>extends</code></td>
          <td>Adalah-a (is-a), anak <strong>harus</strong> boleh diperlakukan
            sebagai induk</td>
          <td><code>Buku</code> adalah <code>Produk</code></td>
          <td><code>Buku</code> adalah <code>Peng decidedly</code></td>
        </tr>
        <tr>
          <td><code>abstract class</code></td>
          <td>Ada kode bersama yang <strong>wajib</strong> dipakai turunan</td>
          <td>Semua produk punya aturan stok minimum</td>
          <td>Base class dengan satu method yang tidak pernah dipakai</td>
        </tr>
        <tr>
          <td><code>interface</code></td>
          <td>Bisa <strong>mengerjakan</strong> sesuatu (bisa melakukan)</td>
          <td>Barang apa saja yang bisa didiskon</td>
          <td>Interface dengan 30 method yang tidak realistis</td>
        </tr>
        <tr>
          <td><code>trait</code></td>
          <td>Perilaku <strong>yang bisa dipakai</strong> di mana saja</td>
          <td>Logging, serialisasi, trait</td>
          <td>Menyimpan state penting di trait</td>
        </tr>
      </tbody>
    </table>

    <h3>Aturan main yang aman</h3>
    <ul>
      <li>Warisi hanya kalau anak memang <em>adalah</em> anak.</li>
      <li>Pecah hierarki yang terlalu dalam — depth 3 sudah sulit dibaca.</li>
      <li>Method yang publik di induk adalah kontrak: mengubah signature-nya
        berarti mengubah semua turunan.</li>
      <li>Kalau ragu, buat interface kecil satu method daripada abstract class
        besar dengan banyak method.</li>
    </ul>

    <aside class="peringatan">
      <strong>Anti-pola: "God class"</strong>
      Jangan pakai satu abstract class raksasa berisi semua perilaku. Itu
      memaksa setiap turunan menarik behavior yang tidak relevan. Pecah jadi
      beberapa interface kecil: <code>BisaDiskon</code>,
      <code>BisaDinilai</code>, <code>BisaDikirim</code>.
    </aside>
  </section>

  <!-- ===================== LATIHAN ===================== -->
  <section class="bagian latihan" id="latihan">
    <h2><span class="nomor">&check;</span> Latihan</h2>
    <p>
      Kerjakan berurutan. Simpan jawabannya di file baru
      (<code>latihan-12/</code>), bukan di file materi ini.
    </p>
    <ol>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat kelas induk <code>Kendaraan</code> (atribut, method
        <code>kecepatanMaks()</code>) dan dua anak <code>Motor</code> serta
        <code>Mobil</code> yang meng-override method tersebut. Cetak keduanya
        dalam satu loop <code>foreach</code>.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Ubah <code>KecepatanMaks</code> menjadi interface dengan satu method.
        Buat satu kelas <code>Helikopter</code> yang sama sekali tidak punya
        induk, tapi tetap bisa dipanggil lewat tipe interface tersebut.
      </li>
      <li>
        <span class="label-level level-mudah">Mudah</span>
        Buat trait <code>Timestamp</code> yang menyimpan property
        <code>dibuatPada</code> dan method <code>umur()</code> dalam detik.
        Tempelkan trait itu ke tiga kelas berbeda.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Buat abstract class <code>B Forms</code> dengan method abstrak
        <code>area()</code> dan method biasa <code>perimeter()</code> yang
        memakai <code>area()</code>. Turunkan menjadi <code>Persegi</code> dan
        <code>PersegiPanjang</code>.
      </li>
      <li>
        <span class="label-level level-sedang">Sedang</span>
        Tulis fungsi <code>totalNilai(array $item)</code> yang menerima
        campuran objek bertipe interface <code>BisaDinilai</code> dan objek
        biasa. Jelaskan dalam komentar kenapa parameter-nya tidak ditulis
        sebagai tipe kelas tertentu.
      </li>
      <li>
        <span class="label-level level-tantangan">Tantangan</span>
        Bangun <code>Employee</code> sebagai abstract class dengan method
        abstrak <code>gajiBulanan()</code> dan trait
        <code>HitungPajak</code>. Turunkan <code>Staf</code> dan
        <code>Manajer</code>. Tulis 3 pengujian otomatis dengan
        <code>assert()</code> yang membuktikan nilai <code>parent::</code>
        terpanggil dengan benar.
      </li>
    </ol>
  </section>

  <nav class="nav-bawah" aria-label="Navigasi materi">
    <a href="../index.html">&larr; Daftar materi</a>
    <a href="11_kelas_oop.php">Materi 11: Kelas &amp; OOP</a>
    <a href="13_session_cookie.php">Materi 13: Session &amp; Cookie &rarr;</a>
  </nav>

</main>

<footer class="lesson-footer">
  <div class="wrap">
    Materi 12 · Pewarisan &amp; Interface · Kurikulum PHP
  </div>
</footer>

</body>
</html>
