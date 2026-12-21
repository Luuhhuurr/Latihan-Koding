# Belajar & Latihan Python

Folder ini adalah kurikulum belajar **Python dari nol sampai bisa membuat CLI,
REST API, pengujian otomatis, dan program konkuren**. Disusun sebagai file
materi mandiri: setiap file `.py` berisi penjelasan di komentar, kode demo yang
bisa langsung dijalankan, dan latihan di bagian akhir.

Total: **32 materi inti** dalam 3 section, plus **4 proyek** (CLI to-do,
inventori JSON, REST API, dan aplikasi kuis).

> Python adalah bahasa **interpreted** yang sintaksnya ringkas dan mudah
> dibaca. Kode dijalankan baris demi baris oleh interpreter, jadi tidak perlu
> compile manual. Kurikulum ini memakai Python 3.10+ dan **standard library**
> saja — tidak perlu `pip install` apa pun.

## Struktur

| Folder | Materi | Fokus |
|--------|--------|-------|
| `01_dasar` | 01-10 | Hello world, tooling, variabel & tipe data, operator, string, I/O, percabangan, perulangan, fungsi, list & tuple |
| `02_struktur_data` | 11-18 | Komprehension, list lanjutan, dictionary, tuple & set, file I/O, error handling, modul & paket, OOP dasar |
| `03_lanjutan` | 19-32 | OOP lanjutan, dataclass, context manager, generator, decorator, fungsi lanjutan, JSON, datetime, regex, testing, threading, asyncio, SQLite, HTTP |
| `04_proyek` | 33-36 | **Proyek 1:** CLI to-do, **Proyek 2:** inventori JSON, **Proyek 3:** REST API, **Proyek 4:** aplikasi kuis |

Peta materi lengkap ada di bawah dan di `index.html` (buka dengan browser).

## Peta Materi

### 01 - Dasar

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 01 | `01_hello_world.py` | Hello World | `print()`, komentar, f-string, escape sequence, fungsi pertama |
| 02 | `02_python_tooling.py` | Python & tooling | `python`, `pip`, `venv`, REPL, `.py` vs `.pyc`, PEP 8 |
| 03 | `03_variabel_tipe_data.py` | Variabel & tipe data | `int`, `float`, `str`, `bool`, `None`, `type()`, konversi, mutable vs immutable |
| 04 | `04_operator.py` | Operator | Aritmetika, prioritas, augmented assignment, logika, `is` vs `==`, `in` |
| 05 | `05_string.py` | String | Escape, raw string, slicing, f-string, method string, Unicode |
| 06 | `06_input_output.py` | Input & output | `print(sep, end)`, `input()` aman untuk mode non-interaktif, format output |
| 07 | `07_percabangan.py` | Percabangan | `if/elif/else`, ternary, truthiness, short-circuit, `match` |
| 08 | `08_perulangan.py` | Perulangan | `for`, `while`, `range()`, `break`/`continue`, `else`, `enumerate`, `zip` |
| 09 | `09_fungsi.py` | Fungsi | `def`, parameter, `*args`/`**kwargs`, rekursi, docstring, type hint |
| 10 | `10_list_tuple.py` | List & tuple | Indexing, slicing, method list, unpacking, nested, aliasing vs copy |

### 02 - Struktur Data

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 11 | `11_komprehension.py` | Komprehension | List/dict/set comprehension, generator expression, bersyarat |
| 12 | `12_list_lanjutan.py` | List lanjutan | Slicing step, `copy`/`deepcopy`, `sort(key=)`, `sorted`, list bersarang |
| 13 | `13_dictionary_lanjutan.py` | Dictionary lanjutan | `get`, `setdefault`, `update`, operator `|`, defaultdict, Counter |
| 14 | `14_tuple_set.py` | Tuple & set | `namedtuple`, unpacking `*`, operasi himpunan, `frozenset`, iterasi terurut |
| 15 | `15_file_io.py` | File I/O | `pathlib`, `open()`, `with`, UTF-8, CSV, `tempfile` |
| 16 | `16_error_handling.py` | Error handling | `try/except/else/finally`, `raise`, custom exception, chaining |
| 17 | `17_modul_paket.py` | Modul & paket | `import`, `__name__`, stdlib, package, `venv`, `pip` |
| 18 | `18_oop_dasar.py` | OOP dasar | Class, `__init__`, `self`, atribut, `__str__`/`__repr__`, komposisi |

### 03 - Lanjutan

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 19 | `19_oop_lanjutan.py` | OOP lanjutan | Inheritance, `super()`, override, property, classmethod, ABC, MRO |
| 20 | `20_dataclass.py` | Dataclass | `@dataclass`, `field(default_factory)`, `asdict`, frozen, slots |
| 21 | `21_kontext_manager.py` | Context manager | `__enter__`/`__exit__`, `@contextmanager`, `closing` |
| 22 | `22_generator_iterator.py` | Generator & iterator | `iter`/`next`, `yield`, `yield from`, generator expression, `itertools` |
| 23 | `23_decorator.py` | Decorator | First-class function, closure, `functools.wraps`, decorator factory |
| 24 | `24_fungsi_lanjutan.py` | Fungsi lanjutan | `lambda`, `map/filter/reduce`, `partial`, jebakan closure, type hint |
| 25 | `25_json.py` | JSON | `dumps`/`loads`, `dump`/`load`, indent, `sort_keys`, `ensure_ascii` |
| 26 | `26_datetime.py` | Date & time | `date`, `datetime`, `timedelta`, timezone, `strftime`/`strptime` |
| 27 | `27_regex.py` | Regex | `re.compile`, `match/search/findall`, group, `sub`, `split`, flag |
| 28 | `28_pengujian.py` | Pengujian | `unittest`, `assertRaises`, `subTest`, table-driven test |
| 29 | `29_threading.py` | Threading | Thread, GIL, race condition, `Lock`, `ThreadPoolExecutor`, `Queue` |
| 30 | `30_asyncio.py` | Asyncio | `async/await`, `asyncio.run`, `gather`, `create_task` |
| 31 | `31_sqlite.py` | SQLite | Database `:memory:`, parameterized query, CRUD, `with conn` |
| 32 | `32_http_dasar.py` | HTTP dasar | `urllib`, `http.server`, JSON API lokal, GET/POST |

### 04 - Proyek

| No | File | Proyek | Yang dilatih |
|----|------|--------|--------------|
| 33 | `33_proyek_cli_todo.py` | CLI To-Do List | `argparse`, persistensi JSON, CRUD, mode demo |
| 34 | `34_proyek_inventori.py` | Sistem Inventori | Dataclass, validasi, laporan, sorting, JSON |
| 35 | `35_proyek_rest_api.py` | REST API Buku | `http.server`, CRUD, status code, validasi, request lokal |
| 36 | `36_proyek_kuis.py` | Aplikasi Kuis | Soal JSON, `random.Random(seed)`, skor, pembahasan |

## Cara Menjalankan

Semua materi dijalankan dari folder `Python/`:

```powershell
cd "B:\Data\Latihan Koding\Python"
python 01_dasar/01_hello_world.py
```

Ganti path file untuk materi lain. Beberapa catatan:

- **Proyek 33-36** dijalankan tanpa argumen untuk **mode demo** yang selesai
  otomatis dan memakai `tempfile`, sehingga tidak meninggalkan file di repo.
  Proyek 33 & 34 juga punya mode CLI sungguhan lewat `argparse`, proyek 35 punya
  mode server sungguhan, dan proyek 36 punya mode `--interactive`.
- **Materi 28** bisa dijalankan langsung (`python 03_lanjutan/28_pengujian.py`)
  atau lewat `python -m unittest 03_lanjutan/28_pengujian.py`.
- **Materi 32** menyalakan server lokal di port 0 dan mematikannya sendiri di
  akhir demo, jadi tidak membuka port permanen.

Cek Python terpasang:

```powershell
python --version
```

Kurikulum ini ditulis untuk **Python 3.10+** (memakai `match`, `X | Y`,
`dataclass(slots=True)`, dan `|` untuk menggabungkan dict). Versi lebih baru
tetap bisa dipakai.

## Alat Bantu yang Dipakai

| Alat | Kegunaan |
|------|----------|
| Interpreter `python` | Menjalankan file materi |
| `python -m py_compile <file>.py` | Cek sintaks tanpa menjalankan program |
| `python -m unittest` | Menjalankan unit test |
| `python -m venv .venv` | Lingkungan virtual (materi 02 & 17) |
| `pip` | Mengelola paket eksternal (dijelaskan, tapi tidak dipakai) |
| VS Code + ekstensi Python | Highlight, autocomplete, dan runner |

## Konvensi Setiap File

1. **Banner komentar** di 25 baris pertama: topik, prasyarat, estimasi, peta
   bagian, cara menjalankan, dan catatan.
2. **BAGIAN 1..N**: satu konsep per bagian, dijelaskan sebelum kode.
3. **Demo berjalan**: setiap file adalah program utuh yang langsung bisa
   dijalankan dengan `python`.
4. **Output berlabel** supaya mudah dicocokkan dengan kode.
5. **Kotak catatan** di komentar untuk hal yang sering salah.
6. **Blok LATIHAN** di akhir file: tugas bertingkat, tanpa jawaban.
7. File mandiri: satu file = satu program, standard library saja.
8. Teks Bahasa Indonesia; nama fungsi/variabel tetap bahasa Inggris.
9. Format PEP 8 (indentasi 4 spasi).

## Cara Belajar yang Disarankan

1. Jalankan file **tanpa mengubah apa pun**, lalu cocokkan output dengan kode.
2. Baca banner dan komentar tiap bagian sambil mengubah satu nilai.
3. Sengaja buat error: salah indentasi, lupa tanda kurung, salah tipe. Bacalah
   pesan error Python — itu keterampilan tersendiri.
4. Kerjakan `LATIHAN`. Simpan jawaban di folder baru, jangan menimpa materi.
5. Sebelum lanjut, pastikan bisa menjelaskan **kenapa** kode ditulis begitu.
6. Setelah section 03, kerjakan 4 proyek di section 04.

Urutan cepat sesuai tujuan:

- **Ingin cepat bisa dasar Python:** 01 → 03 → 04 → 07 → 08 → 09 → 10 → 11
- **Ingin siap backend:** 15-18, 25, 31, 32, lalu 35
- **Ingin paham data & otomasi:** 11 → 12 → 13 → 15 → 22 → 27
- **Ingin paham konkurensi & async:** 29 → 30 → 36
- **Ingin kode rapi & teruji:** 16, 17, 20, 23, 24, 28

## Progress

Centang setelah materi dibaca, dijalankan, dan latihannya dikerjakan.

- [ ] `01_dasar` (10 materi)
- [ ] `02_struktur_data` (8 materi)
- [ ] `03_lanjutan` (14 materi)
- [ ] `04_proyek` (4 proyek)
- [ ] Semua file berjalan tanpa error
- [ ] `python -m unittest 03_lanjutan/28_pengujian.py` lulus

## Catatan

- **Tanpa dependency eksternal.** Semua materi memakai standard library Python,
  jadi 100% offline dan tidak perlu `pip install`.
- **Output deterministik.** Tidak ada hasil yang berubah-ubah antar menjalankan:
  `random` memakai seed, `set` ditampilkan lewat `sorted()`, dan tanggal
  memakai nilai tetap di demo utama.
- **Proyek tidak meninggalkan sampah.** Mode demo memakai `tempfile` atau
  database `:memory:`, jadi folder repo tetap bersih.
- Materi ditulis untuk kejelasan belajar. Untuk proyek nyata, tambahkan
  pengujian lebih lengkap, logging terstruktur, konfigurasi, dan code review.
