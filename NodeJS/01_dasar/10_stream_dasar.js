/*
 * =============================================================================
 * MATERI 10 - STREAM DASAR
 * =============================================================================
 *
 * PRASYARAT : materi 09 (buffer dan encoding)
 * ESTIMASI  : 45 menit
 * FILE      : 01_dasar/10_stream_dasar.js
 *
 * PETA BAGIAN:
 *   1. Event data, end, dan error
 *   2. pipe ke write stream
 *   3. Menangani error saat file tidak ada
 *   4. Ringkasan stream
 *   5. Cleanup
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 01_dasar/10_stream_dasar.js
 *
 * CATATAN:
 *   Semua berkas dibuat di folder sementara `os.tmpdir()` dan dihapus di
 *   blok `finally`. Tidak ada server dan tidak ada input yang memblokir.
 * =============================================================================
 */

import {
    createReadStream,
    createWriteStream,
    mkdtempSync,
    readFileSync,
    rmSync,
    statSync,
    writeFileSync,
} from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";

const direktori = mkdtempSync(join(tmpdir(), "nodejs-10-"));
const sumber = join(direktori, "sumber.txt");
const tujuan = join(direktori, "tujuan.txt");

try {
    writeFileSync(sumber, "baris satu\nbaris dua\nbaris tiga\n", "utf8");

    // -------------------------------------------------------------------------
    // 1. Event data, end, dan error
    // -------------------------------------------------------------------------
    // Readable stream mengirim potongan data lewat event `data`, lalu `end`
    // saat habis. Event `error` wajib didengarkan agar tidak melempar.
    console.log("=== 1. Event data / end / error ===");
    await new Promise((resolve, reject) => {
        const stream = createReadStream(sumber, "utf8");
        let isi = "";
        let jumlahChunk = 0;
        stream.on("data", (chunk) => {
            isi += chunk;
            jumlahChunk += 1;
        });
        stream.on("end", () => {
            console.log("  jumlah chunk :", jumlahChunk);
            console.log("  isi          :", JSON.stringify(isi));
            console.log("  stream selesai:", true);
            resolve();
        });
        stream.on("error", reject);
    });

    // -------------------------------------------------------------------------
    // 2. pipe ke write stream
    // -------------------------------------------------------------------------
    // `pipe()` mengalirkan semua data dari Readable ke Writable. Event `finish`
    // menandakan semua data sudah ditulis ke tujuan.
    console.log("\n=== 2. pipe ke write stream ===");
    await new Promise((resolve, reject) => {
        const baca = createReadStream(sumber);
        const tulis = createWriteStream(tujuan);
        baca.on("error", reject);
        tulis.on("error", reject);
        tulis.on("finish", resolve);
        baca.pipe(tulis);
    });
    console.log("  ukuran sumber:", statSync(sumber).size);
    console.log("  ukuran tujuan:", statSync(tujuan).size);
    console.log("  isi sama     :", readFileSync(sumber, "utf8") === readFileSync(tujuan, "utf8"));

    // -------------------------------------------------------------------------
    // 3. Menangani error saat file tidak ada
    // -------------------------------------------------------------------------
    // Membaca file yang tidak ada memicu event `error` dengan kode ENOENT.
    // Selalu pasangkan handler agar proses tidak berhenti mendadak.
    console.log("\n=== 3. Event error (file tidak ada) ===");
    await new Promise((resolve) => {
        const stream = createReadStream(join(direktori, "tidak_ada.txt"));
        stream.on("error", (err) => {
            console.log("  kode error   :", err.code);
            console.log("  tertangkap   :", true);
            resolve();
        });
    });

    // -------------------------------------------------------------------------
    // 4. Ringkasan stream
    // -------------------------------------------------------------------------
    // Stream bekerja potongan per potongan, jadi hemat memori untuk file besar.
    // `pipe` otomatis mengatur aliran, tetapi error tetap harus ditangani di
    // kedua sisi (pembaca dan penulis).
    console.log("\n=== 4. Ringkasan stream ===");
    console.log("  Readable: data, end, error");
    console.log("  Writable: drain, finish, error");
    console.log("  pipe() mengalirkan otomatis; tangani error di kedua sisi");
} finally {
    // -------------------------------------------------------------------------
    // 5. Cleanup
    // -------------------------------------------------------------------------
    // `recursive` menghapus isi folder, `force` mengabaikan bila sudah hilang.
    rmSync(direktori, { recursive: true, force: true });
    console.log("\n=== 5. Cleanup ===");
    console.log("  folder sementara dihapus:", true);
}

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Buat `createReadStream` dari berkas sementara dan hitung
//               jumlah chunk lewat event `data`.
// 2. [Mudah]    Cetak `err.code` saat membaca berkas yang tidak ada.
// 3. [Sedang]   Salin berkas memakai `pipe()` dan bandingkan ukurannya.
// 4. [Sedang]   Tulis stream ke tujuan, lalu tunggu event `finish` sebelum
//               mencetak "selesai".
// 5. [Tantangan] Buat fungsi `bacaSemua(path)` yang mengembalikan Promise
//               berisi seluruh isi berkas, menolak saat `error`, dan selalu
//               menutup stream saat `end`.
// =============================================================================
