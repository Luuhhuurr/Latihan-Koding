// =============================================================================
// MATERI 08 - FUNGSI, PARAMETER, DAN REKURSI
// =============================================================================
//
// PRASYARAT : materi 06 (percabangan) dan 07 (perulangan)
// ESTIMASI  : 35 menit
// FILE      : 01_dasar/08_fungsi.rs
//
// PETA BAGIAN:
//   1. Deklarasi fungsi dan pemanggilan
//   2. Parameter dan anotasi tipe
//   3. Nilai kembali: ekspresi vs statement
//   4. Early return
//   5. Fungsi tanpa nilai kembali ()
//   6. Rekursi
//   7. Fungsi sebagai nilai (function pointer) sekilas
//   +  Latihan
//
// CARA MENJALANKAN (PowerShell, dari folder Rust/):
//   rustc --edition 2021 01_dasar/08_fungsi.rs -o 08_fungsi.exe
//   .\08_fungsi.exe
//
// CATATAN:
//   Badan fungsi Rust terdiri dari statement dan ekspresi. Ekspresi terakhir
//   TANPA titik koma menjadi nilai kembali. `return x;` juga sah, tapi gaya
//   idiomatik Rust lebih suka ekspresi terakhir.
// =============================================================================

// -----------------------------------------------------------------------------
// 1 & 2 (lanjutan). Fungsi di luar main
// -----------------------------------------------------------------------------
// Parameter wajib beranotasi tipe; tipe kembalian ditulis setelah `->`.
// Urutan parameter penting di Rust (tidak ada named argument / default).
fn tambah(a: i32, b: i32) -> i32 {
    a + b // ekspresi terakhir: tidak ada titik koma
}

fn sapa(nama: &str) -> String {
    // format! mengembalikan String baru.
    format!("Halo, {nama}!")
}

// -----------------------------------------------------------------------------
// 4 (lanjutan). Early return
// -----------------------------------------------------------------------------
fn klasifikasi(n: i32) -> &'static str {
    if n < 0 {
        return "negatif"; // keluar lebih awal
    }
    if n == 0 {
        return "nol";
    }
    if n % 2 == 0 {
        return "genap positif";
    }
    "ganjil positif" // ekspresi terakhir
}

// -----------------------------------------------------------------------------
// 6 (lanjutan). Rekursi
// -----------------------------------------------------------------------------
fn faktorial(n: u64) -> u64 {
    if n <= 1 {
        1
    } else {
        n * faktorial(n - 1)
    }
}

fn fibonacci(n: u32) -> u64 {
    match n {
        0 => 0,
        1 => 1,
        _ => fibonacci(n - 1) + fibonacci(n - 2),
    }
}

// Fungsi dengan parameter generik (dibahas di materi 19).
fn terbesar<T: PartialOrd + Copy>(a: T, b: T) -> T {
    if a > b {
        a
    } else {
        b
    }
}

fn main() {
    // -------------------------------------------------------------------------
    // 1. Deklarasi fungsi dan pemanggilan
    // -------------------------------------------------------------------------
    println!("=== 1. Deklarasi & pemanggilan ===");
    // Fungsi bisa dipanggil sebelum didefinisikan; urutan tidak penting.
    let hasil = tambah(3, 4);
    println!("tambah(3, 4) = {hasil}");
    println!("sapa(\"Rina\") = {}", sapa("Rina"));

    // -------------------------------------------------------------------------
    // 2. Parameter dan anotasi tipe
    // -------------------------------------------------------------------------
    println!("\n=== 2. Parameter ===");
    let a = 10;
    let b = 20;
    println!("tambah(a, b) = {}", tambah(a, b));
    // Argumen diteruskan berdasarkan nilai (copy untuk tipe sederhana).
    // `a` dan `b` tetap bisa dipakai setelah pemanggilan karena i32 Copy.

    // -------------------------------------------------------------------------
    // 3. Nilai kembali: ekspresi vs statement
    // -------------------------------------------------------------------------
    println!("\n=== 3. Ekspresi vs statement ===");
    println!("nilai ekspresi blok: {}", {
        let x = 5;
        x * 2 // blok juga ekspresi
    });
    // CATATAN: menambahkan titik koma pada `a + b;` di fungsi tambah akan
    // membuatnya menjadi statement yang mengembalikan (), sehingga compile
    // error tipe tidak cocok. Ini kesalahan pemula paling umum di Rust.

    // -------------------------------------------------------------------------
    // 4. Early return
    // -------------------------------------------------------------------------
    println!("\n=== 4. Early return ===");
    for n in [-3, 0, 8, 7] {
        println!("klasifikasi({n}) = {}", klasifikasi(n));
    }

    // -------------------------------------------------------------------------
    // 5. Fungsi tanpa nilai kembali ()
    // -------------------------------------------------------------------------
    println!("\n=== 5. Fungsi unit ===");
    cetak_garis(30);
    cetak_ulang("Rust", 3);
    cetak_garis(30);
    // Fungsi tanpa `->` mengembalikan tipe unit `()`. Memanggilnya sebagai
    // statement biasa; `let x = cetak_garis(3);` menghasilkan x: ().

    // -------------------------------------------------------------------------
    // 6. Rekursi
    // -------------------------------------------------------------------------
    println!("\n=== 6. Rekursi ===");
    for n in 0..=6 {
        print!("fib({n})={} ", fibonacci(n));
    }
    println!();
    println!("10! = {}", faktorial(10));
    // Peringatan: rekursi fibonacci naif sangat lambat untuk n besar (O(2^n)).
    // Memoization / iterasi dibahas di latihan dan materi iterator.

    // -------------------------------------------------------------------------
    // 7. Fungsi sebagai nilai (function pointer)
    // -------------------------------------------------------------------------
    println!("\n=== 7. Function pointer ===");
    let operasi: fn(i32, i32) -> i32 = tambah;
    println!("lewat function pointer: {}", operasi(7, 8));
    let angka = [3, 9, 2, 7, 5];
    let maks = angka.iter().copied().reduce(|acc, x| terbesar(acc, x));
    println!("nilai terbesar: {maks:?}");
    // Closure (penutupan) yang menangkap variabel dibahas di materi 22.

    // TIPS: jaga fungsi tetap pendek dan satu tanggung jawab. Nama fungsi
    // memakai snake_case; tipe memakai PascalCase.
}

fn cetak_garis(panjang: usize) {
    println!("{}", "-".repeat(panjang));
}

fn cetak_ulang(teks: &str, kali: u32) {
    for _ in 0..kali {
        println!("{teks}");
    }
}

// =============================================================================
// LATIHAN:
//   1. Buat fungsi `luas_persegi_panjang(p: u32, l: u32) -> u32`.
//   2. Buat fungsi `is_prima(n: u32) -> bool` dan cetak bilangan prima
//      sampai 50.
//   3. Buat fungsi `faktorial_iteratif(n: u64) -> u64` tanpa rekursi.
//   4. Buat fungsi `fibonacci_iteratif(n: u32) -> u64` yang O(n).
//   5. Buat fungsi `pangkat(base: i64, exp: u32) -> i64` secara rekursif.
//   6. Buat fungsi `terbesar_dari_slice(data: &[i32]) -> Option<i32>` yang
//      mengembalikan None untuk slice kosong.
//   7. Tulis ulang `klasifikasi` memakai satu ekspresi `if` bersarang atau
//      `match`, tanpa `return` eksplisit.
// =============================================================================
