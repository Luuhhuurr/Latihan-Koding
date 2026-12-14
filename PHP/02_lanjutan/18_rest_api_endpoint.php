<?php
declare(strict_types=1);
/*
  =============================================================================
  ENDPOINT REST SEDERHANA - MATERI 18
  =============================================================================

  Berkas ini adalah endpoint JSON untuk materi 18. Data diambil dari
  berkas data/artikel.json supaya tidak butuh MySQL.

  Alamat yang tersedia:
    GET /18_rest_api_endpoint.php
        Mengembalikan daftar ringkas semua artikel.

    GET /18_rest_api_endpoint.php?id=1
        Mengembalikan satu artikel.

    GET /18_rest_api_endpoint.php?kategori=teknologi
        Menyaring artikel berdasarkan kategori.

  Jalankan lewat server PHP:
    php -S localhost:8000
  lalu buka:
    http://localhost:8000/18_rest_api_endpoint.php
  =============================================================================
*/

header('Content-Type: application/json; charset=utf-8');
header('X-Content-Type-Options: nosniff');
header('Cache-Control: no-store');

/* ------------------------------------------------------------------
   Fungsi bantu
   ------------------------------------------------------------------ */

function kirimJson(array $data, int $status = 200): never
{
    http_response_code($status);
    echo json_encode(
        $data,
        JSON_PRETTY_PRINT | JSON_UNESCAPED_UNICODE | JSON_UNESCAPED_SLASHES
    );
    exit;
}

function bacaArtikel(): array
{
    $jalur = __DIR__ . '/data/artikel.json';

    if (!is_file($jalur)) {
        return [];
    }

    $isi = file_get_contents($jalur);
    if ($isi === false) {
        return [];
    }

    $data = json_decode($isi, true);

    return is_array($data) ? $data : [];
}

/* ------------------------------------------------------------------
   Endpoint
   ------------------------------------------------------------------ */

$metode = strtoupper($_SERVER['REQUEST_METHOD'] ?? 'GET');

if ($metode !== 'GET') {
    kirimJson([
        'error' => 'Metode tidak diizinkan',
        'method' => $metode,
    ], 405);
}

$artikel = bacaArtikel();

$id       = filter_input(INPUT_GET, 'id', FILTER_VALIDATE_INT);
$kategori = trim((string) ($_GET['kategori'] ?? ''));

if ($id !== false && $id !== null) {
    $cocok = array_values(array_filter(
        $artikel,
        static fn(array $baris): bool => (int) ($baris['id'] ?? 0) === $id
    ));

    if ($cocok === []) {
        kirimJson([
            'error' => 'Artikel tidak ditemukan',
            'id' => $id,
        ], 404);
    }

    kirimJson($cocok[0]);
}

if ($kategori !== '') {
    $disaring = array_values(array_filter(
        $artikel,
        static fn(array $baris): bool => ($baris['kategori'] ?? '') === $kategori
    ));

    kirimJson([
        'total' => count($disaring),
        'data' => $disaring,
    ]);
}

$ringkas = array_map(
    static fn(array $baris): array => [
        'id' => (int) ($baris['id'] ?? 0),
        'judul' => (string) ($baris['judul'] ?? ''),
        'kategori' => (string) ($baris['kategori'] ?? ''),
    ],
    $artikel
);

kirimJson([
    'total' => count($ringkas),
    'data' => $ringkas,
]);
