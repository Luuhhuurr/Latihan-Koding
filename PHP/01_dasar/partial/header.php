<?php
declare(strict_types=1);
/*
  =============================================================================
  HEADER - bagian atas halaman
  =============================================================================

  Berkas ini dipanggil dengan include dari halaman materi. Isinya
  hanya kerangka HTML, tanpa output lain yang tidak perlu.

  Variabel yang boleh dipakai sebelum include:
    $judulMateri  - teks judul halaman
    $deskripsi    - teks meta description
    $jalurAssets  - jalur relatif ke folder assets
    $kicker       - label kecil di atas judul
    $ringkas      - ringkasan singkat, opsional
    $daftarMeta   - daftar butir metadata, opsional
  =============================================================================
*/

$judulMateri  = $judulMateri  ?? 'Judul halaman';
$deskripsi    = $deskripsi    ?? 'Materi kurikulum PHP.';
$jalurAssets  = $jalurAssets  ?? '../assets';
$kicker       = $kicker       ?? 'PHP';
?>
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title><?= htmlspecialchars((string) $judulMateri, ENT_QUOTES, 'UTF-8') ?></title>
  <meta name="description" content="<?= htmlspecialchars((string) $deskripsi, ENT_QUOTES, 'UTF-8') ?>">
  <link rel="icon" href="<?= htmlspecialchars((string) $jalurAssets, ENT_QUOTES, 'UTF-8') ?>/favicon.svg" type="image/svg+xml">
  <link rel="stylesheet" href="<?= htmlspecialchars((string) $jalurAssets, ENT_QUOTES, 'UTF-8') ?>/materi.css">
</head>
<body>

<header class="lesson-header">
  <div class="wrap">
    <p class="kicker"><?= htmlspecialchars((string) $kicker, ENT_QUOTES, 'UTF-8') ?></p>
    <h1><?= htmlspecialchars((string) $judulMateri, ENT_QUOTES, 'UTF-8') ?></h1>
<?php if (!empty($ringkas)): ?>
    <p class="ringkas"><?= htmlspecialchars((string) $ringkas, ENT_QUOTES, 'UTF-8') ?></p>
<?php endif; ?>
<?php if (!empty($daftarMeta)): ?>
    <ul class="meta">
<?php foreach ($daftarMeta as $itemMeta): ?>
      <li><?= htmlspecialchars((string) $itemMeta, ENT_QUOTES, 'UTF-8') ?></li>
<?php endforeach; ?>
    </ul>
<?php endif; ?>
  </div>
</header>

<main class="wrap">
