// =============================================================================
// MATERI 07 - PERULANGAN
// =============================================================================
//
// PRASYARAT : materi 06 (percabangan)
// ESTIMASI  : 35 menit
// FILE      : 01_dasar/07_perulangan.rs
//
// PETA BAGIAN:
//   1. loop: perulangan tak terbatas dengan break
//   2. while: perulangan dengan kondisi
//   3. for dan range
//   4. break, continue, dan label loop
//   5. for dengan iterator (iter, iter_mut, into_iter)
//   6. Nested loop dan pola
//   7. Perbandingan loop vs while vs for
//   +  Latihan
//
// CARA MENJALANKAN (PowerShell, dari folder Rust/):
//   rustc --edition 2021 01_dasar/07_perulangan.rs -o 07_perulangan.exe
//   .\07_perulangan.exe
//
// CATATAN:
//   Rust tidak punya perulangan `do...while`; gunakan `loop` + `break`.
//   `loop` adalah ekspresi: nilai `break nilai;` menjadi hasil loop.
// =============================================================================

fn main() {
    // -------------------------------------------------------------------------
    // 1. loop: perulangan tak terbatas dengan break
    // -------------------------------------------------------------------------
    println!("=== 1. loop + break ===");
    let mut hitung = 1;
    loop {
        println!("hitung = {hitung}");
        if hitung == 3 {
            break;
        }
        hitung += 1;
    }

    // loop menghasilkan nilai lewat break.
    let mut i = 0;
    let hasil = loop {
        i += 1;
        if i * i > 50 {
            break i * i;
        }
    };
    println!("kuadrat pertama > 50 adalah {hasil}");

    // -------------------------------------------------------------------------
    // 2. while: perulangan dengan kondisi
    // -------------------------------------------------------------------------
    println!("\n=== 2. while ===");
    let mut sisa = 10;
    while sisa > 0 {
        print!("{sisa} ");
        sisa -= 3;
    }
    println!("(selesai)");

    let mut angka = 27u32;
    let mut langkah = 0;
    while angka != 1 {
        angka = if angka % 2 == 0 {
            angka / 2
        } else {
            3 * angka + 1
        };
        langkah += 1;
    }
    println!("Collatz 27 mencapai 1 dalam {langkah} langkah");

    // -------------------------------------------------------------------------
    // 3. for dan range
    // -------------------------------------------------------------------------
    println!("\n=== 3. for & range ===");
    for n in 1..=5 {
        print!("{n} ");
    }
    println!("<- 1..=5 inklusif");

    for n in (0..10).step_by(2) {
        print!("{n} ");
    }
    println!("<- step 2");

    for n in (5..=1).rev() {
        print!("{n} ");
    }
    println!("<- mundur");

    // Variabel loop bersifat immutable; buat `mut` jika perlu diubah.
    for k in 1..=3 {
        let kuadrat = k * k;
        println!("{k}^2 = {kuadrat}");
    }

    // -------------------------------------------------------------------------
    // 4. break, continue, dan label loop
    // -------------------------------------------------------------------------
    println!("\n=== 4. break, continue & label ===");
    for n in 1..=10 {
        if n % 2 == 0 {
            continue; // lewati angka genap
        }
        if n > 7 {
            break; // hentikan loop
        }
        print!("{n} ");
    }
    println!("<- ganjil <= 7");

    // Label loop: berguna untuk keluar dari nested loop.
    let mut pasangan = None;
    'luar: for a in 1..=5 {
        for b in 1..=5 {
            if a * b == 12 {
                pasangan = Some((a, b));
                break 'luar; // keluar dari loop bernama 'luar
            }
        }
    }
    println!("pasangan perkalian 12 pertama: {pasangan:?}");

    // break dengan nilai pada while/for tidak diizinkan; hanya pada loop.
    // `continue 'label` juga bisa menuju iterasi berikutnya loop luar.

    // -------------------------------------------------------------------------
    // 5. for dengan iterator
    // -------------------------------------------------------------------------
    println!("\n=== 5. for dengan iterator ===");
    let daftar = vec!["apel", "jeruk", "mangga"];
    for buah in &daftar {
        print!("{buah} ");
    }
    println!("<- iterasi reference");

    let mut skor = vec![70, 80, 90];
    for s in &mut skor {
        *s += 5; // dereference untuk mengubah nilai
    }
    println!("skor setelah +5: {skor:?}");

    // into_iter memindahkan kepemilikan (koleksi tidak bisa dipakai lagi).
    let dimiliki = vec![1, 2, 3];
    let total: i32 = {
        let mut t = 0;
        for v in dimiliki {
            t += v;
        }
        t
    };
    println!("total pindah kepemilikan: {total}");

    // enumerate memberi (indeks, nilai)
    for (idx, buah) in daftar.iter().enumerate() {
        println!("{idx}: {buah}");
    }

    // -------------------------------------------------------------------------
    // 6. Nested loop dan pola
    // -------------------------------------------------------------------------
    println!("\n=== 6. Nested loop & pola ===");
    for baris in 1..=4 {
        for _kolom in 1..=baris {
            print!("*");
        }
        println!();
    }

    // Tabel perkalian 3x3
    for a in 1..=3 {
        for b in 1..=3 {
            print!("{:>3}", a * b);
        }
        println!();
    }

    // -------------------------------------------------------------------------
    // 7. Perbandingan loop vs while vs for
    // -------------------------------------------------------------------------
    println!("\n=== 7. Kapan pakai yang mana ===");
    println!("loop  : jumlah iterasi tak diketahui / butuh nilai break / server.");
    println!("while : berhenti saat kondisi berubah, mis. baca sampai EOF.");
    println!("for   : iterasi koleksi atau range yang jelas -> paling umum.");
    // Kode idiomatik Rust lebih sering memakai for + iterator daripada while
    // dengan indeks manual, karena lebih aman dari out-of-bounds.

    // CATATAN: `for i in 0..v.len()` aman untuk v.len() milik Vec, tapi
    // memodifikasi panjang v di dalam loop akan ditolak borrow checker.
}

// =============================================================================
// LATIHAN:
//   1. Cetak bilangan 1..=100; untuk kelipatan 3 cetak "Fizz", kelipatan 5
//      cetak "Buzz", kelipatan keduanya cetak "FizzBuzz".
//   2. Hitung faktorial 10 dengan for, lalu dengan while. Bandingkan hasilnya.
//   3. Buat pola segitiga terbalik bintang dengan tinggi 5.
//   4. Cari bilangan prima 1..=50 memakai loop bersarang dan label.
//   5. Buat program yang mencari indeks pertama elemen bernilai 42 dalam
//      array memakai for + enumerate + break.
//   6. Jumlahkan semua bilangan ganjil 1..=99 dengan iterator.
//   7. Buat loop yang menghasilkan Fibonacci ke-20 memakai `loop` + break nilai.
// =============================================================================
