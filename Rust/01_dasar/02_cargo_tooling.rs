// =============================================================================
// MATERI 02 - RUSTC, CARGO, DAN TOOLING
// =============================================================================
//
// PRASYARAT : materi 01 (hello world)
// ESTIMASI  : 30 menit
// FILE      : 01_dasar/02_cargo_tooling.rs
//
// PETA BAGIAN:
//   1. rustc vs cargo
//   2. Perintah rustc untuk file tunggal
//   3. Cargo: package, crate, target
//   4. Struktur proyek Cargo
//   5. Cargo.toml dan profile
//   6. Perintah cargo sehari-hari
//   7. Membaca pesan compiler
//   +  Latihan
//
// CARA MENJALANKAN (PowerShell, dari folder Rust/):
//   rustc --edition 2021 01_dasar/02_cargo_tooling.rs -o 02_cargo_tooling.exe
//   .\02_cargo_tooling.exe
//
// CATATAN:
//   Materi ini mendemokan konsep tooling lewat output terprogram, bukan dengan
//   menjalankan cargo dari dalam program. Coba perintah cargo sungguhan di
//   terminal seperti yang ditulis di komentar bagian 6.
// =============================================================================

// -----------------------------------------------------------------------------
// 1. rustc vs cargo
// -----------------------------------------------------------------------------
fn main() {
    println!("=== 1. rustc vs cargo ===");
    println!("rustc  = compiler Rust, mengubah .rs menjadi executable.");
    println!("cargo  = build tool + package manager resmi Rust.");
    println!("File tunggal : rustc --edition 2021 file.rs -o program");
    println!("Proyek serius: cargo new nama_proyek, lalu cargo run.");

    // -------------------------------------------------------------------------
    // 2. Perintah rustc untuk file tunggal
    // -------------------------------------------------------------------------
    println!("\n=== 2. Perintah rustc ===");
    let perintah = [
        "rustc --version",
        "rustc --edition 2021 main.rs -o program",
        "rustc --edition 2021 --test file.rs -o test_program",
        "rustc --edition 2021 -O main.rs -o program_optimasi",
        "rustc --edition 2021 --crate-type lib lib.rs",
    ];
    for (i, cmd) in perintah.iter().enumerate() {
        println!("{}. {}", i + 1, cmd);
    }
    println!("Flag -O mengaktifkan optimasi; compile lebih lama, program lebih cepat.");

    // -------------------------------------------------------------------------
    // 3. Cargo: package, crate, target
    // -------------------------------------------------------------------------
    println!("\n=== 3. Istilah Cargo ===");
    let istilah = [
        ("package", "satu folder proyek dengan Cargo.toml"),
        ("crate", "satu unit kompilasi: library atau binary"),
        ("target", "hasil build: bin, lib, test, example, benchmark"),
        ("registry", "sumber crate pihak ketiga di crates.io"),
        ("Cargo.lock", "catatan versi persis dependency yang dipakai"),
    ];
    for (nama, arti) in istilah {
        println!("- {:<12} : {}", nama, arti);
    }

    // -------------------------------------------------------------------------
    // 4. Struktur proyek Cargo
    // -------------------------------------------------------------------------
    println!("\n=== 4. Struktur proyek Cargo ===");
    println!("nama_proyek/");
    println!("  Cargo.toml        manifest: nama, versi, dependency");
    println!("  Cargo.lock        dikunci otomatis oleh Cargo");
    println!("  src/");
    println!("    main.rs         binary utama (crate root)");
    println!("    lib.rs          opsional: library");
    println!("  tests/            integration test");
    println!("  target/           hasil build, jangan di-commit");

    // -------------------------------------------------------------------------
    // 5. Cargo.toml dan profile
    // -------------------------------------------------------------------------
    println!("\n=== 5. Contoh Cargo.toml ===");
    let manifest = r#"[package]
name = "latihan_rust"
version = "0.1.0"
edition = "2021"

[dependencies]
# crate eksternal ditulis di sini, misalnya: serde = "1"

[profile.release]
opt-level = 3
"#;
    println!("{manifest}");
    // CATATAN: kurikulum Rust ini sengaja tanpa dependency eksternal supaya
    // setiap materi cukup dikompilasi dengan rustc dan 100% offline.

    // -------------------------------------------------------------------------
    // 6. Perintah cargo sehari-hari
    // -------------------------------------------------------------------------
    println!("=== 6. Perintah cargo sehari-hari ===");
    let cargo_cmds = [
        ("cargo new nama", "buat proyek binary baru"),
        ("cargo init", "inisialisasi proyek di folder yang ada"),
        ("cargo build", "compile mode debug ke target/debug"),
        ("cargo run", "compile lalu jalankan"),
        ("cargo check", "cek tipe tanpa menghasilkan binary (cepat)"),
        ("cargo test", "jalankan unit test dan integration test"),
        ("cargo fmt", "rapikan format dengan rustfmt"),
        ("cargo clippy", "lint gaya dan potensi bug"),
        ("cargo doc --open", "bangun dan buka dokumentasi HTML"),
        ("cargo build --release", "compile mode release teroptimasi"),
    ];
    for (cmd, arti) in cargo_cmds {
        println!("- {:<22} {}", cmd, arti);
    }

    // -------------------------------------------------------------------------
    // 7. Membaca pesan compiler
    // -------------------------------------------------------------------------
    println!("\n=== 7. Anatomi pesan error compiler ===");
    println!("error[E0382]: borrow of moved value: `data`");
    println!("  --> src/main.rs:10:20");
    println!("   |");
    println!("10 |     consume(data);");
    println!("   |             ^^^^ value moved here");
    println!("   = note: move occurs because `data` has type `String`");
    println!("   = help: consider cloning the value if performance allows");
    println!();
    println!("Bacalah dari atas: kode error, lokasi, sebab, lalu saran help.");
    println!("Pesan compiler Rust adalah guru terbaik saat belajar ownership.");

    // Demo kecil: memeriksa versi edition yang dipakai saat compile.
    println!("\n=== Info build ===");
    #[cfg(debug_assertions)]
    println!("Profil build : debug (assertions aktif)");
    #[cfg(not(debug_assertions))]
    println!("Profil build : release (optimasi aktif)");

    let edisi = if cfg!(edition = "2024") {
        "2024"
    } else if cfg!(edition = "2021") {
        "2021"
    } else {
        "lain"
    };
    println!("Edition aktif: {edisi}");
    println!("OS target   : {}", std::env::consts::OS);
    println!("Arsitektur  : {}", std::env::consts::ARCH);
}

// =============================================================================
// LATIHAN:
//   1. Di terminal, jalankan `cargo new coba_cargo`, masuk foldernya, lalu
//      `cargo run`. Bandingkan isi src/main.rs dengan materi 01.
//   2. Jalankan `cargo check` lalu `cargo build --release`; bandingkan isi
//      folder target/debug dan target/release.
//   3. Tambahkan satu fungsi di proyek coba_cargo dan panggil dari main.
//   4. Buat kesalahan tipe dengan sengaja, lalu baca pesan compiler dan
//      tuliskan 3 bagian penting dari pesan tersebut.
//   5. Jalankan `cargo fmt --check` dan `cargo clippy` di proyek coba_cargo.
//   6. Cari tahu perbedaan `cargo build` dan `cargo check` lewat `--help`.
// =============================================================================
