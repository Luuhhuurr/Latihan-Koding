// =============================================================================
// MATERI 05 - INPUT, OUTPUT, DAN FORMAT
// =============================================================================
//
// PRASYARAT : materi 03 (variabel) dan 04 (operator)
// ESTIMASI  : 35 menit
// FILE      : 01_dasar/05_input_output.rs
//
// PETA BAGIAN:
//   1. print!, println!, eprint!, eprintln!
//   2. Format specifier: {}, {:?}, {:#?}
//   3. Lebar, perataan, presisi, dan format angka
//   4. Named argument dan capture variabel
//   5. format! dan string building
//   6. Membaca input dengan read_line (via BufRead)
//   7. Parsing input dan validasi sederhana
//   +  Latihan
//
// CARA MENJALANKAN (PowerShell, dari folder Rust/):
//   rustc --edition 2021 01_dasar/05_input_output.rs -o 05_input_output.exe
//   .\05_input_output.exe
//
// CATATAN:
//   Demo input di materi ini memakai `std::io::Cursor`, yaitu "pipa" teks di
//   memori, sehingga program selesai tanpa menunggu keyboard dan output
//   deterministik. Untuk input keyboard sungguhan, ganti Cursor dengan
//   `std::io::stdin().lock()` (contoh di komentar bagian 6).
// =============================================================================

use std::io::{BufRead, Cursor};

fn main() {
    // -------------------------------------------------------------------------
    // 1. print!, println!, eprint!, eprintln!
    // -------------------------------------------------------------------------
    println!("=== 1. print! vs println! ===");
    print!("Ini ");
    print!("satu ");
    println!("baris.");
    // eprintln! menulis ke stderr, berguna untuk pesan error/log.
    eprintln!("(pesan ini dikirim ke stderr, bukan stdout)");

    // -------------------------------------------------------------------------
    // 2. Format specifier: {}, {:?}, {:#?}
    // -------------------------------------------------------------------------
    println!("\n=== 2. Format specifier ===");
    let nama = "Siti";
    let nilai = 87.5;
    println!("Display : {} mendapat nilai {}", nama, nilai);
    println!("Debug   : {:?}", (nama, nilai));
    let daftar = vec![1, 2, 3];
    println!("Debug vec: {:?}", daftar);

    #[derive(Debug)]
    struct Mahasiswa {
        nama: &'static str,
        umur: u8,
    }
    let mhs = Mahasiswa {
        nama: "Andi",
        umur: 20,
    };
    println!("Pretty debug:\n{:#?}", mhs);
    println!("akses field: {} ({})", mhs.nama, mhs.umur);

    // -------------------------------------------------------------------------
    // 3. Lebar, perataan, presisi, dan format angka
    // -------------------------------------------------------------------------
    println!("\n=== 3. Lebar, perataan & presisi ===");
    println!("|{:10}|", "kiri"); // rata kiri default string
    println!("|{:>10}|", "kanan");
    println!("|{:^10}|", "tengah");
    println!("|{:<10}|", "eksplisit kiri");
    println!("|{:010}|", 42); // padding nol
    println!("|{:>8.2}|", 3.14159); // lebar 8, 2 desimal
    println!("{:.3}", 2.0_f64); // 2.000
    println!("{:e}", 12345.678); // notasi ilmiah
    println!(
        "desimal 255 = {:b} biner, {:o} oktal, {:x} heksa",
        255, 255, 255
    );
    println!("heksa besar = {:X}", 255);
    println!("persen      = {:.1}%", 87.5);
    println!("plus sign   = {:+}", 5);

    // -------------------------------------------------------------------------
    // 4. Named argument dan capture variabel
    // -------------------------------------------------------------------------
    println!("\n=== 4. Named argument & capture ===");
    let panjang = 12;
    let lebar = 5;
    println!("panjang={panjang}, lebar={lebar}, luas={}", panjang * lebar);
    println!("{nama} tinggal di {kota}", kota = "Bandung");
    // Posisi bisa diulang dengan indeks.
    println!("{0} suka {1}, {0} juga suka {1}", "Rina", "kopi");

    // -------------------------------------------------------------------------
    // 5. format! dan string building
    // -------------------------------------------------------------------------
    println!("\n=== 5. format! ===");
    let baris = format!("[{nama:^8}] nilai={nilai:.1}");
    println!("{baris}");
    let mut laporan = String::new();
    for i in 1..=3 {
        laporan.push_str(&format!("baris {i}\n"));
    }
    print!("{laporan}");

    // -------------------------------------------------------------------------
    // 6. Membaca input dengan read_line (via BufRead)
    // -------------------------------------------------------------------------
    println!("=== 6. Membaca input ===");
    // Simulasi input keyboard: dua baris teks.
    let data_masuk = "Budi\n21\n";
    let mut reader = Cursor::new(data_masuk);

    // Kode untuk keyboard sungguhan:
    //   let stdin = std::io::stdin();
    //   let mut reader = stdin.lock();
    //   let mut baris = String::new();
    //   reader.read_line(&mut baris)?;
    let nama_input = baca_baris(&mut reader);
    let umur_input = baca_baris(&mut reader);
    println!("input mentah: nama={nama_input:?}, umur={umur_input:?}");
    println!(
        "setelah trim: nama={:?}, umur={:?}",
        nama_input.trim(),
        umur_input.trim()
    );

    // -------------------------------------------------------------------------
    // 7. Parsing input dan validasi sederhana
    // -------------------------------------------------------------------------
    println!("\n=== 7. Parsing & validasi ===");
    let umur: u32 = match umur_input.trim().parse() {
        Ok(n) => n,
        Err(_) => {
            println!("umur tidak valid, memakai 0");
            0
        }
    };
    println!("{nama_input} berumur {umur} tahun");
    if umur >= 18 {
        println!("status: dewasa");
    } else {
        println!("status: belum dewasa");
    }

    // Fungsi bantu: membaca satu baris dari BufRead.
    fn baca_baris<R: BufRead>(reader: &mut R) -> String {
        let mut buffer = String::new();
        reader.read_line(&mut buffer).expect("gagal membaca");
        buffer
    }

    // CATATAN: read_line mengembalikan jumlah byte yang dibaca, dan baris
    // berisi '\n' di akhir (di Windows bisa "\r\n"). Selalu `.trim()` dulu.
}

// =============================================================================
// LATIHAN:
//   1. Cetak tabel 3 kolom (No, Nama, Nilai) dengan lebar rata kanan/kiri.
//   2. Format angka 1234567.891 menjadi "1,234,567.89" (buat manual).
//   3. Buat fungsi `baca_dua_angka` yang membaca dua baris dari BufRead dan
//      mengembalikan Result<(i32, i32), String>.
//   4. Tampilkan 255 dalam biner, oktal, desimal, dan heksadesimal.
//   5. Simulasikan input "salah" lalu "42" dengan Cursor; tampilkan pesan
//      error untuk input pertama dan nilai 42 untuk input kedua.
//   6. Cetak pi dengan lebar 10 dan presisi 4, rata tengah.
// =============================================================================
