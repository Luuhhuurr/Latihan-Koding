// =============================================================================
// MATERI 18 - TRAIT
// =============================================================================
//
// PRASYARAT : materi 11 (struct), materi 12 (impl), materi 13 (enum)
// ESTIMASI  : 50 menit
// FILE      : 02_struktur_data/18_trait.rs
//
// PETA BAGIAN:
//   1. Trait dan impl untuk tipe
//   2. Default method
//   3. Trait bound (generik dan impl Trait)
//   4. Trait object (dyn Trait)
//   5. Derive dan Display manual
//   6. Operator trait (Add)
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 02_struktur_data/18_trait.rs -o 18_trait
//   .\18_trait        (Windows)
//   ./18_trait        (Linux/macOS)
//
// CATATAN:
//   Trait mendefinisikan perilaku (sekumpulan method) yang bisa dipakai oleh
//   banyak tipe. Mirip interface di bahasa lain. Method dengan `&self` atau
//   `&mut self` membuat trait bisa dijadikan trait object (`dyn Trait`).
// =============================================================================

use std::fmt;
use std::ops::Add;

trait Summary {
    // Method wajib: tipe pengimplementasi harus menyediakannya.
    fn title(&self) -> String;

    // Default method: sudah punya implementasi, boleh di-override.
    fn summarize(&self) -> String {
        format!("{} (ringkasan bawaan)", self.title())
    }
}

#[derive(Debug, Clone, PartialEq)]
struct Book {
    title: String,
    pages: u32,
}

impl Summary for Book {
    fn title(&self) -> String {
        self.title.clone()
    }

    // Override default method dengan perilaku khusus Book.
    fn summarize(&self) -> String {
        format!("Buku '{}' ({} halaman)", self.title, self.pages)
    }
}

#[derive(Debug, Clone, PartialEq)]
struct Article {
    headline: String,
}

impl Summary for Article {
    fn title(&self) -> String {
        self.headline.clone()
    }
    // Tidak override `summarize`, jadi default method yang dipakai.
}

// -----------------------------------------------------------------------------
// BAGIAN 3: Trait bound
// -----------------------------------------------------------------------------
// `<T: Summary>` membatasi T hanya untuk tipe yang mengimplementasikan Summary.
// `T: Summary + Clone` berarti harus memenuhi dua trait sekaligus.
fn print_summary<T: Summary>(item: &T) {
    println!("  {}", item.summarize());
}

fn show_twice<T: Summary + Clone>(item: &T) {
    let copy = item.clone();
    println!("  pertama: {} | salinan: {}", item.title(), copy.title());
}

// `impl Trait` di parameter adalah cara singkat menulis trait bound generik.
fn greeting(item: &impl Summary) -> String {
    format!("Halo, {}", item.title())
}

// -----------------------------------------------------------------------------
// BAGIAN 5: Display manual
// -----------------------------------------------------------------------------
// `#[derive(Debug)]` sudah memberi format `{:?}`. Untuk `{}` kita perlu
// mengimplementasikan `fmt::Display` sendiri.
impl fmt::Display for Book {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        write!(f, "{} ({} hlm)", self.title, self.pages)
    }
}

// -----------------------------------------------------------------------------
// BAGIAN 6: Operator trait
// -----------------------------------------------------------------------------
// Operator seperti `+` sebenarnya hanyalah trait (`std::ops::Add`). Dengan
// mengimplementasikannya, tipe buatan kita bisa dipakai dengan `+`.
#[derive(Debug, Clone, Copy, PartialEq)]
struct Vector2 {
    x: f64,
    y: f64,
}

impl Add for Vector2 {
    type Output = Vector2;

    fn add(self, other: Vector2) -> Vector2 {
        Vector2 {
            x: self.x + other.x,
            y: self.y + other.y,
        }
    }
}

fn main() {
    let book = Book {
        title: String::from("Rust Programming"),
        pages: 520,
    };
    let article = Article {
        headline: String::from("Belajar Trait"),
    };

    // -------------------------------------------------------------------------
    // BAGIAN 1: Trait dan impl untuk tipe
    // -------------------------------------------------------------------------
    println!("=== 1. Trait dan impl untuk tipe ===");
    println!("  book.title() = {}", book.title());
    println!("  article.title() = {}", article.title());

    // -------------------------------------------------------------------------
    // BAGIAN 2: Default method
    // -------------------------------------------------------------------------
    // Book meng-override `summarize`, Article memakai versi default.
    println!("\n=== 2. Default method ===");
    println!("  Book    -> {}", book.summarize());
    println!("  Article -> {}", article.summarize());

    // -------------------------------------------------------------------------
    // BAGIAN 3: Trait bound
    // -------------------------------------------------------------------------
    // Satu fungsi generik bisa melayani semua tipe yang punya trait Summary.
    println!("\n=== 3. Trait bound ===");
    print_summary(&book);
    print_summary(&article);
    show_twice(&book);
    show_twice(&article);
    println!("  {}", greeting(&book));
    println!("  {}", greeting(&article));

    // -------------------------------------------------------------------------
    // BAGIAN 4: Trait object (dyn Trait)
    // -------------------------------------------------------------------------
    // Trait bound = static dispatch (tipe diketahui saat compile).
    // `Box<dyn Summary>` = dynamic dispatch: satu Vec bisa menampung tipe
    // berbeda asalkan semuanya mengimplementasikan Summary.
    println!("\n=== 4. Trait object (dyn Trait) ===");
    let library: Vec<Box<dyn Summary>> = vec![Box::new(book.clone()), Box::new(article.clone())];
    for (i, item) in library.iter().enumerate() {
        println!("  [{}] {}", i, item.summarize());
    }

    // -------------------------------------------------------------------------
    // BAGIAN 5: Derive dan Display manual
    // -------------------------------------------------------------------------
    // Debug (`{:?}`), Clone (`.clone()`), dan PartialEq (`==`) berasal dari
    // derive. Display (`{}`) ditulis manual di atas.
    println!("\n=== 5. Derive dan Display manual ===");
    println!("  debug   = {:?}", book);
    println!("  display = {}", book);
    let book_copy = book.clone();
    println!("  book == book_copy: {}", book == book_copy);
    println!(
        "  book == copy yang diubah: {}",
        book == Book {
            title: book.title.clone(),
            pages: 1
        }
    );

    // -------------------------------------------------------------------------
    // BAGIAN 6: Operator trait (Add)
    // -------------------------------------------------------------------------
    println!("\n=== 6. Operator trait (Add) ===");
    let v1 = Vector2 { x: 1.0, y: 2.0 };
    let v2 = Vector2 { x: 3.5, y: 4.5 };
    let sum = v1 + v2;
    println!(
        "  ({:?}, {:?}) + ({:?}, {:?}) = ({:?}, {:?})",
        v1.x, v1.y, v2.x, v2.y, sum.x, sum.y
    );
    println!(
        "  sum == Vector2 {{ x: 4.5, y: 6.5 }}: {}",
        sum == Vector2 { x: 4.5, y: 6.5 }
    );
}

// =============================================================================
// LATIHAN:
//   1. (Mudah) Buat trait `Shape` dengan method `area(&self) -> f64` dan
//      `name(&self) -> &str`, lalu implementasikan untuk `Circle` dan `Square`.
//   2. (Mudah) Tambahkan default method `description(&self) -> String` pada
//      trait `Shape`, lalu override di salah satu tipe.
//   3. (Sedang) Buat fungsi generik `largest<T: Shape>(items: &[T]) -> Option<&T>`
//      yang mengembalikan referensi bentuk dengan luas terbesar.
//   4. (Sedang) Simpan `Vec<Box<dyn Shape>>`, lalu tampilkan total luas semua
//      bentuk dan nama bentuk terbesar.
//   5. (Tantangan) Implementasikan `fmt::Display` dan `std::ops::Add` untuk
//      struct `Fraction { numerator: i64, denominator: i64 }`, sederhanakan
//      hasil penjumlahannya dengan GCD.
// =============================================================================
