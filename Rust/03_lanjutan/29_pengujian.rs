// =============================================================================
// MATERI 29 - PENGUJIAN (UNIT TEST)
// =============================================================================
//
// PRASYARAT : fungsi, Option & Result, panic, module
// ESTIMASI  : 45 menit
// FILE      : 03_lanjutan/29_pengujian.rs
//
// PETA BAGIAN:
//   1. Fungsi yang akan diuji
//   2. Modul #[cfg(test)], #[test], assert_eq! & assert!
//   3. Assertion dengan pesan kustom
//   4. Table-driven test & helper
//   5. #[should_panic] dan test yang mengembalikan Result
//   6. Demo fungsi + cara menjalankan `rustc --test` / `cargo test`
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 03_lanjutan/29_pengujian.rs -o 29_pengujian
//   .\29_pengujian
//
//   Menjalankan unit test (tanpa Cargo):
//   rustc --edition 2021 --test 03_lanjutan/29_pengujian.rs -o 29_pengujian_test
//   .\29_pengujian_test
//
// CATATAN:
//   Modul `#[cfg(test)]` hanya dikompilasi saat test (flag `--test` atau
//   `cargo test`), jadi binary biasa tidak membawa kode test. Saat `--test`
//   dipakai, `fn main` diabaikan dan rustc membuat main test-runner sendiri.
// =============================================================================

// -----------------------------------------------------------------------------
// 1. Fungsi yang akan diuji
// -----------------------------------------------------------------------------

/// Harga setelah diskon `percent` persen (dibulatkan ke bawah).
fn apply_discount(price: u32, percent: u32) -> u32 {
    price - price * percent / 100
}

/// Rata-rata slice; `None` jika slice kosong.
fn average(values: &[f64]) -> Option<f64> {
    if values.is_empty() {
        None
    } else {
        Some(values.iter().sum::<f64>() / values.len() as f64)
    }
}

/// Parse umur dari teks: harus angka 0..=150.
fn parse_age(text: &str) -> Result<u32, String> {
    let age = text
        .trim()
        .parse::<u32>()
        .map_err(|_| format!("umur tidak valid: {:?}", text))?;
    if age > 150 {
        return Err(format!("umur tidak masuk akal: {}", age));
    }
    Ok(age)
}

/// Pembagian bulat; panic jika pembagi nol.
fn divide(a: i32, b: i32) -> i32 {
    if b == 0 {
        panic!("pembagi tidak boleh nol");
    }
    a / b
}

fn fizz_buzz(n: u32) -> String {
    match (n % 3, n % 5) {
        (0, 0) => "FizzBuzz".to_string(),
        (0, _) => "Fizz".to_string(),
        (_, 0) => "Buzz".to_string(),
        _ => n.to_string(),
    }
}

/// True jika teks sama dengan kebalikannya, mengabaikan spasi & tanda baca.
fn is_palindrome(text: &str) -> bool {
    let cleaned: String = text
        .chars()
        .filter(|ch| ch.is_alphanumeric())
        .flat_map(|ch| ch.to_lowercase())
        .collect();
    let reversed: String = cleaned.chars().rev().collect();
    cleaned == reversed
}

// -----------------------------------------------------------------------------
// 2-5. Unit test: hanya ada saat kompilasi test
// -----------------------------------------------------------------------------
#[cfg(test)]
mod tests {
    use super::*;

    // Helper untuk test yang berulang: bandingkan float dengan toleransi.
    fn assert_average(values: &[f64], expected: f64) {
        let result = average(values).expect("average harus Some");
        assert!(
            (result - expected).abs() < 1e-9,
            "rata-rata {} tidak sama dengan {}",
            result,
            expected
        );
    }

    #[test]
    fn apply_discount_returns_discounted_price() {
        assert_eq!(apply_discount(100_000, 15), 85_000);
        assert_ne!(apply_discount(100_000, 15), 100_000);
    }

    #[test]
    fn apply_discount_zero_percent_keeps_price() {
        assert_eq!(apply_discount(50_000, 0), 50_000);
    }

    #[test]
    fn average_uses_helper_and_handles_empty() {
        assert_average(&[70.0, 80.0, 90.0], 80.0);
        assert_average(&[5.5], 5.5);
        assert_eq!(average(&[]), None);
    }

    #[test]
    fn parse_age_handles_valid_and_invalid_input() {
        assert_eq!(parse_age(" 21 "), Ok(21));
        assert!(parse_age("abc").is_err());
        assert!(parse_age("200").is_err());
        assert!(parse_age("-5").is_err());
    }

    // Table-driven: satu test menjalankan banyak kasus.
    #[test]
    fn fizz_buzz_table_driven() {
        let cases = [
            (1, "1"),
            (3, "Fizz"),
            (5, "Buzz"),
            (15, "FizzBuzz"),
            (30, "FizzBuzz"),
            (98, "98"),
        ];
        for (input, expected) in cases {
            assert_eq!(
                fizz_buzz(input),
                expected,
                "fizz_buzz({}) menghasilkan nilai salah",
                input
            );
        }
    }

    #[test]
    fn palindrome_table_driven() {
        let cases = [
            ("kasur rusak", true),
            ("Racecar", true),
            ("A man, a plan, a canal: Panama", true),
            ("rust", false),
            ("", true),
        ];
        for (text, expected) in cases {
            assert_eq!(
                is_palindrome(text),
                expected,
                "is_palindrome({:?}) menghasilkan nilai salah",
                text
            );
        }
    }

    #[test]
    #[should_panic(expected = "pembagi tidak boleh nol")]
    fn divide_by_zero_panics() {
        let _ = divide(10, 0);
    }

    // Test boleh mengembalikan Result: pakai `?` untuk error yang tak terduga.
    #[test]
    fn parse_age_with_question_mark() -> Result<(), String> {
        let age = parse_age("30")?;
        assert_eq!(age, 30);
        Ok(())
    }
}

// -----------------------------------------------------------------------------
// 6. Demo fungsi & petunjuk menjalankan test
// -----------------------------------------------------------------------------
fn main() {
    println!("=== DEMO FUNGSI YANG DIUJI ===");
    println!(
        "apply_discount(100_000, 15)  = {}",
        apply_discount(100_000, 15)
    );
    println!(
        "average(&[70.0, 80.0, 90.0]) = {:?}",
        average(&[70.0, 80.0, 90.0])
    );
    println!("average(&[])                 = {:?}", average(&[]));
    println!("parse_age(\"21\")              = {:?}", parse_age("21"));
    println!("parse_age(\"abc\")             = {:?}", parse_age("abc"));
    println!("divide(10, 3)                = {}", divide(10, 3));
    println!("fizz_buzz(15)                = {}", fizz_buzz(15));
    println!(
        "is_palindrome(\"kasur rusak\") = {}",
        is_palindrome("kasur rusak")
    );

    println!("\n=== CARA MENJALANKAN UNIT TEST ===");
    println!("1. Tanpa Cargo (test harness bawaan rustc):");
    println!("   rustc --edition 2021 --test 03_lanjutan/29_pengujian.rs -o 29_pengujian_test");
    println!("   .\\29_pengujian_test");
    println!("2. Dengan Cargo (file berada dalam project Cargo):");
    println!("   cargo test");
    println!("Catatan: saat --test dipakai, fn main ini DIABAIKAN dan rustc membuat");
    println!("main test-runner sendiri. Semua fungsi #[test] dijalankan lalu diringkas.");
}

// =============================================================================
// LATIHAN:
//   1. Tulis test untuk `is_palindrome` dengan kalimat berhuruf kapital dan
//      tanda baca, lalu tambahkan satu test yang sengaja gagal untuk melihat
//      bagaimana test harness melaporkan kegagalan.
//   2. Buat fungsi `fn slugify(text: &str) -> String` (huruf kecil, spasi jadi
//      '-') lalu uji dengan table-driven test minimal 5 kasus.
//   3. Buat fungsi `fn sum_positive(values: &[i32]) -> i32` dan helper test
//      `assert_sum(values, expected)`. Uji juga slice kosong.
//   4. Tambahkan `#[should_panic(expected = "...")]` untuk fungsimu sendiri
//      yang memang seharusnya panic saat input tidak valid.
//   5. Ubah satu test menjadi mengembalikan `Result<(), String>` dan gunakan
//      operator `?` untuk meneruskan error.
// =============================================================================
