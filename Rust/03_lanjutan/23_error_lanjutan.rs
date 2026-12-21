// =============================================================================
// MATERI 23 - ERROR LANJUTAN
// =============================================================================
//
// PRASYARAT : materi 14 (Option & Result), 26 (file I/O) — konsep dasar saja
// ESTIMASI  : 50 menit
// FILE      : 03_lanjutan/23_error_lanjutan.rs
//
// PETA BAGIAN:
//   1. Error buatan sendiri: enum + Display + Error
//   2. Operator `?` dan konversi otomatis lewat From
//   3. map_err: mengganti tipe error dengan konteks
//   4. Box<dyn Error>: satu tipe untuk banyak sumber error
//   5. source(): merangkai error berlapis
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 03_lanjutan/23_error_lanjutan.rs -o 23_error_lanjutan
//   .\23_error_lanjutan
//
// CATATAN:
//   `?` hanya bekerja jika error bisa dikonversi ke tipe error fungsi saat ini.
//   Implementasi `From<E> for AppError` membuat konversi itu otomatis. Pakai
//   `Box<dyn Error>` untuk prototipe/server kecil; untuk library, enum error
//   konkret lebih baik karena pemanggil bisa mencocokkan tiap variannya.
//   Demo memakai folder sementara dan membersihkannya di akhir.
// =============================================================================

use std::env;
use std::error::Error;
use std::fmt;
use std::fs;
use std::io;
use std::num::ParseIntError;
use std::path::{Path, PathBuf};

// -----------------------------------------------------------------------------
// 1. Error buatan sendiri
// -----------------------------------------------------------------------------
#[derive(Debug)]
enum AppError {
    Io(io::Error),
    Parse(ParseIntError),
    Invalid(String),
}

// Display dipakai saat error dicetak ke user: `println!("{err}")`.
impl fmt::Display for AppError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            Self::Io(e) => write!(f, "gagal membaca file: {e}"),
            Self::Parse(e) => write!(f, "isi bukan angka: {e}"),
            Self::Invalid(reason) => write!(f, "nilai tidak valid: {reason}"),
        }
    }
}

// Error menghubungkan error kita ke ekosistem `Box<dyn Error>` dan `source()`.
impl Error for AppError {
    fn source(&self) -> Option<&(dyn Error + 'static)> {
        match self {
            Self::Io(e) => Some(e),
            Self::Parse(e) => Some(e),
            Self::Invalid(_) => None,
        }
    }
}

// Implementasi From membuat `?` otomatis mengubah io::Error/ParseIntError.
impl From<io::Error> for AppError {
    fn from(error: io::Error) -> Self {
        Self::Io(error)
    }
}

impl From<ParseIntError> for AppError {
    fn from(error: ParseIntError) -> Self {
        Self::Parse(error)
    }
}

// -----------------------------------------------------------------------------
// 2. `?` + From: tiga kemungkinan gagal dalam satu fungsi
// -----------------------------------------------------------------------------
fn baca_angka(path: &Path) -> Result<i32, AppError> {
    let teks = fs::read_to_string(path)?; // io::Error  -> AppError::Io
    let angka: i32 = teks.trim().parse()?; // ParseIntError -> AppError::Parse
    if angka < 0 {
        return Err(AppError::Invalid("angka harus >= 0".to_string()));
    }
    Ok(angka)
}

// -----------------------------------------------------------------------------
// 3. map_err: menambah konteks / mengganti tipe error
// -----------------------------------------------------------------------------
fn baca_angka_berlabel(path: &Path) -> Result<i32, String> {
    baca_angka(path).map_err(|err| format!("[baca_angka_berlabel] {err}"))
}

// -----------------------------------------------------------------------------
// 4. Box<dyn Error>: satu tipe untuk bermacam error
// -----------------------------------------------------------------------------
fn pipeline(path: &Path) -> Result<i32, Box<dyn Error>> {
    let angka = baca_angka(path)?; // AppError otomatis jadi Box<dyn Error>
    if angka > 100 {
        return Err("angka terlalu besar".into());
    }
    Ok(angka * 2)
}

// -----------------------------------------------------------------------------
// 5. source(): membaca error terdalam
// -----------------------------------------------------------------------------
fn tampilkan_rantai(label: &str, error: &(dyn Error + 'static)) {
    println!("  {label}: {error}");
    let mut sumber = error.source();
    let mut level = 1;
    while let Some(err) = sumber {
        println!("    sumber {level}: {err}");
        sumber = err.source();
        level += 1;
    }
}

fn folder_demo() -> PathBuf {
    let dir = env::temp_dir().join(format!("rust_materi23_{}", std::process::id()));
    let _ = fs::remove_dir_all(&dir);
    fs::create_dir_all(&dir).expect("gagal membuat folder sementara");
    dir
}

fn main() {
    let dir = folder_demo();
    let bagus = dir.join("bagus.txt");
    let buruk = dir.join("buruk.txt");
    let negatif = dir.join("negatif.txt");
    fs::write(&bagus, "21\n").expect("gagal menulis demo");
    fs::write(&buruk, "bukan-angka\n").expect("gagal menulis demo");
    fs::write(&negatif, "-5\n").expect("gagal menulis demo");

    println!("=== 1 & 2. Error kustom + operator ? ===");
    match baca_angka(&bagus) {
        Ok(n) => println!("  file bagus            : {n}"),
        Err(e) => println!("  file bagus error      : {e}"),
    }
    for path in [&buruk, &negatif] {
        if let Err(err) = baca_angka(path) {
            tampilkan_rantai("error", &err);
        }
    }
    let missing = baca_angka(&dir.join("tidak_ada.txt")).unwrap_err();
    println!("  error IO              : {missing}");

    println!("\n=== 3. map_err: tambah konteks ===");
    match baca_angka_berlabel(&buruk) {
        Ok(n) => println!("  hasil                 : {n}"),
        Err(pesan) => println!("  pesan                 : {pesan}"),
    }

    println!("\n=== 4. Box<dyn Error> ===");
    match pipeline(&bagus) {
        Ok(n) => println!("  pipeline sukses       : {n}"),
        Err(e) => println!("  pipeline gagal        : {e}"),
    }
    let besar = dir.join("besar.txt");
    fs::write(&besar, "500\n").expect("gagal menulis demo");
    if let Err(err) = pipeline(&besar) {
        println!("  pipeline gagal        : {err}");
    }

    println!("\n=== 5. source() pada error berlapis ===");
    let err: Box<dyn Error> = AppError::Parse("x".parse::<i32>().unwrap_err()).into();
    tampilkan_rantai("error berlapis", err.as_ref());

    let _ = fs::remove_dir_all(&dir);
    println!("\n  folder sementara dibersihkan: {}", !dir.exists());
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tambahkan varian `Kosong` pada AppError dan kembalikan itu
//               jika file berisi string kosong.
// 2. [Mudah]    Ubah `baca_angka` supaya menerima batas minimum sebagai argumen
//               (mis. `min: i32`) dan pakai `AppError::Invalid` saat dilanggar.
// 3. [Sedang]   Buat `fn baca_pasangan(path: &Path) -> Result<(i32, i32), AppError>`
//               yang membaca dua angka dipisah koma; gunakan `?` dan `map_err`.
// 4. [Sedang]   Implementasikan `From<&str> for AppError` yang membuat
//               `AppError::Invalid`, lalu pakai `Err("pesan".into())`.
// 5. [Tantangan] Buat struct `ConfigError { path: PathBuf, source: io::Error }`
//               dengan `Display` & `Error::source`, lalu bandingkan dengan
//               `AppError::Io` di atas: mana yang lebih informatif?
// =============================================================================
