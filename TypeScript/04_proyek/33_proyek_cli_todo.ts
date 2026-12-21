/*
 * =============================================================================
 * PROYEK 33 - CLI TO-DO LIST
 * =============================================================================
 *
 * PRASYARAT : materi 07, 11, 21, 22, 24
 * ESTIMASI  : 60 menit
 * FILE      : 04_proyek/33_proyek_cli_todo.ts
 *
 * PETA BAGIAN:
 *   1. Model data & validasi
 *   2. Muat/simpan JSON
 *   3. Operasi CRUD
 *   4. Mode demo (tanpa argumen)
 *   5. Mode CLI (dengan argumen)
 *   +  Latihan
 *
 * CARA MENJALANKAN:
 *   node 04_proyek/33_proyek_cli_todo.ts
 *   node 04_proyek/33_proyek_cli_todo.ts tambah "Belajar TypeScript"
 *   node 04_proyek/33_proyek_cli_todo.ts daftar
 *   TODO_FILE=/path/todo.json node 04_proyek/33_proyek_cli_todo.ts daftar
 *
 * CATATAN:
 *   Tanpa argumen program menjalankan demo mandiri di folder sementara dan
 *   membersihkannya di `finally`. Mode CLI memakai path tetap di tmpdir agar
 *   data bertahan antar-pemanggilan, atau env TODO_FILE bila diset.
 * =============================================================================
 */

import { existsSync, readFileSync, unlinkSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";

// -----------------------------------------------------------------------------
// 1. Model data
// -----------------------------------------------------------------------------
type Todo = {
  id: number;
  judul: string;
  selesai: boolean;
};

function validJudul(judul: string): boolean {
  return judul.trim().length > 0;
}

// -----------------------------------------------------------------------------
// 2. Muat / simpan
// -----------------------------------------------------------------------------
function muat(path: string): Todo[] {
  if (!existsSync(path)) return [];
  try {
    const hasil: unknown = JSON.parse(readFileSync(path, "utf8"));
    if (!Array.isArray(hasil)) return [];
    return hasil.filter((x): x is Todo =>
      typeof x === "object" && x !== null &&
      typeof (x as Todo).id === "number" &&
      typeof (x as Todo).judul === "string" &&
      typeof (x as Todo).selesai === "boolean"
    );
  } catch {
    return [];
  }
}

function simpan(path: string, items: Todo[]): void {
  writeFileSync(path, JSON.stringify(items, null, 2), "utf8");
}

// -----------------------------------------------------------------------------
// 3. CRUD
// -----------------------------------------------------------------------------
function tambah(items: Todo[], judul: string): number {
  if (!validJudul(judul)) return -1;
  const id = items.length === 0 ? 1 : Math.max(...items.map((i) => i.id)) + 1;
  items.push({ id, judul: judul.trim(), selesai: false });
  return id;
}

function daftar(items: Todo[]): void {
  if (items.length === 0) {
    console.log("  (belum ada tugas)");
    return;
  }
  [...items].sort((a, b) => a.id - b.id).forEach((t) => {
    console.log(`  ${t.id}. [${t.selesai ? "x" : " "}] ${t.judul}`);
  });
}

function ubahStatus(items: Todo[], id: number, selesai: boolean): boolean {
  const item = items.find((t) => t.id === id);
  if (!item) return false;
  item.selesai = selesai;
  return true;
}

function hapus(items: Todo[], id: number): boolean {
  const index = items.findIndex((t) => t.id === id);
  if (index < 0) return false;
  items.splice(index, 1);
  return true;
}

// -----------------------------------------------------------------------------
// 4. Mode demo
// -----------------------------------------------------------------------------
function demo(): void {
  const path = join(tmpdir(), `ts-todo-demo-${process.pid}.json`);
  console.log("=== Demo CLI To-Do ===");
  try {
    let items: Todo[] = muat(path);
    console.log("=== 1. Tambah ===");
    console.log("  id:", tambah(items, "Belajar TypeScript"));
    console.log("  id:", tambah(items, "Buat REST API"));
    console.log("  judul kosong ditolak:", tambah(items, "   ") === -1);

    console.log("\n=== 2. Daftar ===");
    daftar(items);

    console.log("\n=== 3. Selesai & hapus ===");
    console.log("  selesai id 1:", ubahStatus(items, 1, true));
    console.log("  hapus id 2  :", hapus(items, 2));
    daftar(items);

    console.log("\n=== 4. Simpan & muat ulang ===");
    simpan(path, items);
    const ulang = muat(path);
    console.log(`  jumlah tersimpan: ${ulang.length}`);
    console.log("  valid JSON      :", ulang[0]?.judul === "Belajar TypeScript");
  } finally {
    if (existsSync(path)) unlinkSync(path);
    console.log("\nberkas demo dibersihkan:", !existsSync(path));
  }
}

// -----------------------------------------------------------------------------
// 5. Mode CLI
// -----------------------------------------------------------------------------
function cli(args: string[]): void {
  const path = process.env.TODO_FILE ?? join(tmpdir(), "ts-todo-cli.json");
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
    const ok = perintah === "selesai"
      ? ubahStatus(items, id, true)
      : hapus(items, id);
    if (!ok) {
      console.error(`tugas ${sisa[0] ?? "-"} tidak ditemukan`);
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
// 1. [Mudah]    Tambah perintah `bersihkan` yang mengosongkan semua tugas.
// 2. [Mudah]    Tampilkan jumlah tugas selesai di akhir `daftar`.
// 3. [Sedang]   Tambah_field `prioritas: "rendah" | "tinggi"` dan urutkan
//               daftar berdasarkan prioritas lalu id.
// 4. [Sedang]   Ganti penyimpanan JSON dengan format baris-per-baris agar
//               dua proses bisa menambah tugas bersamaan.
// 5. [Tantangan] Buat versi interaktif dengan `readline` dan perintah teks.
// =============================================================================
