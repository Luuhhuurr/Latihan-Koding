// =============================================================================
// MATERI 12 - METHOD & BLOK IMPL
// =============================================================================
//
// PRASYARAT : materi 11 (struct)
// ESTIMASI  : 40 menit
// FILE      : 02_struktur_data/12_method_impl.rs
//
// PETA BAGIAN:
//   1. Method dengan &self
//   2. Method dengan &mut self
//   3. Method dengan self (consuming)
//   4. Associated function (new, square)
//   5. Multiple impl blocks
//   6. Method chaining
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 02_struktur_data/12_method_impl.rs -o 12_method_impl
//   .\12_method_impl        (Windows)
//   ./12_method_impl        (Linux/macOS)
//
// CATATAN:
//   Method adalah fungsi di dalam blok `impl` yang parameter pertamanya
//   `self` (atau `&self` / `&mut self`). Associated function TIDAK punya
//   `self` dan dipanggil lewat nama tipe, misalnya `Rectangle::new(...)`.
// =============================================================================

#[derive(Debug, Clone, PartialEq)]
struct Rectangle {
    width: f64,
    height: f64,
}

impl Rectangle {
    // Associated function: tanpa `self`, dipanggil dengan `Tipe::fungsi`.
    fn new(width: f64, height: f64) -> Self {
        Self { width, height }
    }

    fn square(size: f64) -> Self {
        Self::new(size, size)
    }

    // BAGIAN 1: `&self` meminjam nilai tanpa memindahkan ownership, sehingga
    // method bisa dipanggil berkali-kali pada variabel yang sama.
    fn area(&self) -> f64 {
        self.width * self.height
    }

    fn is_square(&self) -> bool {
        self.width == self.height
    }

    fn is_larger_than(&self, other: &Self) -> bool {
        self.area() > other.area()
    }

    // BAGIAN 2: `&mut self` meminjam secara mutable agar field bisa diubah.
    // Variabel pemanggil wajib `mut`.
    fn scale(&mut self, factor: f64) {
        self.width *= factor;
        self.height *= factor;
    }

    // BAGIAN 3: `self` mengambil ownership. Setelah dipanggil, nilai asli
    // tidak bisa dipakai lagi. Cocok untuk transformasi yang menghabiskan nilai.
    fn into_square(self) -> Self {
        let side = (self.width + self.height) / 2.0;
        Self::new(side, side)
    }
}

// BAGIAN 5: Satu tipe boleh punya lebih dari satu blok `impl`.
impl Rectangle {
    fn perimeter(&self) -> f64 {
        2.0 * (self.width + self.height)
    }

    fn label(&self) -> String {
        format!("{:.1} x {:.1}", self.width, self.height)
    }
}

// BAGIAN 6: Method yang menerima `self` dan mengembalikan `Self` bisa
// dirantai (method chaining / builder pattern).
#[derive(Debug)]
struct Accumulator {
    total: i32,
}

impl Accumulator {
    fn new() -> Self {
        Self { total: 0 }
    }

    fn add(mut self, value: i32) -> Self {
        self.total += value;
        self
    }

    fn multiply(mut self, factor: i32) -> Self {
        self.total *= factor;
        self
    }

    fn result(&self) -> i32 {
        self.total
    }
}

fn main() {
    println!("=== 1. Method dengan &self ===");
    let rect = Rectangle::new(4.0, 5.0);
    let square = Rectangle::square(3.0);
    println!("rect = {} | {:?}", rect.label(), rect);
    println!(
        "area = {:.1}, perimeter = {:.1}",
        rect.area(),
        rect.perimeter()
    );
    println!("is_square = {}", rect.is_square());
    println!(
        "square: area = {:.1}, is_square = {}",
        square.area(),
        square.is_square()
    );
    println!("rect > square: {}", rect.is_larger_than(&square));
    println!(
        "rect == new(4.0, 5.0): {}",
        rect == Rectangle::new(4.0, 5.0)
    );

    println!("\n=== 2. Method dengan &mut self ===");
    let mut box_shape = Rectangle::new(2.0, 3.0);
    println!("sebelum scale: {}", box_shape.label());
    box_shape.scale(2.0);
    println!(
        "setelah scale(2.0): {}, area {:.1}",
        box_shape.label(),
        box_shape.area()
    );
    // PERINGATAN: tanpa `mut` pada `box_shape`, pemanggilan `scale` gagal
    // dengan error E0596 (cannot borrow as mutable).

    println!("\n=== 3. Method dengan self ===");
    let consumed = Rectangle::new(4.0, 6.0);
    let converted = consumed.into_square();
    // CATATAN: `consumed` sudah di-move; memakainya lagi adalah error
    // borrow checker (use of moved value).
    println!("4.0 x 6.0 -> square {}", converted.label());

    println!("\n=== 4. Associated function ===");
    println!("Rectangle::new -> {}", Rectangle::new(6.0, 2.0).label());
    println!("Rectangle::square -> {}", Rectangle::square(5.0).label());

    println!("\n=== 5. Multiple impl blocks ===");
    // `perimeter` dan `label` ada di blok `impl` kedua, dipanggil seperti biasa.
    println!("{} keliling = {:.1}", rect.label(), rect.perimeter());

    println!("\n=== 6. Method chaining ===");
    let score = Accumulator::new().add(2).add(3).multiply(4).result();
    println!("(0 + 2 + 3) * 4 = {}", score);
    // TIPS: chaining cocok untuk operasi berurutan pada nilai yang sama.
    // Setiap method mengembalikan `Self`, lalu method berikutnya melanjutkan.
}

// =============================================================================
// LATIHAN:
//   1. (Mudah) Buat struct `Circle { radius: f64 }` dengan method
//      `area(&self) -> f64` dan `circumference(&self) -> f64`.
//   2. (Mudah) Buat struct `Counter { value: i32 }` dengan associated function
//      `new()` serta method `increment(&mut self)` dan `get(&self) -> i32`.
//   3. (Sedang) Tambahkan method `into_rectangle(self) -> Rectangle` pada
//      struct `Square { side: f64 }`, lalu buktikan `Square` tidak bisa
//      dipakai setelah method consuming dipanggil.
//   4. (Sedang) Buat builder `TextBuilder` dengan method berantai `append`,
//      `newline`, dan `build(self) -> String`.
//   5. (Tantangan) Buat struct `BankAccount` dengan method `deposit(&mut self)`
//      dan `withdraw(&mut self) -> Result<(), String>`. Uji saldo tidak cukup.
// =============================================================================
