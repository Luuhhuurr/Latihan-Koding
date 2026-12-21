/*
 * =============================================================================
 * MATERI 17 - CHILD PROCESS: execFile, spawn, DAN EXIT STATUS
 * =============================================================================
 *
 * PRASYARAT : materi 04 (process.argv), materi 08 (error handling)
 * ESTIMASI  : 45 menit
 * FILE      : 02_standar/17_child_process.js
 *
 * PETA BAGIAN:
 *   1. Menjalankan proses anak dengan `execFile`
 *   2. Argumen aman tanpa shell
 *   3. `spawn` dan event stdout
 *   4. Status keluar (exit code)
 *   5. Merangkum hasil secara deterministik
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 02_standar/17_child_process.js
 *
 * CATATAN:
 *   `exec()` memakai shell sehingga rentan terhadap injeksi jika argumen
 *   berasal dari pengguna. Di sini kita memakai `execFile`/`spawn` dengan
 *   array argumen. Semua proses dijalankan memakai `process.execPath`, jadi
 *   tidak bergantung pada perintah khusus sistem operasi.
 * =============================================================================
 */

import { execFile, spawn, spawnSync } from "node:child_process";
import { promisify } from "node:util";

const jalankanFile = promisify(execFile);
const hasil = [];

function catat(label, nilai) {
  hasil.push({ label, nilai });
}

// -----------------------------------------------------------------------------
// 1. Menjalankan proses anak dengan `execFile`
// -----------------------------------------------------------------------------
// `execFile(path, args)` menjalankan satu executable dengan argumen sebagai
// array. Hasilnya berupa `{ stdout, stderr }` (lewat versi promise).

console.log("=== 1. execFile ===");
const pertama = await jalankanFile(process.execPath, [
  "-e",
  "process.stdout.write('dari anak: ' + process.argv.slice(1).join('/'))",
  "satu",
  "dua",
]);
catat("stdout execFile", pertama.stdout.trim());

// -----------------------------------------------------------------------------
// 2. Argumen aman tanpa shell
// -----------------------------------------------------------------------------
// Karena tidak memakai shell, karakter seperti `;` atau `&` dianggap sebagai
// teks biasa, bukan perintah. Ini alasan utama memilih `execFile` daripada
// `exec` ketika argumen berasal dari input pengguna.

console.log("\n=== 2. Argumen aman ===");
const berbahaya = "a; echo TIDAK_SEHARUSNYA && b";
const aman = await jalankanFile(process.execPath, [
  "-e",
  "process.stdout.write(process.argv[1])",
  berbahaya,
]);
catat("argumen utuh", aman.stdout.trim());
catat("tidak dieksekusi shell", !aman.stdout.includes("TIDAK_SEHARUSNYA"));

// -----------------------------------------------------------------------------
// 3. `spawn` dan event stdout
// -----------------------------------------------------------------------------
// `spawn` cocok untuk output yang mengalir (stream). Kita mengumpulkan potongan
// `data` lalu menggabungkannya setelah event `close`.

console.log("\n=== 3. spawn ===");
async function kumpulkanSpawn() {
  return await new Promise((resolve, reject) => {
    const anak = spawn(process.execPath, ["-e", "process.stdout.write('A' + 'B' + 'C')"]);
    let keluar = "";
    anak.stdout.on("data", (bagian) => (keluar += bagian.toString()));
    anak.stderr.on("data", (bagian) => (keluar += bagian.toString()));
    anak.on("error", reject);
    anak.on("close", () => resolve(keluar));
  });
}
catat("stdout spawn", await kumpulkanSpawn());

// -----------------------------------------------------------------------------
// 4. Status keluar (exit code)
// -----------------------------------------------------------------------------
// `spawnSync` menjalankan proses secara sinkron hasilnya berisi `status`.
// `execFile` promise melempar error jika proses keluar dengan kode bukan 0.

console.log("\n=== 4. Exit status ===");
const gagal = spawnSync(process.execPath, ["-e", "process.exit(7)"]);
catat("exit code", gagal.status);

let pesanError = "";
try {
  await jalankanFile(process.execPath, ["-e", "process.exit(3)"]);
} catch (err) {
  pesanError = `kode ${err.code}`;
}
catat("execFile gagal", pesanError);

// -----------------------------------------------------------------------------
// 5. Merangkum hasil secara deterministik
// -----------------------------------------------------------------------------
console.log("\n=== 5. Ringkasan (diurutkan) ===");
hasil.sort((a, b) => a.label.localeCompare(b.label, "id"));
hasil.forEach(({ label, nilai }) => {
  console.log(`  ${label.padEnd(24)} : ${nilai}`);
});

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Jalankan `process.execPath` dengan `-e` untuk mencetak
//               `process.version`, lalu simpan hasilnya ke variabel.
// 2. [Mudah]    Ubah argumen pada contoh `execFile` menjadi tiga nama dan
//               cetak hasilnya.
// 3. [Sedang]   Buat fungsi `jalankanKode(kode)` memakai `execFile` yang
//               mengembalikan stdout atau `"ERROR: <kode>"` jika gagal.
// 4. [Sedang]   Bandingkan `exec` dan `execFile` untuk argumen `"a && b"`;
//               jelaskan mengapa hasilnya berbeda (tanpa menjalankan shell
//               berbahaya di demo utama).
// 5. [Tantangan] Buat fungsi `jalankanBersama(daftarKode)` yang menjalankan
//               beberapa proses secara paralel dengan `Promise.all`, lalu
//               mengembalikan array hasil yang diurutkan berdasarkan indeks.
// =============================================================================
