/*
 * =============================================================================
 * MATERI 24 - NET SOCKET
 * =============================================================================
 *
 * PRASYARAT : materi 14 (HTTP server)
 * ESTIMASI  : 40 menit
 * FILE      : 03_lanjutan/24_net_socket.js
 *
 * PETA BAGIAN:
 *   1. TCP vs HTTP
 *   2. Membuat echo server di port 0
 *   3. Client node:net
 *   4. Menutup koneksi & server
 *   5. Catatan production
 *   +  Latihan
 *
 * CARA MENJALANKAN:
 *   node 03_lanjutan/24_net_socket.js
 *
 * CATATAN:
 *   Server bind ke 127.0.0.1:0 sehingga tidak bentrok dengan port lain.
 *   Semua socket ditutup sebelum program selesai — tidak ada proses menggantung.
 * =============================================================================
 */

import net from "node:net";

// -----------------------------------------------------------------------------
// 1. TCP vs HTTP
// -----------------------------------------------------------------------------
console.log("=== 1. TCP vs HTTP ===");
console.log("  TCP : stream byte mentah, tanpa header & metode");
console.log("  HTTP: protokol di atas TCP dengan request/response");

// -----------------------------------------------------------------------------
// 2. Echo server
// -----------------------------------------------------------------------------
console.log("\n=== 2. Echo server ===");
const klienSockets = new Set();
const server = net.createServer((socket) => {
  klienSockets.add(socket);
  socket.on("data", (potongan) => {
    socket.write(`gema:${potongan.toString().trim()}\n`);
    socket.end();
  });
  socket.on("error", () => klienSockets.delete(socket));
  socket.on("close", () => klienSockets.delete(socket));
});

await new Promise((resolve, reject) => {
  server.once("error", reject);
  server.listen(0, "127.0.0.1", resolve);
});

const alamat = server.address();
console.log("  mendengar di port sementara:", alamat.port > 0);

// -----------------------------------------------------------------------------
// 3. Client
// -----------------------------------------------------------------------------
console.log("\n=== 3. Client ===");
function kirimPesan(port, pesan) {
  return new Promise((resolve, reject) => {
    const klien = net.createConnection({ host: "127.0.0.1", port }, () => {
      klien.write(pesan);
    });
    let jawaban = "";
    klien.on("data", (potongan) => { jawaban += potongan.toString(); });
    klien.on("end", () => resolve(jawaban.trim()));
    klien.on("error", reject);
  });
}

try {
  for (const pesan of ["halo", "dunia"]) {
    const jawaban = await kirimPesan(alamat.port, pesan);
    console.log(`  kirim '${pesan}' -> terima '${jawaban}'`);
  }
} finally {
  // ---------------------------------------------------------------------------
  // 4. Cleanup
  // ---------------------------------------------------------------------------
  for (const socket of klienSockets) socket.destroy();
  await new Promise((resolve) => server.close(resolve));
  console.log("\n=== 4. Cleanup ===");
  console.log("  server ditutup:", !server.listening);
}

// -----------------------------------------------------------------------------
// 5. Catatan
// -----------------------------------------------------------------------------
console.log("\n=== 5. Catatan ===");
console.log("  gunakan framing (panjang + payload) untuk pesan lebih dari satu paket");
console.log("  selalu tangani event 'error' agar process tidak crash");

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Kirim tiga pesan berbeda dan cetak semua jawabannya.
// 2. [Mudah]    Ubah prefix `gema:` menjadi `ECHO:`.
// 3. [Sedang]   Tambah perintah `KELUAR` yang menutup koneksi dari server.
// 4. [Sedang]   Batasi satu koneksi per client dan tolak sisanya.
// 5. [Tantangan] Buat framing sederhana: 4 byte panjang + isi, lalu kirim
//               pesan yang lebih panjang dari satu chunk TCP.
// =============================================================================
