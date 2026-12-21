/*
 * =============================================================================
 * MATERI 16 - MAPPED TYPES
 * =============================================================================
 *
 * PRASYARAT : materi 04 (type & interface) & materi 10 (utility dasar)
 * ESTIMASI  : 45 menit
 * FILE      : 02_struktur/16_mapped_types.ts
 *
 * PETA BAGIAN:
 *   1. Mapped type dasar
 *   2. `-?` menghapus sifat optional
 *   3. `+readonly` dan `-readonly`
 *   4. Key remapping dengan `as`
 *   5. Membayangkan hasilnya di runtime
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 02_struktur/16_mapped_types.ts
 *
 * CATATAN:
 *   Mapped type adalah "perulangan" di level tipe: `[K in keyof T]` mengunjungi
 *   setiap kunci. Semua itu dihapus saat type stripping, jadi demo di bawah
 *   memakai objek nyata untuk menunjukkan bentuk hasilnya. Modifier `-?`,
 *   `+readonly`, `-readonly`, dan `as` semuanya erasable.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. Mapped type dasar
// -----------------------------------------------------------------------------
// Pola `[K in keyof T]` membuat tipe baru dengan kunci yang sama, tetapi nilai
// setiap kuinya didefinisikan ulang. Di sini semua nilai diubah jadi boolean.
type Fitur = {
    debug: string;
    suara: string;
    online: string;
};

type StatusFitur<T> = {
    [K in keyof T]: boolean;
};

type Status = StatusFitur<Fitur>;

console.log("=== 1. Mapped type dasar ===");
console.log("  Status = { debug: boolean; suara: boolean; online: boolean }");
const status: Status = { debug: true, suara: false, online: true };
console.log("  contoh :", JSON.stringify(status));

// -----------------------------------------------------------------------------
// 2. `-?` menghapus sifat optional
// -----------------------------------------------------------------------------
// Tanda `-?` membuang modifier optional. Perlu diingat: tipe nilainya tetap
// bisa memuat `undefined` kalau memang begitu adanya di tipe asal.
type Pengaturan = {
    host?: string;
    port?: number;
};

type Wajib<T> = {
    [K in keyof T]-?: T[K];
};

type PengaturanWajib = Wajib<Pengaturan>;

console.log("\n=== 2. Modifier -? ===");
console.log("  PengaturanWajib.host: string | undefined (kini wajib ada)");
const lengkap: PengaturanWajib = { host: "localhost", port: 8080 };
console.log("  contoh :", JSON.stringify(lengkap));

// -----------------------------------------------------------------------------
// 3. `+readonly` dan `-readonly`
// -----------------------------------------------------------------------------
// `+readonly` menambah sifat readonly pada semua kunci, `-readonly`
// menghapusnya. Keduanya tidak mengubah objek saat runtime.
type Beku<T> = {
    +readonly [K in keyof T]: T[K];
};

type Bebas<T> = {
    -readonly [K in keyof T]: T[K];
};

type TitikSumber = {
    readonly x: number;
    readonly y: number;
};

type TitikBebas = Bebas<TitikSumber>;
type TitikBeku = Beku<TitikBebas>;

console.log("\n=== 3. Modifier readonly ===");
const titik: TitikBeku = { x: 3, y: 4 };
console.log("  titik  :", JSON.stringify(titik));
console.log("  '+readonly' menambah, '-readonly' menghapus (efeknya di `tsc`)");

// -----------------------------------------------------------------------------
// 4. Key remapping dengan `as`
// -----------------------------------------------------------------------------
// Setelah `as` kita boleh mengganti nama kunci. `Capitalize` mengubah huruf
// pertama, sehingga `klik` menjadi `Klik` lalu digabung jadi `onKlik`.
type EventDasar = {
    klik: string;
    change: string;
};

type Handler<T> = {
    [K in keyof T as `on${Capitalize<string & K>}`]: T[K];
};

type EventHandler = Handler<EventDasar>;

console.log("\n=== 4. Key remapping (as) ===");
console.log("  kunci baru: onKlik, onChange");
const handler: EventHandler = { onKlik: "klik", onChange: "ubah" };
console.log("  contoh    :", JSON.stringify(handler));

// -----------------------------------------------------------------------------
// 5. Membayangkan hasilnya di runtime
// -----------------------------------------------------------------------------
// Mapped type tidak menghasilkan kode. Untuk melihat "bentuk" hasilnya di
// konsol, kita tiru dengan Object.fromEntries dan data contoh yang tetap.
function jadikanStatus(kunci: string[]): Record<string, boolean> {
    return Object.fromEntries(
        kunci.map((k): [string, boolean] => [k, k !== "suara"])
    );
}

console.log("\n=== 5. Bentuk di runtime ===");
const kunciFitur = Object.keys({ debug: 1, suara: 1, online: 1 });
console.log("  status:", JSON.stringify(jadikanStatus(kunciFitur.sort())));

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Buat `type Flip<T> = { [K in keyof T]: string }`, terapkan pada
//               `{ a: number; b: boolean }`, lalu buat satu objek contohnya.
// 2. [Mudah]    Buat `type Opsional<T> = { [K in keyof T]?: T[K] }` dan cetak
//               objek yang hanya mengisi sebagian field.
// 3. [Sedang]   Gabungkan `-?` dan `readonly` dalam satu mapped type bernama
//               `Kaku<T>`, lalu jelaskan apa yang berubah dibanding tipe asal.
// 4. [Sedang]   Buat `type Prefix<T> = { [K in keyof T as `field_${string & K}`]: T[K] }`
//               dan terapkan pada tipe dengan tiga kunci; cetak objek hasilnya.
// 5. [Tantangan] Tulis `type PilihTipe<T, U> = { [K in keyof T as T[K] extends U ? K : never]: T[K] }`
//               lalu pakai untuk mengambil hanya field bertipe `number` dari
//               sebuah objek contoh. Cetak objek hasilnya.
// =============================================================================
