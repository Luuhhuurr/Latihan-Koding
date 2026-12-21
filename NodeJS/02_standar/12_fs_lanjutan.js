/*
 * =============================================================================
 * MATERI 12 - FS LANJUTAN
 * =============================================================================
 *
 * PRASYARAT : materi 11 (fs sync dan async)
 * ESTIMASI  : 45 menit
 * FILE      : 02_standar/12_fs_lanjutan.js
 *
 * PETA BAGIAN:
 *   1. mkdir
 *   2. writeFile dan readdir
 *   3. stat
 *   4. rename
 *   5. unlink dan rm
 *   6. Cleanup akhir
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 02_standar/12_fs_lanjutan.js
 *
 * CATATAN:
 *   Nama folder sementara tidak dicetak; yang ditampilkan hanya nama berkas
 *   relatif agar hasil tetap deterministik. Semua dibersihkan di `finally`.
 * =============================================================================
 */

import { mkdtempSync } from "node:fs";
import * as fsp from "node:fs/promises";
import { tmpdir } from "node:os";
import { join } from "node:path";

const dasar = mkdtempSync(join(tmpdir(), "nodejs-12-"));
const sub = join(dasar, "sub");

try {
    // -------------------------------------------------------------------------
    // 1. mkdir
    // -------------------------------------------------------------------------
    // `mkdir(path, { recursive: true })` membuat folder beserta induknya dan
    // tidak error bila sudah ada.
    console.log("=== 1. mkdir ===");
    await fsp.mkdir(sub, { recursive: true });
    console.log("  subdir terbuat:", (await fsp.stat(sub)).isDirectory());

    // -------------------------------------------------------------------------
    // 2. writeFile dan readdir
    // -------------------------------------------------------------------------
    // `readdir` mengembalikan nama entri dalam folder. Urutannya tidak dijamin,
    // jadi kita `.sort()` agar output stabil.
    console.log("\n=== 2. writeFile & readdir ===");
    await fsp.writeFile(join(sub, "b.txt"), "BB", "utf8");
    await fsp.writeFile(join(sub, "a.txt"), "AAA", "utf8");
    await fsp.writeFile(join(dasar, "root.txt"), "R", "utf8");
    console.log("  isi sub  :", (await fsp.readdir(sub)).sort().join(", "));
    console.log("  isi dasar:", (await fsp.readdir(dasar)).sort().join(", "));

    // -------------------------------------------------------------------------
    // 3. stat
    // -------------------------------------------------------------------------
    // `stat` memberi informasi: `isFile()`, `isDirectory()`, dan `size` dalam
    // byte. Ukuran di sini tetap karena isi berkasnya tetap.
    console.log("\n=== 3. stat ===");
    const infoA = await fsp.stat(join(sub, "a.txt"));
    const infoSub = await fsp.stat(sub);
    console.log("  a.txt adalah file :", infoA.isFile());
    console.log("  a.txt ukuran      :", infoA.size);
    console.log("  sub adalah folder :", infoSub.isDirectory());

    // -------------------------------------------------------------------------
    // 4. rename
    // -------------------------------------------------------------------------
    // `rename` memindahkan atau mengganti nama berkas. Setelah dipindah, nama
    // lama hilang dari folder asal.
    console.log("\n=== 4. rename ===");
    await fsp.rename(join(sub, "b.txt"), join(dasar, "pindahan.txt"));
    console.log("  isi sub setelah pindah   :", (await fsp.readdir(sub)).sort().join(", "));
    console.log("  isi dasar setelah pindah :", (await fsp.readdir(dasar)).sort().join(", "));

    // -------------------------------------------------------------------------
    // 5. unlink dan rm
    // -------------------------------------------------------------------------
    // `unlink` menghapus satu berkas. `rm` dengan `recursive` menghapus folder
    // beserta isinya.
    console.log("\n=== 5. unlink & rm ===");
    await fsp.unlink(join(dasar, "root.txt"));
    await fsp.unlink(join(dasar, "pindahan.txt"));
    await fsp.unlink(join(sub, "a.txt"));
    console.log("  isi dasar sebelum rm:", (await fsp.readdir(dasar)).sort().join(", "));
    await fsp.rm(sub, { recursive: true, force: true });
    console.log("  isi dasar setelah rm:", (await fsp.readdir(dasar)).sort().join(", "));
} finally {
    // -------------------------------------------------------------------------
    // 6. Cleanup akhir
    // -------------------------------------------------------------------------
    // Folder dasar ikut dihapus meski ada langkah yang gagal.
    await fsp.rm(dasar, { recursive: true, force: true });
    console.log("\n=== 6. Cleanup akhir ===");
    console.log("  dasar sementara dihapus:", true);
}

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Buat folder sementara dengan `fsp.mkdir(..., { recursive: true })`
//               lalu cek `isDirectory()`.
// 2. [Mudah]    Tulis dua berkas, lalu cetak `readdir` yang sudah diurutkan.
// 3. [Sedang]   Pakai `fsp.stat` untuk mencetak `size` dan `isFile()` sebuah
//               berkas di folder sementara.
// 4. [Sedang]   Pindahkan berkas dengan `fsp.rename`, lalu buktikan nama lama
//               tidak ada lagi.
// 5. [Tantangan] Buat fungsi `bersihkan(dasar)` yang menghapus semua berkas
//               di dalamnya memakai `unlink`, lalu menghapus foldernya dengan
//               `rm`, dan memastikan tidak ada sisa.
// =============================================================================
