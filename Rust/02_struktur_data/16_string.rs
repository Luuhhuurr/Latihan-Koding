// =============================================================================
// MATERI 16 - STRING
// =============================================================================
//
// PRASYARAT : materi 10 (ownership), materi 15 (Vec)
// ESTIMASI  : 45 menit
// FILE      : 02_struktur_data/16_string.rs
//
// PETA BAGIAN:
//   1. String vs &str
//   2. UTF-8: bytes vs chars
//   3. push_str, push, format!, dan join
//   4. split, lines, dan trim
//   5. replace, contains, dan prefix/suffix
//   6. Parsing string menjadi angka
//   7. Ownership string
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 02_struktur_data/16_string.rs -o 16_string
//   .\16_string        (Windows)
//   ./16_string        (Linux/macOS)
//
// CATATAN:
//   `String` adalah string yang dimiliki (owned, mutable, di heap).
//   `&str` adalah string slice (pinjaman, immutable, sering berupa literal).
//   String di Rust selalu UTF-8 valid, sehingga indeks byte TIDAK sama dengan
//   indeks karakter.
// =============================================================================

fn shout(text: &str) -> String {
    format!("{}!", text.to_uppercase())
}

fn first_word(text: &str) -> &str {
    text.split_whitespace().next().unwrap_or("")
}

fn consume(text: String) -> usize {
    text.len()
}

fn main() {
    // -------------------------------------------------------------------------
    // BAGIAN 1: String vs &str
    // -------------------------------------------------------------------------
    // Literal "..." bertipe &'static str. `String::from` membuat data owned.
    // `&String` bisa dipakai sebagai `&str` lewat deref coercion.
    println!("=== 1. String vs &str ===");
    let owned: String = String::from("Halo");
    let literal: &str = "Dunia";
    let borrowed: &str = &owned;
    println!(
        "owned = {}, literal = {}, borrowed = {}",
        owned, literal, borrowed
    );

    let mut built = String::new();
    built.push_str(literal);
    println!("built = {}", built);

    // -------------------------------------------------------------------------
    // BAGIAN 2: UTF-8: bytes vs chars
    // -------------------------------------------------------------------------
    // `len()` menghitung BYTE, sedangkan `chars().count()` menghitung karakter
    // Unicode. Karakter non-ASCII memakan lebih dari satu byte.
    println!("\n=== 2. UTF-8: bytes vs chars ===");
    let word = "café";
    println!(
        "{:?}: len() = {} byte, chars().count() = {} karakter",
        word,
        word.len(),
        word.chars().count()
    );
    for (byte_index, ch) in word.char_indices() {
        println!("  byte {} -> '{}'", byte_index, ch);
    }
    let bytes: Vec<u8> = "Aé".bytes().collect();
    println!("bytes dari \"Aé\" = {:?}", bytes);
    println!("huruf ke-4 = {:?}", word.chars().nth(3));
    println!("slice aman [..3] = {:?}", &word[..3]);

    // PERINGATAN: `&word[0..4]` PANIC karena memotong karakter 'é' di tengah
    // (byte 3..5). Slicing string memakai indeks byte dan harus jatuh di
    // batas karakter. Untuk aman, gunakan `chars()`, `char_indices()`, atau
    // `get(..)`.

    // -------------------------------------------------------------------------
    // BAGIAN 3: push_str, push, format!, dan join
    // -------------------------------------------------------------------------
    println!("\n=== 3. push_str, push, format!, dan join ===");
    let mut text = String::from("Rust");
    text.push_str(" itu");
    text.push(' ');
    text.push_str("seru");
    println!("{}", text);

    let joined = ["apel", "jeruk", "mangga"].join(", ");
    println!("join = {}", joined);
    let formatted = format!("{}-{}-{}", 2026, "Rust", joined);
    println!("format! = {}", formatted);

    // TIPS: `format!` tidak mengambil ownership operand, jadi lebih nyaman
    // daripada operator `+` yang memindahkan String di sisi kiri.

    // -------------------------------------------------------------------------
    // BAGIAN 4: split, lines, dan trim
    // -------------------------------------------------------------------------
    // `split` menghasilkan iterator `&str`; `collect` mengubahnya jadi Vec.
    println!("\n=== 4. split, lines, dan trim ===");
    let csv = " apel , jeruk , mangga ";
    let fruits: Vec<&str> = csv.split(',').map(|part| part.trim()).collect();
    println!("split + trim = {:?}", fruits);
    println!("trim() = {:?}", "  halo  ".trim());
    println!(
        "split_whitespace = {:?}",
        "satu  dua   tiga".split_whitespace().collect::<Vec<_>>()
    );

    let lines = "baris-1\nbaris-2\nbaris-3";
    for (i, line) in lines.lines().enumerate() {
        println!("  baris {}: {}", i + 1, line);
    }

    // -------------------------------------------------------------------------
    // BAGIAN 5: replace, contains, dan prefix/suffix
    // -------------------------------------------------------------------------
    println!("\n=== 5. replace, contains, dan prefix/suffix ===");
    let sentence = "Saya suka Python, Python menyenangkan";
    println!("contains(\"Python\") = {}", sentence.contains("Python"));
    println!("starts_with(\"Saya\") = {}", sentence.starts_with("Saya"));
    println!(
        "ends_with(\"menyenangkan\") = {}",
        sentence.ends_with("menyenangkan")
    );
    println!("replace = {}", sentence.replace("Python", "Rust"));
    println!("to_lowercase = {}", "HALO RUST".to_lowercase());

    // -------------------------------------------------------------------------
    // BAGIAN 6: Parsing string menjadi angka
    // -------------------------------------------------------------------------
    // `parse()` memakai turbofish `::<T>` atau anotasi tipe, dan mengembalikan
    // Result karena input bisa tidak valid.
    println!("\n=== 6. Parsing string menjadi angka ===");
    let parsed: Result<i32, _> = "  42 ".trim().parse::<i32>();
    println!("parse(\"  42 \") = {:?}", parsed);
    println!("parse(\"4.2\") ke i32 = {:?}", "4.2".parse::<i32>());
    let pi: f64 = "3.14".parse().unwrap();
    println!("parse(\"3.14\") ke f64 = {:.2}", pi);

    // -------------------------------------------------------------------------
    // BAGIAN 7: Ownership string
    // -------------------------------------------------------------------------
    // Fungsi yang hanya membaca cukup menerima `&str`. Fungsi yang membuat
    // string baru mengembalikan `String`. Parameter `String` by value berarti
    // memindahkan ownership ke fungsi.
    println!("\n=== 7. Ownership string ===");
    let name = String::from("Rina");
    let loud = shout(&name); // meminjam, `name` tetap hidup
    println!("shout(&name) = {}, name = {}", loud, name);
    println!("first_word = {:?}", first_word("belajar rust bersama"));

    let cloned = name.clone();
    let byte_len = consume(cloned); // `cloned` di-move ke consume
                                    // PERINGATAN: `println!("{}", cloned);` di sini akan error (use of moved
                                    // value). Kalau masih perlu `cloned`, kirim `&cloned` atau ubah signature.
    println!("consume(cloned) = {} byte", byte_len);
    println!("name masih bisa dipakai = {}", name);
}

// =============================================================================
// LATIHAN:
//   1. (Mudah) Tulis fungsi `is_palindrome(text: &str) -> bool` yang
//      mengabaikan huruf besar/kecil dan spasi.
//   2. (Mudah) Pisahkan kalimat menjadi kata, lalu tampilkan setiap kata
//      beserta jumlah karakternya.
//   3. (Sedang) Buat fungsi `title_case(text: &str) -> String` yang membuat
//      huruf pertama tiap kata kapital.
//   4. (Sedang) Parse string "12,7,3,9" menjadi Vec<i32>, lalu hitung rata-rata.
//   5. (Tantangan) Tulis `fn reverse_words(text: &str) -> String` yang
//      membalik urutan kata tetapi tidak membalik huruf di dalam kata, dan
//      aman untuk karakter Unicode.
// =============================================================================
