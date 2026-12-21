// =============================================================================
// MATERI 15 - VEC
// =============================================================================
//
// PRASYARAT : materi 10 (ownership & borrowing)
// ESTIMASI  : 45 menit
// FILE      : 02_struktur_data/15_vec.rs
//
// PETA BAGIAN:
//   1. Membuat Vec, push, pop, extend
//   2. Indexing vs get
//   3. Iterasi immutable, mutable, dan enumerate
//   4. Slice, first, dan last
//   5. sort, sort_by_key, dedup, dan retain
//   6. insert, remove, dan contains
//   7. VecDeque dasar
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 02_struktur_data/15_vec.rs -o 15_vec
//   .\15_vec        (Windows)
//   ./15_vec        (Linux/macOS)
//
// CATATAN:
//   `Vec<T>` adalah array yang ukurannya bisa bertambah (di heap). Semua
//   elemen bertipe sama. Indexing `v[i]` akan PANIC jika di luar batas;
//   `v.get(i)` mengembalikan `Option<&T>` sehingga lebih aman.
// =============================================================================

use std::collections::VecDeque;

fn main() {
    // -------------------------------------------------------------------------
    // BAGIAN 1: Membuat Vec, push, pop, extend
    // -------------------------------------------------------------------------
    println!("=== 1. Membuat Vec, push, pop, extend ===");
    let mut numbers: Vec<i32> = Vec::new();
    numbers.push(10);
    numbers.push(20);
    numbers.extend([30, 40, 50]);
    println!("numbers = {:?}, len = {}", numbers, numbers.len());
    println!("is_empty = {}", numbers.is_empty());

    let popped = numbers.pop();
    println!("pop() = {:?}, sisa = {:?}", popped, numbers);

    // TIPS: `vec![nilai; n]` membuat Vec berisi n salinan nilai yang sama.
    let zeros = vec![0; 4];
    println!("vec![0; 4] = {:?}", zeros);

    // -------------------------------------------------------------------------
    // BAGIAN 2: Indexing vs get
    // -------------------------------------------------------------------------
    // `v[i]` langsung memberi nilai (atau panic). `get(i)` memberi Option.
    println!("\n=== 2. Indexing vs get ===");
    println!("numbers[0] = {}", numbers[0]);
    println!("numbers.get(2) = {:?}", numbers.get(2));
    println!("numbers.get(99) = {:?}", numbers.get(99));

    // PERINGATAN: `numbers[99]` akan PANIC saat runtime dengan pesan
    // "index out of bounds". Pakai `.get()` bila indeks berasal dari input
    // atau perhitungan yang belum tentu valid.

    // -------------------------------------------------------------------------
    // BAGIAN 3: Iterasi immutable, mutable, dan enumerate
    // -------------------------------------------------------------------------
    println!("\n=== 3. Iterasi ===");
    for (i, value) in numbers.iter().enumerate() {
        println!("  [{}] = {}", i, value);
    }

    // `&mut Vec` menghasilkan referensi mutable ke tiap elemen.
    // Dereference `*value` diperlukan untuk mengubah isinya.
    for value in &mut numbers {
        *value *= 2;
    }
    println!("setelah dikali 2 = {:?}", numbers);

    // PERINGATAN: jangan `push` ke Vec saat masih memegang referensi ke
    // elemennya (mis. `let first = &numbers[0]; numbers.push(60);`). Borrow
    // checker menolaknya karena push bisa membuat alokasi ulang.

    // -------------------------------------------------------------------------
    // BAGIAN 4: Slice, first, dan last
    // -------------------------------------------------------------------------
    // Slice `&v[a..b]` meminjam sebagian elemen (a inklusif, b eksklusif).
    println!("\n=== 4. Slice, first, dan last ===");
    let slice = &numbers[1..4];
    println!("slice [1..4] = {:?}, len = {}", slice, slice.len());
    println!("first = {:?}, last = {:?}", numbers.first(), numbers.last());
    println!("jumlah slice = {}", slice.iter().sum::<i32>());

    // `chunks(n)` memecah slice menjadi potongan berukuran n.
    for chunk in numbers.chunks(2) {
        println!("  chunk = {:?}", chunk);
    }

    // -------------------------------------------------------------------------
    // BAGIAN 5: sort, sort_by_key, dedup, dan retain
    // -------------------------------------------------------------------------
    println!("\n=== 5. sort, sort_by_key, dedup, dan retain ===");
    let mut scores = vec![88, 72, 95, 72, 60, 88, 100];
    scores.sort();
    println!("sort() = {:?}", scores);
    // `dedup` hanya menghapus duplikat yang BERSEBELAHAN, jadi urutkan dulu.
    scores.dedup();
    println!("dedup() = {:?}", scores);
    scores.retain(|&score| score >= 75);
    println!("retain(>= 75) = {:?}", scores);

    let mut items = vec![("mangga", 3), ("apel", 5), ("jeruk", 2)];
    items.sort_by_key(|&(_, qty)| qty);
    println!("sort_by_key(qty) = {:?}", items);

    // -------------------------------------------------------------------------
    // BAGIAN 6: insert, remove, dan contains
    // -------------------------------------------------------------------------
    println!("\n=== 6. insert, remove, dan contains ===");
    let mut fruits = vec!["apel", "jeruk"];
    // `insert(indeks, nilai)` menggeser elemen lain ke kanan dan tidak
    // mengembalikan nilai apa pun.
    fruits.insert(1, "mangga");
    println!("setelah insert(1, \"mangga\") = {:?}", fruits);
    let removed = fruits.remove(0);
    println!("remove(0) = {}, sisa = {:?}", removed, fruits);
    println!("contains(\"mangga\") = {}", fruits.contains(&"mangga"));
    println!(
        "posisi \"mangga\" = {:?}",
        fruits.iter().position(|&f| f == "mangga")
    );

    // -------------------------------------------------------------------------
    // BAGIAN 7: VecDeque dasar
    // -------------------------------------------------------------------------
    // `VecDeque` mendukung push/pop di kedua ujung dengan O(1). Cocok untuk
    // antrean (queue) atau deque.
    println!("\n=== 7. VecDeque dasar ===");
    let mut queue: VecDeque<&str> = VecDeque::new();
    queue.push_back("tugas-1");
    queue.push_back("tugas-2");
    queue.push_front("tugas-0");
    println!("antrean = {:?}, len = {}", queue, queue.len());
    println!("pop_front() = {:?}", queue.pop_front());
    println!("pop_back() = {:?}", queue.pop_back());
    println!("sisa = {:?}", queue);
}

// =============================================================================
// LATIHAN:
//   1. (Mudah) Buat Vec berisi 10 bilangan ganjil pertama memakai loop, lalu
//      jumlahkan dengan `iter().sum()`.
//   2. (Mudah) Tulis fungsi `safe_get(v: &[i32], index: usize) -> Option<i32>`
//      yang mengembalikan salinan nilai tanpa panic.
//   3. (Sedang) Hitung frekuensi nilai dalam Vec memakai `sort` dan `dedup`,
//      lalu tampilkan nilai unik berurutan beserta kemunculannya.
//   4. (Sedang) Buat Vec<String> nama, urutkan berdasarkan panjang lalu
//      alfabet, lalu hapus nama yang panjangnya kurang dari 4 karakter.
//   5. (Tantangan) Simulasikan antrean cetak dengan VecDeque: tambah 3 job di
//      belakang, satu job prioritas di depan, lalu proses semua job.
// =============================================================================
