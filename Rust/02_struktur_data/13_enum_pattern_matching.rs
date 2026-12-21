// =============================================================================
// MATERI 13 - ENUM & PATTERN MATCHING
// =============================================================================
//
// PRASYARAT : materi 11 (struct), materi 07 (percabangan)
// ESTIMASI  : 45 menit
// FILE      : 02_struktur_data/13_enum_pattern_matching.rs
//
// PETA BAGIAN:
//   1. Enum sederhana dan match
//   2. Enum dengan data
//   3. Exhaustiveness dan wildcard
//   4. if let dan while let
//   5. Match guard
//   6. @ binding
//   7. Preview Option dan Result
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 02_struktur_data/13_enum_pattern_matching.rs -o 13_enum_pattern_matching
//   .\13_enum_pattern_matching        (Windows)
//   ./13_enum_pattern_matching        (Linux/macOS)
//
// CATATAN:
//   Enum di Rust jauh lebih kuat daripada enum di banyak bahasa lain: setiap
//   varian boleh membawa data berbeda. `match` wajib mencakup SEMUA varian
//   (exhaustive); kalau ada yang terlewat, compiler menolak kode.
// =============================================================================

#[derive(Debug, Clone, Copy)]
enum Direction {
    North,
    East,
    South,
    West,
}

#[derive(Debug)]
enum Message {
    Quit,
    Move { x: i32, y: i32 },
    Write(String),
    ChangeColor(u8, u8, u8),
}

fn delta(direction: Direction) -> (i32, i32) {
    match direction {
        Direction::North => (0, 1),
        Direction::East => (1, 0),
        Direction::South => (0, -1),
        Direction::West => (-1, 0),
    }
}

fn describe(message: &Message) -> String {
    match message {
        Message::Quit => String::from("keluar dari program"),
        Message::Move { x, y } => format!("pindah ke ({}, {})", x, y),
        Message::Write(text) => format!("tulis: {}", text),
        Message::ChangeColor(r, g, b) => format!("warna rgb({}, {}, {})", r, g, b),
    }
}

fn main() {
    // -------------------------------------------------------------------------
    // BAGIAN 1: Enum sederhana dan match
    // -------------------------------------------------------------------------
    println!("=== 1. Enum sederhana dan match ===");
    for dir in [
        Direction::North,
        Direction::East,
        Direction::South,
        Direction::West,
    ] {
        let (dx, dy) = delta(dir);
        println!("  {:?} -> dx = {}, dy = {}", dir, dx, dy);
    }

    // -------------------------------------------------------------------------
    // BAGIAN 2: Enum dengan data
    // -------------------------------------------------------------------------
    // Varian bisa berbentuk unit, struct, tuple, atau membawa String.
    println!("\n=== 2. Enum dengan data ===");
    let inbox = vec![
        Message::Quit,
        Message::Move { x: 3, y: -2 },
        Message::Write(String::from("halo rust")),
        Message::ChangeColor(255, 128, 0),
    ];
    for msg in &inbox {
        println!("  {:?} => {}", msg, describe(msg));
    }

    // -------------------------------------------------------------------------
    // BAGIAN 3: Exhaustiveness dan wildcard
    // -------------------------------------------------------------------------
    // `_` menangani semua nilai yang tidak disebut di atas. Letakkan wildcard
    // di paling bawah agar varian spesifik tidak tertutup.
    println!("\n=== 3. Exhaustiveness dan wildcard ===");
    for code in [200, 201, 404, 500] {
        let category = match code {
            200 => "OK",
            201 => "Created",
            400..=499 => "client error",
            _ => "lainnya",
        };
        println!("  status {} -> {}", code, category);
    }

    // PERINGATAN: menghapus `_` di atas membuat compiler error karena match
    // tidak exhaustive. Ini fitur, bukan gangguan: varian enum baru langsung
    // ketahuan saat kode lama belum menanganinya.

    // -------------------------------------------------------------------------
    // BAGIAN 4: if let dan while let
    // -------------------------------------------------------------------------
    // `if let` cocok untuk satu pola saja tanpa menulis match lengkap.
    println!("\n=== 4. if let dan while let ===");
    let inbox_with_some: Vec<Option<&str>> = vec![Some("pesan-1"), None, Some("pesan-2")];
    for entry in inbox_with_some {
        if let Some(text) = entry {
            println!("  if let: ada -> {}", text);
        } else {
            println!("  if let: kosong");
        }
    }

    // `while let` terus mengulang selama pola masih cocok.
    let mut stack = vec!["pertama", "kedua", "ketiga"];
    while let Some(top) = stack.pop() {
        println!("  while let pop: {}", top);
    }
    println!("  stack kosong? {}", stack.is_empty());

    // -------------------------------------------------------------------------
    // BAGIAN 5: Match guard
    // -------------------------------------------------------------------------
    // Guard (`if kondisi`) menambah syarat pada sebuah arm. Urutan arm penting:
    // arm pertama yang cocok yang dipakai.
    println!("\n=== 5. Match guard ===");
    for n in [0, -3, 4, 7] {
        let label = match n {
            0 => String::from("nol"),
            x if x < 0 => format!("{} negatif", x),
            x if x % 2 == 0 => format!("{} genap", x),
            x => format!("{} ganjil", x),
        };
        println!("  {} -> {}", n, label);
    }

    // -------------------------------------------------------------------------
    // BAGIAN 6: @ binding
    // -------------------------------------------------------------------------
    // `nama @ pola` menangkap nilai sekaligus menguji apakah cocok dengan pola.
    println!("\n=== 6. @ binding ===");
    for age in [10, 15, 25, 70] {
        match age {
            a @ 0..=12 => println!("  usia {} -> anak-anak (a = {})", age, a),
            a @ 13..=19 => println!("  usia {} -> remaja (a = {})", age, a),
            a @ 20..=59 => println!("  usia {} -> dewasa (a = {})", age, a),
            other => println!("  usia {} -> senior (other = {})", age, other),
        }
    }

    // -------------------------------------------------------------------------
    // BAGIAN 7: Preview Option dan Result
    // -------------------------------------------------------------------------
    // Option dan Result adalah enum dari standard library. Keduanya dibahas
    // lebih dalam di materi 14.
    println!("\n=== 7. Preview Option dan Result ===");
    let present: Option<i32> = Some(42);
    match present {
        Some(value) => println!("  Option: Some({})", value),
        None => println!("  Option: None"),
    }

    let parsed: Result<i32, _> = "bukan angka".parse::<i32>();
    match parsed {
        Ok(value) => println!("  Result: Ok({})", value),
        Err(error) => println!("  Result: Err({})", error),
    }
}

// =============================================================================
// LATIHAN:
//   1. (Mudah) Buat enum `Color { Red, Green, Blue }` dan fungsi `to_rgb` yang
//      mengembalikan tuple (u8, u8, u8) memakai `match`.
//   2. (Mudah) Buat enum `Shape` berisi `Circle { radius: f64 }` dan
//      `Rectangle { width: f64, height: f64 }`, lalu hitung luasnya.
//   3. (Sedang) Buat enum `Command { Add(i32), Sub(i32), Reset, Repeat(usize) }`
//      dan proses Vec berisi perintah dengan `match`.
//   4. (Sedang) Gunakan match guard dan @ binding untuk mengklasifikasikan
//      nilai ujian: < 0 tidak valid, 0..=59 gagal, 60..=79 lulus, 80..=100
//      sangat baik.
//   5. (Tantangan) Buat enum `Expr { Num(i64), Add(Box<Expr>, Box<Expr>) }`
//      dan fungsi evaluasi rekursif dengan `match`.
// =============================================================================
