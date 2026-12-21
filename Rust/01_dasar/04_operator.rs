// =============================================================================
// MATERI 04 - OPERATOR DAN PRIORITAS
// =============================================================================
//
// PRASYARAT : materi 03 (variabel & tipe data)
// ESTIMASI  : 30 menit
// FILE      : 01_dasar/04_operator.rs
//
// PETA BAGIAN:
//   1. Operator aritmetika
//   2. Pembagian integer dan remainder
//   3. Operator perbandingan dan logika
//   4. Operator bitwise dan shift
//   5. Assignment dan compound assignment
//   6. Prioritas operator
//   7. Operator khusus: range, ? (sekilas), deref (sekilas)
//   +  Latihan
//
// CARA MENJALANKAN (PowerShell, dari folder Rust/):
//   rustc --edition 2021 01_dasar/04_operator.rs -o 04_operator.exe
//   .\04_operator.exe
//
// CATATAN:
//   Rust tidak punya operator ternary `?:`; gunakan `if kondisi { a } else { b }`.
//   Operator aritmetika bekerja pada tipe yang SAMA. i32 + i64 tidak valid
//   tanpa konversi `as` atau `try_into()`.
// =============================================================================

fn main() {
    // -------------------------------------------------------------------------
    // 1. Operator aritmetika
    // -------------------------------------------------------------------------
    println!("=== 1. Operator aritmetika ===");
    let a = 17;
    let b = 5;
    println!("{a} + {b} = {}", a + b);
    println!("{a} - {b} = {}", a - b);
    println!("{a} * {b} = {}", a * b);
    println!("{a} / {b} = {}", a / b); // pembagian integer
    println!("{a} % {b} = {}", a % b); // sisa bagi

    let x = 2.5_f64;
    let y = 4.0_f64;
    println!("float: {x} + {y} = {}, {x} * {y} = {}", x + y, x * y);
    println!("float negasi: -{x} = {}", -x);

    // -------------------------------------------------------------------------
    // 2. Pembagian integer dan remainder
    // -------------------------------------------------------------------------
    println!("\n=== 2. Pembagian integer & remainder ===");
    println!("7 / 2  = {} (dibulatkan ke bawah)", 7 / 2);
    println!("-7 / 2 = {} (menuju nol)", -7 / 2);
    println!("-7 % 2 = {}", -7 % 2);
    // CATATAN: pembagian integer memotong bagian pecahan; tidak dibulatkan.
    println!("rem_euclid(-7, 2) = {}", (-7_i32).rem_euclid(2));
    println!("7.0 / 2.0 = {}", 7.0_f64 / 2.0_f64);

    // -------------------------------------------------------------------------
    // 3. Operator perbandingan dan logika
    // -------------------------------------------------------------------------
    println!("\n=== 3. Perbandingan & logika ===");
    println!("a == b : {}", a == b);
    println!("a != b : {}", a != b);
    println!("a > b  : {}", a > b);
    println!("a >= b : {}", a >= b);

    let benar = true;
    let salah = false;
    // Operator logika memakai short-circuit: `&&` berhenti jika kiri false,
    // `||` berhenti jika kiri true.
    println!("true && false = {}", benar && salah);
    println!("true || false = {}", benar || salah);
    println!("!true         = {}", !benar);

    // Contoh short-circuit yang aman: cek panjang sebelum indeks.
    let teks = "rust";
    let aman = teks.len() > 2 && teks.as_bytes()[2] == b's';
    println!("short-circuit aman: {aman}");

    // -------------------------------------------------------------------------
    // 4. Operator bitwise dan shift
    // -------------------------------------------------------------------------
    println!("\n=== 4. Bitwise & shift ===");
    let p: u8 = 0b1100_1010; // 202
    let q: u8 = 0b1010_0110; // 166
    println!("p          = {:08b}", p);
    println!("q          = {:08b}", q);
    println!("p & q      = {:08b}", p & q);
    println!("p | q      = {:08b}", p | q);
    println!("p ^ q      = {:08b}", p ^ q);
    println!("!p         = {:08b}", !p);
    println!("p << 1     = {:08b}", p << 1);
    println!("p >> 2     = {:08b}", p >> 2);

    // -------------------------------------------------------------------------
    // 5. Assignment dan compound assignment
    // -------------------------------------------------------------------------
    println!("\n=== 5. Assignment & compound assignment ===");
    let mut n = 10;
    n += 5;
    println!("n += 5  -> {n}");
    n -= 3;
    println!("n -= 3  -> {n}");
    n *= 2;
    println!("n *= 2  -> {n}");
    n /= 4;
    println!("n /= 4  -> {n}");
    n %= 4;
    println!("n %= 4  -> {n}");
    n <<= 3;
    println!("n <<= 3 -> {n}");
    n |= 1;
    println!("n |= 1  -> {n}");

    // -------------------------------------------------------------------------
    // 6. Prioritas operator
    // -------------------------------------------------------------------------
    println!("\n=== 6. Prioritas operator ===");
    let hasil_tanpa_kurung = 2 + 3 * 4;
    let hasil_dengan_kurung = (2 + 3) * 4;
    println!("2 + 3 * 4   = {hasil_tanpa_kurung}");
    println!("(2 + 3) * 4 = {hasil_dengan_kurung}");
    println!(
        "2 + 3 * 4 == 14 && 10 / 2 == 5 -> {}",
        2 + 3 * 4 == 14 && 10 / 2 == 5
    );
    // Urutan kasar dari kuat ke lemah:
    // unary (-, !, &, *) > as > * / % > + - > << >> > & > ^ > | >
    // == != < > <= >= > && > || > .. > = += dll.
    // TIPS: jika ragu, tambahkan tanda kurung agar niat kode jelas.

    // -------------------------------------------------------------------------
    // 7. Operator khusus
    // -------------------------------------------------------------------------
    println!("\n=== 7. Operator khusus ===");
    // Range: 1..5 (1,2,3,4) dan 1..=5 (1,2,3,4,5)
    let eksklusif: Vec<i32> = (1..5).collect();
    let inklusif: Vec<i32> = (1..=5).collect();
    println!("1..5  = {eksklusif:?}");
    println!("1..=5 = {inklusif:?}");

    // Dereference dan referensi (dibahas detail di materi 09-10).
    let angka = 42;
    let r = &angka;
    println!("&angka = {:p}, *r = {}", r, *r);

    // Ternary: tidak ada di Rust, pakai if-expression.
    let umur = 20;
    let status = if umur >= 18 { "dewasa" } else { "anak" };
    println!("status umur {umur}: {status}");

    // Operator `?` dibahas di materi 14 & 23 (error propagation).
    // Operator `as` untuk cast primitif.
    println!("65 as u8 as char = {}", 65u8 as char);
    println!("'a' as u32       = {}", 'a' as u32);
}

// =============================================================================
// LATIHAN:
//   1. Hitung luas dan keliling lingkaran dengan jari-jari 7.5 (f64).
//   2. Tukar isi dua variabel `a` dan `b` tanpa variabel ketiga.
//   3. Cek apakah sebuah tahun adalah kabisat memakai operator logika.
//   4. Hitung `2 pangkat 5` tanpa `pow`, gunakan shift kiri.
//   5. Buat program yang mengecek apakah `x` berada di rentang 10..=20
//      dengan satu ekspresi logika.
//   6. Gunakan `if` expression untuk memilih nilai terkecil dari dua angka.
//   7. Ubah huruf kecil 'a' menjadi huruf besar dengan operasi bitwise
//      (petunjuk: ASCII 'a' = 97, 'A' = 65, selisih 32).
// =============================================================================
