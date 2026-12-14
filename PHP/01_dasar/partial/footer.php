<?php
declare(strict_types=1);
/*
  =============================================================================
  FOOTER - bagian bawah halaman
  =============================================================================

  Dipanggil dengan include dari halaman materi. Berisi penutup
  elemen HTML.

  Variabel yang boleh dipakai sebelum include:
    $teksFooter - teks kecil di footer, opsional
  =============================================================================
*/

$teksFooter = $teksFooter ?? 'Kurikulum PHP';
?>
</main>

<footer class="lesson-footer">
  <div class="wrap">
    <?= htmlspecialchars((string) $teksFooter, ENT_QUOTES, 'UTF-8') ?>
  </div>
</footer>

</body>
</html>
