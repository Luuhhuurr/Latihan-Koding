// =============================================================================
// MATERI 22 - CLOSURE & ITERATOR
// =============================================================================
//
// PRASYARAT : materi 08 (fungsi), 15 (Vec), 18 (trait)
// ESTIMASI  : 50 menit
// FILE      : 03_lanjutan/22_closure_iterator.rs
//
// PETA BAGIAN:
//   1. Closure: fungsi anonim yang menangkap lingkungan
//   2. Fn, FnMut, FnOnce: tiga trait pemanggil
//   3. Keyword move & kepemilikan captured value
//   4. Iterator adaptor: map, filter, take, fold, collect, zip
//   5. Custom iterator: implementasi trait Iterator
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 03_lanjutan/22_closure_iterator.rs -o 22_closure_iterator
//   .\22_closure_iterator
//
// CATATAN:
//   Closure menyimpan nilai dari scope sekitarnya (capture). Trait mana yang
//   dipenuhi closure ditentukan oleh APA yang dilakukannya terhadap captured
//   value: hanya membaca -> Fn, memutasi -> FnMut, mengambil alih -> FnOnce.
//   Iterator bersifat lazy: adaptor tidak melakukan kerja sebelum `collect`,
//   `for`, atau konsumsi lain dipanggil.
// =============================================================================

// -----------------------------------------------------------------------------
// 1. Closure dasar & type inference
// -----------------------------------------------------------------------------
fn closure_dasar() {
    let faktor = 3;
    let kali = |x: i32| x * faktor; // menangkap `faktor` by reference
    println!("  kali(4)                 : {}", kali(4));

    // Tidak perlu annotation jika konteksnya jelas:
    let mut counter = 0;
    let mut tambah = || {
        counter += 1;
        counter
    };
    println!("  panggil #1, #2          : {}, {}", tambah(), tambah());

    let sapa = |nama: &str| format!("Halo, {nama}!");
    println!("  hasil format            : {}", sapa("Rust"));
}

// -----------------------------------------------------------------------------
// 2. Fn / FnMut / FnOnce
// -----------------------------------------------------------------------------
// Fn     : bisa dipanggil berkali-kali, hanya membaca captured value.
fn hitung<F: Fn(i32) -> i32>(f: F, input: i32) -> i32 {
    f(input)
}

// FnMut  : bisa dipanggil berkali-kali, BOLEH memutasi captured value.
fn jalankan<F: FnMut(i32)>(mut f: F, data: &[i32]) {
    for &nilai in data {
        f(nilai);
    }
}

// FnOnce : hanya bisa dipanggil sekali karena memindahkan captured value.
fn sekali<F: FnOnce() -> String>(f: F) -> String {
    f()
}

fn trait_pemanggil() {
    let offset = 10;
    println!("  Fn dengan offset        : {}", hitung(|x| x + offset, 5));

    let mut total = 0;
    jalankan(|x| total += x, &[1, 2, 3, 4]);
    println!("  FnMut akumulasi         : {total}");

    let pesan = String::from("dimakan sekali");
    let hasil = sekali(move || format!("{pesan} -> OK"));
    println!("  FnOnce                  : {hasil}");
    // `pesan` tidak bisa dipakai lagi di sini: sudah dipindahkan ke closure.
}

// -----------------------------------------------------------------------------
// 3. Keyword move
// -----------------------------------------------------------------------------
fn move_demo() {
    let nama = String::from("Rust");

    // Tanpa move, closure meminjam `nama`. Dengan move, closure mengambil alih.
    let cetak = move || println!("  move closure            : {nama}");
    cetak();
    cetak();
    println!("  nama sudah dipindah     : tidak bisa dipakai lagi di sini");

    let teks = String::from("abc");
    let panjang = move || teks.len();
    println!("  captured by value       : {}", panjang());
}

// -----------------------------------------------------------------------------
// 4. Iterator adaptor (lazy) & konsumsi
// -----------------------------------------------------------------------------
fn adaptor_demo() {
    let data = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10];

    let hasil: Vec<i32> = data
        .iter()
        .copied()
        .filter(|x| x % 2 == 0)
        .map(|x| x * x)
        .take(3)
        .collect();
    println!("  filter -> map -> take   : {hasil:?}");

    let jumlah: i32 = data.iter().copied().filter(|x| x % 3 == 0).sum();
    println!("  sum kelipatan 3         : {jumlah}");

    let produk: i32 = data.iter().copied().fold(1, |acc, x| acc * x);
    println!("  fold (1*2*...*10)       : {produk}");

    let berpasangan: Vec<String> = data
        .iter()
        .take(3)
        .zip(["a", "b", "c"])
        .map(|(n, s)| format!("{s}{n}"))
        .collect();
    println!("  zip + map               : {berpasangan:?}");

    let pertama = data.iter().copied().find(|x| *x > 7);
    println!("  find (> 7)              : {pertama:?}");

    let semua_genap = data.iter().copied().all(|x| x % 2 == 0);
    println!("  all genap               : {semua_genap}");

    // Lazy: closure di dalam `inspect` tidak jalan sampai iterator dikonsumsi.
    // PENTING: closure meminjam `terpanggil` secara mutabel selama iterator
    // hidup, jadi jangan membaca `terpanggil` sebelum iterator selesai.
    println!("  sebelum ada iterator    : 0");
    let mut terpanggil = 0;
    let iter = data.iter().inspect(|_| terpanggil += 1);
    let jumlah_item = iter.count();
    println!("  sesudah dikonsumsi      : {terpanggil} dari {jumlah_item} item");
}

// -----------------------------------------------------------------------------
// 5. Custom iterator
// -----------------------------------------------------------------------------
struct Langkah {
    current: i32,
    end: i32,
    step: i32,
}

impl Langkah {
    fn new(start: i32, end: i32, step: i32) -> Self {
        Self {
            current: start,
            end,
            step,
        }
    }
}

// Cukup mengimplementasikan `next`; semua adaptor (map, filter, collect, ...)
// langsung tersedia karena blanket impl Iterator.
impl Iterator for Langkah {
    type Item = i32;

    fn next(&mut self) -> Option<Self::Item> {
        if self.current > self.end {
            return None;
        }
        let value = self.current;
        self.current += self.step;
        Some(value)
    }
}

fn main() {
    println!("=== 1. Closure dasar ===");
    closure_dasar();

    println!("\n=== 2. Fn, FnMut, FnOnce ===");
    trait_pemanggil();

    println!("\n=== 3. move ===");
    move_demo();

    println!("\n=== 4. Iterator adaptor ===");
    adaptor_demo();

    println!("\n=== 5. Custom iterator ===");
    let genap: Vec<i32> = Langkah::new(1, 10, 2).collect();
    println!("  Langkah(1..10, 2)       : {genap:?}");
    println!(
        "  jumlah                  : {}",
        Langkah::new(1, 10, 2).sum::<i32>()
    );
    assert_eq!(genap, vec![1, 3, 5, 7, 9]);
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tulis closure `|s: &str| s.chars().count()` dan hitung panjang
//               tiga string.
// 2. [Mudah]    Buat fungsi `fn terapkan<F: FnMut(i32) -> i32>(f: F, data: &[i32]) -> Vec<i32>`
//               yang mengembalikan hasil transformasi semua elemen.
// 3. [Sedang]   Dari Vec<String> berisi "3", "x", "7", gunakan filter_map dan
//               `parse::<i32>().ok()` untuk mengambil angka valid saja.
// 4. [Sedang]   Buat iterator `Fibonacci { a, b }` yang menghasilkan deret
//               tak hingga, lalu `take(10).collect()`.
// 5. [Tantangan] Buat struct `Batch<T>` dengan method `chunks(&self, n) -> Vec<&[T]>`
//               memakai iterator (bukan indexing manual), lalu uji dengan Vec.
// =============================================================================
