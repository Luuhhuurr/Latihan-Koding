/*
 * =============================================================================
 * PROYEK 34 - SISTEM INVENTORI
 * =============================================================================
 *
 * PRASYARAT : materi 11, 16, 31
 * ESTIMASI  : 60 menit
 * FILE      : 04_proyek/34_proyek_inventori.js
 *
 * PETA BAGIAN:
 *   1. Validasi
 *   2. Penyimpanan
 *   3. Transaksi stok
 *   4. Laporan
 *   5. Demo & CLI
 *   +  Latihan
 *
 * CARA MENJALANKAN:
 *   node 04_proyek/34_proyek_inventori.js
 *   INVENTORI_FILE=/path/inv.json node 04_proyek/34_proyek_inventori.js laporan
 *
 * CATATAN:
 *   Semua output diurutkan agar deterministik. Demo memakai folder sementara
 *   dan membersihkannya di finally.
 * =============================================================================
 */

import { existsSync, readFileSync, unlinkSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";

// -----------------------------------------------------------------------------
// 1. Validasi
// -----------------------------------------------------------------------------
function validBarang(b) {
  if (!b.kode || !b.nama || b.kode.trim() === "" || b.nama.trim() === "") return "kode/nama kosong";
  if (!Number.isFinite(b.harga) || b.harga <= 0) return "harga harus > 0";
  if (!Number.isInteger(b.stok) || b.stok < 0) return "stok harus >= 0";
  return null;
}

// -----------------------------------------------------------------------------
// 2. Penyimpanan
// -----------------------------------------------------------------------------
function muat(path) {
  if (!existsSync(path)) return [];
  try {
    const hasil = JSON.parse(readFileSync(path, "utf8"));
    if (!Array.isArray(hasil)) return [];
    return hasil.filter((b) => b && typeof b.kode === "string" &&
      typeof b.nama === "string" && typeof b.harga === "number" &&
      typeof b.stok === "number");
  } catch {
    return [];
  }
}

function simpan(path, items) {
  writeFileSync(path, JSON.stringify(items, null, 2), "utf8");
}

function cari(items, kode) {
  return items.find((b) => b.kode === kode);
}

// -----------------------------------------------------------------------------
// 3. Transaksi
// -----------------------------------------------------------------------------
function tambahBarang(items, barang) {
  const error = validBarang(barang);
  if (error) {
    console.log(`  ditolak: ${error}`);
    return false;
  }
  if (cari(items, barang.kode)) {
    console.log("  ditolak: kode sudah ada");
    return false;
  }
  items.push({ ...barang, kode: barang.kode.trim(), nama: barang.nama.trim() });
  return true;
}

function ubahStok(items, kode, delta) {
  const barang = cari(items, kode);
  if (!barang || !Number.isInteger(delta)) return false;
  const baru = barang.stok + delta;
  if (baru < 0) return false;
  barang.stok = baru;
  return true;
}

// -----------------------------------------------------------------------------
// 4. Laporan
// -----------------------------------------------------------------------------
function daftar(items) {
  if (items.length === 0) {
    console.log("  (inventori kosong)");
    return;
  }
  [...items].sort((a, b) => a.kode.localeCompare(b.kode)).forEach((b) => {
    console.log(`  ${b.kode} | ${b.nama.padEnd(10)} | Rp ${b.harga} | stok ${b.stok}`);
  });
}

function laporan(items) {
  const totalNilai = items.reduce((n, b) => n + b.harga * b.stok, 0);
  const totalStok = items.reduce((n, b) => n + b.stok, 0);
  console.log(`  total jenis: ${items.length}`);
  console.log(`  total stok : ${totalStok}`);
  console.log(`  total nilai: Rp ${totalNilai}`);
  console.log("  per barang (terurut):");
  [...items]
    .sort((a, b) => b.harga * b.stok - a.harga * a.stok || a.kode.localeCompare(b.kode))
    .forEach((b) => console.log(`    ${b.kode}: ${b.harga * b.stok}`));
}

// -----------------------------------------------------------------------------
// 5. Demo & CLI
// -----------------------------------------------------------------------------
function demo() {
  const path = join(tmpdir(), `inventori-demo-${process.pid}.json`);
  console.log("=== Demo Inventori ===");
  try {
    const items = muat(path);
    console.log("=== 1. Tambah & validasi ===");
    console.log("  P01:", tambahBarang(items, { kode: "P01", nama: "Oli", harga: 45000, stok: 12 }));
    console.log("  B01:", tambahBarang(items, { kode: "B01", nama: "Ban", harga: 250000, stok: 4 }));
    console.log("  harga 0:", tambahBarang(items, { kode: "X01", nama: "Gratis", harga: 0, stok: 1 }));
    console.log("  duplikat:", tambahBarang(items, { kode: "P01", nama: "Oli 2", harga: 45000, stok: 1 }));

    console.log("\n=== 2. Stok ===");
    console.log("  tambah 3 :", ubahStok(items, "P01", 3));
    console.log("  kurang 99:", ubahStok(items, "P01", -99));

    console.log("\n=== 3. Daftar ===");
    daftar(items);

    console.log("\n=== 4. Laporan ===");
    laporan(items);

    console.log("\n=== 5. Round-trip ===");
    simpan(path, items);
    const ulang = muat(path);
    console.log(`  tersimpan: ${ulang.length} barang`);
  } finally {
    if (existsSync(path)) unlinkSync(path);
    console.log("\nberkas dibersihkan:", !existsSync(path));
  }
}

function cli(args) {
  const path = process.env.INVENTORI_FILE ?? join(tmpdir(), "inventori-cli.json");
  const items = muat(path);
  const [perintah, ...sisa] = args;

  if (perintah === "tambah") {
    const ok = tambahBarang(items, {
      kode: sisa[0] ?? "", nama: sisa[1] ?? "",
      harga: Number(sisa[2]), stok: Number(sisa[3]),
    });
    if (ok) simpan(path, items);
    else process.exitCode = 1;
  } else if (perintah === "stok") {
    const ok = ubahStok(items, sisa[0] ?? "", Number(sisa[1]));
    if (!ok) {
      console.error("kode tidak ditemukan atau stok minus");
      process.exitCode = 1;
    } else simpan(path, items);
  } else if (perintah === "daftar") {
    daftar(items);
  } else if (perintah === "laporan") {
    laporan(items);
  } else {
    console.error("perintah: tambah <kode> <nama> <harga> <stok> | stok <kode> <delta> | daftar | laporan");
    process.exitCode = 1;
  }
}

const args = process.argv.slice(2);
if (args.length === 0) demo();
else cli(args);

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tambah perintah `hapus <kode>`.
// 2. [Mudah]    Tandai barang dengan stok < 5 sebagai "restock".
// 3. [Sedang]   Tambah validasi panjang nama maksimal 30 karakter.
// 4. [Sedang]   Ekstrak fungsi `nilaiInventori()` untuk dipakai ulang.
// 5. [Tantangan] Simpan riwayat transaksi dan tampilkan 5 terakhir.
// =============================================================================
