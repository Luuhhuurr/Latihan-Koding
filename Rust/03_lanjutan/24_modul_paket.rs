// =============================================================================
// MATERI 24 - MODUL & PAKET
// =============================================================================
//
// PRASYARAT : materi 08 (fungsi), 11 (struct), 18 (trait)
// ESTIMASI  : 45 menit
// FILE      : 03_lanjutan/24_modul_paket.rs
//
// PETA BAGIAN:
//   1. Modul: namespace & privacy
//   2. pub, private, dan akses dari module lain
//   3. use, alias, super, self, crate
//   4. Modul bertingkat & re-export
//   5. Cargo: package vs crate (cara kerja di proyek asli)
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 03_lanjutan/24_modul_paket.rs -o 24_modul_paket
//   .\24_modul_paket
//
// CATATAN:
//   File ini mendemonstrasikan modul secara INLINE supaya tetap mandiri dengan
//   `rustc`. Di proyek Cargo, `mod nama;` memuat `src/nama.rs` atau
//   `src/nama/mod.rs`. Item bersifat private dari module induk kecuali `pub`.
//   Aturan penting: child module boleh mengakses item private milik ancestor;
//   ancestor TIDAK boleh mengakses item private milik child.
// =============================================================================

// -----------------------------------------------------------------------------
// 1 & 2. Modul, namespace, privacy
// -----------------------------------------------------------------------------
mod matematika {
    // `pub mod` membuat module ini bisa diakses dari luar `matematika`.
    pub mod geometri {
        pub fn luas_persegi(sisi: f64) -> f64 {
            sisi * sisi
        }

        pub fn luas_lingkaran(jari: f64) -> f64 {
            std::f64::consts::PI * jari * jari
        }
    }

    pub fn jumlah(a: i32, b: i32) -> i32 {
        a + b
    }

    // Private: hanya bisa dipakai di dalam `matematika` dan turunannya.
    fn rahasia() -> i32 {
        42
    }

    pub fn ambil_rahasia() -> i32 {
        rahasia()
    }
}

mod utilitas {
    // `super` = module induk (di sini: crate root).
    use super::matematika::geometri;

    pub fn luas_dari(sisi: f64) -> f64 {
        geometri::luas_persegi(sisi)
    }

    pub mod teks {
        pub fn besar(s: &str) -> String {
            s.to_uppercase()
        }

        pub fn berlabel(s: &str) -> String {
            format!(">> {s}")
        }
    }

    pub fn demo_self() {
        // `self` = module saat ini (`utilitas`), jadi `self::teks` = `utilitas::teks`.
        let hasil = self::teks::berlabel(&self::teks::besar("self"));
        println!("  self::teks            : {hasil}");
    }
}

// -----------------------------------------------------------------------------
// 3 & 4. use, alias, crate, re-export
// -----------------------------------------------------------------------------
use matematika::geometri::{luas_lingkaran, luas_persegi as luas_kotak};
use utilitas::teks;

// Re-export: module `api` menyediakan ulang fungsi dari module lain.
mod api {
    pub use crate::matematika::jumlah;
    pub fn versi() -> &'static str {
        "api v1"
    }
}

// -----------------------------------------------------------------------------
// 5. Cargo: package vs crate (penjelasan, bukan demo yang dijalankan)
// -----------------------------------------------------------------------------
// - Crate = unit kompilasi tunggal. `rustc file.rs` menghasilkan satu crate.
// - Package = satu atau lebih crate + Cargo.toml. `cargo new nama` membuat:
//     Cargo.toml              -> metadata & dependency
//     src/main.rs             -> binary crate (punya fn main)
//     src/lib.rs              -> library crate (opsional, untuk dipakai ulang)
//     src/modules/nama.rs     -> dimuat via `mod modules; pub mod nama;`
// - `pub use` di `lib.rs` membuat API publik rapi, mis. `crate::api::jumlah`.
// - Cargo otomatis menangani `--edition 2021`, build, test (`cargo test`), dan
//   dependency. Di kurikulum ini semua file mandiri, jadi `rustc` sudah cukup.
fn main() {
    println!("=== 1 & 2. Modul & privacy ===");
    println!("  jumlah(3, 4)          : {}", matematika::jumlah(3, 4));
    println!("  dari private          : {}", matematika::ambil_rahasia());
    println!(
        "  luas persegi (3)      : {}",
        matematika::geometri::luas_persegi(3.0)
    );

    // `matematika::rahasia()` TIDAK bisa dipanggil di sini (E0603).

    println!("\n=== 3. use, alias, super, self, crate ===");
    let kotak = luas_kotak(4.0);
    let lingkaran = luas_lingkaran(2.0);
    let dari_utilitas = utilitas::luas_dari(5.0);
    println!("  alias luas_kotak(4)   : {kotak}");
    println!("  luas_lingkaran(2)     : {lingkaran:.2}");
    println!("  utilitas::luas_dari(5): {dari_utilitas:.2}");
    println!(
        "  crate path            : {}",
        crate::matematika::jumlah(10, 20)
    );
    utilitas::demo_self();

    println!("\n=== 4. Re-export ===");
    println!("  api::jumlah(7, 8)     : {}", api::jumlah(7, 8));
    println!("  api::versi()          : {}", api::versi());
    println!("  teks::besar           : {}", teks::besar("modul"));

    println!("\n=== 5. Ringkasan ===");
    println!("  mod -> namespace, pub -> terlihat, use -> jalur pendek.");
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat module `konversi` dengan `pub fn km_ke_m(km: f64) -> f64`
//               dan panggil dari `main` lewat jalur penuh.
// 2. [Mudah]    Tambahkan `pub mod dalam` di dalam `konversi` berisi fungsi
//               `m_ke_cm`, lalu akses dengan `konversi::dalam::m_ke_cm`.
// 3. [Sedang]   Buat module `akun` dengan field struct private dan method
//               `pub fn set_nama` / `pub fn nama`; tunjukkan akses langsung
//               terhadap field ditolak compiler.
// 4. [Sedang]   Gunakan `use ... as ...` untuk menghindari bentrok dua fungsi
//               bernama `format` dari dua module berbeda.
// 5. [Tantangan] Buat module `perpustakaan` yang me-re-export `pub use` seluruh
//               API penting dari submodule `buku` dan `anggota`, lalu pakai
//               jalur `perpustakaan::...` saja di `main`.
// =============================================================================
