/*
 * =============================================================================
 * MATERI 19 - ASYNC BERTIPE
 * =============================================================================
 *
 * PRASYARAT : materi 07 (fungsi bertipe) & materi 09 (generics dasar)
 * ESTIMASI  : 45 menit
 * FILE      : 03_lanjutan/19_async_typed.ts
 *
 * PETA BAGIAN:
 *   1. Program async di dalam .ts
 *   2. Promise<T> dan jeda nyata
 *   3. Promise.all dengan tipe
 *   4. Promise.allSettled dengan tipe
 *   5. Mengurutkan hasil agar deterministik
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 03_lanjutan/19_async_typed.ts
 *
 * CATATAN:
 *   Demo ini benar-benar menunggu dengan `setTimeout`, bukan pura-pura.
 *   Karena durasi berbeda-beda, urutan selesai bisa berubah; oleh karena itu
 *   hasil diurutkan berdasarkan `id` sebelum dicetak. `Promise<T>` adalah
 *   tipe generik bawaan yang dibersihkan saat type stripping.
 * =============================================================================
 */

type HasilTugas = {
    id: number;
    label: string;
    ms: number;
};

function tunda(ms: number): Promise<void> {
    return new Promise<void>((resolve) => {
        setTimeout(resolve, ms);
    });
}

async function jalankanTugas(tugas: HasilTugas): Promise<HasilTugas> {
    await tunda(tugas.ms);
    return { id: tugas.id, label: tugas.label, ms: tugas.ms };
}

async function main(): Promise<void> {
    // -------------------------------------------------------------------------
    // 1. Program async di dalam .ts
    // -------------------------------------------------------------------------
    // Karena tidak memakai top-level await, seluruh demo dibungkus fungsi
    // `async`. Node menunggu Promise yang dikembalikan `main()` selesai.
    console.log("=== 1. Program async ===");
    console.log("  semua langkah ada di dalam async function main()");
    console.log("  Node menunggu Promise dari main() hingga selesai");

    // -------------------------------------------------------------------------
    // 2. Promise<T> dan jeda nyata
    // -------------------------------------------------------------------------
    // `Promise<void>` berarti janji yang selesai tanpa nilai. `await`
    // menunggu jeda itu benar-benar berlalu sebelum baris berikutnya jalan.
    console.log("\n=== 2. Promise<T> & jeda nyata ===");
    const satu = await jalankanTugas({ id: 1, label: "unduh", ms: 12 });
    console.log("  selesai setelah 12 ms:", JSON.stringify(satu));

    // -------------------------------------------------------------------------
    // 3. Promise.all dengan tipe
    // -------------------------------------------------------------------------
    // `Promise.all` menjalankan semua tugas bersamaan. Tipe hasilnya adalah
    // array dari tipe setiap anggota, di sini `HasilTugas[]`.
    const daftar: HasilTugas[] = [
        { id: 2, label: "proses", ms: 22 },
        { id: 3, label: "simpan", ms: 8 },
        { id: 1, label: "unduh", ms: 15 },
    ];

    const semuaHasil: HasilTugas[] = await Promise.all(daftar.map(jalankanTugas));
    console.log("\n=== 3. Promise.all bertipe ===");
    console.log("  jumlah hasil          :", semuaHasil.length);
    console.log("  urutan sesuai input   :", semuaHasil.map((h) => h.id).join(","));
    console.log("  label                 :", semuaHasil.map((h) => h.label).join(", "));

    // -------------------------------------------------------------------------
    // 4. Promise.allSettled dengan tipe
    // -------------------------------------------------------------------------
    // Berbeda dengan `Promise.all`, `allSettled` tidak berhenti kalau ada yang
    // gagal. Tiap hasil punya `status: "fulfilled"` atau `"rejected"`.
    const tugasCampuran: HasilTugas[] = [
        { id: 1, label: "oke", ms: 5 },
        { id: 2, label: "gagal", ms: 9 },
        { id: 3, label: "oke", ms: 3 },
    ];

    const hasilSettled = await Promise.allSettled(
        tugasCampuran.map(async (t) => {
            await tunda(t.ms);
            if (t.label === "gagal") {
                throw new Error(`tugas ${t.id} gagal`);
            }
            return t.id;
        })
    );

    const ringkas = hasilSettled
        .map((s, i) => ({
            id: tugasCampuran[i]?.id ?? 0,
            status: s.status === "fulfilled" ? "penuh" : "gagal",
        }))
        .sort((a, b) => a.id - b.id);

    console.log("\n=== 4. Promise.allSettled bertipe ===");
    console.log("  ringkasan:", ringkas.map((r) => `${r.id}:${r.status}`).join(", "));

    // -------------------------------------------------------------------------
    // 5. Mengurutkan hasil agar deterministik
    // -------------------------------------------------------------------------
    // Jeda nyata membuat urutan penyelesaian tidak dijamin. Mengurutkan
    // berdasarkan `id` membuat keluaran selalu sama setiap kali dijalankan.
    const diurutkan = [...semuaHasil].sort((a, b) => a.id - b.id);
    console.log("\n=== 5. Output deterministik ===");
    console.log("  setelah diurutkan:", diurutkan
        .map((h) => `${h.id}:${h.label}`)
        .join(", "));
    console.log("  dijalankan ulang tetap menghasilkan urutan yang sama");
}

main();

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Buat `function tunda(ms: number): Promise<void>` memakai
//               `setTimeout`, lalu panggil dengan `await tunda(5)`.
// 2. [Mudah]    Buat `async function ambilAngka(): Promise<number>` yang
//               mengembalikan 7 setelah jeda 10 ms, lalu cetak hasilnya.
// 3. [Sedang]   Jalankan tiga `ambilAngka()` bersamaan dengan `Promise.all`,
//               lalu cetak jumlah array hasilnya (bukan jumlah nilainya).
// 4. [Sedang]   Ubah salah satu tugas agar melempar Error dan gunakan
//               `Promise.allSettled` untuk tetap mencetak status semua tugas.
// 5. [Tantangan] Buat lima tugas dengan jeda acak tapi tetap (misal 3, 8, 1,
//               6, 4 ms). Kumpulkan lewat `Promise.all`, urutkan berdasarkan
//               `id`, lalu cetak hasilnya sehingga deterministik.
// =============================================================================
