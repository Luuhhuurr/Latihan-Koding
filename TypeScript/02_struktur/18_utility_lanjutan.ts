/*
 * =============================================================================
 * MATERI 18 - UTILITY TYPES LANJUTAN
 * =============================================================================
 *
 * PRASYARAT : materi 10 (utility dasar) & materi 17 (conditional types)
 * ESTIMASI  : 45 menit
 * FILE      : 02_struktur/18_utility_lanjutan.ts
 *
 * PETA BAGIAN:
 *   1. Exclude & Extract
 *   2. NonNullable
 *   3. Awaited
 *   4. Parameters & ReturnType
 *   5. Menggabungkan semuanya
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 02_struktur/18_utility_lanjutan.ts
 *
 * CATATAN:
 *   Utility types ini dibangun dari conditional types & mapped types yang
 *   sudah dipelajari. Hasilnya hanya tipe, jadi tiap bagian disertai padanan
 *   runtime agar bisa dilihat di konsol. Semua tipe dihapus saat dijalankan.
 * =============================================================================
 */

async function main(): Promise<void> {
    // -------------------------------------------------------------------------
    // 1. Exclude & Extract
    // -------------------------------------------------------------------------
    // `Exclude<T, U>` membuang anggota union T yang bisa ditugaskan ke U.
    // `Extract<T, U>` mengambil hanya anggota yang COCOK dengan U.
    type Warna = "merah" | "biru" | "hijau";
    type TanpaMerah = Exclude<Warna, "merah">;             // "biru" | "hijau"
    type MerahBiru = Extract<Warna, "merah" | "biru">;     // "merah" | "biru"

    console.log("=== 1. Exclude & Extract ===");
    console.log("  Exclude<Warna, 'merah'>       = 'biru' | 'hijau'");
    console.log("  Extract<Warna, 'merah'|'biru'> = 'merah' | 'biru'");
    const daftarWarna: Warna[] = ["merah", "biru", "hijau"];
    console.log("  runtime exclude :", daftarWarna.filter((w) => w !== "merah").join(", "));
    console.log("  runtime extract :", daftarWarna
        .filter((w): w is "merah" | "biru" => w === "merah" || w === "biru")
        .join(", "));

    // -------------------------------------------------------------------------
    // 2. NonNullable
    // -------------------------------------------------------------------------
    // `NonNullable<T>` membuang `null` dan `undefined` dari sebuah union.
    // Di runtime kita lakukan hal yang sama dengan filter + type predicate.
    type BisaKosong = string | null | undefined;
    type PastiAda = NonNullable<BisaKosong>; // string

    console.log("\n=== 2. NonNullable ===");
    console.log("  NonNullable<string | null | undefined> = string");
    const data: BisaKosong[] = ["a", null, "b", undefined, "c"];
    const bersih = data.filter((x): x is string => x !== null && x !== undefined);
    console.log("  hasil filter    :", bersih.join(", "));

    // -------------------------------------------------------------------------
    // 3. Awaited
    // -------------------------------------------------------------------------
    // `Awaited<T>` mengupas Promise bertingkat sampai ke tipe akhirnya.
    type HasilAsync = Awaited<Promise<number>>; // number

    console.log("\n=== 3. Awaited ===");
    console.log("  Awaited<Promise<number>> = number");
    const angka = await Promise.resolve(21);
    console.log("  nilai await    :", angka, `(${typeof angka})`);

    // -------------------------------------------------------------------------
    // 4. Parameters & ReturnType
    // -------------------------------------------------------------------------
    // Keduanya membaca tipe dari sebuah fungsi: tuple argumen dan tipe hasil.
    function sapa(nama: string, sopan: boolean): string {
        return sopan ? `Halo, ${nama}` : `Hai, ${nama}`;
    }

    type ArgumenSapa = Parameters<typeof sapa>; // [nama: string, sopan: boolean]
    type HasilSapa = ReturnType<typeof sapa>;   // string

    console.log("\n=== 4. Parameters & ReturnType ===");
    console.log("  Parameters<typeof sapa> = [string, boolean]");
    console.log("  ReturnType<typeof sapa> = string");
    console.log("  contoh          :", sapa("Budi", true));
    const args: ArgumenSapa = ["Sari", false];
    console.log("  lewat tuple     :", sapa(...args));

    // -------------------------------------------------------------------------
    // 5. Menggabungkan semuanya
    // -------------------------------------------------------------------------
    // Tipe nyata sering merupakan gabungan beberapa utility di atas.
    type Pilihan = Exclude<Warna, "hijau">;

    async function ambil(nama: string): Promise<string> {
        return await Promise.resolve(`item-${nama}`);
    }

    console.log("\n=== 5. Gabungan ===");
    const hasil = await ambil("merah");
    console.log("  Awaited<ReturnType<typeof ambil>> = string");
    console.log("  nilai           :", hasil);
    console.log("  pilihan         :", JSON.stringify(["merah", "biru"] as Pilihan[]));
}

main();

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Buat `type Huruf = "a" | "b" | "c"`, lalu tulis hasil dari
//               `Exclude<Huruf, "a">` dan `Extract<Huruf, "b">` di komentar.
// 2. [Mudah]    Buat array berisi string, null, dan undefined; saring dengan
//               type predicate lalu cetak hasilnya.
// 3. [Sedang]   Tulis `type Bersih<T> = NonNullable<Exclude<T, false>>` dan
//               terapkan pada `string | null | undefined | false`. Jelaskan
//               urutan pengupasannya.
// 4. [Sedang]   Buat fungsi `function jumlah(a: number, b: number): number`,
//               lalu gunakan `Parameters` dan `ReturnType`-nya untuk membuat
//               tuple argumen baru dan memanggil fungsi tersebut.
// 5. [Tantangan] Gabungkan `Awaited`, `ReturnType`, dan `Exclude`: buat fungsi
//               async yang mengembalikan `Promise<"oke" | "gagal">`, lalu
//               turunkan tipe `type Sukses = Exclude<Awaited<ReturnType<typeof f>>, "gagal">`
//               dan buat fungsi runtime yang hanya mengembalikan "oke".
// =============================================================================
