/*
 * =============================================================================
 * MATERI 30 - BRANDED TYPES: NOMINAL TYPING VIA BRAND
 * =============================================================================
 *
 * PRASYARAT : materi 06 (union & literal), 15 (as & satisfies), 21 (validasi JSON)
 * ESTIMASI  : 45 menit
 * FILE      : 03_lanjutan/30_branded_types.ts
 *
 * PETA BAGIAN:
 *   1. Masalah: dua string tidak selalu bisa ditukar
 *   2. Brand memakai properti unik bertipe `unique symbol`
 *   3. Fabrik validasi: satu-satunya jalan membuat brand
 *   4. Brand untuk string lain & number
 *   5. Batasan brand: murni kompilasi, butuh validasi runtime
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder TypeScript/):
 *   node 03_lanjutan/30_branded_types.ts
 *
 * CATATAN:
 *   TypeScript bersifat struktural: `UserId` dan `Email` yang sama-sama string
 *   akan dianggap cocok. Brand menyisipkan properti "hantu" yang tidak pernah
 *   ada di runtime, supaya pengecek tipe membedakannya. Properti itu dibuat
 *   dengan `declare const ...: unique symbol`, yang dibuang saat stripping.
 *   Ingat: brand BUKAN validasi. Tetap cek nilai di runtime sebelum memakai
 *   fungsi fabrik.
 * =============================================================================
 */

// -----------------------------------------------------------------------------
// 1. Masalah: dua string tidak selalu bisa ditukar
// -----------------------------------------------------------------------------
// Secara struktural, `string` adalah `string`. Tanpa brand, fungsi yang menunggu
// ID pengguna dengan senang hati menerima alamat email, dan sebaliknya.
console.log("=== 1. Masalah tipe struktural ===");

type UserIdMentah = string;
type EmailMentah = string;

const idMentah: UserIdMentah = "42";
const emailMentah: EmailMentah = "42";
console.log(`  id mentah    : ${idMentah}`);
console.log(`  email mentah : ${emailMentah}`);
console.log("  keduanya diterima sebagai string -> bug bisa lolos");

// -----------------------------------------------------------------------------
// 2. Brand dengan properti unik
// -----------------------------------------------------------------------------
// `unique symbol` hanya bisa dibuat sebagai `declare const`. Propertinya tidak
// pernah muncul di objek asli; ia hanya "label" bagi pengecek tipe.
console.log("\n=== 2. Membuat brand ===");

declare const brand: unique symbol;

type Brand<T, N extends string> = T & { readonly [brand]: N };
type UserId = Brand<string, "UserId">;
type Email = Brand<string, "Email">;
type Harga = Brand<number, "Harga">;

console.log("  Brand<T, N>  : T & { readonly [brand]: N }");
console.log("  contoh       : UserId, Email, Harga");
console.log("  di runtime   : brand tidak pernah dibuat (hanya tipe)");

// -----------------------------------------------------------------------------
// 3. Fabrik validasi: satu-satunya jalan membuat brand
// -----------------------------------------------------------------------------
// Kunci keamanan brand: jangan menandai nilai mentah dengan `as` sembarangan. Pakai fungsi
// yang memvalidasi lalu mengembalikan `null` kalau formatnya salah.
console.log("\n=== 3. Fabrik tervalidasi ===");

function buatUserId(nilai: string): UserId | null {
  return /^\d{1,6}$/.test(nilai) ? (nilai as UserId) : null;
}

function buatEmail(nilai: string): Email | null {
  return /^[^\s@]+@[^\s@]+\.[^\s@]+$/.test(nilai) ? (nilai as Email) : null;
}

const input: readonly string[] = ["42", "42@example.com", "abc", "tidak-ada"];

const hasilId = input.map((s) => buatUserId(s));
const hasilEmail = input.map((s) => buatEmail(s));

console.log(`  userId valid : ${hasilId.filter((x) => x !== null).sort().join(", ")}`);
console.log(`  email valid  : ${hasilEmail.filter((x) => x !== null).sort().join(", ")}`);
console.log(`  ditolak      : ${input.filter((s, i) => hasilId[i] === null && hasilEmail[i] === null).sort().join(", ")}`);

// -----------------------------------------------------------------------------
// 4. Brand untuk tipe lain
// -----------------------------------------------------------------------------
// Brand bisa membungkus `number`, `bigint`, atau tipe apa pun, bukan cuma string.
// Di sini `Harga` dipastikan bukan negatif oleh fabriknya.
console.log("\n=== 4. Brand bertipe number ===");

function buatHarga(nilai: number): Harga | null {
  return Number.isFinite(nilai) && nilai >= 0 ? (nilai as Harga) : null;
}

const harga: readonly Harga[] = [15000, 2000, 500]
  .map(buatHarga)
  .filter((x): x is Harga => x !== null);

function total(daftar: readonly Harga[]): number {
  return daftar.reduce((akum, h) => akum + h, 0);
}

console.log(`  harga        : ${[...harga].sort((a, b) => a - b).join(", ")}`);
console.log(`  total        : ${total(harga)}`);
console.log(`  harga negatif: ${buatHarga(-1)}`);

// -----------------------------------------------------------------------------
// 5. Batasan brand
// -----------------------------------------------------------------------------
// Brand tidak menambah properti di runtime, jadi `Object.keys` tetap kosong.
// Ia juga tidak menggantikan validasi: `as UserId` langsung tetap bisa ditulis,
// dan itulah yang harus dihindari dalam kode aplikasi.
console.log("\n=== 5. Batasan & kebiasaan baik ===");

const idAman = buatUserId("7") as UserId;
console.log(`  idAman       : ${idAman}`);
console.log(`  Object.keys  : [${Object.keys(idAman).sort().join(", ")}]`);
console.log("  hindari      : const idPalsu = '7' as UserId (tanpa validasi)");
console.log("  gunakan      : fabrik buatUserId -> null bila format salah");

function alamat(id: UserId, email: Email): string {
  return `#${id} <${email}>`;
}

const user = buatUserId("7");
const surel = buatEmail("budi@example.com");
if (user !== null && surel !== null) {
  console.log(`  alamat       : ${alamat(user, surel)}`);
}
console.log("  tsc menolak  : alamat(surel, user) -> argumen tertukar");

// =============================================================================
// ===== LATIHAN =====
// =============================================================================
// 1. [Mudah]    Buat `type KodePos = Brand<string, "KodePos">` dan fabrik yang
//               hanya menerima lima digit angka, lalu cetak hasilnya.
// 2. [Mudah]    Coba `const x: UserId = "42";` dalam komentar dan jelaskan kenapa
//               `tsc` menolaknya meski nilai di runtime identik.
// 3. [Sedang]   Tambahkan `type Slug = Brand<string, "Slug">` dengan fabrik yang
//               mengubah "Belajar TS" menjadi "belajar-ts", lalu cetak hasilnya.
// 4. [Sedang]   Tulis `function gabung(a: Harga, b: Harga): Harga` yang menjumlah
//               dua harga tervalidasi, lalu uji dengan dua nilai dari `buatHarga`.
// 5. [Tantangan] Buat `type TanggalISO = Brand<string, "TanggalISO">` dengan
//               fabrik yang memakai `Date.parse` dan regex, lalu tunjukkan bahwa
//               `Email` tetap tidak bisa dikirim ke fungsi yang menunggunya.
// =============================================================================
