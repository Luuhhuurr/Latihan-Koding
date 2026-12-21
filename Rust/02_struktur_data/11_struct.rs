// =============================================================================
// MATERI 11 - STRUCT
// =============================================================================
//
// PRASYARAT : materi 03 (tipe data), materi 10 (ownership)
// ESTIMASI  : 40 menit
// FILE      : 02_struktur_data/11_struct.rs
//
// PETA BAGIAN:
//   1. Definisi dan literal struct
//   2. Mengakses dan mengubah field
//   3. Update syntax (..)
//   4. Tuple struct
//   5. Unit struct
//   6. Struct bersarang (nested)
//   7. Struct di dalam Vec
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 02_struktur_data/11_struct.rs -o 11_struct
//   .\11_struct        (Windows)
//   ./11_struct        (Linux/macOS)
//
// CATATAN:
//   Struct menggabungkan beberapa field bertipe berbeda menjadi satu nilai.
//   Tidak seperti tuple, field struct punya nama sehingga kode lebih mudah
//   dibaca. Struct sendiri tidak punya method; method ditulis di blok `impl`
//   (materi 12).
// =============================================================================

#[derive(Debug, Clone, PartialEq)]
struct Student {
    id: u32,
    name: String,
    gpa: f64,
    active: bool,
}

#[derive(Debug, Clone, Copy, PartialEq)]
struct Point(i32, i32);

#[derive(Debug)]
struct Centimeter;

#[derive(Debug, Clone)]
struct Address {
    street: String,
    city: String,
}

#[derive(Debug)]
struct Employee {
    name: String,
    address: Address,
}

fn main() {
    // --- BAGIAN 1: Definisi dan literal struct ---
    // Literal struct mengisi field dengan `nama: nilai`; semua field wajib
    // diisi kecuali memakai update syntax (bagian 3).
    println!("=== 1. Definisi dan literal struct ===");
    let mut student = Student {
        id: 1,
        name: String::from("Rina"),
        gpa: 3.75,
        active: true,
    };
    println!("student = {:?}", student);
    println!("name = {}, gpa = {:.2}", student.name, student.gpa);

    // --- BAGIAN 2: Mengakses dan mengubah field ---
    // Field diakses dengan titik. Untuk mengubah field, variabelnya harus `mut`.
    // PERINGATAN: tanpa `mut`, perubahan field gagal dikompilasi (E0596).
    println!("\n=== 2. Mengakses dan mengubah field ===");
    student.gpa = 3.80;
    student.active = false;
    println!("gpa = {:.2}, active = {}", student.gpa, student.active);

    // --- BAGIAN 3: Update syntax (..) ---
    // `..other` menyalin/memindahkan sisa field dari nilai lain. Field yang
    // disebut eksplisit tidak ikut diambil dari `other`.
    println!("\n=== 3. Update syntax (..) ===");
    let next = Student {
        id: 2,
        name: String::from("Budi"),
        ..student.clone()
    };
    println!("next    = {:?}", next);
    println!("student = {:?}", student);
    println!("student == student.clone(): {}", student == student.clone());

    // Tanpa `.clone()`, field `String` milik `student` di-MOVE ke `moved`.
    let moved = Student { id: 3, ..student };
    // CATATAN: setelah baris di atas, `student` tidak boleh dipakai lagi
    // karena sebagian field-nya sudah dipindahkan (partially moved).
    println!("moved   = {:?}", moved);

    // --- BAGIAN 4: Tuple struct ---
    // Tuple struct punya nama tipe, tetapi field-nya diakses dengan indeks.
    println!("\n=== 4. Tuple struct ===");
    let origin = Point(0, 0);
    let point = Point(3, 4);
    println!("point = ({}, {})", point.0, point.1);
    println!("origin == point: {}", origin == point);

    // --- BAGIAN 5: Unit struct ---
    // Unit struct tidak punya field; berguna sebagai penanda tipe (marker).
    println!("\n=== 5. Unit struct ===");
    let unit = Centimeter;
    println!("unit struct = {:?}", unit);

    // --- BAGIAN 6: Struct bersarang (nested) ---
    // Field struct boleh bertipe struct lain; aksesnya berantai dengan titik.
    println!("\n=== 6. Struct bersarang ===");
    let mut employee = Employee {
        name: String::from("Sari"),
        address: Address {
            street: String::from("Jl. Merdeka 1"),
            city: String::from("Bandung"),
        },
    };
    println!("{} tinggal di {}", employee.name, employee.address.street);
    println!("kota: {}", employee.address.city);
    employee.address.city = String::from("Bogor");
    println!("kota baru: {}", employee.address.city);

    // --- BAGIAN 7: Struct di dalam Vec ---
    // `Vec<Student>` menyimpan banyak nilai bertipe sama. Iterasi `&mut`
    // memungkinkan kita mengubah field tiap elemen.
    println!("\n=== 7. Struct di dalam Vec ===");
    let mut students = vec![
        Student {
            id: 1,
            name: String::from("Rina"),
            gpa: 3.80,
            active: true,
        },
        Student {
            id: 2,
            name: String::from("Budi"),
            gpa: 3.45,
            active: false,
        },
        Student {
            id: 3,
            name: String::from("Sari"),
            gpa: 3.60,
            active: true,
        },
    ];
    for s in &mut students {
        if s.id == 2 {
            s.active = true;
        }
    }
    for (i, s) in students.iter().enumerate() {
        println!(
            "  {}. [{}] {} | {:.2} | aktif {}",
            i + 1,
            s.id,
            s.name,
            s.gpa,
            s.active
        );
    }
    let active_count = students.iter().filter(|s| s.active).count();
    println!("mahasiswa aktif = {}", active_count);
}

// =============================================================================
// LATIHAN:
//   1. (Mudah) Buat struct `Buku` dengan field `title`, `author`, `year`, dan
//      `price`. Buat 3 literal buku lalu tampilkan semuanya dengan `{:?}`.
//   2. (Mudah) Buat tuple struct `Duration(u32, u32)` berisi menit dan detik,
//      lalu tulis fungsi yang mengubahnya menjadi total detik.
//   3. (Sedang) Buat struct `Book` yang berisi struct `Publisher`. Tampilkan
//      judul dan nama penerbit, lalu ubah kota penerbitnya.
//   4. (Sedang) Buat `Vec<Buku>`, cari buku dengan harga tertinggi, dan
//      tampilkan judul serta harganya tanpa mengubah isi Vec.
//   5. (Tantangan) Buat struct `Person` lalu salin dengan update syntax `..`
//      untuk mengganti satu field saja. Jelaskan di komentar kapan `.clone()`
//      diperlukan dan kapan tidak.
// =============================================================================
