// =============================================================================
// MATERI 10 - BORROWING DAN REFERENSI
// =============================================================================
//
// PRASYARAT : materi 09 (ownership)
// ESTIMASI  : 45 menit
// FILE      : 01_dasar/10_borrowing_reference.rs
//
// PETA BAGIAN:
//   1. Referensi immutable (&T)
//   2. Referensi mutable (&mut T)
//   3. Aturan borrowing
//   4. NLL (Non-Lexical Lifetimes)
//   5. Referensi ke fungsi
//   6. Slices: &[T] dan &str
//   7. Dangling reference dicegah compiler
//   +  Latihan
//
// CARA MENJALANKAN (PowerShell, dari folder Rust/):
//   rustc --edition 2021 01_dasar/10_borrowing_reference.rs -o 10_borrowing_reference.exe
//   .\10_borrowing_reference.exe
//
// CATATAN:
//   Aturan emas borrowing:
//   - Banyak &T (read-only) boleh bersamaan.
//   - ATAU satu &mut T (read-write), tanpa &T lain.
//   - Referensi tidak boleh menggantung (outlive pemiliknya).
//   Aturan ini menjamin tidak ada data race dan tidak ada iterator invalid.
// =============================================================================

fn main() {
    // -------------------------------------------------------------------------
    // 1. Referensi immutable (&T)
    // -------------------------------------------------------------------------
    println!("=== 1. Referensi immutable (&T) ===");
    let nilai = vec![10, 20, 30];
    let r1 = &nilai;
    let r2 = &nilai; // boleh banyak pembaca bersamaan
    println!("r1={r1:?}, r2={r2:?}, jumlah={}", jumlahkan(&nilai));

    // -------------------------------------------------------------------------
    // 2. Referensi mutable (&mut T)
    // -------------------------------------------------------------------------
    println!("\n=== 2. Referensi mutable (&mut T) ===");
    let mut saldo = 100;
    tambah_saldo(&mut saldo, 50);
    println!("saldo setelah tambah 50 = {saldo}");

    let mut daftar = vec![1, 2, 3];
    kalikan_semua(&mut daftar, 2);
    println!("daftar * 2 = {daftar:?}");

    // -------------------------------------------------------------------------
    // 3. Aturan borrowing
    // -------------------------------------------------------------------------
    println!("\n=== 3. Aturan borrowing ===");
    let mut data = vec![1, 2, 3];

    // Banyak &T boleh bersamaan.
    {
        let a = &data;
        let b = &data;
        println!("dua pembaca: {a:?} dan {b:?}");
    }

    // Satu &mut T boleh, selama tidak ada referensi lain yang aktif.
    {
        let m = &mut data;
        m.push(4);
        println!("penulis tunggal: {m:?}");
    }
    println!("data setelah diubah: {data:?}");

    // Kode berikut TIDAK akan compile:
    // let a = &data;
    // let b = &mut data; // ERROR: cannot borrow `data` as mutable because
    // println!("{a} {b:?}"); // it is also borrowed as immutable
    //
    // let m1 = &mut data;
    // let m2 = &mut data; // ERROR: cannot borrow as mutable more than once
    // println!("{m1:?} {m2:?}");
    println!("Aturan: banyak pembaca ATAU satu penulis, tidak keduanya.");

    // -------------------------------------------------------------------------
    // 4. NLL (Non-Lexical Lifetimes)
    // -------------------------------------------------------------------------
    println!("\n=== 4. NLL (Non-Lexical Lifetimes) ===");
    // Borrow berakhir pada penggunaan terakhir referensi, bukan akhir blok.
    let mut angka = vec![1, 2, 3];
    let pertama = &angka[0];
    println!("elemen pertama: {pertama}"); // penggunaan terakhir `pertama`
    angka.push(4); // AMAN: borrow pertama sudah berakhir (NLL)
    println!("angka setelah push: {angka:?}");
    // Compiler menganalisis lifetime secara otomatis; anotasi hanya perlu
    // saat fungsi menerima/mengembalikan referensi (materi 20).

    // -------------------------------------------------------------------------
    // 5. Referensi ke fungsi
    // -------------------------------------------------------------------------
    println!("\n=== 5. Referensi ke fungsi ===");
    let teks = String::from("Halo Rust");
    println!("panjang({teks:?}) = {}", hitung_panjang(&teks));
    println!("awal dari {teks:?} = {}", huruf_awal(&teks));
    // `teks` tetap milik main, fungsi hanya meminjam sementara.

    let mut kata = String::from("Halo");
    sambung(&mut kata, " Rust");
    println!("setelah sambung: {kata}");

    // -------------------------------------------------------------------------
    // 6. Slices: &[T] dan &str
    // -------------------------------------------------------------------------
    println!("\n=== 6. Slices ===");
    let angka = [5, 3, 8, 1, 9, 2];
    let tengah: &[i32] = &angka[2..5];
    println!("tengah = {tengah:?}, total={}", jumlahkan_slice(tengah));
    println!("maksimum seluruh array = {}", cari_maks(&angka));

    let kalimat = String::from("belajar borrow checker");
    let kata_pertama = kata_pertama(&kalimat);
    println!("kata pertama dari {kalimat:?} = {kata_pertama:?}");

    let mut v = vec![4, 1, 3];
    urutkan(&mut v);
    println!("setelah urutkan: {v:?}");

    // -------------------------------------------------------------------------
    // 7. Dangling reference dicegah compiler
    // -------------------------------------------------------------------------
    println!("\n=== 7. Dangling reference dicegah compiler ===");
    println!("Fungsi di bawah ini TIDAK akan compile:");
    println!("  fn rusak() -> &String {{");
    println!("      let s = String::from(\"sementara\");");
    println!("      &s");
    println!("  }}");
    println!("Compiler menolak karena `s` di-drop saat fungsi selesai,");
    println!("sehingga referensi yang dikembalikan akan menggantung.");
    println!("Solusi: kembalikan String (pindahkan kepemilikan), bukan &String.");

    // CATATAN: untuk tipe Copy seperti i32, meneruskan per referensi tetap
    // sah tetapi sering tidak perlu; passing by value lebih sederhana.
}

fn jumlahkan(v: &Vec<i32>) -> i32 {
    v.iter().sum()
}

fn jumlahkan_slice(s: &[i32]) -> i32 {
    s.iter().sum()
}

fn tambah_saldo(saldo: &mut i32, jumlah: i32) {
    *saldo += jumlah; // dereference untuk mengubah nilai di balik referensi
}

fn kalikan_semua(v: &mut Vec<i32>, faktor: i32) {
    for x in v.iter_mut() {
        *x *= faktor;
    }
}

fn hitung_panjang(s: &str) -> usize {
    s.len()
}

fn huruf_awal(s: &str) -> char {
    s.chars().next().unwrap_or('?')
}

fn sambung(target: &mut String, tambahan: &str) {
    target.push_str(tambahan);
}

fn cari_maks(data: &[i32]) -> i32 {
    let mut maks = data[0];
    for &x in data {
        if x > maks {
            maks = x;
        }
    }
    maks
}

fn kata_pertama(teks: &str) -> &str {
    match teks.find(' ') {
        Some(pos) => &teks[..pos],
        None => teks,
    }
}

fn urutkan(v: &mut [i32]) {
    v.sort();
}

// =============================================================================
// LATIHAN:
//   1. Buat fungsi `gandakan(v: &mut Vec<i32>)` yang mengalikan setiap elemen
//      dengan 2, lalu panggil dari main.
//   2. Buat fungsi `jumlah_positif(data: &[i32]) -> i32` yang hanya
//      menjumlahkan elemen > 0.
//   3. Buat fungsi `potong_kata(teks: &str, n: usize) -> &str` yang
//      mengembalikan n karakter pertama (aman untuk UTF-8).
//   4. Sengaja buat dua referensi mutable sekaligus, compile, lalu tulis
//      pesan error dan cara memperbaikinya.
//   5. Buat fungsi `ganti_kata(teks: &mut String, dari: &str, ke: &str)`.
//   6. Jelaskan di komentar mengapa fungsi yang mengembalikan `&str` tetapi
//      hanya punya satu parameter `&str` tidak butuh anotasi lifetime.
//   7. Buat program yang meminjam Vec untuk dihitung rata-ratanya, lalu
//      setelah itu baru memodifikasi Vec tersebut (memanfaatkan NLL).
// =============================================================================
