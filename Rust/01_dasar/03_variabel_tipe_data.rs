// =============================================================================
// MATERI 03 - VARIABEL, MUTABILITAS, DAN TIPE DATA
// =============================================================================
//
// PRASYARAT : materi 01 (hello world)
// ESTIMASI  : 35 menit
// FILE      : 01_dasar/03_variabel_tipe_data.rs
//
// PETA BAGIAN:
//   1. let, mut, dan shadowing
//   2. const dan static
//   3. Tipe data skalar
//   4. Tipe data majemuk: tuple dan array
//   5. Inferensi dan anotasi tipe
//   6. Konversi tipe eksplisit
//   7. Batas nilai integer dan overflow
//   +  Latihan
//
// CARA MENJALANKAN (PowerShell, dari folder Rust/):
//   rustc --edition 2021 01_dasar/03_variabel_tipe_data.rs -o 03_variabel_tipe_data.exe
//   .\03_variabel_tipe_data.exe
//
// CATATAN:
//   Di Rust variabel TIDAK bisa diubah secara default. `let x = 5;` membuat x
//   immutable. Untuk variabel yang bisa diubah, tulis `let mut x = 5;`.
//   Ini berbeda dari Python/JS/Go dan membantu mencegah bug.
// =============================================================================

// -----------------------------------------------------------------------------
// 2 (lanjutan). const dan static
// -----------------------------------------------------------------------------
// const: konstanta compile-time, wajib beranotasi tipe, bisa di scope mana pun.
const MAKS_NILAI: u32 = 100;
const NAMA_APLIKASI: &str = "Belajar Rust";

// static: variabel global dengan alamat tetap selama program hidup.
static JUMLAH_HARI: u8 = 7;

fn main() {
    // -------------------------------------------------------------------------
    // 1. let, mut, dan shadowing
    // -------------------------------------------------------------------------
    println!("=== 1. let, mut, dan shadowing ===");
    let x = 10; // immutable
    println!("x awal        : {x}");
    // x = 11; // ERROR: cannot assign twice to immutable variable

    let mut y = 10; // mutable
    y += 5;
    println!("y setelah +5  : {y}");

    // Shadowing: deklarasi ulang dengan nama sama, boleh beda tipe.
    let angka = "42";
    println!("angka sebagai teks : {angka}");
    let angka: i32 = angka.parse().expect("bukan angka");
    println!("angka sebagai i32  : {angka}");

    let nilai = 5;
    let nilai = nilai * 2;
    let nilai = nilai + 1;
    println!("shadowing berantai : {nilai}");

    // -------------------------------------------------------------------------
    // 2. const dan static
    // -------------------------------------------------------------------------
    println!("\n=== 2. const dan static ===");
    println!("MAKS_NILAI    : {MAKS_NILAI}");
    println!("NAMA_APLIKASI : {NAMA_APLIKASI}");
    println!("JUMLAH_HARI   : {JUMLAH_HARI}");

    // -------------------------------------------------------------------------
    // 3. Tipe data skalar
    // -------------------------------------------------------------------------
    println!("\n=== 3. Tipe data skalar ===");
    // Integer: i8 i16 i32 i64 i128 isize, dan unsigned u8 u16 u32 u64 u128 usize
    let suhu: i32 = -5;
    let umur: u8 = 20; // 0..=255
    let jumlah_penduduk: u64 = 281_000_000;
    println!("i32 : {suhu}, u8 : {umur}, u64 : {jumlah_penduduk}");

    // Float: f32 dan f64 (default f64)
    let pi: f64 = 3.14159;
    let pecahan: f32 = 0.5;
    println!("f64 : {pi}, f32 : {pecahan}");

    // bool
    let aktif: bool = true;
    println!("bool: {aktif} dan {}", !aktif);

    // char: satu karakter Unicode, ditulis dengan kutip tunggal
    let huruf: char = 'A';
    let emoji: char = '🦀';
    println!(
        "char: {huruf} {emoji}, ukuran {} byte",
        std::mem::size_of::<char>()
    );

    // -------------------------------------------------------------------------
    // 4. Tipe data majemuk: tuple dan array
    // -------------------------------------------------------------------------
    println!("\n=== 4. Tuple dan array ===");
    // Tuple: panjang tetap, elemen boleh beda tipe.
    let data: (&str, i32, bool) = ("Budi", 21, true);
    println!("tuple : {:?}", data);
    println!("akses : nama={}, umur={}", data.0, data.1);
    let (nama, umur_budi, lulus) = data; // destructuring
    println!("destructuring: {nama}, {umur_budi}, {lulus}");

    // Array: panjang tetap, semua elemen harus satu tipe.
    let nilai: [i32; 5] = [80, 75, 90, 60, 85];
    println!("array : {:?}", nilai);
    println!(
        "elemen pertama {} dan terakhir {}",
        nilai[0],
        nilai[nilai.len() - 1]
    );
    let nol = [0u8; 4]; // [0, 0, 0, 0]
    println!("array nol: {:?}", nol);

    // -------------------------------------------------------------------------
    // 5. Inferensi dan anotasi tipe
    // -------------------------------------------------------------------------
    println!("\n=== 5. Inferensi dan anotasi tipe ===");
    let terinferensi = 7; // compiler menebak i32
    let eksplisit: i64 = 7;
    println!(
        "default i32={} byte, i64={} byte",
        std::mem::size_of_val(&terinferensi),
        std::mem::size_of_val(&eksplisit)
    );
    // Jika ragu, beri anotasi tipe. Ini juga memperjelas maksud kode.

    // -------------------------------------------------------------------------
    // 6. Konversi tipe eksplisit
    // -------------------------------------------------------------------------
    println!("\n=== 6. Konversi tipe eksplisit ===");
    // Rust tidak mengonversi angka secara implisit (tidak seperti C/JS).
    let a: i32 = 10;
    let b: i64 = a as i64; // aman karena i64 lebih lebar
    println!("i32 -> i64: {b}");
    let c: i32 = 300;
    let d: u8 = c as u8; // memotong bit, hasil 44
    println!("300 as u8 : {d} (terpotong, hati-hati!)");
    let teks = "123";
    let angka_hasil: i32 = teks.parse().unwrap();
    println!("\"123\".parse::<i32>() = {angka_hasil}");
    let angka_ke_teks = angka_hasil.to_string();
    println!("i32 -> String: {angka_ke_teks}");

    // -------------------------------------------------------------------------
    // 7. Batas nilai integer dan overflow
    // -------------------------------------------------------------------------
    println!("\n=== 7. Batas nilai integer ===");
    println!("i8::MIN={} i8::MAX={}", i8::MIN, i8::MAX);
    println!("u8::MAX={} u32::MAX={}", u8::MAX, u32::MAX);
    // Di mode debug, overflow angka akan panic. Di release, wrapping diam-diam.
    let aman = 200u8.checked_add(100);
    println!("200u8.checked_add(100) = {aman:?}");
    let jenuh = 200u8.saturating_add(100);
    println!("200u8.saturating_add(100) = {jenuh}");
    println!("2 pangkat 10 = {}", 2u32.pow(10));

    // CATATAN: gunakan usize untuk indeks array/panjang koleksi.
    // TIPS: biasakan `let` immutable; tambahkan `mut` hanya bila perlu.
}

// =============================================================================
// LATIHAN:
//   1. Buat variabel `mut saldo = 50_000`, tambah 25_000, kurangi 10_000,
//      lalu cetak saldonya.
//   2. Buat shadowing yang mengubah `let kata = "123"` menjadi i32, kalikan 2.
//   3. Simpan data dirimu (nama, umur, tinggi) dalam satu tuple, lalu cetak
//      dengan destructuring.
//   4. Buat array 5 suhu bertipe f64, hitung rata-ratanya dengan perulangan.
//   5. Apa hasil `300i32 as u8`? Lalu bandingkan dengan `300i32.checked_as`?
//      (Petunjuk: checked cast tidak ada di std sebagai method `checked_as`;
//      gunakan `u8::try_from(300i32)` dan tangani Err.)
//   6. Buat const `KECEPATAN_CAHAYA: u64 = 299_792_458` dan cetak dalam km/jam.
// =============================================================================
