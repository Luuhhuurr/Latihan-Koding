/*
 * =============================================================================
 * PROYEK 33 - CLI TO-DO LIST
 * =============================================================================
 *
 * PRASYARAT : materi 04, 11, 15, 31
 * ESTIMASI  : 60 menit
 * FILE      : 04_proyek/33_proyek_cli_todo.js
 *
 * PETA BAGIAN:
 *   1. Model & validasi
 *   2. Muat/simpan JSON
 *   3. CRUD
 *   4. Mode demo
 *   5. Mode CLI
 *   +  Latihan
 *
 * CARA MENJALANKAN:
 *   node 04_proyek/33_proyek_cli_todo.js
 *   node 04_proyek/33_proyek_cli_todo.js tambah "Belajar Node.js"
 *   TODO_FILE=/path/todo.json node 04_proyek/33_proyek_cli_todo.js daftar
 *
 * CATATAN:
 *   Tanpa argumen program memakai berkas sementara yang dibersihkan di finally.
 *   Mode CLI memakai path tetap di tmpdir, atau env TODO_FILE bila diset.
 * =============================================================================
 */

import { existsSync, readFileSync, unlinkSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";

// -----------------------------------------------------------------------------
// 1. Model
// -----------------------------------------------------------------------------
function validJudul(judul) {
  return typeof judul === "string" && judul.trim().length > 0;
}

// -----------------------------------------------------------------------------
// 2. Muat / simpan
// -----------------------------------------------------------------------------
function muat(path) {
  if (!existsSync(path)) return [];
  try {
    const hasil = JSON.parse(readFileSync(path, "utf8"));
    if (!Array.isArray(hasil)) return [];
    return hasil.filter((t) =>
      t && typeof t.id === "number" &&
      typeof t.judul === "string" && typeof t.selesai === "boolean"
    );
  } catch {
    return [];
  }
}

function simpan(path, items) {
  writeFileSync(path, JSON.stringify(items, null, 2), "utf8");
}

// -----------------------------------------------------------------------------
// 3. CRUD
// -----------------------------------------------------------------------------
function tambah(items, judul) {
  if (!validJudul(judul)) return -1;
  const id = items.length === 0 ? 1 : Math.max(...items.map((t) => t.id)) + 1;
  items.push({ id, judul: judul.trim(), selesai: false });
  return id;
}

function daftar(items) {
  if (items.length === 0) {
    console.log("  (belum ada tugas)");
    return;
  }
  [...items].sort((a, b) => a.id - b.id).forEach((t) => {
    console.log(`  ${t.id}. [${t.selesai ? "x" : " "}] ${t.judul}`);
  });
}

function selesai(items, id) {
  const t = items.find((x) => x.id === id);
  if (!t) return false;
  t.selesai = true;
  return true;
}

function hapus(items, id) {
  const i = items.findIndex((x) => x.id === id);
  if (i < 0) return false;
  items.splice(i, 1);
  return true;
}

// -----------------------------------------------------------------------------
// 4. Demo
// -----------------------------------------------------------------------------
function demo() {
  const path = join(tmpdir(), `todo-demo-${process.pid}.json`);
  console.log("=== Demo CLI To-Do ===");
  try {
    const items = muat(path);
    console.log("=== 1. Tambah ===");
    console.log("  id:", tambah(items, "Belajar Node.js"));
    console.log("  id:", tambah(items, "Buat REST API"));
    console.log("  kosong ditolak:", tambah(items, "   ") === -1);

    console.log("\n=== 2. Daftar ===");
    daftar(items);

    console.log("\n=== 3. Ubah ===");
    console.log("  selesai id 1:", selesai(items, 1));
    console.log("  hapus id 2  :", hapus(items, 2));
    daftar(items);

    console.log("\n=== 4. Simpan & muat ===");
    simpan(path, items);
    const ulang = muat(path);
    console.log(`  tersimpan: ${ulang.length}`);
  } finally {
    if (existsSync(path)) unlinkSync(path);
    console.log("\nberkas dibersihkan:", !existsSync(path));
  }
}

// -----------------------------------------------------------------------------
// 5. CLI
// -----------------------------------------------------------------------------
function cli(args) {
  const path = process.env.TODO_FILE ?? join(tmpdir(), "todo-cli.json");
  const items = muat(path);
  const [perintah, ...sisa] = args;

  if (perintah === "tambah") {
    const judul = sisa.join(" ");
    const id = tambah(items, judul);
    if (id < 0) {
      console.error("judul tidak boleh kosong");
      process.exitCode = 1;
      return;
    }
    simpan(path, items);
    console.log(`ditambah: [${id}] ${judul}`);
  } else if (perintah === "daftar") {
    daftar(items);
  } else if (perintah === "selesai" || perintah === "hapus") {
    const id = Number(sisa[0]);
    const ok = perintah === "selesai" ? selesai(items, id) : hapus(items, id);
    if (!ok) {
      console.error("tugas tidak ditemukan");
      process.exitCode = 1;
      return;
    }
    simpan(path, items);
    console.log(`${perintah}: ${sisa[0]}`);
  } else {
    console.error("perintah: tambah <judul> | daftar | selesai <id> | hapus <id>");
    process.exitCode = 1;
  }
}

const args = process.argv.slice(2);
if (args.length === 0) demo();
else cli(args);

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tambah perintah `bersihkan`.
// 2. [Mudah]    Tampilkan jumlah tugas selesai di akhir `daftar`.
// 3. [Sedang]   Tambah field `prioritas` dan urutkan berdasarkan prioritas.
// 4. [Sedang]   Pakai atomic write (materi 31) untuk penyimpanan.
// 5. [Tantangan] Buat mode interaktif dengan node:readline.
// =============================================================================
