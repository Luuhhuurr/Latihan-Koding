// =============================================================================
// MATERI 01 - HELLO WORLD DAN DASAR PROGRAM RUST
// =============================================================================
//
// PRASYARAT : tidak ada (titik awal kurikulum Rust)
// ESTIMASI  : 25 menit
// FILE      : 01_dasar/01_hello_world.rs
//
// PETA BAGIAN:
//   1. Apa itu Rust
//   2. Kompilasi dan menjalankan file
//   3. Komentar
//   4. println!, escape sequence, dan format dasar
//   5. Fungsi pertama
//   +  Latihan
//
// CARA MENJALANKAN (PowerShell, dari folder Rust/):
//   rustc --edition 2021 01_dasar/01_hello_world.rs -o 01_hello_world.exe
//   .\01_hello_world.exe
//
// CATATAN:
//   Rust adalah bahasa compiled. File .rs TIDAK dijalankan langsung seperti
//   Python; ia dikompilasi dulu menjadi executable oleh rustc. Compiler Rust
//   sangat ketat: banyak kesalahan baru ketahuan saat kompilasi, bukan saat
//   program berjalan. Itu fitur, bukan bug.
// =============================================================================

// -----------------------------------------------------------------------------
// 1. Apa itu Rust
// -----------------------------------------------------------------------------
// Setiap program yang bisa dijalankan punya fungsi `main`.
// Kode di dalam main adalah titik mulai program.
fn main() {
    println!("=== 1. Apa itu Rust ===");
    println!("Rust: bahasa compiled, cepat, aman dari data race dan null pointer.");
    println!("Kurikulum ini memakai rustc 1.70+ dengan edition 2021.");

    // -------------------------------------------------------------------------
    // 2. Kompilasi dan menjalankan file
    // -------------------------------------------------------------------------
    println!("\n=== 2. Kompilasi dan menjalankan file ===");
    println!("Langkah: tulis .rs -> rustc -> executable -> jalankan.");
    println!("Perintah: rustc --edition 2021 file.rs -o nama_program");

    // -------------------------------------------------------------------------
    // 3. Komentar
    // -------------------------------------------------------------------------
    println!("\n=== 3. Komentar ===");
    // Ini komentar satu baris: diabaikan compiler.
    /*
       Ini komentar blok: cocok untuk penjelasan beberapa baris.
       Berguna untuk menonaktifkan kode sementara saat debugging.
    */
    println!("Komentar tidak ikut dicetak, tapi dibaca manusia.");

    // -------------------------------------------------------------------------
    // 4. println!, escape sequence, dan format dasar
    // -------------------------------------------------------------------------
    println!("\n=== 4. println! dan format ===");
    let nama = "Rina";
    let umur = 20;
    // println! adalah macro, bukan fungsi biasa. Tanda seru (!) menandakan macro.
    println!("Halo, {}! Umurmu {} tahun.", nama, umur);
    println!("Nama dan umur bisa diulang: {} berumur {}", nama, umur);

    // {} disebut format specifier. Variabel juga bisa ditulis langsung.
    println!("Sapaan langsung: {nama}, {umur}");
    // Escape sequence
    println!("Tab:\tdipisahkan\tdengan\ttab");
    println!("Baris pertama\nBaris kedua setelah \\n");
    println!("Tanda kutip: \" dan backslash: \\");

    // -------------------------------------------------------------------------
    // 5. Fungsi pertama
    // -------------------------------------------------------------------------
    println!("\n=== 5. Fungsi pertama ===");
    println!("{}", sapaan("Budi"));
    println!("{}", sapaan("Siti"));

    // CATATAN: fungsi baru berjalan saat dipanggil, bukan saat didefinisikan.
}

/// Mengembalikan satu kalimat sapaan untuk nama yang diberikan.
fn sapaan(nama: &str) -> String {
    format!("Halo, {nama}! Selamat belajar Rust.")
}

// =============================================================================
// LATIHAN:
//   1. Ubah variabel `nama` menjadi namamu sendiri, lalu jalankan ulang.
//   2. Buat fungsi `perkenalan(nama, umur)` yang mengembalikan satu kalimat,
//      lalu panggil untuk dua orang berbeda.
//   3. Cetak tiga escape sequence berbeda memakai println!.
//   4. Hapus titik koma di akhir salah satu baris `println!`, compile, lalu
//      baca pesan error compiler-nya. Kembalikan titik koma setelahnya.
//   5. Buat fungsi `luas_persegi(sisi: u32) -> u32` dan panggil di main.
// =============================================================================
