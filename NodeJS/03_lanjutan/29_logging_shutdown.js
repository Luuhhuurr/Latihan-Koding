/*
 * =============================================================================
 * MATERI 29 - LOGGING BERLEVEL DAN graceful shutdown
 * =============================================================================
 *
 * PRASYARAT : materi 07 (event loop), materi 13 (EventEmitter), materi 14 (http)
 * ESTIMASI  : 50 menit
 * FILE      : 03_lanjutan/29_logging_shutdown.js
 *
 * PETA BAGIAN:
 *   1. Logger berlevel
 *   2. Log terstruktur dan sanitasi
 *   3. Handler sinyal SIGINT/SIGTERM
 *   4. Graceful shutdown berurutan (LIFO)
 *   5. Pola try/finally dan exit code
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 03_lanjutan/29_logging_shutdown.js
 *
 * CATATAN:
 *   Demo memicu sinyal dengan `process.emit`, bukan sinyal asli sistem,
 *   supaya proses tidak menunggu input atau Ctrl+C. Log memakai jam tetap
 *   (tanpa timestamp asli) agar output deterministik.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. Logger berlevel
// -----------------------------------------------------------------------------
// Level diurutkan debug < info < warn < error. Sebuah logger hanya mencetak
// pesan yang levelnya sama atau lebih tinggi dari ambang (threshold).
console.log("=== 1. Logger berlevel ===");

const LEVEL = { debug: 10, info: 20, warn: 30, error: 40 };

function buatLogger(ambang) {
  return {
    catat(level, pesan, meta = {}) {
      if (LEVEL[level] < LEVEL[ambang]) return;
      const kunci = Object.keys(meta).sort();
      const bagian = kunci.map((k) => `${k}=${JSON.stringify(meta[k])}`);
      const akhir = bagian.length ? ` ${bagian.join(" ")}` : "";
      console.log(`[${level.toUpperCase()}] ${pesan}${akhir}`);
    },
  };
}

const log = buatLogger("info");
log.catat("debug", "pesan ini tersembunyi karena di bawah ambang");
for (const [level, pesan] of [
  ["info", "server siap"],
  ["warn", "stok menipis"],
  ["error", "gagal menyimpan"],
]) {
  log.catat(level, pesan);
}
console.log("  urutan level: debug < info < warn < error");

// -----------------------------------------------------------------------------
// 2. Log terstruktur dan sanitasi
// -----------------------------------------------------------------------------
// Untuk dibaca mesin, log sebaiknya JSON satu baris. Kunci diurutkan agar
// mudah dibandingkan. Data sensitif harus disaring sebelum dicetak.
console.log("\n=== 2. Log terstruktur ===");

function jsonStabil(nilai) {
  if (Array.isArray(nilai)) return `[${nilai.map(jsonStabil).join(", ")}]`;
  if (nilai !== null && typeof nilai === "object") {
    return `{${Object.keys(nilai)
      .sort()
      .map((k) => `${JSON.stringify(k)}: ${jsonStabil(nilai[k])}`)
      .join(", ")}}`;
  }
  return JSON.stringify(nilai);
}

const entri = {
  level: "info",
  pesan: "permintaan selesai",
  meta: { status: 200, path: "/buku", method: "GET", token: "<disembunyikan>" },
};
console.log("  " + jsonStabil(entri));
console.log("  jangan pernah mencetak kata sandi, token, atau header Authorization");

// -----------------------------------------------------------------------------
// 3. Handler sinyal SIGINT/SIGTERM
// -----------------------------------------------------------------------------
// Pasang handler sebelum pekerjaan dimulai. Di demo kita memanggil
// `process.emit` agar handler teruji tanpa menunggu Ctrl+C dari terminal.
console.log("\n=== 3. Handler sinyal ===");

const sinyalDiterima = [];
for (const nama of ["SIGINT", "SIGTERM"]) {
  process.on(nama, () => {
    sinyalDiterima.push(nama);
    log.catat("warn", "sinyal diterima", { sinyal: nama });
  });
}
process.emit("SIGINT");
process.emit("SIGTERM");
console.log("  sinyal tercatat:", sinyalDiterima.join(", "));
console.log("  produksi: hentikan penerimaan tugas, tunggu yang berjalan, tutup resource");

// -----------------------------------------------------------------------------
// 4. Graceful shutdown berurutan (LIFO)
// -----------------------------------------------------------------------------
// Resource ditutup berlawanan urutan pembuatannya: yang terakhir dibuka
// ditutup lebih dulu. Ini mencegah antrean menulis ke database yang sudah mati.
console.log("\n=== 4. Graceful shutdown ===");

const sumberDaya = [
  { nama: "server", tutup: async () => log.catat("info", "server ditutup") },
  { nama: "database", tutup: async () => log.catat("info", "database ditutup") },
  { nama: "antrean", tutup: async () => log.catat("info", "antrean dikosongkan") },
];

async function tutupSemua(daftar) {
  for (const sumber of [...daftar].reverse()) {
    await sumber.tutup();
  }
}

console.log("  urutan penutupan: LIFO (terakhir dibuat, pertama ditutup)");
await tutupSemua(sumberDaya);

// -----------------------------------------------------------------------------
// 5. Pola try/finally dan exit code
// -----------------------------------------------------------------------------
// `finally` tetap berjalan walau ada error, sehingga cocok untuk cleanup.
// Hindari `process.exit()` di dalam finally karena bisa memotong flush stdout;
// cukup tetapkan `process.exitCode`.
console.log("\n=== 5. Pola akhir ===");

try {
  log.catat("info", "pekerjaan selesai");
} catch (kesalahan) {
  log.catat("error", kesalahan.message);
  process.exitCode = 1;
} finally {
  log.catat("info", "blok finally selalu dijalankan");
}
console.log("  hindari process.exit() di finally: bisa memotong tulisan stdout");
console.log("  exit code demo:", process.exitCode ?? 0);

// ===== LATIHAN =====
// 1. [Mudah]    Tambahkan level `trace: 5` dan cetak pesan trace dengan
//               ambang `debug`; amati bahwa pesan tetap tersembunyi.
// 2. [Mudah]    Ubah ambang menjadi `error`, lalu sebutkan level mana saja
//               yang masih tampil.
// 3. [Sedang]   Tambahkan field `waktu` berupa counter tetap (1, 2, 3) ke
//               setiap log JSON tanpa memakai `new Date()`.
// 4. [Sedang]   Buat fungsi `pasangPenutup(handler)` yang mengembalikan
//               fungsi `tutup()` untuk menghapus listener sinyal setelah dipakai.
// 5. [Tantangan] Gabungkan pola ini dengan server `node:http`: pada SIGTERM,
//               hentikan penerimaan request, tunggu request aktif selesai,
//               lalu panggil `server.close()` sebelum keluar.
// =============================================================================
