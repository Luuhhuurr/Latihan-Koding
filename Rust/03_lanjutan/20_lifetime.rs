// =============================================================================
// MATERI 20 - LIFETIME
// =============================================================================
//
// PRASYARAT : materi 12 (ownership & borrowing), materi 19 (generics)
// ESTIMASI  : 45 menit
// FILE      : 03_lanjutan/20_lifetime.rs
//
// PETA BAGIAN:
//   1. Kenapa lifetime ada
//   2. Fungsi dengan lifetime annotation
//   3. Struct dengan reference + lifetime
//   4. Elision rules
//   5. Lifetime di method
//   6. 'static sekilas
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 03_lanjutan/20_lifetime.rs -o 20_lifetime
//   .\20_lifetime
//
// CATATAN:
//   Lifetime tidak memperpanjang umur data. Ia hanya menjelaskan hubungan
//   antar-reference agar borrow checker bisa memverifikasi keamanan.
// =============================================================================

// -----------------------------------------------------------------------------
// 1. Kenapa lifetime ada
// -----------------------------------------------------------------------------
// Setiap reference punya lifetime: rentang scope selama reference itu valid.
// Borrow checker menolak reference yang hidup lebih lama dari datanya.
fn scope_demo() {
    let data = String::from("rust");
    {
        let borrowed = &data;
        println!("  di dalam scope : {borrowed}");
    } // pinjaman selesai; data tetap hidup
    println!("  setelah scope  : {data}");

    // Kode berikut TIDAK akan compile (E0597):
    // let dangling;
    // {
    //     let local = String::from("sementara");
    //     dangling = &local; // local mati di akhir block, dangling jadi tak valid
    // }
}

// -----------------------------------------------------------------------------
// 2. Fungsi dengan lifetime annotation
// -----------------------------------------------------------------------------
// 'a berarti: hasil valid selama KEDUA input valid. Anotasi ini tidak
// memperpanjang umur input; ia hanya menyatakan relasi ke pemanggil.
fn longest<'a>(a: &'a str, b: &'a str) -> &'a str {
    if a.len() >= b.len() {
        a
    } else {
        b
    }
}

// -----------------------------------------------------------------------------
// 3. Struct dengan reference + lifetime
// -----------------------------------------------------------------------------
// Struct yang menyimpan reference wajib punya parameter lifetime.
#[derive(Debug)]
struct Excerpt<'a> {
    title: &'a str,
    body: &'a str,
}

impl<'a> Excerpt<'a> {
    fn new(title: &'a str, body: &'a str) -> Self {
        Self { title, body }
    }
}

// -----------------------------------------------------------------------------
// 4. Elision rules
// -----------------------------------------------------------------------------
// Compiler mengisi lifetime yang tidak ditulis dengan tiga aturan:
//   1. Tiap input reference mendapat lifetime berbeda ('a, 'b, ...).
//   2. Jika hanya ada satu input lifetime, output memakai lifetime itu.
//   3. Jika method punya &self / &mut self, output memakai lifetime self.
// Karena aturan 2, signature di bawah tidak perlu anotasi eksplisit.
// Sebaliknya `fn longest(a: &str, b: &str) -> &str` gagal: ada dua input.
fn first_word(text: &str) -> &str {
    text.split_whitespace().next().unwrap_or("")
}

// -----------------------------------------------------------------------------
// 5. Lifetime di method
// -----------------------------------------------------------------------------
struct WordCounter<'a> {
    source: &'a str,
    pos: usize,
}

impl<'a> WordCounter<'a> {
    fn new(source: &'a str) -> Self {
        Self { source, pos: 0 }
    }

    // Output diikat ke 'a (sumber), bukan ke pinjaman &mut self. Dengan begitu
    // hasilnya bisa dikumpulkan sementara self terus dimutasi.
    fn next_word(&mut self) -> Option<&'a str> {
        let bytes = self.source.as_bytes();
        while self.pos < bytes.len() && bytes[self.pos].is_ascii_whitespace() {
            self.pos += 1;
        }
        if self.pos >= bytes.len() {
            return None;
        }
        let start = self.pos;
        while self.pos < bytes.len() && !bytes[self.pos].is_ascii_whitespace() {
            self.pos += 1;
        }
        Some(&self.source[start..self.pos])
    }

    // Elision aturan 3: hasil terikat pada pinjaman &self, bukan 'a.
    fn remaining(&self) -> &str {
        self.source[self.pos..].trim_start()
    }
}

// -----------------------------------------------------------------------------
// 6. 'static sekilas
// -----------------------------------------------------------------------------
// &'static str valid selama program hidup; string literal bertipe ini.
// Bound T: 'static berarti T tidak menyimpan pinjaman berumur pendek;
// tipe milik sendiri seperti String memenuhinya.
// PERINGATAN: jangan pakai 'static atau Box::leak hanya untuk melawan borrow
// checker, karena data yang di-leak tidak pernah dibebaskan.
fn title() -> &'static str {
    "Belajar Rust"
}

fn keep_static<T: 'static>(value: T) -> T {
    value
}

fn main() {
    println!("=== 1. Kenapa lifetime ada ===");
    scope_demo();

    println!("=== 2. Fungsi dengan lifetime annotation ===");
    {
        let left = String::from("panjang");
        let right = String::from("dua");
        let result = longest(&left, &right);
        println!("  longest : {result}");
        // `result` tidak boleh dipakai di luar block ini karena left/right mati.
    }

    println!("=== 3. Struct dengan reference + lifetime ===");
    let book = String::from("Bab 1\nisi bab pertama");
    {
        let title = String::from("Rust");
        let excerpt = Excerpt::new(&title, &book);
        println!("  excerpt : {:?}", excerpt);
        println!(
            "  judul   : {}, baris: {}",
            excerpt.title,
            excerpt.body.lines().next().unwrap_or("")
        );
    }
    println!(
        "  book tetap hidup: {:?}",
        book.lines().next().unwrap_or("")
    );

    println!("=== 4. Elision rules ===");
    let sentence = String::from("belajar lifetime itu menyenangkan");
    println!("  first_word: {}", first_word(&sentence));

    println!("=== 5. Lifetime di method ===");
    let source = String::from("  alpha beta gamma");
    let mut counter = WordCounter::new(&source);
    let first = counter.next_word();
    let second = counter.next_word();
    println!("  dua kata : {:?}, {:?}", first, second);
    println!("  sisa     : {:?}", counter.remaining());
    let mut rest = Vec::new();
    while let Some(word) = counter.next_word() {
        rest.push(word);
    }
    println!("  sisanya  : {:?}", rest);

    println!("=== 6. 'static sekilas ===");
    let literal: &'static str = "literal";
    let owned = String::from("dimiliki");
    let kept = keep_static(owned);
    println!("  literal   : {literal}");
    println!("  title()   : {}", title());
    println!("  owned     : {kept} (panjang {})", kept.len());
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tulis `fn last_line(text: &str) -> &str` tanpa anotasi lifetime,
//               lalu jelaskan aturan elision mana yang membuatnya compile.
// 2. [Mudah]    Buat `longest3<'a>(a: &'a str, b: &'a str, c: &'a str) -> &'a str`
//               dan uji dengan tiga string berbeda panjang.
// 3. [Sedang]   Buat struct `Token<'a> { kind: &'a str, text: &'a str }` dan
//               fungsi `tokenize<'a>(input: &'a str) -> Vec<Token<'a>>` yang
//               memisahkan kata dan angka (kind "word" / "number").
// 4. [Sedang]   Tambahkan method `longest_word(&self) -> &'a str` pada
//               WordCounter yang mengembalikan kata terpanjang tanpa mengubah pos.
// 5. [Tantangan] Buat struct `Log<'a> { lines: Vec<&'a str> }` dengan method
//               `latest(&self) -> Option<&'a str>`. Pastikan hasil `latest` masih
//               bisa dipakai setelah nilai `Log` di-drop, selama sumbernya hidup.
// =============================================================================
