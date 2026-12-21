# Belajar & Latihan Rust

Folder ini adalah kurikulum belajar **Rust dari nol sampai bisa membuat CLI,
REST API, pengujian otomatis, dan program konkuren**. Disusun sebagai file
materi mandiri: setiap file `.rs` berisi penjelasan di komentar, kode demo yang
bisa langsung dikompilasi dan dijalankan, dan latihan di bagian akhir.

Total: **32 materi inti** dalam 3 section, plus **4 proyek** (CLI to-do,
inventori JSON, REST API, dan worker pool).

> Rust adalah bahasa **compiled** yang cepat dan aman: ownership, borrow
> checker, dan tipe kuat mencegah banyak bug saat kompilasi. Kode dikompilasi
> dengan `rustc` atau `cargo` menjadi satu executable. Kurikulum ini memakai
> **Rust edition 2021** dan **standard library saja** — tidak perlu crate
> eksternal.

## Struktur

| Folder | Materi | Fokus |
|--------|--------|-------|
| `01_dasar` | 01-10 | Hello world, tooling, variabel & tipe data, operator, I/O & format, percabangan, perulangan, fungsi, ownership, borrowing |
| `02_struktur_data` | 11-18 | Struct, method & impl, enum & pattern matching, Option & Result, Vec, String, HashMap, trait |
| `03_lanjutan` | 19-32 | Generics, lifetime, smart pointer, closure & iterator, error lanjutan, modul & paket, macro, file I/O, JSON, sorting & searching, pengujian, thread & mutex, channel, HTTP dasar |
| `04_proyek` | 33-36 | **Proyek 1:** CLI to-do, **Proyek 2:** inventori JSON, **Proyek 3:** REST API, **Proyek 4:** worker pool |

Peta materi lengkap ada di bawah dan di `index.html` (buka dengan browser).

## Peta Materi

### 01 - Dasar

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 01 | `01_hello_world.rs` | Hello World | `fn main`, `println!`, komentar, escape sequence, fungsi pertama |
| 02 | `02_cargo_tooling.rs` | Rustc, Cargo & tooling | `rustc`, `cargo`, `Cargo.toml`, struktur proyek, membaca pesan compiler |
| 03 | `03_variabel_tipe_data.rs` | Variabel & tipe data | `let`, `mut`, shadowing, `const`, skalar, tuple, array, konversi |
| 04 | `04_operator.rs` | Operator | Aritmetika, perbandingan, logika, bitwise, prioritas, range |
| 05 | `05_input_output.rs` | Input & output | `print!`/`println!`, format specifier, `format!`, `BufRead`, parsing |
| 06 | `06_percabangan.rs` | Percabangan & match | `if/else`, if-expression, `match`, range, guard, `if let` |
| 07 | `07_perulangan.rs` | Perulangan | `loop`, `while`, `for`, range, `break`/`continue`, label, iterator |
| 08 | `08_fungsi.rs` | Fungsi & rekursi | Parameter, ekspresi vs statement, early return, rekursi, function pointer |
| 09 | `09_ownership.rs` | Ownership | Tiga aturan ownership, Copy vs Move, clone, borrow sekilas, slice |
| 10 | `10_borrowing_reference.rs` | Borrowing & referensi | `&T`, `&mut T`, aturan borrow, NLL, slice, dangling reference |

### 02 - Struktur Data

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 11 | `11_struct.rs` | Struct | Definisi, literal, update syntax, tuple struct, unit struct, nested |
| 12 | `12_method_impl.rs` | Method & impl | `&self`, `&mut self`, `self`, associated function, method chaining |
| 13 | `13_enum_pattern_matching.rs` | Enum & pattern matching | Enum berdata, `match`, `if let`, `while let`, guard, `@` binding |
| 14 | `14_option_result.rs` | Option & Result | `Option<T>`, `Result<T, E>`, combinator, operator `?`, error dasar |
| 15 | `15_vec.rs` | Vec | Push/pop, indexing vs `get`, iterasi, slice, sort, dedup, retain |
| 16 | `16_string.rs` | String & `&str` | UTF-8, `push_str`, `format!`, `chars`/`bytes`, split, trim, parsing |
| 17 | `17_hashmap.rs` | HashMap & HashSet | `insert`, `get`, `entry`, iterasi terurut, set |
| 18 | `18_trait.rs` | Trait | Implementasi trait, default method, trait bound, `dyn Trait`, derive |

### 03 - Lanjutan

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 19 | `19_generics.rs` | Generics | Generic function, struct, enum, trait bound, monomorphization |
| 20 | `20_lifetime.rs` | Lifetime | Anotasi lifetime, fungsi & struct dengan referensi, elision, `'static` |
| 21 | `21_smart_pointer.rs` | Smart pointer | `Box`, `Rc`, `RefCell`, `Rc<RefCell<T>>`, linked list & tree |
| 22 | `22_closure_iterator.rs` | Closure & iterator | `Fn`/`FnMut`/`FnOnce`, `move`, adaptor iterator, custom iterator |
| 23 | `23_error_lanjutan.rs` | Error lanjutan | Custom error, `Display` + `Error`, `?`, `From`, boxed error |
| 24 | `24_modul_paket.rs` | Modul & paket | `mod`, `pub`, `use`, `super`/`self`, Cargo package & crate |
| 25 | `25_macro_dasar.rs` | Macro dasar | `macro_rules!`, pola, repetisi, hygiene, macro vs function |
| 26 | `26_file_io.rs` | File I/O | `fs::write`/`read_to_string`, `OpenOptions`, `BufReader`, `BufWriter` |
| 27 | `27_json.rs` | JSON manual | Enum `Json`, parser rekursif descent, serializer, `BTreeMap` |
| 28 | `28_sorting_searching.rs` | Sorting & searching | `sort_by`, `sort_by_key`, multi-kriteria, `binary_search` |
| 29 | `29_pengujian.rs` | Pengujian | `#[test]`, `assert_eq!`, `#[should_panic]`, `rustc --test` |
| 30 | `30_thread_mutex.rs` | Thread & mutex | `thread::spawn`, `Arc<Mutex<T>>`, atomic, race condition |
| 31 | `31_channel.rs` | Channel & konkurensi | `mpsc`, multiple producer, shared queue, worker pool mini |
| 32 | `32_http_dasar.rs` | HTTP dasar | `TcpListener`, request line, routing, response JSON, tes lokal |

### 04 - Proyek

| No | File | Proyek | Yang dilatih |
|----|------|--------|--------------|
| 33 | `33_proyek_cli_todo.rs` | CLI To-Do List | `std::env::args`, persistensi JSON, CRUD, mode demo |
| 34 | `34_proyek_inventori.rs` | Sistem Inventori | Struct, `BTreeMap`, validasi stok, laporan, sorting, JSON |
| 35 | `35_proyek_rest_api.rs` | REST API Buku | `TcpListener`, CRUD, `Arc<Mutex<...>>`, status code, validasi |
| 36 | `36_proyek_worker_pool.rs` | Worker Pool | Thread, `mpsc`, `Arc<Mutex<VecDeque<...>>>`, hasil deterministik |

## Cara Menjalankan

Materi Rust adalah file mandiri yang dikompilasi dengan `rustc`. Jalankan dari
folder `Rust/`:

```powershell
cd "B:\Data\Latihan Koding\Rust"
rustc --edition 2021 01_dasar/01_hello_world.rs -o 01_hello_world.exe
.\01_hello_world.exe
```

Di Linux/macOS, nama executable tidak perlu `.exe`:

```bash
cd Rust
rustc --edition 2021 01_dasar/01_hello_world.rs -o 01_hello_world
./01_hello_world
```

Ganti path file untuk materi lain. Beberapa catatan:

- Jika `rustc` belum dikenali di PowerShell, pastikan folder Cargo sudah ada di
  `PATH` (biasanya `%USERPROFILE%\.cargo\bin`):

  ```powershell
  $env:Path = "$env:USERPROFILE\.cargo\bin;$env:Path"
  ```

- **Materi 29 (pengujian)** punya unit test sungguhan. Selain dijalankan biasa,
  uji dengan `rustc --test`:

  ```powershell
  rustc --edition 2021 --test 03_lanjutan/29_pengujian.rs -o 29_pengujian.exe
  .\29_pengujian.exe
  ```

- **Proyek 33 & 34** menulis data JSON di folder kerja. Jalankan tanpa argumen
  untuk mode demo yang memakai folder sementara dan membersihkan dirinya
  sendiri; atau beri perintah CLI:

  ```powershell
  rustc --edition 2021 04_proyek/33_proyek_cli_todo.rs -o 33_proyek_cli_todo.exe
  .\33_proyek_cli_todo.exe tambah "Belajar Rust"
  .\33_proyek_cli_todo.exe daftar
  .\33_proyek_cli_todo.exe selesai 1
  .\33_proyek_cli_todo.exe hapus 2
  ```

- **Proyek 35 (REST API)** tanpa argumen menjalankan demo lokal (server di
  port sementara, request via `TcpStream`, lalu berhenti). Untuk server
  sungguhan, pakai argumen port lalu buka `http://localhost:8080/buku`:

  ```powershell
  .\35_proyek_rest_api.exe --port 8080
  ```

- **Proyek 36 (worker pool)** menerima argumen:

  ```powershell
  .\36_proyek_worker_pool.exe --workers 4 --jobs 12
  ```

Cek Rust terpasang:

```powershell
rustc --version
cargo --version
```

Kurikulum ini memakai fitur stabil hingga **Rust edition 2021** (misalnya
`let else` dan `is_some_and`). Versi lebih baru tetap bisa dipakai. Jika
`rustc` gagal mengompilasi materi tertentu, coba jalankan `rustc --edition 2021`
tanpa `-D warnings`; semua materi diuji kompilasi tanpa warning.

## Alat Bantu yang Dipakai

| Alat | Kegunaan |
|------|----------|
| `rustc` | Compiler Rust; cukup untuk semua materi file tunggal |
| `rustc --edition 2021 file.rs -o program` | Mengompilasi satu file materi |
| `cargo` | Build tool & package manager (dijelaskan di materi 02) |
| `rustfmt` | Merapikan format kode |
| `cargo clippy` | Lint gaya dan potensi bug |
| `rustc --test file.rs` | Menjalankan unit test materi 29 |
| `rust-analyzer` / VS Code + rust-analyzer | Highlight, autocomplete, diagnosa |

## Konvensi Setiap File

1. **Banner komentar** di atas: topik, prasyarat, estimasi, peta bagian, cara
   menjalankan, dan catatan.
2. **BAGIAN 1..N**: satu konsep per bagian, dijelaskan sebelum kode.
3. **Demo berjalan**: setiap file program utuh dengan `fn main()` yang langsung
   bisa dikompilasi dengan `rustc`.
4. **Output berlabel** supaya mudah dicocokkan dengan kode.
5. **Kotak catatan** di komentar untuk hal yang sering salah.
6. **Blok LATIHAN** di akhir file: tugas bertingkat, tanpa jawaban.
7. File mandiri: satu file = satu program, standard library saja.
8. Teks Bahasa Indonesia; nama fungsi/variabel/tipe tetap bahasa Inggris.
9. Format resmi `rustfmt` (indentasi 4 spasi).

## Cara Belajar yang Disarankan

1. Jalankan file **tanpa mengubah apa pun**, lalu cocokkan output dengan kode.
2. Baca banner dan komentar tiap bagian sambil mencoba mengubah satu nilai.
3. Sengaja buat error: hapus `mut`, pakai nilai setelah move, lupakan `&`.
   Baca pesan compiler Rust — pesannya sangat informatif dan menjadi
   keterampilan tersendiri.
4. Kerjakan `LATIHAN`. Simpan jawaban di folder baru, jangan menimpa materi.
5. Sebelum lanjut, pastikan bisa menjelaskan **kenapa** kode ditulis begitu.
6. Setelah section 03, kerjakan 4 proyek di section 04.

Urutan cepat sesuai tujuan:

- **Ingin cepat bisa dasar Rust:** 01 → 02 → 03 → 06 → 07 → 08 → 09 → 10 → 11 → 15
- **Ingin paham ownership & borrow checker:** 09 → 10 → 11 → 12 → 20 → 21
- **Ingin siap backend/CLI:** 15-18, 23, 26, 27, lalu 33, 35
- **Ingin paham konkurensi:** 30 → 31 → 36
- **Ingin kode rapi & teruji:** 18, 23, 24, 29, 28

## Progress

Centang setelah materi dibaca, dijalankan, dan latihannya dikerjakan.

- [ ] `01_dasar` (10 materi)
- [ ] `02_struktur_data` (8 materi)
- [ ] `03_lanjutan` (14 materi)
- [ ] `04_proyek` (4 proyek)
- [ ] Semua file terkompilasi dan berjalan tanpa error
- [ ] `rustc --test 03_lanjutan/29_pengujian.rs` lulus

## Catatan

- **Tanpa dependency eksternal.** Semua materi memakai standard library Rust,
  jadi 100% offline dan tidak perlu `cargo add`.
- **Output deterministik.** Iterasi `HashMap` di materi yang relevan diurutkan
  sebelum ditampilkan; data acak memakai nilai tetap; proyek demo memakai
  folder sementara dan membersihkannya sendiri.
- **Materi 32 & 35** membuka port lokal di `127.0.0.1` dengan port sementara
  (0) untuk pengujian, lalu menutupnya sebelum program selesai.
- **Materi 30 & 31** memakai thread sungguhan; hasil dikumpulkan dan diurutkan
  agar output stabil.
- Materi ditulis untuk kejelasan belajar. Untuk proyek nyata, tambahkan
  pengujian lebih lengkap, logging terstruktur, konfigurasi, dan code review.
