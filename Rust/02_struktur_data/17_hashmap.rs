// =============================================================================
// MATERI 17 - HASHMAP & HASHSET
// =============================================================================
//
// PRASYARAT : materi 15 (Vec), materi 16 (String)
// ESTIMASI  : 45 menit
// FILE      : 02_struktur_data/17_hashmap.rs
//
// PETA BAGIAN:
//   1. HashMap: insert, get, dan len
//   2. Update nilai: get_mut dan entry
//   3. Menghitung frekuensi kata (output terurut)
//   4. remove dan contains_key
//   5. or_insert_with dan Vec sebagai value
//   6. HashSet dan operasi himpunan
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 02_struktur_data/17_hashmap.rs -o 17_hashmap
//   .\17_hashmap        (Windows)
//   ./17_hashmap        (Linux/macOS)
//
// CATATAN:
//   HashMap menyimpan pasangan key -> value. Urutan iterasinya TIDAK
//   dijamin (diacak per proses karena hasher default), jadi selalu urutkan
//   key sebelum menampilkan output agar deterministik. Untuk urutan key
//   terurut otomatis, gunakan BTreeMap.
// =============================================================================

use std::collections::{HashMap, HashSet};

fn main() {
    // -------------------------------------------------------------------------
    // BAGIAN 1: HashMap: insert, get, dan len
    // -------------------------------------------------------------------------
    println!("=== 1. HashMap: insert, get, dan len ===");
    let mut stock: HashMap<String, u32> = HashMap::new();
    stock.insert(String::from("apel"), 10);
    stock.insert(String::from("jeruk"), 5);
    stock.insert(String::from("mangga"), 0);
    println!("jumlah jenis = {}", stock.len());
    println!("get(\"apel\") = {:?}", stock.get("apel"));
    println!("get(\"durian\") = {:?}", stock.get("durian"));

    // TIPS: `get` menerima `&str` walaupun key bertipe `String`, berkat trait
    // `Borrow<str>`. Jadi kita tidak perlu membuat String baru hanya untuk
    // mencari.

    // -------------------------------------------------------------------------
    // BAGIAN 2: Update nilai: get_mut dan entry
    // -------------------------------------------------------------------------
    // `get_mut` memberi referensi mutable ke value jika key ada.
    // `entry(key)` menerima key lalu `.or_insert(default)` menyisipkan jika
    // belum ada, dan mengembalikan `&mut V` untuk key tersebut.
    println!("\n=== 2. Update nilai: get_mut dan entry ===");
    *stock.entry(String::from("apel")).or_insert(0) += 3;
    if let Some(qty) = stock.get_mut("jeruk") {
        *qty += 2;
    }
    println!(
        "apel = {:?}, jeruk = {:?}",
        stock.get("apel"),
        stock.get("jeruk")
    );

    // -------------------------------------------------------------------------
    // BAGIAN 3: Menghitung frekuensi kata (output terurut)
    // -------------------------------------------------------------------------
    println!("\n=== 3. Menghitung frekuensi kata ===");
    let sentence = "rust itu aman rust cepat rust menyenangkan";
    let mut counts: HashMap<String, u32> = HashMap::new();
    for word in sentence.split_whitespace() {
        *counts.entry(word.to_string()).or_insert(0) += 1;
    }
    // Kumpulkan key, urutkan, baru tampilkan -> output selalu sama.
    let mut keys: Vec<String> = counts.keys().cloned().collect();
    keys.sort();
    for key in &keys {
        println!("  {} = {}", key, counts[key]);
    }

    // -------------------------------------------------------------------------
    // BAGIAN 4: remove dan contains_key
    // -------------------------------------------------------------------------
    println!("\n=== 4. remove dan contains_key ===");
    let removed = stock.remove("jeruk");
    println!("remove(\"jeruk\") = {:?}", removed);
    println!("remove(\"durian\") = {:?}", stock.remove("durian"));
    println!("contains_key(\"jeruk\") = {}", stock.contains_key("jeruk"));
    println!("contains_key(\"apel\") = {}", stock.contains_key("apel"));

    // -------------------------------------------------------------------------
    // BAGIAN 5: or_insert_with dan Vec sebagai value
    // -------------------------------------------------------------------------
    // Pakai `or_insert_with(closure)` bila nilai default perlu dihitung atau
    // dialokasikan; closure hanya dipanggil saat key belum ada.
    println!("\n=== 5. or_insert_with dan Vec sebagai value ===");
    let mut groups: HashMap<&str, Vec<u32>> = HashMap::new();
    for number in [1, 2, 3, 4, 5, 6, 7, 8] {
        let key = if number % 2 == 0 { "genap" } else { "ganjil" };
        groups.entry(key).or_insert_with(Vec::new).push(number);
    }
    let mut group_keys: Vec<&&str> = groups.keys().collect();
    group_keys.sort();
    for key in group_keys {
        println!("  {} = {:?}", key, groups[key]);
    }

    // -------------------------------------------------------------------------
    // BAGIAN 6: HashSet dan operasi himpunan
    // -------------------------------------------------------------------------
    // HashSet menyimpan nilai unik tanpa pasangan key-value.
    // `insert` mengembalikan `true` jika nilai benar-benar baru.
    println!("\n=== 6. HashSet dan operasi himpunan ===");
    let mut seen: HashSet<&str> = HashSet::new();
    let unique: Vec<&str> = ["rust", "go", "rust", "python", "go"]
        .into_iter()
        .filter(|lang| seen.insert(lang))
        .collect();
    println!("urutan unik (sesuai input) = {:?}", unique);
    println!("contains(\"rust\") = {}", seen.contains("rust"));

    let a: HashSet<i32> = [1, 2, 3, 4].into_iter().collect();
    let b: HashSet<i32> = [3, 4, 5].into_iter().collect();
    let mut union: Vec<i32> = a.union(&b).copied().collect();
    let mut intersection: Vec<i32> = a.intersection(&b).copied().collect();
    let mut difference: Vec<i32> = a.difference(&b).copied().collect();
    union.sort();
    intersection.sort();
    difference.sort();
    println!("union = {:?}", union);
    println!("intersection = {:?}", intersection);
    println!("difference (a - b) = {:?}", difference);
}

// =============================================================================
// LATIHAN:
//   1. (Mudah) Buat HashMap stok barang (nama -> jumlah), tambah 3 barang,
//      kurangi stok satu barang, lalu tampilkan semua dalam urutan nama.
//   2. (Mudah) Hitung frekuensi setiap huruf pada sebuah kalimat dan tampilkan
//      hasilnya terurut abjad.
//   3. (Sedang) Buat HashMap<String, Vec<String>> untuk mengelompokkan nama
//      berdasarkan huruf pertamanya; tampilkan tiap kelompok terurut.
//   4. (Sedang) Tulis fungsi yang menerima dua slice dan mengembalikan Vec
//      berisi elemen unik (tanpa duplikat) memakai HashSet.
//   5. (Tantangan) Buat HashMap "inventori gudang" dengan entry API untuk
//      menambah stok, mengurangi stok (hapus key jika stok jadi 0), dan
//      menampilkan laporan terurut berdasarkan jumlah stok terbanyak.
// =============================================================================
