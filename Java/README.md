# Belajar & Latihan Java

Folder ini adalah kurikulum belajar **Java 21 dari nol sampai bisa membuat CLI,
REST API, pengujian otomatis, dan program konkuren**. Disusun sebagai file
materi mandiri: setiap file `.java` berisi penjelasan di komentar, kode demo
yang bisa langsung dikompilasi dan dijalankan, dan latihan di bagian akhir.

Total: **32 materi inti** dalam 3 section, plus **4 proyek** (CLI to-do,
inventori JSON, REST API buku, dan worker pool).

> Java adalah bahasa **compiled** yang dijalankan di JVM. `javac` mengubah
> sumber `.java` menjadi bytecode `.class`, lalu `java` menjalankannya.
> Kurikulum ini memakai **Java 21 (LTS)** dan **standard library saja** —
> tanpa Maven, Gradle, atau dependency eksternal.

## Struktur

| Folder | Materi | Fokus |
|--------|--------|-------|
| `01_dasar` | 01-10 | Hello world, tooling JDK, variabel & tipe data, operator, I/O & format, percabangan, perulangan, array, method, String |
| `02_oop` | 11-18 | Kelas & objek, pewarisan, abstract/interface, polimorfisme, enum/record, List/Set, Map, exception |
| `03_lanjutan` | 19-32 | Generics, lambda, stream, file I/O, JSON manual, regex, waktu, thread, konkurensi, pengujian, sorting, HTTP, Optional, package |
| `04_proyek` | 33-36 | **Proyek 1:** CLI to-do, **Proyek 2:** inventori JSON, **Proyek 3:** REST API buku, **Proyek 4:** worker pool |

Peta materi lengkap juga ada di `index.html` (buka dengan browser) dan di
`_RENCANA_MATERI.md` di akar repo.

## Peta Materi

### 01 - Dasar

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 01 | `01_hello_world.java` | Hello World | `class`, `main`, `System.out`, komentar, escape |
| 02 | `02_tooling_jdk.java` | JDK, javac & tooling | JVM, bytecode, classpath, `jar`, pesan compiler |
| 03 | `03_variabel_tipe_data.java` | Variabel & tipe data | Primitif, referensi, `var`, `final`, konversi, autoboxing |
| 04 | `04_operator.java` | Operator | Aritmetika, perbandingan, logika, bitwise, ternary |
| 05 | `05_input_output.java` | Input & output | `print`/`println`/`printf`, format, parsing, argumen CLI |
| 06 | `06_percabangan.java` | Percabangan | `if/else`, switch expression, `->`, `yield` |
| 07 | `07_perulangan.java` | Perulangan | `for`, `while`, `do-while`, for-each, label |
| 08 | `08_array.java` | Array | Array 1D/2D, `Arrays`, copy, sort, binary search |
| 09 | `09_metode.java` | Method | Parameter, return, overload, varargs, rekursi |
| 10 | `10_string.java` | String & StringBuilder | Immutability, `equals`, split, join, format |

### 02 - OOP & Struktur Data

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 11 | `11_kelas_objek.java` | Kelas & objek | Field, constructor, `this`, enkapsulasi, `toString` |
| 12 | `12_pewarisan.java` | Pewarisan | `extends`, `super`, `@Override`, constructor chain |
| 13 | `13_abstrak_interface.java` | Abstract & interface | Abstract method, default/static method, `final` |
| 14 | `14_polimorfisme.java` | Polimorfisme | Upcasting, dynamic dispatch, `instanceof` pattern |
| 15 | `15_enum_record.java` | Enum & record | Enum berdata, switch enum, `record` |
| 16 | `16_koleksi_list_set.java` | List & Set | `ArrayList`, `LinkedHashSet`, `TreeSet`, iterator |
| 17 | `17_map.java` | Map | `HashMap`, `TreeMap`, `entrySet`, `computeIfAbsent` |
| 18 | `18_exception.java` | Exception | Checked/unchecked, `try/catch/finally`, try-with-resources |

### 03 - Lanjutan

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 19 | `19_generics.java` | Generics | Generic class/method, bound, wildcard, erasure |
| 20 | `20_lambda.java` | Lambda | Functional interface, lambda, method reference |
| 21 | `21_stream_api.java` | Stream API | Pipeline, filter/map, reduce, collect, groupingBy |
| 22 | `22_file_io.java` | File I/O | `Path`, `Files`, buffered reader/writer, cleanup |
| 23 | `23_json_manual.java` | JSON manual | Serializer & parser rekursif tanpa library |
| 24 | `24_regex.java` | Regex | `Pattern`, `Matcher`, group, replace, split |
| 25 | `25_kalender_waktu.java` | Kalender & waktu | `LocalDate`, `Duration`, `DateTimeFormatter` |
| 26 | `26_thread.java` | Thread | `Thread`, `Runnable`, `join`, `synchronized`, atomic |
| 27 | `27_konkurensi.java` | Konkurensi | `ExecutorService`, `Future`, `CountDownLatch` |
| 28 | `28_pengujian.java` | Pengujian | Harness assert mandiri tanpa JUnit |
| 29 | `29_sorting_searching.java` | Sorting & searching | `Comparator`, multi-kriteria, `binarySearch` |
| 30 | `30_http_dasar.java` | HTTP dasar | `HttpServer`, routing, `HttpClient`, port sementara |
| 31 | `31_optional_collector.java` | Optional & collector | `Optional`, `flatMap`, collector lanjutan |
| 32 | `32_modul_package.java` | Modul & package | `package`, akses, inner class, `jar` |

### 04 - Proyek

| No | File | Proyek | Yang dilatih |
|----|------|--------|--------------|
| 33 | `33_proyek_cli_todo.java` | CLI To-Do List | Argumen CLI, CRUD, persistensi JSON |
| 34 | `34_proyek_inventori.java` | Sistem Inventori | `TreeMap`, validasi stok, laporan, JSON |
| 35 | `35_proyek_rest_api.java` | REST API Buku | `HttpServer`, CRUD, status code, validasi |
| 36 | `36_proyek_worker_pool.java` | Worker Pool | `ExecutorService`, `Future`, hasil deterministik |

## Cara Menjalankan

Materi Java adalah file mandiri. Kompilasi lalu jalankan dari folder `Java/`:

```powershell
cd "B:\Data\Latihan Koding\Java"
javac -encoding UTF-8 -d out 01_dasar/01_hello_world.java
java -cp out HelloWorld
```

Di Linux/macOS perintahnya sama, tanpa `.exe`:

```bash
cd Java
javac -encoding UTF-8 -d out 01_dasar/01_hello_world.java
java -cp out HelloWorld
```

Ganti path file dan nama class sesuai materi. Beberapa catatan:

- **Nama class != nama file.** Karena file diawali nomor, Java melarang
  `public class` (nama public class harus sama persis dengan nama file).
  Setiap materi memakai class **package-private** bernama PascalCase dengan
  `public static void main`. Itu sah dan tetap bisa dijalankan dengan
  `java -cp out <NamaClass>`.
- Selalu pakai `-encoding UTF-8` supaya komentar dan string Bahasa Indonesia
  terbaca benar di Windows.
- Folder `out` hanya untuk hasil kompilasi. Hapus ketika selesai agar tidak
  meninggalkan `.class` di repo.
- **Proyek 33 & 34** tanpa argumen menjalankan mode demo dengan folder
  sementara yang dibersihkan sendiri. Mode CLI contoh:

  ```powershell
  javac -encoding UTF-8 -d out 04_proyek/33_proyek_cli_todo.java
  java -cp out ProyekCliTodo tambah "Belajar Java"
  java -cp out ProyekCliTodo daftar
  ```

- **Proyek 35** tanpa argumen menjalankan demo lokal di port sementara.
  Untuk server sungguhan:

  ```powershell
  java -cp out ProyekRestApi --port 8080
  ```

- **Proyek 36** menerima argumen:

  ```powershell
  java -cp out ProyekWorkerPool --workers 4 --jobs 12
  ```

Cek Java terpasang:

```powershell
javac -version
java -version
```

Kurikulum ini memakai fitur stabil Java 21, termasuk `var`, switch expression,
`record`, pattern matching untuk `instanceof`, dan text block Versi lebih baru
tetap bisa dipakai.

## Alat Bantu yang Dipakai

| Alat | Kegunaan |
|------|----------|
| `javac` | Compiler Java; cukup untuk semua materi file tunggal |
| `javac -encoding UTF-8 -d out <file>.java` | Mengompilasi satu file materi |
| `java -cp out <NamaClass>` | Menjalankan hasil kompilasi |
| `jar` | Mengemas banyak `.class` (materi 32) |
| `javap` | Membongkar bytecode untuk belajar (materi 02) |
| VS Code + Extension Pack for Java | Highlight, autocomplete, diagnosa |

## Konvensi Setiap File

1. **Banner komentar** di atas: topik, prasyarat, estimasi, peta bagian, cara
   menjalankan, dan catatan.
2. **BAGIAN 1..N**: satu konsep per bagian, dijelaskan sebelum kode.
3. **Demo berjalan**: setiap file program utuh dengan `main` yang langsung
   bisa dikompilasi dengan `javac`.
4. **Output berlabel** supaya mudah dicocokkan dengan kode.
5. **Kotak catatan** di komentar untuk hal yang sering salah.
6. **Blok LATIHAN** di akhir file: tugas bertingkat, tanpa jawaban.
7. File mandiri: satu file = satu program, standard library saja.
8. Teks Bahasa Indonesia; nama fungsi/variabel/tipe tetap bahasa Inggris.
9. Indentasi 4 spasi, gaya Java standar.

## Cara Belajar yang Disarankan

1. Jalankan file **tanpa mengubah apa pun**, lalu cocokkan output dengan kode.
2. Baca banner dan komentar tiap bagian sambil mencoba mengubah satu nilai.
3. Sengaja buat error: hapus `;` lupa `}`, pakai `==` pada String, lupa `break`
   di switch. Baca pesan compiler Java — pesannya sangat informatif.
4. Kerjakan `LATIHAN`. Simpan jawaban di folder baru, jangan menimpa materi.
5. Sebelum lanjut, pastikan bisa menjelaskan **kenapa** kode ditulis begitu.
6. Setelah section 03, kerjakan 4 proyek di section 04.

Urutan cepat sesuai tujuan:

- **Ingin cepat bisa dasar Java:** 01 → 03 → 04 → 06 → 07 → 08 → 09 → 11
- **Ingin paham OOP:** 11 → 12 → 13 → 14 → 15
- **Ingin siap backend/CLI:** 16-18, 22, 23, 30, lalu 33, 35
- **Ingin paham konkurensi:** 26 → 27 → 36
- **Ingin kode rapi & teruji:** 19, 20, 21, 28, 29

## Progress

Centang setelah materi dibaca, dijalankan, dan latihannya dikerjakan.

- [ ] `01_dasar` (10 materi)
- [ ] `02_oop` (8 materi)
- [ ] `03_lanjutan` (14 materi)
- [ ] `04_proyek` (4 proyek)
- [ ] Semua file terkompilasi dan berjalan tanpa error

## Catatan

- **Tanpa dependency eksternal.** Semua materi memakai standard library Java,
  jadi 100% offline dan tidak perlu `mvn install` atau `gradle build`.
- **Output deterministik.** Iterasi `HashMap`/`HashSet` diurutkan sebelum
  ditampilkan; data acak memakai seed; thread di-join lalu hasilnya diurutkan.
- Demo yang menulis data memakai folder sementara dan membersihkannya sendiri.
- **Materi 30 & 35** membuka server lokal di `127.0.0.1` dengan port sementara
  (`0`) untuk pengujian, lalu menutupnya sebelum program selesai.
- Materi ditulis untuk kejelasan belajar. Untuk proyek nyata, pertimbangkan
  build tool (Maven/Gradle), framework, logging, konfigurasi, dan pengujian
  yang lebih lengkap.
