/*
 * =============================================================================
 * MATERI 14 - HTTP SERVER DENGAN NODE:HTTP
 * =============================================================================
 *
 * PRASYARAT : materi 09 (Buffer), materi 13 (EventEmitter)
 * ESTIMASI  : 45 menit
 * FILE      : 02_standar/14_http_server.js
 *
 * PETA BAGIAN:
 *   1. Membuat server HTTP
 *   2. Objek request dan response
 *   3. Routing sederhana
 *   4. Menguji server dengan fetch
 *   5. Menutup server sebelum program selesai
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 02_standar/14_http_server.js
 *
 * CATATAN:
 *   Server memakai 127.0.0.1 dan port 0 (port dipilih oleh sistem operasi).
 *   Semua request diuji dari dalam file yang sama dengan `fetch`, lalu server
 *   ditutup sebelum program selesai. Tidak ada port yang menggantung.
 * =============================================================================
 */

import { createServer } from "node:http";

// -----------------------------------------------------------------------------
// 1. Membuat server HTTP
// -----------------------------------------------------------------------------
// `createServer(listener)` mengembalikan objek Server (turunan EventEmitter).
// Fungsi listener dipanggil untuk setiap request: menerima `req` (IncomingMessage)
// dan `res` (ServerResponse). Kita tidak perlu menulis header secara manual
// apabila memakai `res.writeHead()` dan `res.end()`.

console.log("=== 1. Membuat server HTTP ===");
console.log("  createServer tersedia :", typeof createServer === "function");

// -----------------------------------------------------------------------------
// 2 & 3. Request, response, dan routing sederhana
// -----------------------------------------------------------------------------
// Routing = memilih respons berdasarkan method + path. Di materi ini router
// ditulis manual memakai objek `petaRute`. Untuk aplikasi besar, pola ini bisa
// diganti modul Router, tetapi idenya tetap sama: cocokkan method dan path.

const petaRute = new Map([
  ["GET /", { status: 200, pesan: "selamat datang" }],
  ["GET /tentang", { status: 200, pesan: "materi node http" }],
]);

function pilihRute(method, path) {
  const kunci = `${method} ${path}`;
  if (petaRute.has(kunci)) return petaRute.get(kunci);
  if (kunci === "POST /echo") return { status: 201, pesan: "echo diterima" };
  return { status: 404, pesan: "tidak ditemukan" };
}

const server = createServer((req, res) => {
  // `new URL()` memisahkan path dari query string dengan aman.
  const path = new URL(req.url, "http://127.0.0.1").pathname;
  const rute = pilihRute(req.method, path);

  // Untuk POST, baca body sebelum mengirim respons agar tidak ada data yang
  // terbuang. Di sini kita hanya menghitung panjangnya (deterministik).
  let panjangBody = 0;
  req.on("data", (potongan) => {
    panjangBody += potongan.length;
  });
  req.on("end", () => {
    const isi = {
      status: rute.status,
      method: req.method,
      path,
      pesan: rute.pesan,
      panjangBody,
    };
    res.writeHead(rute.status, { "Content-Type": "application/json; charset=utf-8" });
    res.end(JSON.stringify(isi));
  });
});

console.log("\n=== 2. Objek server ===");
console.log("  server adalah EventEmitter :", typeof server.on === "function");
console.log("  rute terdaftar            :", [...petaRute.keys()].sort().join(", "));

// -----------------------------------------------------------------------------
// 4. Menguji server dengan fetch
// -----------------------------------------------------------------------------
// Kita menunggu event `listening` supaya alamat server sudah tersedia. Port 0
// berarti "pilih port kosong apa pun", sehingga tidak bentrok dengan program lain.

async function jalankan() {
  await new Promise((resolve, reject) => {
    server.once("error", reject);
    server.listen(0, "127.0.0.1", resolve);
  });

  const { port } = server.address();
  console.log("\n=== 4. Uji dengan fetch ===");
  // Port dipilih sistem, jadi angkanya sengaja disembunyikan agar output tetap
  // identik setiap kali dijalankan.
  console.log("  alamat server : http://127.0.0.1:<port>");

  const dasar = `http://127.0.0.1:${port}`;
  const hasil = [];

  async function uji(label, path, opsi = {}) {
    const respons = await fetch(dasar + path, opsi);
    const data = await respons.json();
    hasil.push({ label, status: respons.status, pesan: data.pesan });
  }

  try {
    await uji("GET /", "/");
    await uji("GET /tentang", "/tentang");
    await uji("GET /tidak-ada", "/tidak-ada");
    await uji("POST /echo", "/echo", {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ nilai: 42 }),
    });

    // Urutkan sebelum dicetak supaya output selalu sama.
    hasil.sort((a, b) => a.label.localeCompare(b.label, "id"));
    hasil.forEach((baris) => {
      console.log(`  ${baris.label.padEnd(16)} -> ${baris.status} ${baris.pesan}`);
    });
  } finally {
    // -------------------------------------------------------------------------
    // 5. Menutup server sebelum program selesai
    // -------------------------------------------------------------------------
    // `close()` berhenti menerima koneksi baru, lalu menunggu koneksi lama
    // selesai. Koneksi idle dari fetch ditutup dengan `closeIdleConnections()`,
    // dan `closeAllConnections()` menjadi pengaman agar proses tidak menggantung.
    const selesaiDitutup = new Promise((resolve, reject) => {
      server.close((err) => (err ? reject(err) : resolve()));
    });
    server.closeIdleConnections?.();
    server.closeAllConnections?.();
    await selesaiDitutup;
    console.log("\n=== 5. Penutupan ===");
    console.log("  server ditutup : true");
  }
}

await jalankan();

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tambahkan rute `GET /waktu` yang mengembalikan pesan "utc" dan
//               status 200, lalu uji dengan fetch.
// 2. [Mudah]    Ubah pesan 404 menjadi "halaman tidak ada" dan perhatikan
//               perubahan output.
// 3. [Sedang]   Tambahkan rute `POST /jumlah` yang menerima JSON `{ angka: [...] }`
//               lalu mengembalikan jumlahnya di dalam respons.
// 4. [Sedang]   Kirim dua request secara bersamaan dengan `Promise.all` dan
//               buktikan kedua respons tetap diterima (urutkan hasilnya).
// 5. [Tantangan] Buat middleware kecil yang menolak request tanpa header
//               `x-api-key` dengan status 401, lalu uji dua skenario.
// =============================================================================
