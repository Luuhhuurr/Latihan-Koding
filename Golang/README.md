# Belajar & Latihan Go (Golang)

Folder ini adalah kurikulum belajar **Go (Golang) dari nol sampai bisa membuat
CLI, REST API, dan program konkuren**. Disusun sebagai file materi mandiri:
setiap file `.go` berisi penjelasan di komentar, kode demo yang bisa langsung
dijalankan, dan latihan di bagian akhir.

Total: **32 materi inti** dalam 3 section, plus **4 proyek** (CLI to-do,
inventori JSON, REST API, worker pool).

> Go adalah bahasa **compiled** yang cepat, sederhana, dan punya konkurensi
> bawaan (goroutine + channel). Kode ditulis ringkas, diformat otomatis dengan
> `gofmt`, dan di-compile menjadi satu executable.

## Struktur

| Folder | Materi | Fokus |
|--------|--------|-------|
| `01_dasar` | 01-10 | Hello world, go mod & tooling, variabel & tipe data, operator, input/output & format, percabangan, perulangan, range, fungsi, closure & defer |
| `02_struktur_data` | 11-18 | Pointer, array & slice, map, struct, method & receiver, string/rune/byte, error handling, embedding & komposisi |
| `03_lanjutan` | 19-32 | Interface, type switch/assertion, generics, error wrapping, panic & recover, file I/O, JSON, HTTP, goroutine, channel, select & context, sync, sorting & searching, pengujian |
| `04_proyek` | 33-36 | **Proyek 1:** CLI to-do, **Proyek 2:** inventori JSON, **Proyek 3:** REST API, **Proyek 4:** worker pool |

Peta materi lengkap ada di bawah dan di `index.html` (buka dengan browser).

## Peta Materi

### 01 - Dasar

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 01 | `01_hello_world.go` | Hello World | `package main`, `func main`, `fmt.Println`, komentar, escape sequence |
| 02 | `02_go_mod_tooling.go` | Go mod & tooling | `go run/build/test/fmt/vet`, `go.mod`, struktur folder, lingkungan runtime |
| 03 | `03_variabel_tipe_data.go` | Variabel & tipe data | `var`/`:=`, zero value, tipe dasar, `iota`, konversi eksplisit, shadowing |
| 04 | `04_operator.go` | Operator | Aritmetika, perbandingan, logika, bitwise, penugasan, prioritas |
| 05 | `05_input_output_fmt.go` | Input & output | `fmt` verb, lebar & presisi, `Sprintf`, `bufio.Scanner`, `strconv` |
| 06 | `06_percabangan.go` | Percabangan | `if/else if/else`, init statement, `switch` ekspresi & tanpa ekspresi |
| 07 | `07_perulangan.go` | Perulangan | `for` tiga bentuk, `break`, `continue`, label, nested loop |
| 08 | `08_range.go` | Range | Slice, array, string (rune), map, angka (Go 1.22+), channel |
| 09 | `09_fungsi.go` | Fungsi | Multiple return, named return, variadic, fungsi sebagai nilai, rekursi |
| 10 | `10_closure_defer.go` | Closure & defer | Closure, factory state, variabel loop, `defer` LIFO, argumen defer |

### 02 - Struktur Data

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 11 | `11_pointer.go` | Pointer | `&` dan `*`, pointer sebagai parameter, `nil`, `new()`, tanpa pointer arithmetic |
| 12 | `12_array_slice.go` | Array & slice | Array vs slice, `make`, `append`, `len`/`cap`, subslice, `copy`, `slices` |
| 13 | `13_map.go` | Map | Literal & `make`, comma-ok, `delete`, set, map bersarang, iterasi terurut |
| 14 | `14_struct.go` | Struct | Literal, field, perbandingan, nested, anonymous struct, slice of struct |
| 15 | `15_method_receiver.go` | Method & receiver | Value vs pointer receiver, constructor, method tipe non-struct, `Stringer`, chaining |
| 16 | `16_string_rune_byte.go` | String, rune & byte | UTF-8, `[]rune`/`[]byte`, package `strings`, `strings.Builder`, reverse |
| 17 | `17_error_handling.go` | Error handling | `error` sebagai nilai, `errors.New`, `fmt.Errorf`, custom error |
| 18 | `18_embedding_composition.go` | Embedding & komposisi | Komposisi, embedding, method promotion, overriding, embedding pointer |

### 03 - Lanjutan

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 19 | `19_interface.go` | Interface | Kontrak method, implementasi implisit, polimorfisme, `any`, `Stringer` |
| 20 | `20_type_switch_assertion.go` | Type switch & assertion | `v, ok := x.(T)`, `switch x.(type)`, normalisasi tipe dari JSON |
| 21 | `21_generics.go` | Generics | Type parameter, constraint `comparable`/union, `~`, struct generik |
| 22 | `22_error_wrapping.go` | Error wrapping | Sentinel error, `%w`, `errors.Is`, `errors.As`, `errors.Join` |
| 23 | `23_panic_recover.go` | Panic & recover | `panic`, `recover` di `defer`, re-panic, kapan panic dipakai |
| 24 | `24_file_io.go` | File I/O | `os.ReadFile`/`WriteFile`, `bufio.Scanner`, append, `os.Stat`, `filepath` |
| 25 | `25_json.go` | JSON | Struct tag, `Marshal`/`Unmarshal`, `omitempty`, nested, Encoder/Decoder |
| 26 | `26_http_dasar.go` | HTTP dasar | Handler, `ServeMux` Go 1.22, path/query param, JSON API, `httptest` |
| 27 | `27_goroutine.go` | Goroutine | `go`, `sync.WaitGroup`, urutan tak dijamin, `GOMAXPROCS` |
| 28 | `28_channel.go` | Channel | Unbuffered & buffered, `close`/`range`, channel berarah, pipeline, deadlock |
| 29 | `29_select_context.go` | Select & context | `select`, `time.After`, `default`, `WithCancel`, `WithTimeout`, `WithValue` |
| 30 | `30_sync_mutex.go` | Sync | Race condition, `Mutex`, `RWMutex`, `atomic`, `sync.Once`, `-race` |
| 31 | `31_sorting_searching.go` | Sorting & searching | `slices.SortFunc`, multi-kriteria, stable sort, binary search |
| 32 | `32_pengujian.go` | Pengujian | `_test.go`, table-driven test, `go test -v/-cover/-race`, benchmark |

### 04 - Proyek

| No | File | Proyek | Yang dilatih |
|----|------|--------|--------------|
| 33 | `33_proyek_cli_todo.go` | CLI To-Do List | `os.Args`, persistensi JSON, CRUD slice, mode demo |
| 34 | `34_proyek_inventori.go` | Sistem Inventori | `map` + struct, validasi stok, laporan, sorting, JSON |
| 35 | `35_proyek_rest_api.go` | REST API Buku | CRUD `net/http`, `RWMutex`, middleware, validasi, `httptest` |
| 36 | `36_proyek_worker_pool.go` | Worker Pool | Goroutine, channel, `WaitGroup`, `context`, hasil deterministik |

## Cara Menjalankan

Semua materi dijalankan dari folder `Golang/`:

```powershell
cd "B:\Data\Latihan Koding\Golang"
go run 01_dasar/01_hello_world.go
```

Ganti path file untuk materi lain. Beberapa catatan:

- **Materi 32** punya file uji sungguhan di `03_lanjutan/contoh_pengujian/`:

  ```powershell
  go test -v ./03_lanjutan/contoh_pengujian
  go test -cover ./03_lanjutan/contoh_pengujian
  ```

- **Proyek 33 & 34** menulis data JSON di folder kerja. Jalankan tanpa argumen
  untuk mode demo (memakai folder sementara), atau dengan perintah CLI:

  ```powershell
  go run 04_proyek/33_proyek_cli_todo.go
  go run 04_proyek/33_proyek_cli_todo.go tambah "Belajar Go"
  go run 04_proyek/33_proyek_cli_todo.go daftar
  go run 04_proyek/33_proyek_cli_todo.go selesai 1
  go run 04_proyek/33_proyek_cli_todo.go hapus 2
  ```

- **Proyek 35 (REST API)** bisa diuji tanpa membuka port, atau dijalankan
  sebagai server sungguhan:

  ```powershell
  go run 04_proyek/35_proyek_rest_api.go -demo
  go run 04_proyek/35_proyek_rest_api.go
  # buka http://localhost:8080/buku
  ```

- **Proyek 36 (worker pool)** menerima flag:

  ```powershell
  go run 04_proyek/36_proyek_worker_pool.go -workers 4 -jobs 12
  ```

Cek Go terpasang:

```powershell
go version
```

Kurikulum ini memakai fitur hingga **Go 1.22** (misalnya `range 3` dan pola
routing `GET /buku/{id}` di `net/http`). Versi lebih baru tetap bisa dipakai.

## Alat Bantu yang Dipakai

| Alat | Kegunaan |
|------|----------|
| Go toolchain (`go`) | Compile, run, test, format |
| `go run file.go` | Menjalankan satu file materi |
| `go fmt ./...` | Merapikan format kode |
| `go vet file.go` | Mencari kesalahan logika umum |
| `go test` | Menjalankan unit test |
| `go doc fmt.Println` | Dokumentasi dari terminal |
| VS Code + ekstensi Go | Highlight, autocomplete, gofmt saat simpan |

## Konvensi Setiap File

1. **Banner komentar** di atas: topik, prasyarat, estimasi, peta bagian, dan
   cara menjalankan.
2. **BAGIAN 1..N**: satu konsep per bagian, dijelaskan sebelum kode.
3. **Demo berjalan**: setiap file adalah program utuh `package main` dengan
   `func main()`, jadi bisa langsung `go run`.
4. **Output berlabel** supaya mudah dicocokkan dengan kode.
5. **Kotak catatan** di komentar untuk hal yang sering salah.
6. **Blok LATIHAN** di akhir file: tugas bertingkat, tanpa jawaban.
7. File mandiri: satu file = satu program yang bisa dijalankan sendiri.
8. Teks Bahasa Indonesia; nama fungsi/method/tipe tetap bahasa Inggris.
9. Format resmi `gofmt` (TAB untuk indentasi).

## Cara Belajar yang Disarankan

1. Jalankan file **tanpa mengubah apa pun**, lalu cocokkan output dengan kode.
2. Baca banner dan komentar tiap bagian sambil mencoba mengubah satu nilai.
3. Sengaja buat error: hapus import, salah tipe, lupa `err != nil`. Baca pesan
   compiler Go — pesannya cukup jelas dan menjadi keterampilan tersendiri.
4. Kerjakan `LATIHAN`. Simpan jawaban di folder baru, jangan menimpa materi.
5. Sebelum lanjut, pastikan bisa menjelaskan **kenapa** kode ditulis begitu.
6. Setelah section 03, kerjakan 4 proyek di section 04.

Urutan cepat sesuai tujuan:

- **Ingin cepat bisa dasar Go:** 01 → 02 → 03 → 04 → 06 → 07 → 09 → 12 → 14
- **Ingin siap backend:** 01-32, lalu 33-36, terutama 26 (HTTP) dan 35 (REST API)
- **Ingin paham konkurensi:** 27 → 28 → 29 → 30 → 36
- **Ingin menulis kode Go yang rapi:** tambah 17, 22, 32 (error & testing)

## Progress

Centang setelah materi dibaca, dijalankan, dan latihannya dikerjakan.

- [ ] `01_dasar` (10 materi)
- [ ] `02_struktur_data` (8 materi)
- [ ] `03_lanjutan` (14 materi)
- [ ] `04_proyek` (4 proyek)
- [ ] Semua file `go run` berjalan tanpa error
- [ ] `go test ./03_lanjutan/contoh_pengujian` lulus

## Catatan

- **Tanpa dependency eksternal.** Semua materi memakai standard library Go,
  jadi 100% offline dan tidak perlu `go get`.
- **Proyek 33 & 34** menyimpan data di JSON lokal; file data contoh tidak
  diperlukan.
- **Materi 27-30** memakai `time.Sleep` kecil hanya untuk simulasi; jangan
  meniru `time.Sleep` untuk sinkronisasi di kode produksi.
- **Materi 26 & 35** memakai `httptest` agar bisa diuji tanpa membuka port;
  versi server sungguhan dijelaskan di masing-masing file.
- Materi ditulis untuk kejelasan belajar. Untuk proyek nyata, tambahkan
  pengujian lebih lengkap, logging terstruktur, konfigurasi, dan code review.
