// =============================================================================
// MATERI 19 - GENERICS
// =============================================================================
//
// PRASYARAT : materi 09 (fungsi), materi 14 (struct & enum), materi 17 (trait)
// ESTIMASI  : 45 menit
// FILE      : 03_lanjutan/19_generics.rs
//
// PETA BAGIAN:
//   1. Generic function
//   2. Trait bound dan multiple bounds
//   3. Generic struct
//   4. Generic enum
//   5. Multiple type parameter
//   6. Monomorphization
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 03_lanjutan/19_generics.rs -o 19_generics
//   .\19_generics
//
// CATATAN:
//   Generic ditulis dengan <T>. Compiler membuat salinan khusus untuk setiap
//   tipe konkret yang dipakai (monomorphization), jadi abstraksinya gratis
//   saat runtime tetapi ukuran binary bisa bertambah.
// =============================================================================

use std::fmt::Display;

// -----------------------------------------------------------------------------
// 1. Generic function
// -----------------------------------------------------------------------------
// T adalah type parameter. Bound PartialOrd diperlukan karena kita memakai >.
fn largest<T: PartialOrd>(items: &[T]) -> Option<&T> {
    let mut best = items.first()?;
    for item in items.iter().skip(1) {
        if item > best {
            best = item;
        }
    }
    Some(best)
}

// -----------------------------------------------------------------------------
// 2. Trait bound dan multiple bounds
// -----------------------------------------------------------------------------
// Tanpa bound, T hanya boleh diperlakukan sebagai nilai bebas. Tanda +
// menggabungkan trait; where menjaga signature tetap mudah dibaca.
fn show_largest<T>(items: &[T]) -> String
where
    T: PartialOrd + Display,
{
    match largest(items) {
        Some(value) => format!("terbesar = {value}"),
        None => String::from("daftar kosong"),
    }
}

// impl Trait di parameter hanyalah gula sintaks untuk parameter generic.
fn tag(value: impl Display) -> String {
    format!("<{value}>")
}

// -----------------------------------------------------------------------------
// 3. Generic struct
// -----------------------------------------------------------------------------
#[derive(Debug)]
struct Stack<T> {
    items: Vec<T>,
}

impl<T> Stack<T> {
    fn new() -> Self {
        Self { items: Vec::new() }
    }
    fn push(&mut self, item: T) {
        self.items.push(item);
    }
    fn pop(&mut self) -> Option<T> {
        self.items.pop()
    }
    fn len(&self) -> usize {
        self.items.len()
    }
}

// Impl dengan bound tambahan: joined() hanya tersedia jika T: Display.
impl<T: Display> Stack<T> {
    fn joined(&self) -> String {
        self.items
            .iter()
            .map(|item| item.to_string())
            .collect::<Vec<_>>()
            .join(" | ")
    }
}

// -----------------------------------------------------------------------------
// 4. Generic enum
// -----------------------------------------------------------------------------
#[derive(Debug)]
enum Outcome<T> {
    Ok(T),
    Err(String),
}

impl<T> Outcome<T> {
    // Method generic sendiri: U boleh berbeda dari T.
    fn map<U>(self, f: impl FnOnce(T) -> U) -> Outcome<U> {
        match self {
            Outcome::Ok(value) => Outcome::Ok(f(value)),
            Outcome::Err(message) => Outcome::Err(message),
        }
    }
}

// -----------------------------------------------------------------------------
// 5. Multiple type parameter
// -----------------------------------------------------------------------------
#[derive(Debug)]
struct Pair<A, B> {
    first: A,
    second: B,
}

impl<A, B> Pair<A, B> {
    fn new(first: A, second: B) -> Self {
        Self { first, second }
    }
    fn swap(self) -> Pair<B, A> {
        Pair {
            first: self.second,
            second: self.first,
        }
    }
}

impl<A: Display, B: Display> Pair<A, B> {
    fn label(&self) -> String {
        format!("({}, {})", self.first, self.second)
    }
}

// -----------------------------------------------------------------------------
// 6. Monomorphization
// -----------------------------------------------------------------------------
// Compiler menyalin badan fungsi generic untuk setiap tipe konkret yang dipakai.
// largest(&[i32]) dan largest(&[&str]) menjadi dua fungsi terpisah di binary.
// Static dispatch dan inlining jadi gratis; sebagai gantinya binary bisa membesar.
fn identity<T>(value: T) -> T {
    value
}

fn main() {
    println!("=== 1. Generic function ===");
    let numbers = [3, 9, 2, 7];
    let words = ["pear", "apple", "mango"];
    println!("  largest numbers : {:?}", largest(&numbers));
    println!("  largest words   : {:?}", largest(&words));
    let empty: &[i32] = &[];
    println!("  largest kosong  : {:?}", largest(empty));

    println!("=== 2. Trait bound ===");
    println!("  {}", show_largest(&numbers));
    println!("  {}", show_largest(&empty));
    println!("  tag(42) = {} | tag(\"rust\") = {}", tag(42), tag("rust"));

    println!("=== 3. Generic struct ===");
    let mut scores: Stack<i32> = Stack::new();
    scores.push(10);
    scores.push(20);
    scores.push(30);
    println!("  pop i32 : {:?}, sisa = {}", scores.pop(), scores.len());
    let mut tags = Stack::new();
    tags.push(String::from("rust"));
    tags.push(String::from("cargo"));
    println!("  joined  : {}", tags.joined());

    println!("=== 4. Generic enum ===");
    let ok: Outcome<i32> = Outcome::Ok(21);
    let err: Outcome<i32> = Outcome::Err(String::from("gagal"));
    println!("  map ok  : {:?}", ok.map(|n| n * 2));
    println!("  map err : {:?}", err.map(|n| n * 2));

    println!("=== 5. Multiple type parameter ===");
    let pair = Pair::new("Ayu", 95);
    println!("  pair    : {}", pair.label());
    let swapped = pair.swap();
    println!("  swapped : {:?}", swapped);
    println!("  label   : {}", swapped.label());

    println!("=== 6. Monomorphization ===");
    let a = identity(7); // versi identity::<i32>
    let b = identity("rust"); // versi identity::<&str>
    println!("  identity(7) = {a} | identity(\"rust\") = {b}");
    println!("  dua panggilan ini menjadi dua fungsi berbeda di binary.");
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tulis fungsi generic `min_all` yang mengembalikan Option<&T>
//               terkecil dari slice, lalu uji dengan i32 dan &str.
// 2. [Mudah]    Buat struct generic `Queue<T>` dengan VecDeque: `enqueue`,
//               `dequeue`, dan `peek` (tanpa unwrap).
// 3. [Sedang]   Buat enum `Either<L, R>` dengan `Left(L)` / `Right(R)` dan
//               method `map_left` serta `map_right` yang hanya mengubah satu sisi.
// 4. [Sedang]   Tulis fungsi generic `count_if<T, F>(items: &[T], f: F) -> usize`
//               dengan F: FnMut(&T) -> bool, lalu hitung bilangan genap dan
//               kata yang panjangnya > 4.
// 5. [Tantangan] Buat struct `Cache<K, V>` berbasis BTreeMap<K, V> dengan bound
//               K: Ord dan method `get`, `insert`, `len`. Uji dengan dua tipe kunci.
// =============================================================================
