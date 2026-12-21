// =============================================================================
// MATERI 09 - OWNERSHIP (KEPEMILIKAN)
// =============================================================================
//
// PRASYARAT : materi 03 (tipe data) dan 08 (fungsi)
// ESTIMASI  : 45 menit
// FILE      : 01_dasar/09_ownership.rs
//
// PETA BAGIAN:
//   1. Tiga aturan ownership
//   2. Copy vs Move
//   3. Fungsi dan ownership
//   4. Clone: menyalin data heap secara eksplisit
//   5. Borrow sekilas: referensi tanpa memindahkan
//   6. Slice &str sekilas
//   7. Mengapa ownership penting: memory safety tanpa garbage collector
//   +  Latihan
//
// CARA MENJALANKAN (PowerShell, dari folder Rust/):
//   rustc --edition 2021 01_dasar/09_ownership.rs -o 09_ownership.exe
//   .\09_ownership.exe
//
// CATATAN:
//   Ownership adalah konsep PALING PENTING di Rust. Setiap nilai punya satu
//   pemilik. Saat pemilik keluar dari scope, nilai di-drop (dibebaskan).
//   Memindahkan nilai (move) membuat variabel lama tidak bisa dipakai lagi.
// =============================================================================

fn main() {
    // -------------------------------------------------------------------------
    // 1. Tiga aturan ownership
    // -------------------------------------------------------------------------
    println!("=== 1. Tiga aturan ownership ===");
    println!("1) Setiap nilai punya tepat satu pemilik (owner).");
    println!("2) Hanya boleh ada satu owner pada satu waktu.");
    println!("3) Saat owner keluar scope, nilai dibebaskan (drop).");

    {
        let pesan = String::from("hidup di dalam blok");
        println!("di dalam blok: {pesan}");
    } // pesan di-drop di sini
      // println!("{pesan}"); // ERROR: pesan sudah tidak ada
    println!("di luar blok: pesan sudah dibebaskan");

    // -------------------------------------------------------------------------
    // 2. Copy vs Move
    // -------------------------------------------------------------------------
    println!("\n=== 2. Copy vs Move ===");
    // Tipe primitif (integer, float, bool, char, tuple of Copy) adalah Copy:
    // nilainya disalin otomatis.
    let a = 5;
    let b = a;
    println!("Copy: a={a}, b={b} (keduanya tetap bisa dipakai)");

    // String adalah tipe heap yang TIDAK Copy: assignment = move.
    let s1 = String::from("halo");
    let s2 = s1; // kepemilikan pindah dari s1 ke s2
    println!("Move: s2={s2}");
    // println!("{s1}"); // ERROR: borrow of moved value: `s1`
    // CATATAN: Rust tidak menyalin isi heap diam-diam; s1 dan s2 tidak akan
    // pernah double-free karena s1 sudah dianggap tidak valid.

    // Contoh lain move: Vec
    let v1 = vec![1, 2, 3];
    let v2 = v1;
    println!("Vec move: v2={v2:?}");
    // println!("{:?}", v1); // ERROR: v1 sudah dipindahkan

    // -------------------------------------------------------------------------
    // 3. Fungsi dan ownership
    // -------------------------------------------------------------------------
    println!("\n=== 3. Fungsi dan ownership ===");
    let nama = String::from("Budi");
    // Meneruskan String ke fungsi = memindahkan kepemilikan.
    let panjang = ambil_kepemilikan(nama);
    println!("panjang nama = {panjang}");
    // println!("{nama}"); // ERROR: nama sudah dipindahkan ke fungsi

    // Fungsi juga bisa mengembalikan kepemilikan ke pemanggil.
    let nama2 = String::from("Siti");
    let nama2 = kembalikan_kepemilikan(nama2);
    println!("nama dikembalikan: {nama2}");

    // Pola yang lebih baik: pinjam dengan referensi (&) -> materi 10.
    let nama3 = String::from("Andi");
    let panjang3 = hitung_panjang(&nama3);
    println!("hitung_panjang(&nama3) = {panjang3}, nama3 masih hidup: {nama3}");

    // -------------------------------------------------------------------------
    // 4. Clone: menyalin data heap secara eksplisit
    // -------------------------------------------------------------------------
    println!("\n=== 4. Clone ===");
    let asli = String::from("data asli");
    let salinan = asli.clone(); // copy heap yang dalam (deep copy)
    println!("asli={asli}, salinan={salinan}");
    // Kloning bisa mahal untuk data besar; jangan pakai untuk menghindari
    // belajar borrow. Compiler sengaja membuat move terlihat jelas.

    // -------------------------------------------------------------------------
    // 5. Borrow sekilas: referensi tanpa memindahkan
    // -------------------------------------------------------------------------
    println!("\n=== 5. Borrow sekilas ===");
    let kalimat = String::from("Belajar Rust");
    let r: &String = &kalimat; // meminjam, bukan memindahkan
    println!("dipinjam lewat r: {r}");
    println!("kalimat masih bisa dipakai: {kalimat}");
    // Referensi tidak boleh hidup lebih lama dari pemiliknya (dibahas di 10 & 20).

    // -------------------------------------------------------------------------
    // 6. Slice &str sekilas
    // -------------------------------------------------------------------------
    println!("\n=== 6. Slice &str ===");
    let teks = String::from("Halo, dunia!");
    let kata_pertama: &str = &teks[0..5]; // meminjam sebagian String
    println!("kata_pertama = {kata_pertama}");
    let literal: &str = "literal di binary"; // &str statis
    println!("literal = {literal}");
    // Slice meminjam data; selama slice hidup, String pemilik tidak boleh
    // diubah dengan cara yang bisa menggeser alamat memorinya.

    // -------------------------------------------------------------------------
    // 7. Mengapa ownership penting
    // -------------------------------------------------------------------------
    println!("\n=== 7. Mengapa ownership penting ===");
    println!("- Tanpa garbage collector: memori dibebaskan deterministik saat drop.");
    println!("- Tanpa use-after-free: compiler menolak memakai nilai yang sudah move.");
    println!("- Tanpa double-free: hanya satu owner yang bertanggung jawab.");
    println!("- Tanpa data race: aturan ownership + borrow diperiksa saat compile.");

    let mut daftar = Vec::new();
    daftar.push(String::from("apel"));
    daftar.push(String::from("jeruk"));
    for item in &daftar {
        println!("item: {item} (panjang {})", item.len());
    }
    println!("daftar masih utuh: {daftar:?}");
    // Ringkasan aturan praktis:
    // - Tipe Copy (angka, bool, char): bebas disalin.
    // - Tipe heap (String, Vec, Box, tipe buatan sendiri tanpa Copy): move
    //   atau clone eksplisit.
    // - Ingin meminjam tanpa memindahkan: gunakan referensi &T / &mut T.
}

fn ambil_kepemilikan(s: String) -> usize {
    s.len()
} // s di-drop di sini setelah fungsi selesai

fn kembalikan_kepemilikan(s: String) -> String {
    s // kembalikan kepemilikan ke pemanggil
}

fn hitung_panjang(s: &String) -> usize {
    s.len()
}

// =============================================================================
// LATIHAN:
//   1. Buat `let s1 = String::from("rust"); let s2 = s1;` lalu coba cetak s1.
//      Baca error-nya; perbaiki dengan clone atau referensi.
//   2. Buat fungsi `ambil_dan_kembalikan(v: Vec<i32>) -> (Vec<i32>, i32)`
//      yang mengembalikan vec utuh dan jumlah elemennya.
//   3. Jelaskan (di komentar) mengapa `let t = (String::from("a"), 1);`
//      yang di-assign ke variabel lain membuat String ikut pindah.
//   4. Buat fungsi `tanpa_efek(s: String)` dan `dengan_efek(s: &String)`;
//      panggil keduanya dan tunjukkan variabel mana yang masih bisa dipakai.
//   5. Buat program yang memindahkan Vec ke dalam fungsi, lalu fungsi itu
//      mengembalikan Vec yang sudah diurutkan.
//   6. Buat daftar `Vec<String>` berisi 3 nama; pindahkan ke fungsi yang
//      mencetak semuanya; pastikan daftar tidak dipakai lagi setelahnya.
// =============================================================================
