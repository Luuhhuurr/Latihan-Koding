// =============================================================================
// MATERI 28 - SORTING & SEARCHING
// =============================================================================
//
// PRASYARAT : Vec & slice, closure, trait Ord/PartialOrd, struct
// ESTIMASI  : 40 menit
// FILE      : 03_lanjutan/28_sorting_searching.rs
//
// PETA BAGIAN:
//   1. sort, sort_by, sort_by_key
//   2. sort_unstable_by multi-kriteria + studi kasus struct Employee
//   3. dedup & dedup_by_key
//   4. binary_search & binary_search_by_key
//   5. partition_point
//   6. max, min, sum, count
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 03_lanjutan/28_sorting_searching.rs -o 28_sorting_searching
//   .\28_sorting_searching
//
// CATATAN:
//   binary_search dan partition_point HANYA benar pada data yang sudah
//   terurut. Selalu sort dulu, atau hasilnya bisa salah tanpa error.
//   sort() bersifat stabil; sort_unstable() lebih cepat tetapi tidak
//   menjamin urutan relatif elemen yang dianggap sama.
// =============================================================================

use std::cmp::Reverse;

#[derive(Debug, Clone, PartialEq)]
struct Employee {
    name: &'static str,
    division: &'static str,
    salary: u32,
}

fn print_employees(title: &str, list: &[Employee]) {
    println!("{}", title);
    for employee in list {
        println!(
            "  {:<8} | {:<11} | {:>10}",
            employee.name, employee.division, employee.salary
        );
    }
}

fn main() {
    // -------------------------------------------------------------------------
    // 1. sort, sort_by, sort_by_key
    // -------------------------------------------------------------------------
    println!("=== 1. sort, sort_by, sort_by_key ===");
    let mut scores = vec![42, 7, 19, 3, 88, 19, 7, 55];
    scores.sort();
    println!("sort()            : {:?}", scores);
    scores.sort_by(|a, b| b.cmp(a));
    println!("sort_by(desc)     : {:?}", scores);
    scores.sort_by_key(|value| value % 10);
    println!("sort_by_key(%10)  : {:?}", scores);

    // sort stabil: "rust" dan "java" sama-sama panjang 4, urutan asli dipertahankan
    let mut words = vec!["rust", "go", "python", "c", "java"];
    words.sort_by_key(|word| word.len());
    println!("sort_by_key(len)  : {:?}", words);

    // Reverse membalik urutan tanpa menulis closure perbandingan manual
    scores.sort_by_key(|value| Reverse(*value));
    println!("sort_by_key(Rev)  : {:?}", scores);

    // -------------------------------------------------------------------------
    // 2. sort_unstable_by multi-kriteria + struct
    // -------------------------------------------------------------------------
    println!("\n=== 2. Multi-kriteria pada struct Employee ===");
    let mut employees = vec![
        Employee {
            name: "Budi",
            division: "Engineering",
            salary: 9_000_000,
        },
        Employee {
            name: "Sari",
            division: "Design",
            salary: 8_000_000,
        },
        Employee {
            name: "Andi",
            division: "Engineering",
            salary: 12_000_000,
        },
        Employee {
            name: "Dewi",
            division: "Design",
            salary: 8_500_000,
        },
        Employee {
            name: "Citra",
            division: "Engineering",
            salary: 12_000_000,
        },
        Employee {
            name: "Eko",
            division: "Finance",
            salary: 7_500_000,
        },
    ];
    // Urutan: division A-Z, lalu salary dari besar ke kecil, lalu name A-Z.
    employees.sort_unstable_by(|a, b| {
        a.division
            .cmp(b.division)
            .then_with(|| b.salary.cmp(&a.salary))
            .then_with(|| a.name.cmp(b.name))
    });
    print_employees("division asc, salary desc, name asc:", &employees);

    // -------------------------------------------------------------------------
    // 3. dedup & dedup_by_key
    // -------------------------------------------------------------------------
    println!("\n=== 3. dedup & dedup_by_key ===");
    let mut numbers = vec![5, 1, 5, 3, 1, 5, 2];
    numbers.sort();
    println!("sesudah sort       : {:?}", numbers);
    numbers.dedup();
    println!("sesudah dedup      : {:?}", numbers);

    // dedup hanya menghapus duplikat yang BERURUTAN; data harus terurut dulu.
    // Karena employees sudah terurut per division, duplikat division berdekatan.
    // dedup_by_key menyimpan elemen PERTAMA dari tiap kelompok.
    let mut one_per_division = employees.clone();
    one_per_division.dedup_by_key(|employee| employee.division);
    let leaders: Vec<&str> = one_per_division
        .iter()
        .map(|employee| employee.name)
        .collect();
    println!("1 per division     : {:?}", leaders);

    // -------------------------------------------------------------------------
    // 4. binary_search & binary_search_by_key
    // -------------------------------------------------------------------------
    println!("\n=== 4. binary_search ===");
    let sorted = [2, 5, 8, 12, 16, 23, 38, 56, 72, 91];
    println!("cari 23 -> {:?}", sorted.binary_search(&23));
    println!("cari 10 -> {:?}", sorted.binary_search(&10));
    println!("cari 91 -> {:?}", sorted.binary_search(&91));
    // Err(index) adalah titik sisip agar array tetap terurut:
    // menyisipkan 10 di index 3 menghasilkan [2, 5, 8, 10, 12, ...].

    let mut by_salary = employees.clone();
    by_salary.sort_by_key(|employee| employee.salary);
    let target = 8_500_000;
    match by_salary.binary_search_by_key(&target, |employee| employee.salary) {
        Ok(index) => println!("gaji {} ditemukan di index {}", target, index),
        Err(index) => println!("gaji {} tidak ada, titik sisip {}", target, index),
    }

    // -------------------------------------------------------------------------
    // 5. partition_point
    //    Predikat harus true untuk prefix, lalu false untuk sisanya.
    // -------------------------------------------------------------------------
    println!("\n=== 5. partition_point ===");
    let sorted_scores = [55, 62, 70, 78, 85, 90, 96];
    let count_below_80 = sorted_scores.partition_point(|&score| score < 80);
    let (below, at_least) = sorted_scores.split_at(count_below_80);
    println!("jumlah < 80   : {}", count_below_80);
    println!("di bawah 80   : {:?}", below);
    println!("80 ke atas    : {:?}", at_least);

    let before_finance = employees.partition_point(|employee| employee.division < "Finance");
    println!("division < Finance: {} orang", before_finance);

    // -------------------------------------------------------------------------
    // 6. max, min, sum, count
    // -------------------------------------------------------------------------
    println!("\n=== 6. max, min, sum, count ===");
    let values = [12, 45, 7, 30, 45, 18];
    println!("max          : {:?}", values.iter().max());
    println!("min          : {:?}", values.iter().min());
    println!("sum          : {}", values.iter().sum::<i32>());
    println!(
        "count 45     : {}",
        values.iter().filter(|&&v| v == 45).count()
    );
    // max_by_key mengembalikan elemen TERAKHIR jika ada nilai maksimum kembar.
    println!(
        "gaji tertinggi: {:?}",
        employees
            .iter()
            .max_by_key(|employee| employee.salary)
            .map(|employee| employee.name)
    );
    println!(
        "gaji terendah : {:?}",
        employees
            .iter()
            .min_by_key(|employee| employee.salary)
            .map(|employee| employee.name)
    );

    let empty: [i32; 0] = [];
    println!("max slice kosong: {:?}", empty.iter().max());

    // Verifikasi cepat agar demo tetap benar jika data diubah.
    assert_eq!(sorted.binary_search(&23), Ok(5));
    assert_eq!(sorted.binary_search(&10), Err(3));
    assert_eq!(count_below_80, 4);
    assert_eq!(values.iter().sum::<i32>(), 157);
}

// =============================================================================
// LATIHAN:
//   1. Urutkan `words` berdasarkan panjang, lalu abjad, memakai `sort_by`.
//   2. Buat struct `Student { name, major, gpa }` dan urutkan: major A-Z,
//      gpa dari tinggi ke rendah, lalu name A-Z. Cetak hasilnya.
//   3. Buat fungsi `find_by_name(list: &[Employee], name: &str)` yang
//      mensyaratkan `list` terurut berdasarkan name lalu memakai
//      `binary_search_by`. Tangani kasus tidak ditemukan.
//   4. Dari data `employees`, buat `Vec<Employee>` unik per division yang
//      menyimpan gaji TERTINGGI (gunakan sort lalu `dedup_by` atau manual).
//   5. Hitung `partition_point` pada `by_salary` untuk menjawab: berapa
//      karyawan dengan gaji di bawah 10 juta?
//   6. Tanpa sort, jelaskan mengapa `binary_search` pada `[5, 1, 9]` bisa
//      mengembalikan `Ok` atau `Err` yang salah. Uji dengan kode.
// =============================================================================
