// =============================================================================
// MATERI 25 - MACRO DASAR (macro_rules!)
// =============================================================================
//
// PRASYARAT : materi 08 (fungsi), 18 (trait), 19 (generics)
// ESTIMASI  : 45 menit
// FILE      : 03_lanjutan/25_macro_dasar.rs
//
// PETA BAGIAN:
//   1. macro_rules!: pola, rule, dan expansion
//   2. Fragment specifier: expr, ident, ty, literal
//   3. Repetisi: $($x:expr),* dan trailing comma
//   4. Hygiene: variabel lokal macro tidak bentrok dengan pemanggil
//   5. Macro vs fungsi & `println!` sekilas
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 03_lanjutan/25_macro_dasar.rs -o 25_macro_dasar
//   .\25_macro_dasar
//
// CATATAN:
//   Macro bekerja pada TOKEN, sebelum type checking. Itu sebabnya macro bisa
//   menerima jumlah argumen berubah-ubah dan bahkan membuat item (struct,
//   impl), tetapi error-nya sering muncul di tempat pemanggilan. Gunakan fungsi
//   biasa jika logika bisa dinyatakan dengan tipe; pakai macro jika perlu
//   variadik, kode berulang, atau pembuatan item.
// =============================================================================

// -----------------------------------------------------------------------------
// 1. macro_rules!: aturan pertama yang cocok yang dipakai
// -----------------------------------------------------------------------------
macro_rules! buat_vec {
    // Rule 1: tanpa argumen -> Vec kosong.
    () => {
        Vec::new()
    };
    // Rule 2: satu atau lebih ekspresi, boleh diakhiri koma.
    ($($item:expr),+ $(,)?) => {{
        let mut v = Vec::new();
        $(v.push($item);)+
        v
    }};
}

// -----------------------------------------------------------------------------
// 2. Fragment specifier & multiple rules
// -----------------------------------------------------------------------------
macro_rules! hitung {
    ($a:expr, +, $b:expr) => {
        $a + $b
    };
    ($a:expr, *, $b:expr) => {
        $a * $b
    };
    ($a:expr) => {
        $a
    };
}

macro_rules! info {
    // `ident` = nama variabel, `stringify!` mengubah token jadi string.
    ($nama:ident) => {
        println!("  {} = {} (baris {})", stringify!($nama), $nama, line!())
    };
}

// -----------------------------------------------------------------------------
// 3. Repetisi dengan akumulasi
// -----------------------------------------------------------------------------
macro_rules! maks {
    ($first:expr $(, $rest:expr)* $(,)?) => {{
        let mut tertinggi = $first;
        // Loop tetap ada walaupun `$rest` kosong, jadi `mut` selalu dipakai.
        for nilai in [$($rest),*] {
            if nilai > tertinggi {
                tertinggi = nilai;
            }
        }
        tertinggi
    }};
}

// -----------------------------------------------------------------------------
// 4. Hygiene: `hasil` di dalam macro BUKAN `hasil` milik pemanggil
// -----------------------------------------------------------------------------
macro_rules! kuadrat {
    ($x:expr) => {{
        let hasil = $x * $x;
        hasil
    }};
}

// -----------------------------------------------------------------------------
// 5. Macro bisa membuat item: struct baru dari tipe yang diberikan
// -----------------------------------------------------------------------------
macro_rules! buat_pembungkus {
    ($nama:ident, $t:ty) => {
        #[derive(Debug)]
        struct $nama(pub $t);
    };
}

buat_pembungkus!(Skor, i32);
buat_pembungkus!(Nama, &'static str);

// -----------------------------------------------------------------------------
// `concat!`, `stringify!`, `line!`, `file!` adalah built-in macro yang sering
// dipakai bersama macro_rules! untuk logging dan assertion.
fn main() {
    println!("=== 1. buat_vec! ===");
    let kosong: Vec<i32> = buat_vec![];
    let isi = buat_vec![1, 2, 3,];
    println!("  kosong : {kosong:?}");
    println!("  isi    : {isi:?}");

    println!("\n=== 2. Fragment: expr, ident, literal ===");
    println!("  7 + 5  : {}", hitung!(7, +, 5));
    println!("  7 * 5  : {}", hitung!(7, *, 5));
    println!("  tunggal: {}", hitung!(9));
    let nilai = 42;
    info!(nilai);
    println!("  concat : {}", concat!("rust", "-", "macro"));

    println!("\n=== 3. Repetisi & akumulasi ===");
    println!("  maks   : {}", maks!(3, 9, 2, 7,));
    println!("  satu   : {}", maks!(8));

    println!("\n=== 4. Hygiene ===");
    let hasil = 100;
    println!("  kuadrat!(6) : {}", kuadrat!(6));
    println!("  hasil tetap : {hasil}");

    println!("\n=== 5. Macro pembuat item ===");
    let s = Skor(88);
    let n = Nama("Rust");
    println!("  Skor : {s:?} (nilai {})", s.0);
    println!("  Nama : {n:?} (nilai {})", n.0);

    println!("\n=== Ringkasan macro vs fungsi ===");
    println!("  macro : variadik, token-level, bisa bikin item, error di callsite");
    println!("  fungsi: bertipe, lebih mudah di-debug, tidak bisa bikin struct baru");
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat macro `dua_kali!($x:expr)` yang mengembalikan `$x * 2`,
//               lalu panggil dengan ekspresi dan dengan variabel.
// 2. [Mudah]    Buat macro `tampil!($($arg:tt)*)` yang meneruskan argumen ke
//               `println!`, lalu panggil seperti `tampil!("a={}", 1)`.
// 3. [Sedang]   Buat macro `min!($first:expr $(, $rest:expr)*)` yang mencari
//               nilai terkecil (kebalikan dari `maks!` di atas).
// 4. [Sedang]   Buat macro `bangun!($n:ident { $($field:ident: $val:expr),* })`
//               yang membuat struct literal. Uji dengan struct `Titik { x, y }`.
// 5. [Tantangan] Buat macro `counter!()` yang memakai `static AtomicUsize` dan
//               mengembalikan nomor urut tiap pemanggilan. Jelaskan kenapa
//               `static` dipakai, bukan `let` biasa.
// =============================================================================
