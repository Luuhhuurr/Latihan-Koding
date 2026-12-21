// =============================================================================
// MATERI 14 - OPTION & RESULT
// =============================================================================
//
// PRASYARAT : materi 13 (enum & pattern matching)
// ESTIMASI  : 45 menit
// FILE      : 02_struktur_data/14_option_result.rs
//
// PETA BAGIAN:
//   1. Option<T> dasar
//   2. Combinator Option (map, and_then, filter)
//   3. Result<T, E> dasar
//   4. Operator ? dan combinators Result
//   5. Mengubah Option menjadi Result
//   6. Operator ? pada Option
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 02_struktur_data/14_option_result.rs -o 14_option_result
//   .\14_option_result        (Windows)
//   ./14_option_result        (Linux/macOS)
//
// CATATAN:
//   Rust tidak punya `null` dan tidak memakai exception untuk error biasa.
//   Nilai yang mungkin tidak ada direpresentasikan dengan `Option<T>`
//   (`Some`/`None`), sedangkan operasi yang mungkin gagal dengan
//   `Result<T, E>` (`Ok`/`Err`). Compiler memaksa kita menanganinya.
// =============================================================================

#[derive(Debug, PartialEq)]
enum ParseError {
    Empty,
    NotNumber,
    Negative,
}

fn parse_positive(input: &str) -> Result<i32, ParseError> {
    let trimmed = input.trim();
    if trimmed.is_empty() {
        return Err(ParseError::Empty);
    }
    let value: i32 = trimmed.parse().map_err(|_| ParseError::NotNumber)?;
    if value < 0 {
        return Err(ParseError::Negative);
    }
    Ok(value)
}

fn sum_positive(a: &str, b: &str) -> Result<i32, ParseError> {
    // `?` membongkar Ok atau langsung mengembalikan Err lebih awal.
    let x = parse_positive(a)?;
    let y = parse_positive(b)?;
    Ok(x + y)
}

fn half(n: i32) -> Option<i32> {
    if n % 2 == 0 {
        Some(n / 2)
    } else {
        None
    }
}

fn double_first(values: &[i32]) -> Option<i32> {
    // `?` pada Option: jika None, fungsi langsung mengembalikan None.
    let first = values.first()?;
    Some(first * 2)
}

fn main() {
    // -------------------------------------------------------------------------
    // BAGIAN 1: Option<T> dasar
    // -------------------------------------------------------------------------
    println!("=== 1. Option<T> dasar ===");
    let present: Option<i32> = Some(10);
    let missing: Option<i32> = None;

    match present {
        Some(value) => println!("  present = Some({})", value),
        None => println!("  present = None"),
    }
    println!("  present.is_some() = {}", present.is_some());
    println!("  missing.is_none() = {}", missing.is_none());
    println!("  missing.unwrap_or(0) = {}", missing.unwrap_or(0));
    println!(
        "  missing.unwrap_or_else(|| 99) = {}",
        missing.unwrap_or_else(|| 99)
    );
    println!(
        "  missing.unwrap_or_default() = {}",
        missing.unwrap_or_default()
    );

    // PERINGATAN: `missing.unwrap()` atau `missing.expect("...")` akan PANIC
    // jika nilainya None. Gunakan hanya saat kamu yakin nilainya ada, atau
    // saat panic memang perilaku yang diinginkan.

    // -------------------------------------------------------------------------
    // BAGIAN 2: Combinator Option
    // -------------------------------------------------------------------------
    // Combinator menyusun operasi tanpa match bertingkat.
    println!("\n=== 2. Combinator Option ===");
    let raw_name: Option<&str> = Some("  rina  ");
    let name_len = raw_name
        .map(|s| s.trim())
        .filter(|s| !s.is_empty())
        .map(|s| s.len())
        .unwrap_or(0);
    println!("  panjang nama bersih = {}", name_len);

    println!("  half(12) = {:?}", half(12));
    println!("  half(7)  = {:?}", half(7));
    let chained = Some(12).and_then(half).and_then(half);
    println!("  Some(12).and_then(half).and_then(half) = {:?}", chained);
    println!("  Some(10).and_then(half) = {:?}", Some(10).and_then(half));
    println!("  None.or(Some(5)) = {:?}", None.or(Some(5)));

    // -------------------------------------------------------------------------
    // BAGIAN 3: Result<T, E> dasar
    // -------------------------------------------------------------------------
    // Result dipakai saat kita perlu tahu KENAPA operasi gagal.
    println!("\n=== 3. Result<T, E> dasar ===");
    for input in ["42", "  -7 ", "abc", "   "] {
        match parse_positive(input) {
            Ok(value) => println!("  parse_positive({:?}) = Ok({})", input, value),
            Err(error) => println!("  parse_positive({:?}) = Err({:?})", input, error),
        }
    }

    // -------------------------------------------------------------------------
    // BAGIAN 4: Operator ? dan combinators Result
    // -------------------------------------------------------------------------
    println!("\n=== 4. Operator ? dan combinators Result ===");
    println!(
        "  sum_positive(\"10\", \"5\")  = {:?}",
        sum_positive("10", "5")
    );
    println!(
        "  sum_positive(\"10\", \"x\")  = {:?}",
        sum_positive("10", "x")
    );
    println!(
        "  sum_positive(\"\", \"5\")    = {:?}",
        sum_positive("", "5")
    );

    let doubled = parse_positive("21").map(|v| v * 2);
    println!("  parse_positive(\"21\").map(*2) = {:?}", doubled);
    let adjusted = parse_positive("-5").map_err(|e| format!("gagal: {:?}", e));
    println!("  parse_positive(\"-5\") disesuaikan = {:?}", adjusted);
    println!(
        "  unwrap_or pada Err = {}",
        parse_positive("abc").unwrap_or(-1)
    );

    // -------------------------------------------------------------------------
    // BAGIAN 5: Mengubah Option menjadi Result
    // -------------------------------------------------------------------------
    // `ok_or` mengubah None menjadi Err dengan alasan tertentu.
    println!("\n=== 5. Option menjadi Result ===");
    for candidate in [Some("7"), None] {
        let result = candidate.ok_or(ParseError::Empty);
        println!("  {:?}.ok_or(Empty) = {:?}", candidate, result);
    }
    let nested = Some("9").ok_or(ParseError::Empty).and_then(parse_positive);
    println!("  Some(\"9\") -> parse_positive = {:?}", nested);

    // -------------------------------------------------------------------------
    // BAGIAN 6: Operator ? pada Option
    // -------------------------------------------------------------------------
    println!("\n=== 6. Operator ? pada Option ===");
    println!("  double_first(&[5, 6]) = {:?}", double_first(&[5, 6]));
    println!("  double_first(&[])     = {:?}", double_first(&[]));
}

// =============================================================================
// LATIHAN:
//   1. (Mudah) Buat fungsi `safe_div(a: f64, b: f64) -> Option<f64>` yang
//      mengembalikan None jika `b == 0.0`.
//   2. (Mudah) Buat fungsi `parse_age(text: &str) -> Result<u32, String>`
//      yang menolak input kosong, bukan angka, atau di atas 150.
//   3. (Sedang) Buat fungsi `average(values: &[f64]) -> Option<f64>` lalu
//      pakai `.map(...)` untuk menampilkan hasil dalam persen.
//   4. (Sedang) Rantai `Option` untuk mengambil huruf pertama dari kata
//      kedua sebuah kalimat (`split_whitespace().nth(1)` lalu
//      `chars().next()`), tanpa match bertingkat.
//   5. (Tantangan) Buat fungsi `parse_csv_line(line: &str) -> Result<Vec<i32>, ParseError>`
//      yang memakai `?` di dalam loop dan mengembalikan error pertama.
// =============================================================================
