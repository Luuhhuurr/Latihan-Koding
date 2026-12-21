/*
 * =============================================================================
 * MATERI 15 - HTTP CLIENT: fetch, STATUS, JSON, DAN ABORTCONTROLLER
 * =============================================================================
 *
 * PRASYARAT : materi 14 (HTTP server), materi 19 akan membahas Promise lebih dalam
 * ESTIMASI  : 45 menit
 * FILE      : 02_standar/15_http_client_fetch.js
 *
 * PETA BAGIAN:
 *   1. fetch bawaan Node 24
 *   2. Status dan header respons
 *   3. Mengirim JSON dengan POST
 *   4. Membatalkan request dengan AbortController
 *   5. Server lokal untuk uji yang deterministik
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder NodeJS/):
 *   node 02_standar/15_http_client_fetch.js
 *
 * CATATAN:
 *   Semua contoh memakai server lokal di 127.0.0.1 port 0. Server ditutup
 *   sebelum program selesai, dan nama header diurutkan supaya output tetap
 *   sama setiap kali dijalankan.
 * =============================================================================
 */

import { createServer } from "node:http";

// -----------------------------------------------------------------------------
// 1 & 5. Server lokal sebagai sasaran fetch
// -----------------------------------------------------------------------------
// Agar materi tidak bergantung pada internet, kita membuat server kecil yang
// response-nya sudah diketahui. `fetch` di Node 24 adalah API global (dari
// undici), jadi tidak perlu `import`.

const server = createServer((req, res) => {
  const path = new URL(req.url, "http://127.0.0.1").pathname;

  if (path === "/data") {
    const isi = JSON.stringify([
      { id: 2, nama: "beta" },
      { id: 1, nama: "alfa" },
    ]);
    res.writeHead(200, { "Content-Type": "application/json" });
    res.end(isi);
    return;
  }

  if (path === "/teks") {
    res.writeHead(200, { "Content-Type": "text/plain; charset=utf-8" });
    res.end("halo dari server");
    return;
  }

  if (path === "/gagal") {
    res.writeHead(404, { "Content-Type": "application/json" });
    res.end(JSON.stringify({ error: "tidak ditemukan" }));
    return;
  }

  if (path === "/post") {
    let body = "";
    req.on("data", (bagian) => (body += bagian));
    req.on("end", () => {
      const diterima = JSON.parse(body);
      res.writeHead(201, { "Content-Type": "application/json" });
      res.end(JSON.stringify({ diterima, method: req.method }));
    });
    return;
  }

  if (path === "/lambat") {
    // Sengaja ditunda untuk mendemonstrasikan AbortController.
    setTimeout(() => {
      if (!res.destroyed) res.end("terlambat");
    }, 300);
    return;
  }

  res.writeHead(404);
  res.end();
});

console.log("=== 1. fetch bawaan ===");
console.log("  fetch tersedia :", typeof fetch === "function");

// -----------------------------------------------------------------------------
// 2, 3 & 4. Status, JSON, POST, dan pembatalan
// -----------------------------------------------------------------------------
// `fetch` tidak melempar error untuk status 404/500. Cek `respons.ok` atau
// `respons.status` sendiri. Sedangkan network error (termasuk abort) memang
// melempar exception.

async function jalankan() {
  await new Promise((resolve, reject) => {
    server.once("error", reject);
    server.listen(0, "127.0.0.1", resolve);
  });
  const dasar = `http://127.0.0.1:${server.address().port}`;

  try {
    const dataRespons = await fetch(`${dasar}/data`);
    const daftar = await dataRespons.json();
    daftar.sort((a, b) => a.id - b.id);

    console.log("\n=== 2. Status dan isi ===");
    console.log("  status /data        :", dataRespons.status);
    console.log("  ok /data            :", dataRespons.ok);
    console.log("  isi (diurutkan)     :", daftar.map((x) => `${x.id}:${x.nama}`).join(", "));

    const gagal = await fetch(`${dasar}/gagal`);
    console.log("  status /gagal       :", gagal.status);
    console.log("  ok /gagal           :", gagal.ok);

    const teks = await fetch(`${dasar}/teks`);
    console.log("  teks /teks          :", await teks.text());

    const namaHeader = [...dataRespons.headers.keys()].sort((a, b) => a.localeCompare(b, "id"));
    console.log("  header (diurutkan)  :", namaHeader.join(", "));

    console.log("\n=== 3. POST JSON ===");
    const post = await fetch(`${dasar}/post`, {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ nilai: 7 }),
    });
    const postData = await post.json();
    console.log("  status              :", post.status);
    console.log("  method diterima     :", postData.method);
    console.log("  nilai diterima      :", postData.diterima.nilai);

    console.log("\n=== 4. AbortController ===");
    const pengatur = new AbortController();
    const timer = setTimeout(() => pengatur.abort(), 10);
    let dibatalkan = false;
    try {
      await fetch(`${dasar}/lambat`, { signal: pengatur.signal });
    } catch (err) {
      dibatalkan = err.name === "AbortError";
    } finally {
      clearTimeout(timer);
    }
    console.log("  request dibatalkan  :", dibatalkan);
  } finally {
    const selesaiDitutup = new Promise((resolve, reject) => {
      server.close((err) => (err ? reject(err) : resolve()));
    });
    server.closeIdleConnections?.();
    server.closeAllConnections?.();
    await selesaiDitutup;
    console.log("\n=== Penutupan ===");
    console.log("  server ditutup      : true");
  }
}

await jalankan();

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tambahkan rute `/angka` yang mengembalikan JSON `{ angka: 42 }`,
//               lalu cetak nilainya dengan fetch.
// 2. [Mudah]    Cetak `respons.statusText` untuk setiap request yang sudah ada.
// 3. [Sedang]   Ubah `/gagal` menjadi status 500 dan tunjukkan bahwa `fetch`
//               tetap mengembalikan respons (tidak melempar error).
// 4. [Sedang]   Kirim header `x-trace: abc` dan cetak kembali nilai header
//               tersebut lewat endpoint `/post`.
// 5. [Tantangan] Buat fungsi `fetchDenganBatas(url, ms)` yang membatalkan
//               request setelah `ms` milidetik dan mengembalikan `"timeout"` atau
//               isi respons, lalu uji keduanya.
// =============================================================================
