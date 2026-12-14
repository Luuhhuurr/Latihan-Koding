/**
 * app.js - contoh pemakaian ES module untuk materi 19.
 *
 * Berkas ini mengimpor fungsi dari helper.js, lalu menulis hasilnya ke
 * halaman. Tidak ada callback yang disalin ke mana-mana: semua pekerjaan
 * selesai di dalam modul ini.
 */

import {
  formatTanggal,
  formatAngka,
  potongTeks,
  lamaBaca,
  inisial
} from "./helper.js";

/* ------------------------------------------------------------------
   Bagian 1: memakai named export secara langsung
   ------------------------------------------------------------------ */
function bagianSatuan() {
  const container = document.getElementById("modul-bagian-1");
  const baris = [
    `formatTanggal("2026-01-12")  -> ${formatTanggal("2026-01-12")}`,
    `formatAngka(1250000)        -> ${formatAngka(1250000)}`,
    `formatAngka(1234.5, 2)      -> ${formatAngka(1234.5, 2)}`,
    `potongTeks(teks, 40)        -> ${potongTeks("Materi ini membahas modul ES beserta cara mengimpornya ke dalam halaman web.", 40)}`,
    `lamaBaca(teks)              -> ${lamaBaca("Materi ini membahas modul ES beserta cara mengimpornya ke dalam halaman web.")} menit`,
    `inisial("Rina Andayani")    -> ${inisial("Rina Andayani")}`
  ];

  container.textContent = baris.join("\n");
}

/* ------------------------------------------------------------------
   Bagian 2: memuat modul secara aktif
   ------------------------------------------------------------------ */
async function bagianModul() {
  const container = document.getElementById("modul-bagian-2");
  container.textContent = "Memuat data artikel dari modul/data-artikel.json...";

  try {
    const respons = await fetch("./modul/data-artikel.json");

    if (!respons.ok) {
      throw new Error("Server menjawab status " + respons.status);
    }

    const artikel = await respons.json();
    container.textContent = "";

    const judul = document.getElementById("modul-judul-daftar");
    judul.textContent = "Daftar artikel dari berkas JSON";

    const daftar = document.getElementById("modul-daftar-artikel");
    daftar.innerHTML = "";

    artikel.forEach(function (item) {
      const li = document.createElement("li");

      const h4 = document.createElement("h4");
      h4.textContent = item.judul;

      const meta = document.createElement("p");
      meta.textContent =
        `${item.kategori} · ${formatTanggal(item.tanggal)} · ` +
        `${lamaBaca(item.isi)} menit baca`;

      const ringkas = document.createElement("p");
      ringkas.textContent = potongTeks(item.ringkas, 60);

      li.appendChild(h4);
      li.appendChild(meta);
      li.appendChild(ringkas);
      daftar.appendChild(li);
    });

    container.textContent =
      `Berhasil memuat ${artikel.length} artikel melalui fetch di dalam modul.`;
  } catch (error) {
    container.textContent =
      "Gagal memuat berkas JSON: " + error.message +
      ". Jalankan server statis dari folder kurikulum, " +
      "misalnya python -m http.server 8000, lalu buka lewat http://localhost:8000.";
  }
}

/* ------------------------------------------------------------------
   Bagian 3: modul selalu punya lingkup sendiri
   ------------------------------------------------------------------ */
function bagianLingkup() {
  const container = document.getElementById("modul-bagian-3");
  container.textContent = [
    "Nama helper di dalam modul : " + typeof formatTanggal,
    "Fungsi yang diekspor       : formatTanggal, formatAngka, potongTeks, lamaBaca, inisial",
    "Semua variabel di atas      : berada di lingkup modul, tidak bocor ke halaman",
    "Objek window                : " + Object.keys(window).filter(function (nama) {
      return nama === "formatTanggal";
    }).length + " kemunculan 'formatTanggal' sebagai properti global"
  ].join("\n");
}

/* ------------------------------------------------------------------
   Jalankan semua bagian setelah halaman siap
   ------------------------------------------------------------------ */
document.addEventListener("DOMContentLoaded", function () {
  bagianSatuan();
  bagianModul();
  bagianLingkup();
});
