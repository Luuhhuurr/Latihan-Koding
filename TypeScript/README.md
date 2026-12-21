# Belajar & Latihan TypeScript

Kurikulum **TypeScript dari nol** dengan fokus pada *type system*: dari anotasi
tipe pertama sampai generic, mapped/conditional type, async bertipe, dan 4
proyek utuh. Setiap file `.ts` berisi penjelasan di komentar, demo yang bisa
langsung dijalankan, dan latihan di akhir.

Total: **32 materi inti** + **4 proyek** (36 file).

> Kurikulum ini memakai **Node 24+** yang bisa menjalankan file `.ts` langsung
> lewat *type stripping* (anotasi tipe dibuang saat runtime). Jadi **tidak perlu
> `tsc`, `npm install`, atau dependency apa pun** untuk menjalankan demo.
> `tsc` tetap dibahas sebagai alat *pengecek tipe* opsional di materi 02.

## Kenapa TypeScript?

JavaScript fleksibel, tetapi tidak tahu bahwa `user.nama` seharusnya `string`.
TypeScript menambahkan **tipe statis** yang hanya ada saat penulisan kode:
mencegah salah ketik, memberi autocomplete, dan membuat refactor lebih aman.
Semua tipe itu **hilang** saat dijalankan, sehingga hasilnya tetap JavaScript
biasa.

## Struktur

| Folder | Materi | Fokus |
|--------|--------|-------|
| `01_dasar` | 01-10 | Hello TS, tooling, tipe primitif, objek/interface, array/tuple, union/literal, fungsi, narrowing, generics, utility type dasar |
| `02_struktur` | 11-18 | Class bertipe, pewarisan, abstract/interface, generic class, assertion & `satisfies`, mapped type, conditional type, utility lanjutan |
| `03_lanjutan` | 19-32 | Async bertipe, error, JSON validated, modul `node:*`, deklarasi tipe, `keyof`, template literal type, immutability, DOM types, testing, `import type`, branded type, tsconfig, pustaka bertipe |
| `04_proyek` | 33-36 | CLI to-do, inventori, REST API buku, task queue |

## Peta Materi

### 01 - Dasar

| No | File | Topik |
|----|------|-------|
| 01 | `01_hello_typescript.ts` | TS = JS + tipe, anotasi, inference, batasan type stripping |
| 02 | `02_tooling_node_ts.ts` | Node 24 type stripping, `tsc`, `tsconfig.json` |
| 03 | `03_tipe_primitif.ts` | `string`, `number`, `boolean`, `null`, `undefined`, inference |
| 04 | `04_objek_interface.ts` | `type` vs `interface`, optional, `readonly`, index signature |
| 05 | `05_array_tuple.ts` | Array typed, `readonly`, tuple, spread |
| 06 | `06_union_literal.ts` | Union, literal type, discriminated union |
| 07 | `07_fungsi_typed.ts` | Parameter & return type, optional/default/rest, overload |
| 08 | `08_narrowing_guard.ts` | `typeof`, `instanceof`, `in`, truthy, type guard |
| 09 | `09_generics_dasar.ts` | Generic function/type/interface, constraint |
| 10 | `10_utility_dasar.ts` | `Partial`, `Required`, `Readonly`, `Pick`, `Omit`, `Record` |

### 02 - Struktur

| No | File | Topik |
|----|------|-------|
| 11 | `11_class_typed.ts` | Field/method bertipe, akses modifier, `readonly` |
| 12 | `12_pewarisan.ts` | `extends`, `super`, `override` |
| 13 | `13_abstract_interface.ts` | Abstract class vs interface, `implements` |
| 14 | `14_generic_class.ts` | Generic class, constraint, default type parameter |
| 15 | `15_assertion_satisfies.ts` | `as`, `<T>`, `satisfies`, bahaya double assertion |
| 16 | `16_mapped_types.ts` | Mapped type, `-?`, `+readonly`, key remapping |
| 17 | `17_conditional_types.ts` | Conditional type, `infer`, distributif |
| 18 | `18_utility_lanjutan.ts` | `Exclude`, `Extract`, `NonNullable`, `Awaited`, `Parameters`, `ReturnType` |

### 03 - Lanjutan

| No | File | Topik |
|----|------|-------|
| 19 | `19_async_typed.ts` | `Promise<T>`, `async/await`, `Promise.all` bertipe |
| 20 | `20_error_typed.ts` | `unknown`, narrowing error, subclass `Error` |
| 21 | `21_json_typed.ts` | `JSON.parse` menghasilkan `any`, validasi + type guard |
| 22 | `22_modul_bawaan.ts` | `import` dari `node:*`, ESM, `import type` |
| 23 | `23_deklarasi_tipe.ts` | Deklarasi `type`/`interface`, `.d.ts`, ambient declaration |
| 24 | `24_keyof_indexed.ts` | `keyof`, indexed access, `typeof`, generic key aman |
| 25 | `25_template_literal.ts` | Template literal type, inferensi pola |
| 26 | `26_immutability.ts` | `readonly`, `ReadonlyArray`, `as const`, deep readonly |
| 27 | `27_dom_types.ts` | DOM typing dengan deklarasi tiruan (tetap jalan di Node) |
| 28 | `28_testing_typed.ts` | `node:test` + `assert`, test bertipe |
| 29 | `29_type_only_import.ts` | `import type`, runtime vs compile-time |
| 30 | `30_branded_types.ts` | Nominal typing via brand, validasi ID/email |
| 31 | `31_tsconfig_modul.ts` | `tsconfig.json`, module resolution, struktur proyek |
| 32 | `32_pustaka_tiped.ts` | Mini utility library generik (map/filter/groupBy) |

### 04 - Proyek

| No | File | Proyek |
|----|------|--------|
| 33 | `33_proyek_cli_todo.ts` | CLI to-do + JSON |
| 34 | `34_proyek_inventori.ts` | Inventori + laporan + JSON |
| 35 | `35_proyek_rest_api.ts` | REST API buku (`node:http`) |
| 36 | `36_proyek_task_queue.ts` | Task queue + concurrency bertipe |

## Cara Menjalankan

Dari folder `TypeScript/`:

```powershell
cd "B:\Data\Latihan Koding\TypeScript"
node 01_dasar/01_hello_typescript.ts
```

Di Linux/macOS sama saja:

```bash
cd TypeScript
node 01_dasar/01_hello_typescript.ts
```

Ganti path dan nama file sesuai materi. Cek versi Node dengan `node --version`
(harus 24 atau lebih baru kalau ingin type stripping).

Beberapa catatan penting:

- **Hanya sintaks erasable.** Boleh: `type`, `interface`, anotasi, `as`,
  `satisfies`, generic, `import type`. Tidak boleh: `enum`, `namespace`,
  parameter property (`constructor(public x: T)`), dan decorator. Fitur itu
  butuh kode runtime dari compiler, jadi gagal kalau dijalankan langsung.
- **`tsc` opsional.** Untuk memeriksa tipe tanpa mengubah kode:
  `npx -y typescript tsc --noEmit --target es2022 --module nodenext file.ts`.
  Ini butuh unduhan sekali, tapi **tidak dipakai** oleh materi mana pun.
- Proyek 33, 34, dan 36 tanpa argumen menjalankan demo mandiri di folder
  sementara yang dibersihkan sendiri. Contoh mode CLI:

  ```powershell
  node 04_proyek/33_proyek_cli_todo.ts tambah "Belajar TypeScript"
  node 04_proyek/33_proyek_cli_todo.ts daftar
  ```

- Proyek 35 memakai `node:http` di `127.0.0.1` port `0` untuk demo, lalu
  menutup server sebelum selesai.

## Konvensi Setiap File

1. Banner komentar: MATERI, PRASYARAT, ESTIMASI, FILE, PETA BAGIAN, CARA
   MENJALANKAN, CATATAN.
2. Bagian bernomor dengan penjelasan Bahasa Indonesia sebelum kode.
3. Demo berjalan dengan output berlabel `=== n. Judul ===` dan deterministik.
4. Folder sementara dipakai untuk berkas, lalu dibersihkan di `finally`.
5. Blok `LATIHAN`: 5 tugas (2 Mudah, 2 Sedang, 1 Tantangan), tanpa jawaban.
6. Indentasi 4 spasi, identifier tetap bahasa Inggris.

## Cara Belajar

1. Jalankan file apa adanya, cocokkan output dengan kode.
2. Ubah satu nilai/tipe, lihat apa yang berubah.
3. Sengaja buat error tipe, lalu perbaiki (pahami pesannya).
4. Kerjakan LATIHAN di folder baru, jangan menimpa materi.
5. Setelah 18, kerjakan proyek 33-36.

Urutan cepat: **dasar** 01-10 → **OOP** 11-14 → **type lanjutan** 15-18 →
**backend** 19-23, 30, 35 → **konkurensi** 19, 36.

## Progress

- [ ] `01_dasar` (10 materi)
- [ ] `02_struktur` (8 materi)
- [ ] `03_lanjutan` (14 materi)
- [ ] `04_proyek` (4 proyek)
- [ ] Semua file berjalan tanpa error

## Catatan

- 100% offline, tanpa `npm install`.
- Tidak ada file `.js`, `.d.ts`, atau database yang tertinggal di repo.
- Materi 28 memakai reporter `dot` agar laporan test tidak memuat durasi yang
  berubah-ubah.
- File `.ts` juga bisa dibuka di browser untuk membaca penjelasannya.
