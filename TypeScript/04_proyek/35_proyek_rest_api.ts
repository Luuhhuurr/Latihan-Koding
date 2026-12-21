/*
 * =============================================================================
 * PROYEK 35 - REST API BUKU
 * =============================================================================
 *
 * PRASYARAT : materi 19, 21, 22, 24
 * ESTIMASI  : 60 menit
 * FILE      : 04_proyek/35_proyek_rest_api.ts
 *
 * PETA BAGIAN:
 *   1. Model & penyimpanan
 *   2. Router REST manual
 *   3. Validasi & status code
 *   4. Mode demo dengan port 0
 *   5. Mode server sungguhan
 *   +  Latihan
 *
 * CARA MENJALANKAN:
 *   node 04_proyek/35_proyek_rest_api.ts
 *   node 04_proyek/35_proyek_rest_api.ts --port 8080
 *
 * CATATAN:
 *   Demo memakai 127.0.0.1:0, menguji semua endpoint lewat fetch, lalu
 *   memanggil server.close() di finally. Tidak ada port yang dipakai tetap.
 * =============================================================================
 */

import { createServer, type IncomingMessage, type ServerResponse } from "node:http";
import type { AddressInfo } from "node:net";

// -----------------------------------------------------------------------------
// 1. Model
// -----------------------------------------------------------------------------
type Buku = {
  id: number;
  judul: string;
  penulis: string;
};

const buku: Buku[] = [
  { id: 1, judul: "Clean Code", penulis: "Robert Martin" },
  { id: 2, judul: "Design Patterns", penulis: "Gamma dkk" },
];

function kirim(res: ServerResponse, status: number, data: unknown): void {
  res.writeHead(status, { "content-type": "application/json; charset=utf-8" });
  res.end(JSON.stringify(data));
}

function bacaBody(req: IncomingMessage): Promise<string> {
  return new Promise((resolve, reject) => {
    let teks = "";
    req.on("data", (potongan: Buffer | string) => { teks += potongan.toString(); });
    req.on("end", () => resolve(teks));
    req.on("error", reject);
  });
}

// -----------------------------------------------------------------------------
// 2 & 3. Router, validasi, status code
// -----------------------------------------------------------------------------
async function router(req: IncomingMessage, res: ServerResponse): Promise<void> {
  const url = new URL(req.url ?? "/", "http://127.0.0.1");
  const bagian = url.pathname.split("/").filter(Boolean);

  if (bagian[0] !== "buku") {
    kirim(res, 404, { error: "route tidak ditemukan" });
    return;
  }

  const id = bagian[1] === undefined ? null : Number(bagian[1]);

  if (req.method === "GET" && id === null) {
    kirim(res, 200, [...buku].sort((a, b) => a.id - b.id));
    return;
  }

  if (req.method === "GET" && id !== null) {
    const ditemukan = buku.find((b) => b.id === id);
    if (!ditemukan) {
      kirim(res, 404, { error: "buku tidak ditemukan" });
      return;
    }
    kirim(res, 200, ditemukan);
    return;
  }

  if (req.method === "POST" && id === null) {
    const body: unknown = JSON.parse(await bacaBody(req) || "{}");
    const b = body as Partial<Buku>;
    if (typeof b.judul !== "string" || b.judul.trim() === "" ||
        typeof b.penulis !== "string" || b.penulis.trim() === "") {
      kirim(res, 400, { error: "judul dan penulis wajib" });
      return;
    }
    const baru: Buku = {
      id: buku.length === 0 ? 1 : Math.max(...buku.map((x) => x.id)) + 1,
      judul: b.judul.trim(),
      penulis: b.penulis.trim(),
    };
    buku.push(baru);
    kirim(res, 201, baru);
    return;
  }

  if (req.method === "DELETE" && id !== null) {
    const index = buku.findIndex((b) => b.id === id);
    if (index < 0) {
      kirim(res, 404, { error: "buku tidak ditemukan" });
      return;
    }
    buku.splice(index, 1);
    res.writeHead(204);
    res.end();
    return;
  }

  kirim(res, 405, { error: "metode tidak didukung" });
}

const server = createServer((req, res) => {
  router(req, res).catch(() => kirim(res, 400, { error: "body bukan JSON" }));
});

// -----------------------------------------------------------------------------
// 4. Demo
// -----------------------------------------------------------------------------
async function demo(): Promise<void> {
  console.log("=== Demo REST API ===");
  await new Promise<void>((resolve) => server.listen(0, "127.0.0.1", resolve));
  const alamat = server.address() as AddressInfo;
  const dasar = `http://127.0.0.1:${alamat.port}`;
  console.log("  server aktif di port sementara:", alamat.port > 0);

  try {
    const daftar = await fetch(`${dasar}/buku`);
    console.log("  GET /buku           :", daftar.status);
    console.log("  isi                 :", JSON.stringify(await daftar.json()));

    const satu = await fetch(`${dasar}/buku/1`);
    console.log("  GET /buku/1         :", satu.status);

    const tambah = await fetch(`${dasar}/buku`, {
      method: "POST",
      headers: { "content-type": "application/json" },
      body: JSON.stringify({ judul: "TypeScript Deep Dive", penulis: "Budi" }),
    });
    console.log("  POST /buku (valid)  :", tambah.status);

    const salah = await fetch(`${dasar}/buku`, {
      method: "POST",
      headers: { "content-type": "application/json" },
      body: JSON.stringify({ judul: "", penulis: "" }),
    });
    console.log("  POST /buku (invalid):", salah.status);

    const hapus = await fetch(`${dasar}/buku/2`, { method: "DELETE" });
    console.log("  DELETE /buku/2      :", hapus.status);

    const missing = await fetch(`${dasar}/buku/99`);
    console.log("  GET /buku/99        :", missing.status);

    const akhir = await fetch(`${dasar}/buku`);
    const isiAkhir: Buku[] = await akhir.json();
    console.log("  sisa buku           :", isiAkhir.map((b) => b.judul).sort().join(", "));
  } finally {
    await new Promise<void>((resolve, reject) => {
      server.close((err) => err ? reject(err) : resolve());
    });
    console.log("  server ditutup      :", !server.listening);
  }
}

// -----------------------------------------------------------------------------
// 5. Server sungguhan
// -----------------------------------------------------------------------------
function jalankanServer(port: number): void {
  server.listen(port, "127.0.0.1", () => {
    console.log(`REST API siap di http://127.0.0.1:${port}/buku`);
    console.log("Tekan Ctrl+C untuk menghentikan.");
  });
}

const args = process.argv.slice(2);
const indeks = args.indexOf("--port");
if (indeks >= 0) {
  const port = Number(args[indeks + 1]);
  if (!Number.isInteger(port) || port < 1 || port > 65535) {
    console.error("--port harus angka 1..65535");
    process.exitCode = 1;
  } else {
    jalankanServer(port);
  }
} else {
  demo().catch((error: unknown) => {
    console.error("demo gagal:", error);
    process.exitCode = 1;
  });
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tambah endpoint GET /buku?penulis=... untuk filter.
// 2. [Mudah]    Kembalikan field `error` dengan pesan Bahasa Indonesia.
// 3. [Sedang]   Tambah PUT /buku/:id untuk mengubah judul/penulis.
// 4. [Sedang]   Simpan data ke JSON di tmpdir agar bertahan antar-request.
// 5. [Tantangan] Tambah validasi payload maksimal 1 KB dan status 413.
// =============================================================================
