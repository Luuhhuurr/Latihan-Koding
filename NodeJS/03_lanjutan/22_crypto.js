/*
 * =============================================================================
 * MATERI 22 - NODE:CRYPTO (HASH, HMAC, KUNCI, DAN ENKRIPSI)
 * =============================================================================
 *
 * PRASYARAT : materi 09 (Buffer & encoding), materi 19 (Promise)
 * ESTIMASI  : 55 menit
 * FILE      : 03_lanjutan/22_crypto.js
 *
 * PETA BAGIAN:
 *   1. Hash satu arah dengan `createHash`
 *   2. HMAC dengan kunci rahasia
 *   3. Kunci turunan dengan `pbkdf2Sync`
 *   4. Nilai acak: `randomUUID` dan `randomBytes`
 *   5. Enkripsi AES-GCM dan `timingSafeEqual`
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 03_lanjutan/22_crypto.js
 *
 * CATATAN:
 *   Hash, HMAC, PBKDF2, dan AES dengan IV tetap menghasilkan nilai yang sama
 *   setiap kali dijalankan. `randomUUID()` dan `randomBytes()` memang acak,
 *   jadi yang dicetak adalah hasil validasi bentuknya, bukan nilainya.
 * =============================================================================
 */

import {
  createCipheriv,
  createDecipheriv,
  createHash,
  createHmac,
  pbkdf2Sync,
  randomBytes,
  randomUUID,
  timingSafeEqual,
} from "node:crypto";

const hasil = [];
function catat(label, nilai) {
  hasil.push({ label, nilai });
}

// -----------------------------------------------------------------------------
// 1. Hash satu arah dengan createHash
// -----------------------------------------------------------------------------
// Hash bersifat deterministik: input sama menghasilkan digest sama. Hash tidak
// bisa dikembalikan ke input asli. Cocok untuk sidik jari data.

console.log("=== 1. Hash ===");
const pesan = "kurikulum node";
const hash = createHash("sha256").update(pesan).digest("hex");
catat("sha256 hex", hash);
catat("panjang hex", hash.length);

// -----------------------------------------------------------------------------
// 2. HMAC dengan kunci rahasia
// -----------------------------------------------------------------------------
// HMAC = hash + kunci. Tanpa kunci yang sama, hasil tidak bisa ditiru. Dipakai
// untuk menandatangani payload (misalnya webhook).

console.log("\n=== 2. HMAC ===");
const hmac = createHmac("sha256", "kunci-rahasia").update("pesan").digest("hex");
catat("hmac hex", hmac);
catat("hmac berbeda dari hash", hmac !== hash);

// -----------------------------------------------------------------------------
// 3. Kunci turunan dengan pbkdf2Sync
// -----------------------------------------------------------------------------
// PBKDF2 mengubah kata sandi + garam menjadi kunci dengan iterasi berulang.
// Garam dan jumlah iterasi dibuat tetap agar contoh deterministik.

console.log("\n=== 3. PBKDF2 ===");
const turunan = pbkdf2Sync("sandi", "garam", 1000, 16, "sha256").toString("hex");
catat("kunci pbkdf2", turunan);
catat("panjang kunci", turunan.length / 2);

// -----------------------------------------------------------------------------
// 4. Nilai acak
// -----------------------------------------------------------------------------
// `randomUUID()` menghasilkan UUID versi 4. `randomBytes(n)` menghasilkan
// `n` byte acak. Untuk output deterministik, kita hanya memeriksa bentuknya.

console.log("\n=== 4. Nilai acak ===");
const uuid = randomUUID();
catat("uuid valid v4", /^[0-9a-f]{8}-[0-9a-f]{4}-4[0-9a-f]{3}-[89ab][0-9a-f]{3}-[0-9a-f]{12}$/.test(uuid));
catat("panjang randomBytes(16)", randomBytes(16).length);

// -----------------------------------------------------------------------------
// 5. Enkripsi AES-GCM dan timingSafeEqual
// -----------------------------------------------------------------------------
// AES-256-GCM butuh kunci 32 byte dan IV 12 byte. IV boleh ditampilkan, kunci
// tidak boleh. `authTag` memastikan pesan tidak diubah saat transit.

console.log("\n=== 5. Enkripsi & perbandingan ===");
const kunci = Buffer.alloc(32, 7);
const iv = Buffer.alloc(12, 3);
const cipher = createCipheriv("aes-256-gcm", kunci, iv);
const terenkripsi = Buffer.concat([cipher.update("rahasia", "utf8"), cipher.final()]);
const tag = cipher.getAuthTag();

const decipher = createDecipheriv("aes-256-gcm", kunci, iv);
decipher.setAuthTag(tag);
const hasilDekripsi = Buffer.concat([decipher.update(terenkripsi), decipher.final()]).toString("utf8");

catat("dekripsi benar", hasilDekripsi === "rahasia");
catat("panjang ciphertext", terenkripsi.length);
catat("timingSafeEqual benar", timingSafeEqual(Buffer.from("abc"), Buffer.from("abc")));
catat("timingSafeEqual salah", timingSafeEqual(Buffer.from("abc"), Buffer.from("abd")));

// -----------------------------------------------------------------------------
// Ringkasan deterministik
// -----------------------------------------------------------------------------
console.log("\n=== Ringkasan (diurutkan) ===");
hasil.sort((a, b) => a.label.localeCompare(b.label, "id"));
hasil.forEach(({ label, nilai }) => {
  console.log(`  ${label.padEnd(26)} : ${nilai}`);
});

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Hitung hash sha256 dari string "Halo" dan cetak hasilnya.
// 2. [Mudah]    Buat HMAC sha256 dengan kunci "abc" untuk pesan "pesan".
// 3. [Sedang]   Buktikan bahwa mengubah satu karakter input mengubah hash
//               secara total (bandingkan dua digest).
// 4. [Sedang]   Turunkan kunci 32 byte dengan pbkdf2Sync dari kata sandi dan
//               garam pilihan Anda, lalu gunakan untuk AES-256-GCM.
// 5. [Tantangan] Buat fungsi `verifikasi(hmac, pesan, kunci)` yang menghitung
//               HMAC dan membandingkannya dengan `timingSafeEqual` secara aman.
// =============================================================================
