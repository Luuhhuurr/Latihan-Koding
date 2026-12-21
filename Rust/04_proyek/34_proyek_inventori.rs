// =============================================================================
// MATERI 34 - PROYEK 2: SISTEM INVENTORI
// =============================================================================
//
// PRASYARAT : materi 11 (struct), 17 (HashMap), 23 (error), 26 (file I/O),
//             27 (JSON manual), 28 (sorting)
// ESTIMASI  : 90 menit
// FILE      : 04_proyek/34_proyek_inventori.rs
//
// PETA BAGIAN:
//   1. Model Barang & Inventori (BTreeMap -> kode selalu terurut)
//   2. Validasi: tambah, ubah stok, hapus
//   3. Serialisasi & parser JSON manual
//   4. Laporan: sorting multi-kriteria & total nilai
//   5. Mode demo (folder sementara) + mode CLI
//   +  Latihan
//
// CARA MENJALANKAN (dari folder Rust/):
//   rustc --edition 2021 04_proyek/34_proyek_inventori.rs -o 34_proyek_inventori
//   .\34_proyek_inventori                                (mode demo)
//   .\34_proyek_inventori tambah P01 Pensil 12 2500
//   .\34_proyek_inventori stok P01 -3
//   .\34_proyek_inventori daftar
//   .\34_proyek_inventori laporan
//   .\34_proyek_inventori hapus P01
//
// File data: `inventori.json` (bisa diganti lewat env INVENTORI_FILE).
// CATATAN:
//   BTreeMap dipilih bukan HashMap supaya iterasi sudah terurut -> output
//   deterministik tanpa `sort` tambahan. Parser JSON di sini sengaja dibuat
//   minimal dan hanya membaca format yang ditulis sendiri oleh `to_json`.
//   Mode demo memakai folder sementara dan membersihkannya di akhir.
// =============================================================================

use std::collections::BTreeMap;
use std::env;
use std::fs;
use std::path::{Path, PathBuf};

// -----------------------------------------------------------------------------
// 1 & 2. Model & operasi dengan validasi
// -----------------------------------------------------------------------------
#[derive(Clone, Debug)]
struct Barang {
    kode: String,
    nama: String,
    stok: u32,
    harga: u64,
}

struct Inventori {
    path: PathBuf,
    items: BTreeMap<String, Barang>,
}

impl Inventori {
    fn baru(path: PathBuf) -> Self {
        Self {
            path,
            items: BTreeMap::new(),
        }
    }

    fn tambah(&mut self, kode: &str, nama: &str, stok: u32, harga: u64) -> Result<(), String> {
        if kode.trim().is_empty() || nama.trim().is_empty() {
            return Err("kode dan nama wajib diisi".to_string());
        }
        if harga == 0 {
            return Err("harga harus lebih dari 0".to_string());
        }
        if self.items.contains_key(kode) {
            return Err(format!("kode {kode} sudah ada"));
        }
        self.items.insert(
            kode.to_string(),
            Barang {
                kode: kode.to_string(),
                nama: nama.to_string(),
                stok,
                harga,
            },
        );
        Ok(())
    }

    // Delta negatif menurunkan stok; stok tidak boleh minus.
    fn ubah_stok(&mut self, kode: &str, delta: i64) -> Result<u32, String> {
        let barang = self
            .items
            .get_mut(kode)
            .ok_or_else(|| format!("kode {kode} tidak ditemukan"))?;
        let baru = barang.stok as i64 + delta;
        if baru < 0 {
            return Err(format!("stok tidak boleh negatif (sisa {})", barang.stok));
        }
        barang.stok = baru as u32;
        Ok(barang.stok)
    }

    fn hapus(&mut self, kode: &str) -> Result<Barang, String> {
        self.items
            .remove(kode)
            .ok_or_else(|| format!("kode {kode} tidak ditemukan"))
    }

    fn nilai_total(&self) -> u64 {
        self.items.values().map(|b| b.stok as u64 * b.harga).sum()
    }

    // Urut: stok ascending, lalu kode ascending (BTreeMap sudah urut per kode).
    fn laporan(&self) -> Vec<&Barang> {
        let mut hasil: Vec<&Barang> = self.items.values().collect();
        hasil.sort_by(|a, b| a.stok.cmp(&b.stok).then_with(|| a.kode.cmp(&b.kode)));
        hasil
    }
}

// -----------------------------------------------------------------------------
// 3. Serialisasi & parser JSON manual
// -----------------------------------------------------------------------------
fn escape_json(text: &str) -> String {
    let mut out = String::new();
    for ch in text.chars() {
        match ch {
            '"' => out.push_str("\\\""),
            '\\' => out.push_str("\\\\"),
            '\n' => out.push_str("\\n"),
            '\t' => out.push_str("\\t"),
            c => out.push(c),
        }
    }
    out
}

fn unescape_json(raw: &str) -> Option<(String, &str)> {
    let mut out = String::new();
    let mut chars = raw.char_indices();
    while let Some((index, ch)) = chars.next() {
        match ch {
            '"' => return Some((out, &raw[index + 1..])),
            '\\' => {
                let esc = chars.next()?.1;
                match esc {
                    '"' => out.push('"'),
                    '\\' => out.push('\\'),
                    'n' => out.push('\n'),
                    't' => out.push('\t'),
                    other => out.push(other),
                }
            }
            c => out.push(c),
        }
    }
    None
}

fn baca_field(inner: &str, key: &str) -> Option<String> {
    let penanda = format!("\"{key}\":");
    let after = inner.split_once(&penanda)?.1.trim_start();
    if let Some(rest) = after.strip_prefix('"') {
        return unescape_json(rest).map(|(value, _)| value);
    }
    let end = after.find(|c| c == ',' || c == '}').unwrap_or(after.len());
    Some(after[..end].trim().to_string())
}

impl Inventori {
    fn to_json(&self) -> String {
        let mut out = String::from("[\n");
        let items: Vec<&Barang> = self.items.values().collect();
        for (i, b) in items.iter().enumerate() {
            let koma = if i + 1 < items.len() { "," } else { "" };
            out.push_str(&format!(
                "  {{\"kode\": \"{}\", \"nama\": \"{}\", \"stok\": {}, \"harga\": {}}}{koma}\n",
                escape_json(&b.kode),
                escape_json(&b.nama),
                b.stok,
                b.harga
            ));
        }
        out.push_str("]\n");
        out
    }

    fn simpan(&self) -> Result<(), String> {
        fs::write(&self.path, self.to_json()).map_err(|e| format!("gagal menyimpan: {e}"))
    }

    fn muat(path: &Path) -> Result<Self, String> {
        let mut inv = Self::baru(path.to_path_buf());
        if !path.exists() {
            return Ok(inv);
        }
        let teks = fs::read_to_string(path).map_err(|e| format!("gagal membaca: {e}"))?;
        for baris in teks.lines() {
            let baris = baris.trim().trim_end_matches(',');
            let Some(inner) = baris.strip_prefix('{').and_then(|s| s.strip_suffix('}')) else {
                continue; // lewati "[" dan "]"
            };
            let kode = baca_field(inner, "kode").ok_or("field kode hilang")?;
            let nama = baca_field(inner, "nama").ok_or("field nama hilang")?;
            let stok: u32 = baca_field(inner, "stok")
                .ok_or("field stok hilang")?
                .parse()
                .map_err(|_| "stok bukan angka")?;
            let harga: u64 = baca_field(inner, "harga")
                .ok_or("field harga hilang")?
                .parse()
                .map_err(|_| "harga bukan angka")?;
            inv.items.insert(
                kode.clone(),
                Barang {
                    kode,
                    nama,
                    stok,
                    harga,
                },
            );
        }
        Ok(inv)
    }
}

// -----------------------------------------------------------------------------
// 4 & 5. Laporan, demo, dan CLI
// -----------------------------------------------------------------------------
fn laporan(inv: &Inventori) {
    println!("  kode | nama           | stok | harga  | nilai");
    println!("  -----+----------------+------+--------+----------");
    for b in inv.laporan() {
        println!(
            "  {:<4} | {:<14} | {:>4} | {:>6} | {}",
            b.kode,
            b.nama,
            b.stok,
            b.harga,
            b.stok as u64 * b.harga
        );
    }
    println!("  TOTAL NILAI : {}", inv.nilai_total());
}

fn demo() -> Result<(), String> {
    let dir = env::temp_dir().join(format!("rust_proyek34_{}", std::process::id()));
    let _ = fs::remove_dir_all(&dir);
    fs::create_dir_all(&dir).map_err(|e| e.to_string())?;
    let path = dir.join("inventori.json");

    println!("=== MODE DEMO (folder sementara) ===");
    let mut inv = Inventori::baru(path.clone());
    inv.tambah("P01", "Pensil", 12, 2500)?;
    inv.tambah("B01", "Buku", 4, 15000)?;
    inv.tambah("R01", "Penggaris", 30, 3000)?;

    println!("\n-- validasi --");
    println!(
        "  duplikat      : {:?}",
        inv.tambah("P01", "Duplikat", 1, 100).err()
    );
    println!("  stok minus    : {:?}", inv.ubah_stok("B01", -99).err());
    println!("  ubah stok P01 : {:?}", inv.ubah_stok("P01", -3));

    println!("\n-- laporan sebelum disimpan --");
    laporan(&inv);

    inv.simpan()?;
    println!("\n-- JSON tersimpan --");
    print!("{}", inv.to_json());

    let dimuat = Inventori::muat(&path)?;
    println!("-- dimuat ulang --");
    println!("  jumlah barang : {}", dimuat.items.len());
    println!("  nilai total   : {}", dimuat.nilai_total());
    assert_eq!(dimuat.items.len(), 3);
    assert_eq!(dimuat.nilai_total(), inv.nilai_total());

    let _ = fs::remove_dir_all(&dir);
    println!("\n  folder dibersihkan: {}", !dir.exists());
    Ok(())
}

fn cli(args: &[String]) -> Result<(), String> {
    let path = env::var("INVENTORI_FILE")
        .map(PathBuf::from)
        .unwrap_or_else(|_| PathBuf::from("inventori.json"));
    let mut inv = Inventori::muat(&path)?;

    match args[0].as_str() {
        "tambah" if args.len() == 5 => {
            let stok: u32 = args[3].parse().map_err(|_| "stok bukan angka")?;
            let harga: u64 = args[4].parse().map_err(|_| "harga bukan angka")?;
            inv.tambah(&args[1], &args[2], stok, harga)?;
            inv.simpan()?;
            println!("ditambah: {}", args[1]);
        }
        "stok" if args.len() == 3 => {
            let delta: i64 = args[2].parse().map_err(|_| "delta bukan angka")?;
            let sisa = inv.ubah_stok(&args[1], delta)?;
            inv.simpan()?;
            println!("stok {} sekarang {sisa}", args[1]);
        }
        "hapus" if args.len() == 2 => {
            let barang = inv.hapus(&args[1])?;
            inv.simpan()?;
            println!("dihapus: {} ({})", barang.kode, barang.nama);
        }
        "daftar" => {
            for b in inv.items.values() {
                println!("{} | {} | stok {} | {}", b.kode, b.nama, b.stok, b.harga);
            }
        }
        "laporan" => laporan(&inv),
        _ => {
            return Err(
                "pakai: tambah KODE NAMA STOK HARGA | stok KODE DELTA | hapus KODE | daftar | laporan"
                    .to_string(),
            );
        }
    }
    Ok(())
}

fn main() {
    let args: Vec<String> = env::args().skip(1).collect();
    let hasil = if args.is_empty() { demo() } else { cli(&args) };
    if let Err(err) = hasil {
        eprintln!("Error: {err}");
        std::process::exit(1);
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tambahkan perintah `cari NAMA` yang mencocokkan nama secara
//               case-insensitive dan mencetak semua barang yang cocok.
// 2. [Mudah]    Tambahkan validasi pada `tambah`: stok maksimal 10.000.
// 3. [Sedang]   Ubah `laporan()` menjadi `sort_by_key(|b| Reverse(b.harga))`
//               (harga tertinggi dulu), lalu bandingkan outputnya.
// 4. [Sedang]   Tambahkan perintah `restok MIN` yang menaikkan stok semua
//               barang di bawah MIN sebanyak 10, lalu simpan.
// 5. [Tantangan] Ganti BTreeMap dengan HashMap dan buat output tetap urut
//               dengan mengumpulkan values lalu `sort_by_key(|b| &b.kode)`.
//               Jelaskan trade-off keduanya.
// =============================================================================
