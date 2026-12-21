// =============================================================================
// MATERI 21 - SMART POINTER
// =============================================================================
//
// PRASYARAT : materi 09 (ownership), 10 (borrowing), 11 (struct), 13 (enum)
// ESTIMASI  : 50 menit
// FILE      : 03_lanjutan/21_smart_pointer.rs
//
// PETA BAGIAN:
//   1. Box<T>: heap, ukuran known saat compile, recursive type
//   2. Rc<T>: shared ownership dengan reference counting
//   3. RefCell<T>: interior mutability & aturan borrow saat runtime
//   4. Rc<RefCell<T>>: struktur data dengan banyak pemilik yang bisa diubah
//   5. Kapan memakai masing-masing (dan Weak sekilas)
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 03_lanjutan/21_smart_pointer.rs -o 21_smart_pointer
//   .\21_smart_pointer
//
// CATATAN:
//   Smart pointer adalah struct yang berperilaku seperti pointer TAPI punya
//   metadata dan aturan tambahan. Box memindahkan data ke heap, Rc menghitung
//   pemilik, RefCell memindahkan pemeriksaan borrow dari compile-time ke
//   runtime. Rc + RefCell hanya untuk single-thread; untuk multithread pakai
//   Arc + Mutex (materi 30).
// =============================================================================

use std::cell::RefCell;
use std::rc::Rc;

// -----------------------------------------------------------------------------
// 1. Box<T>: alokasi heap & tipe rekursif
// -----------------------------------------------------------------------------
// Tanpa Box, enum ini berukuran tak terhingga: Cons menyimpan List di dalam
// dirinya sendiri. Box punya ukuran tetap (sebuah pointer), jadi recursive type
// menjadi valid.
#[derive(Debug)]
enum List {
    Cons(i32, Box<List>),
    Nil,
}

fn cons(head: i32, tail: List) -> List {
    List::Cons(head, Box::new(tail))
}

fn sum_list(list: &List) -> i32 {
    match list {
        List::Cons(value, tail) => value + sum_list(tail),
        List::Nil => 0,
    }
}

// -----------------------------------------------------------------------------
// 2. Rc<T>: banyak pemilik, satu data
// -----------------------------------------------------------------------------
// Rc::clone hanya menaikkan hitungan pemilik; data tidak disalin. Data dibebaskan
// saat pemilik terakhir di-drop. Rc tidak bisa dikirim antar-thread.
fn shared_ownership() {
    let nama = Rc::new(String::from("Rust"));
    println!("  Rc awal                 : {}", Rc::strong_count(&nama));

    {
        let pemilik_2 = Rc::clone(&nama);
        let pemilik_3 = nama.clone(); // setara dengan Rc::clone
        println!("  setelah 2 clone         : {}", Rc::strong_count(&nama));
        println!("  isi dari pemilik_2      : {pemilik_2}");
        println!("  isi dari pemilik_3      : {pemilik_3}");
    } // dua clone di-drop di sini

    println!("  setelah clone di-drop   : {}", Rc::strong_count(&nama));
    println!("  data masih bisa dibaca  : {nama}");
}

// -----------------------------------------------------------------------------
// 3. RefCell<T>: interior mutability
// -----------------------------------------------------------------------------
// RefCell membolehkan mutasi lewat pinjaman &T. Aturan borrow tetap berlaku,
// tetapi dicek SAAT PROGRAM BERJALAN: melanggar -> panic, bukan error compiler.
fn interior_mutability() {
    let angka = RefCell::new(vec![1, 2, 3]);

    angka.borrow_mut().push(4);
    println!("  setelah push            : {:?}", angka.borrow());

    {
        let pinjaman = angka.borrow();
        println!(
            "  try_borrow_mut saat dibaca: {:?}",
            angka.try_borrow_mut().err().is_some()
        );
        println!("  pinjaman aktif          : {pinjaman:?}");
    } // pinjaman dilepas

    angka.borrow_mut().push(5);
    println!("  setelah pinjaman lepas  : {:?}", angka.borrow());
}

// -----------------------------------------------------------------------------
// 4. Rc<RefCell<T>>: tree dengan banyak pemilik yang bisa diubah
// -----------------------------------------------------------------------------
#[derive(Debug)]
struct Node {
    value: i32,
    children: Vec<Rc<RefCell<Node>>>,
}

impl Node {
    fn new(value: i32) -> Rc<RefCell<Self>> {
        Rc::new(RefCell::new(Self {
            value,
            children: Vec::new(),
        }))
    }

    fn add_child(&mut self, child: Rc<RefCell<Node>>) {
        self.children.push(child);
    }

    fn collect(&self, out: &mut Vec<i32>) {
        out.push(self.value);
        for child in &self.children {
            child.borrow().collect(out);
        }
    }
}

fn tree_demo() -> Rc<RefCell<Node>> {
    let root = Node::new(1);
    let left = Node::new(2);
    let right = Node::new(3);

    root.borrow_mut().add_child(Rc::clone(&left));
    root.borrow_mut().add_child(Rc::clone(&right));
    left.borrow_mut().add_child(Node::new(4));

    let mut values = Vec::new();
    root.borrow().collect(&mut values);
    println!("  traversal (pre-order)   : {values:?}");
    println!("  pemilik node kiri       : {}", Rc::strong_count(&left));
    assert_eq!(values, vec![1, 2, 4, 3]);
    root
}

// -----------------------------------------------------------------------------
// 5. Kapan memakai masing-masing
// -----------------------------------------------------------------------------
// | Kebutuhan                          | Pilihan                         |
// |------------------------------------|---------------------------------|
// | Pindah ke heap, satu pemilik       | Box<T>                          |
// | Banyak pemilik (single-thread)     | Rc<T>                           |
// | Ubang lewat &T (single-thread)     | RefCell<T>                      |
// | Banyak pemilik + bisa diubah       | Rc<RefCell<T>>                  |
// | Banyak pemilik lintas thread       | Arc<Mutex<T>> (materi 30)       |
//
// Weak<T> adalah referensi ke Rc<T> yang TIDAK menaikkan strong_count. Berguna
// untuk parent pointer tanpa cyclic reference (kebocoran memori).
fn main() {
    println!("=== 1. Box<T> & recursive type ===");
    let list = cons(1, cons(2, cons(3, List::Nil)));
    println!("  list  : {list:?}");
    println!("  jumlah: {}", sum_list(&list));
    assert_eq!(sum_list(&list), 6);

    println!("\n=== 2. Rc<T>: shared ownership ===");
    shared_ownership();

    println!("\n=== 3. RefCell<T>: interior mutability ===");
    interior_mutability();

    println!("\n=== 4. Rc<RefCell<T>>: tree ===");
    let root = tree_demo();
    println!("  pemilik root di main    : {}", Rc::strong_count(&root));

    println!("\n=== 5. Ringkasan ===");
    println!("  Box -> heap, Rc -> jumlah pemilik, RefCell -> borrow runtime.");
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat `fn length(list: &List) -> usize` menghitung jumlah elemen
//               dan uji dengan list 1-2-3.
// 2. [Mudah]    Buat `Rc<String>`, clone 3 kali, lalu cetak strong_count sebelum
//               dan sesudah `drop` salah satu clone.
// 3. [Sedang]   Buat struct `Counter { value: RefCell<i32> }` dengan method
//               `add(&self, n: i32)` dan `get(&self) -> i32` (tanpa `&mut self`).
// 4. [Sedang]   Tambahkan method `find(&self, target: i32) -> Option<Rc<RefCell<Node>>>`
//               pada tree di atas (pencarian pre-order, kembalikan Rc pertama).
// 5. [Tantangan] Ubah tree menjadi graph dengan `Weak<RefCell<Node>>` sebagai
//               parent pointer. Tunjukkan bahwa strong_count tidak bertambah.
// =============================================================================
