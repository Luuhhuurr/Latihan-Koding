/*
 * =============================================================================
 * MATERI 30 - REST TANPA FRAMEWORK
 * =============================================================================
 *
 * PRASYARAT : materi 14, 15, 16
 * ESTIMASI  : 50 menit
 * FILE      : 03_lanjutan/30_rest_tanpa_framework.js
 *
 * PETA BAGIAN:
 *   1. Kenapa tanpa framework
 *   2. Router manual
 *   3. Status code & validasi
 *   4. Uji dengan fetch
 *   5. Menutup server
 *   +  Latihan
 *
 * CARA MENJALANKAN:
 *   node 03_lanjutan/30_rest_tanpa_framework.js
 *
 * CATATAN:
 *   Server memakai 127.0.0.1:0 untuk demo. Semua endpoint diuji dengan fetch,
 *   lalu server ditutup di `finally` agar process keluar dengan exit code 0.
 * =============================================================================
 */

import http from "node:http";

// -----------------------------------------------------------------------------
// 1. Kenapa tanpa framework
// -----------------------------------------------------------------------------
console.log("=== 1. REST tanpa framework ===");
console.log("  node:http sudah cukup untuk router kecil");
console.log("  tidak ada dependency, tapi kita menulis parsing sendiri");

const produk = [
  { kode: "A1", nama: "Pensil", harga: 5000 },
  { kode: "B2", nama: "Buku", harga: 25000 },
];

function json(res, status, data) {
  const isi = JSON.stringify(data);
  res.writeHead(status, {
    "content-type": "application/json; charset=utf-8",
    "content-length": Buffer.byteLength(isi),
  });
  res.end(isi);
}

function bacaBody(req) {
  return new Promise((resolve, reject) => {
    let teks = "";
    req.on("data", (c) => { teks += c.toString(); });
    req.on("end", () => resolve(teks));
    req.on("error", reject);
  });
}

// -----------------------------------------------------------------------------
// 2 & 3. Router, status code, validasi
// -----------------------------------------------------------------------------
async function router(req, res) {
  const url = new URL(req.url ?? "/", "http://127.0.0.1");
  const bagian = url.pathname.split("/").filter(Boolean);

  if (bagian[0] !== "produk") {
    json(res, 404, { error: "route tidak ditemukan" });
    return;
  }

  const kode = bagian[1];

  if (req.method === "GET" && !kode) {
    json(res, 200, [...produk].sort((a, b) => a.kode.localeCompare(b.kode)));
    return;
  }

  if (req.method === "GET" && kode) {
    const hasil = produk.find((p) => p.kode === kode);
    if (!hasil) {
      json(res, 404, { error: "produk tidak ditemukan" });
      return;
    }
    json(res, 200, hasil);
    return;
  }

  if (req.method === "POST" && !kode) {
    const body = JSON.parse((await bacaBody(req)) || "{}");
    if (typeof body.kode !== "string" || typeof body.nama !== "string" ||
        !Number.isFinite(body.harga) || body.harga <= 0) {
      json(res, 400, { error: "kode, nama, dan harga wajib" });
      return;
    }
    if (produk.some((p) => p.kode === body.kode)) {
      json(res, 409, { error: "kode sudah dipakai" });
      return;
    }
    produk.push({ kode: body.kode, nama: body.nama, harga: body.harga });
    json(res, 201, produk[produk.length - 1]);
    return;
  }

  json(res, 405, { error: "metode tidak didukung" });
}

const server = http.createServer((req, res) => {
  router(req, res).catch(() => json(res, 400, { error: "body bukan JSON" }));
});

// -----------------------------------------------------------------------------
// 4 & 5. Uji & tutup
// -----------------------------------------------------------------------------
console.log("\n=== 4. Uji endpoint ===");
await new Promise((resolve) => server.listen(0, "127.0.0.1", resolve));
const { port } = server.address();
const dasar = `http://127.0.0.1:${port}`;

try {
  const daftar = await fetch(`${dasar}/produk`);
  console.log("  GET /produk        :", daftar.status);
  console.log("  isi                :", JSON.stringify(await daftar.json()));

  const satu = await fetch(`${dasar}/produk/A1`);
  console.log("  GET /produk/A1     :", satu.status);

  const baru = await fetch(`${dasar}/produk`, {
    method: "POST",
    headers: { "content-type": "application/json" },
    body: JSON.stringify({ kode: "C3", nama: "Penggaris", harga: 10000 }),
  });
  console.log("  POST valid         :", baru.status);

  const duplikat = await fetch(`${dasar}/produk`, {
    method: "POST",
    headers: { "content-type": "application/json" },
    body: JSON.stringify({ kode: "C3", nama: "Penggaris", harga: 10000 }),
  });
  console.log("  POST duplikat      :", duplikat.status);

  const invalid = await fetch(`${dasar}/produk`, {
    method: "POST",
    headers: { "content-type": "application/json" },
    body: JSON.stringify({ kode: "", nama: "", harga: -1 }),
  });
  console.log("  POST invalid       :", invalid.status);

  const missing = await fetch(`${dasar}/produk/ZZZ`);
  console.log("  GET /produk/ZZZ    :", missing.status);
} finally {
  await new Promise((resolve) => server.close(resolve));
  console.log("\n=== 5. Cleanup ===");
  console.log("  server ditutup:", !server.listening);
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tambah endpoint GET /produk?nama=... untuk pencarian.
// 2. [Mudah]    Ubah 404 menjadi pesan `{ error: "tidak ada" }`.
// 3. [Sedang]   Tambah DELETE /produk/:kode dengan status 204.
// 4. [Sedang]   Tambah PUT /produk/:kode untuk update harga.
// 5. [Tantangan] Terapkan rate limiting sederhana: maksimal 10 request/IP.
// =============================================================================
