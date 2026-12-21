/*
 * =============================================================================
 * PROYEK 35 - REST API BUKU
 * =============================================================================
 *
 * PRASYARAT : materi 14, 15, 30
 * ESTIMASI  : 60 menit
 * FILE      : 04_proyek/35_proyek_rest_api.js
 *
 * PETA BAGIAN:
 *   1. Data & helper response
 *   2. Router CRUD
 *   3. Demo port 0
 *   4. Server sungguhan
 *   5. Penutupan server
 *   +  Latihan
 *
 * CARA MENJALANKAN:
 *   node 04_proyek/35_proyek_rest_api.js
 *   node 04_proyek/35_proyek_rest_api.js --port 8080
 *
 * CATATAN:
 *   Demo memakai 127.0.0.1:0, menguji endpoint dengan fetch, lalu memanggil
 *   server.close() di finally. Tidak ada server yang tertinggal.
 * =============================================================================
 */

import http from "node:http";

// -----------------------------------------------------------------------------
// 1. Data & helper
// -----------------------------------------------------------------------------
const buku = [
  { id: 1, judul: "Clean Code", penulis: "Robert Martin" },
  { id: 2, judul: "Design Patterns", penulis: "Gamma dkk" },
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
// 2. Router
// -----------------------------------------------------------------------------
async function router(req, res) {
  const url = new URL(req.url ?? "/", "http://127.0.0.1");
  const bagian = url.pathname.split("/").filter(Boolean);

  if (bagian[0] !== "buku") {
    json(res, 404, { error: "route tidak ditemukan" });
    return;
  }

  const id = bagian[1] === undefined ? null : Number(bagian[1]);

  if (req.method === "GET" && id === null) {
    json(res, 200, [...buku].sort((a, b) => a.id - b.id));
    return;
  }

  if (req.method === "GET" && id !== null) {
    const hasil = buku.find((b) => b.id === id);
    if (!hasil) {
      json(res, 404, { error: "buku tidak ditemukan" });
      return;
    }
    json(res, 200, hasil);
    return;
  }

  if (req.method === "POST" && id === null) {
    const body = JSON.parse((await bacaBody(req)) || "{}");
    if (typeof body.judul !== "string" || body.judul.trim() === "" ||
        typeof body.penulis !== "string" || body.penulis.trim() === "") {
      json(res, 400, { error: "judul dan penulis wajib" });
      return;
    }
    const baru = {
      id: buku.length === 0 ? 1 : Math.max(...buku.map((b) => b.id)) + 1,
      judul: body.judul.trim(),
      penulis: body.penulis.trim(),
    };
    buku.push(baru);
    json(res, 201, baru);
    return;
  }

  if (req.method === "DELETE" && id !== null) {
    const i = buku.findIndex((b) => b.id === id);
    if (i < 0) {
      json(res, 404, { error: "buku tidak ditemukan" });
      return;
    }
    buku.splice(i, 1);
    res.writeHead(204);
    res.end();
    return;
  }

  json(res, 405, { error: "metode tidak didukung" });
}

const server = http.createServer((req, res) => {
  router(req, res).catch(() => json(res, 400, { error: "body bukan JSON" }));
});

// -----------------------------------------------------------------------------
// 3. Demo
// -----------------------------------------------------------------------------
async function demo() {
  console.log("=== Demo REST API ===");
  await new Promise((resolve) => server.listen(0, "127.0.0.1", resolve));
  const dasar = `http://127.0.0.1:${server.address().port}`;
  console.log("  port sementara aktif:", server.address().port > 0);

  try {
    const daftar = await fetch(`${dasar}/buku`);
    console.log("  GET /buku            :", daftar.status);

    const satu = await fetch(`${dasar}/buku/1`);
    console.log("  GET /buku/1          :", satu.status);

    const tambah = await fetch(`${dasar}/buku`, {
      method: "POST",
      headers: { "content-type": "application/json" },
      body: JSON.stringify({ judul: "Node.js Deep Dive", penulis: "Sari" }),
    });
    console.log("  POST valid           :", tambah.status);

    const invalid = await fetch(`${dasar}/buku`, {
      method: "POST",
      headers: { "content-type": "application/json" },
      body: JSON.stringify({ judul: "", penulis: "" }),
    });
    console.log("  POST invalid         :", invalid.status);

    const hapus = await fetch(`${dasar}/buku/2`, { method: "DELETE" });
    console.log("  DELETE /buku/2       :", hapus.status);

    const missing = await fetch(`${dasar}/buku/99`);
    console.log("  GET /buku/99         :", missing.status);

    const akhir = await fetch(`${dasar}/buku`);
    const isi = await akhir.json();
    console.log("  sisa buku            :", isi.map((b) => b.judul).sort().join(", "));
  } finally {
    // -------------------------------------------------------------------------
    // 5. Penutupan
    // -------------------------------------------------------------------------
    await new Promise((resolve) => server.close(resolve));
    console.log("  server ditutup       :", !server.listening);
  }
}

// -----------------------------------------------------------------------------
// 4. Server sungguhan
// -----------------------------------------------------------------------------
const args = process.argv.slice(2);
const i = args.indexOf("--port");
if (i >= 0) {
  const port = Number(args[i + 1]);
  if (!Number.isInteger(port) || port < 1 || port > 65535) {
    console.error("--port harus angka 1..65535");
    process.exitCode = 1;
  } else {
    server.listen(port, "127.0.0.1", () => {
      console.log(`REST API siap di http://127.0.0.1:${port}/buku`);
    });
  }
} else {
  demo().catch((error) => {
    console.error("demo gagal:", error);
    process.exitCode = 1;
  });
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tambah endpoint GET /buku?penulis=...
// 2. [Mudah]    Kembalikan pesan error Bahasa Indonesia.
// 3. [Sedang]   Tambah PUT /buku/:id untuk update.
// 4. [Sedang]   Simpan data ke JSON di tmpdir.
// 5. [Tantangan] Tambah batas ukuran body 1 KB dengan status 413.
// =============================================================================
