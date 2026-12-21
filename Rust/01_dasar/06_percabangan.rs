// =============================================================================
// MATERI 06 - PERCABANGAN DAN MATCH DASAR
// =============================================================================
//
// PRASYARAT : materi 03 (tipe data) dan 04 (operator)
// ESTIMASI  : 35 menit
// FILE      : 01_dasar/06_percabangan.rs
//
// PETA BAGIAN:
//   1. if, else if, else
//   2. if sebagai ekspresi
//   3. match: pencocokan pola dasar
//   4. match dengan beberapa pola dan wildcard
//   5. match dengan range dan kondisi (guard)
//   6. if let dasar (preview)
//   7. Kapan memakai if vs match
//   +  Latihan
//
// CARA MENJALANKAN (PowerShell, dari folder Rust/):
//   rustc --edition 2021 01_dasar/06_percabangan.rs -o 06_percabangan.exe
//   .\06_percabangan.exe
//
// CATATAN:
//   Kondisi pada if WAJIB bertipe bool. Rust tidak menganggap 0 atau string
//   kosong sebagai false seperti JavaScript/Python. `if 1 { ... }` adalah error.
// =============================================================================

fn main() {
    // -------------------------------------------------------------------------
    // 1. if, else if, else
    // -------------------------------------------------------------------------
    println!("=== 1. if / else if / else ===");
    let nilai = 78;
    if nilai >= 85 {
        println!("nilai {nilai}: A");
    } else if nilai >= 75 {
        println!("nilai {nilai}: B");
    } else if nilai >= 65 {
        println!("nilai {nilai}: C");
    } else if nilai >= 55 {
        println!("nilai {nilai}: D");
    } else {
        println!("nilai {nilai}: E");
    }
    // Kondisi tidak perlu tanda kurung (tapi boleh ditambah).
    if (nilai > 60) && (nilai < 80) {
        println!("nilai {nilai} berada di antara 60 dan 80");
    }

    // -------------------------------------------------------------------------
    // 2. if sebagai ekspresi
    // -------------------------------------------------------------------------
    println!("\n=== 2. if sebagai ekspresi ===");
    let umur = 17;
    // Semua cabang harus bertipe sama; tidak boleh ada titik koma di blok nilai.
    let status = if umur >= 18 { "dewasa" } else { "anak" };
    println!("umur {umur} => {status}");

    let angka = 7;
    let jenis = if angka % 2 == 0 {
        "genap"
    } else if angka % 3 == 0 {
        "kelipatan 3"
    } else {
        "lainnya"
    };
    println!("angka {angka} => {jenis}");

    // -------------------------------------------------------------------------
    // 3. match: pencocokan pola dasar
    // -------------------------------------------------------------------------
    println!("\n=== 3. match dasar ===");
    let hari = 3;
    let nama_hari = match hari {
        1 => "Senin",
        2 => "Selasa",
        3 => "Rabu",
        4 => "Kamis",
        5 => "Jumat",
        6 => "Sabtu",
        7 => "Minggu",
        _ => "tidak valid", // wildcard: wajib agar match exhaustive
    };
    println!("hari {hari} => {nama_hari}");

    // match juga ekspresi, dan setiap cabang bisa berisi blok.
    let x = 10;
    let hasil = match x {
        0 => {
            println!("nol terdeteksi");
            0
        }
        1 => 100,
        _ => x * 2,
    };
    println!("match x={x} => {hasil}");

    // -------------------------------------------------------------------------
    // 4. match dengan beberapa pola dan wildcard
    // -------------------------------------------------------------------------
    println!("\n=== 4. Beberapa pola & wildcard ===");
    for kode in [200, 201, 301, 404, 500] {
        let kategori = match kode {
            200 | 201 | 202 => "sukses",
            301 | 302 => "redirect",
            400..=499 => "kesalahan klien",
            500..=599 => "kesalahan server",
            _ => "kode lain",
        };
        println!("kode {kode} => {kategori}");
    }
    // Jika semua nilai sudah tercakup (mis. bool), `_` tidak diwajibkan.
    let hidup = true;
    let pesan = match hidup {
        true => "nyala",
        false => "mati",
    };
    println!("bool match: {pesan}");

    // -------------------------------------------------------------------------
    // 5. match dengan range dan kondisi (guard)
    // -------------------------------------------------------------------------
    println!("\n=== 5. Range & match guard ===");
    for suhu in [-10, 0, 18, 30, 38] {
        let saran = match suhu {
            t if t < 0 => "dingin sekali, pakai jaket tebal",
            0..=15 => "dingin",
            16..=25 => "nyaman",
            t if t > 35 => "panas sekali, banyak minum",
            _ => "hangat",
        };
        println!("suhu {suhu:>3}°C => {saran}");
    }
    // Guard (`if kondisi`) berguna saat rentang tidak cukup.

    // -------------------------------------------------------------------------
    // 6. if let dasar (preview)
    // -------------------------------------------------------------------------
    println!("\n=== 6. if let dasar ===");
    let mungkin_ada: Option<i32> = Some(42);
    if let Some(nilai_ada) = mungkin_ada {
        println!("ada nilai: {nilai_ada}");
    }
    // Option dibahas lengkap di materi 14. `if let` berguna bila hanya satu
    // pola yang perlu ditangani, sehingga lebih ringkas daripada match.

    // -------------------------------------------------------------------------
    // 7. Kapan memakai if vs match
    // -------------------------------------------------------------------------
    println!("\n=== 7. if vs match ===");
    println!("if    : kondisi boolean sederhana, 1-2 cabang.");
    println!("match : mencocokkan banyak nilai/pola, exhaustive, ekspresi.");
    let pilihan = "kopi";
    match pilihan {
        "teh" => println!("harga 5000"),
        "kopi" => println!("harga 8000"),
        "jus" => println!("harga 10000"),
        lain => println!("{lain} tidak tersedia"),
    }
    // CATATAN: match di Rust wajib exhaustive. Compiler akan menolak jika ada
    // kemungkinan nilai yang tidak tertangani. Ini mencegah bug lupa cabang.
}

// =============================================================================
// LATIHAN:
//   1. Buat program yang menentukan nilai huruf dari skor 0..=100 memakai
//      if/else, lalu tulis ulang memakai match dengan range.
//   2. Buat match untuk nama bulan 1..=12 dan kembalikan jumlah harinya
//      (Februari = 28).
//   3. Buat fungsi `klasifikasi_angka(n: i32) -> &'static str` yang
//      mengembalikan "negatif", "nol", "kecil" (1..=10), "besar" (>10).
//   4. Buat match untuk enum sederhana `Arah { Utara, Selatan, Timur, Barat }`
//      yang mengembalikan lawan arahnya.
//   5. Pelajari match guard: buat match bilangan yang membedakan genap/ganjil
//      di rentang 1..=10.
//   6. Ubah salah satu match agar tidak exhaustive, compile, dan baca pesan
//      error compiler. Kembalikan wildcard setelahnya.
// =============================================================================
