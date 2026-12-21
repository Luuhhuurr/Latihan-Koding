// =============================================================================
// MATERI 26 - FILE I/O
// =============================================================================
//
// PRASYARAT : materi 14 (Result & `?`), 16 (String)
// ESTIMASI  : 45 menit
// FILE      : 03_lanjutan/26_file_io.rs
//
// PETA BAGIAN:
//   1. fs::write & fs::read_to_string (jalan pintas)
//   2. File, OpenOptions, dan mode append
//   3. BufWriter: menulis banyak baris lebih cepat
//   4. BufReader: membaca per baris & `lines()`
//   5. metadata & read_dir; membersihkan folder sementara
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 03_lanjutan/26_file_io.rs -o 26_file_io
//   .\26_file_io
//
// CATATAN:
//   `?` pada fungsi yang mengembalikan Result<_, io::Error> membuat kode I/O
//   pendek dan rapi. `BufWriter`/`BufReader` menyimpan data sementara sehingga
//   mengurangi jumlah syscall — selalu flush (atau drop) sebelum membaca lagi.
//   Demo memakai folder di std::env::temp_dir() dan menghapusnya di akhir,
//   jadi tidak meninggalkan berkas di repo.
// =============================================================================

use std::env;
use std::fs::{self, File, OpenOptions};
use std::io::{self, BufRead, BufReader, BufWriter, Write};
use std::path::{Path, PathBuf};

fn folder_demo() -> PathBuf {
    let dir = env::temp_dir().join(format!("rust_materi26_{}", std::process::id()));
    let _ = fs::remove_dir_all(&dir); // bersihkan sisa dari run sebelumnya
    fs::create_dir_all(&dir).expect("gagal membuat folder sementara");
    dir
}

// -----------------------------------------------------------------------------
// 1. Jalan pintas: fs::write & fs::read_to_string
// -----------------------------------------------------------------------------
fn jalan_pintas(dir: &Path) -> io::Result<()> {
    let path = dir.join("singkat.txt");
    fs::write(&path, "baris pertama\nbaris kedua\n")?;
    let isi = fs::read_to_string(&path)?;
    println!("  isi singkat.txt     : {:?}", isi);
    println!("  panjang karakter    : {}", isi.len());
    Ok(())
}

// -----------------------------------------------------------------------------
// 2. File & OpenOptions
// -----------------------------------------------------------------------------
fn file_dan_append(dir: &Path) -> io::Result<()> {
    let path = dir.join("catatan.txt");

    // File::create = truncate (kosongkan) atau buat baru.
    let mut file = File::create(&path)?;
    file.write_all(b"awal\n")?;
    drop(file); // tutup file sebelum membuka lagi

    // OpenOptions memberi kontrol: create + append tidak menimpa isi lama.
    let mut file = OpenOptions::new().create(true).append(true).open(&path)?;
    file.write_all(b"ditambah\n")?;
    file.flush()?;

    println!("  isi catatan.txt     : {:?}", fs::read_to_string(&path)?);
    Ok(())
}

// -----------------------------------------------------------------------------
// 3 & 4. BufWriter & BufReader
// -----------------------------------------------------------------------------
fn buffer_demo(dir: &Path) -> io::Result<()> {
    let path = dir.join("buffer.txt");

    {
        let file = File::create(&path)?;
        let mut writer = BufWriter::new(file);
        for i in 1..=4 {
            writeln!(writer, "baris-{i}: {:04}", i * i)?;
        }
        writer.flush()?;
        // `writer` di-drop di akhir scope; flush eksplisit di atas sudah aman.
    }

    let file = File::open(&path)?;
    let reader = BufReader::new(file);
    println!("  dibaca per baris    :");
    for (index, line) in reader.lines().enumerate() {
        println!("    [{}] {}", index + 1, line?);
    }

    // Alternatif singkat: fs::read_to_string + `lines()` pada &str.
    let teks = fs::read_to_string(&path)?;
    let jumlah: usize = teks.lines().count();
    println!("  total baris         : {jumlah}");
    Ok(())
}

// -----------------------------------------------------------------------------
// 5. metadata & read_dir
// -----------------------------------------------------------------------------
fn info_folder(dir: &Path) -> io::Result<()> {
    let meta = fs::metadata(dir)?;
    println!("  folder adalah dir   : {}", meta.is_dir());

    let mut nama: Vec<String> = fs::read_dir(dir)?
        .filter_map(|entry| entry.ok())
        .filter_map(|entry| entry.file_name().into_string().ok())
        .collect();
    nama.sort(); // urutan read_dir tidak dijamin -> sort agar deterministik
    println!("  isi folder          : {nama:?}");
    Ok(())
}

fn main() {
    let dir = folder_demo();
    println!("folder sementara    : {}", dir.display());

    println!("\n=== 1. jalan pintas ===");
    jalan_pintas(&dir).expect("jalan_pintas gagal");

    println!("\n=== 2. File & OpenOptions ===");
    file_dan_append(&dir).expect("file_dan_append gagal");

    println!("\n=== 3 & 4. BufWriter / BufReader ===");
    buffer_demo(&dir).expect("buffer_demo gagal");

    println!("\n=== 5. metadata & read_dir ===");
    info_folder(&dir).expect("info_folder gagal");

    let _ = fs::remove_dir_all(&dir);
    println!("\n  dibersihkan         : {}", !dir.exists());
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tulis string "hello\n" ke file sementara lalu baca lagi dengan
//               `fs::read_to_string`; bandingkan dengan `fs::read` (Vec<u8>).
// 2. [Mudah]    Buat fungsi `fn tambah_baris(path: &Path, s: &str) -> io::Result<()>`
//               memakai OpenOptions append, lalu panggil tiga kali.
// 3. [Sedang]   Salin isi file teks ke file lain lewat BufReader + BufWriter
//               (bukan `fs::copy`), lalu cocokkan isinya dengan `assert_eq!`.
// 4. [Sedang]   Baca file CSV 3 kolom per baris, tukar kolom pertama & ketiga,
//               tulis hasilnya ke file baru.
// 5. [Tantangan] Buat fungsi `fn hitung_kata(path: &Path) -> io::Result<BTreeMap<String, usize>>`
//               yang menghitung frekuensi kata (huruf kecil) dan mengembalikan
//               peta terurut. Bersihkan file/folder sementara di akhir.
// =============================================================================
