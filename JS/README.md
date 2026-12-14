# Belajar & Latihan JavaScript

Folder ini adalah kurikulum belajar **JavaScript dari nol sampai bisa membuat
web yang interaktif**. Disusun sebagai file materi mandiri: setiap file adalah
halaman HTML utuh berisi penjelasan, demo yang **benar-benar bisa diklik atau
diisi pembaca**, kode yang bisa disalin, dan latihan di bagian akhir.

Total: **20 materi** dalam 2 section, plus **4 proyek** (to-do, kalkulator,
kuis, galeri).

> JavaScript adalah **bahasa pemrograman**. HTML menentukan isi, CSS
> menentukan tampilan, JavaScript menentukan **perilaku**: apa yang terjadi
> saat pengguna mengklik, mengisi form, atau menggulir halaman.

## Struktur

| Folder | Materi | Fokus |
|--------|--------|-------|
| `01_dasar` | 01-10 | Menjalankan JS, variabel, tipe data, percabangan, perulangan, fungsi, array, objek, string, scope & closure |
| `02_dom` | 11-20 | DOM, event, manipulasi DOM, form & validasi, error handling, async/fetch, storage, OOP class, ES module, prototype |
| `03_proyek` | 21-24 | **Proyek 1:** to-do, **Proyek 2:** kalkulator, **Proyek 3:** kuis, **Proyek 4:** galeri foto |

Peta materi lengkap ada di bawah dan di `index.html` (buka dengan browser).

## Peta Materi

### 01 - Dasar

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 01 | `01_hello_javascript.html` | Hello JavaScript | Menjalankan JS, console, statement, komentar |
| 02 | `02_variabel.html` | Variabel | `var`/`let`/`const`, scope, hoisting |
| 03 | `03_tipe_data.html` | Tipe data | `typeof`, konversi, operator, `===` vs `==` |
| 04 | `04_percabangan.html` | Percabangan | `if/else`, `switch`, operator ternary |
| 05 | `05_perulangan.html` | Perulangan | `for`, `while`, `for...of`, `for...in` |
| 06 | `06_fungsi.html` | Fungsi | Parameter, return, default parameter, arrow function |
| 07 | `07_array.html` | Array | Mutasi, `map`, `filter`, `reduce`, `find`, `sort` |
| 08 | `08_objek.html` | Objek | Property, method, destructuring, spread, optional chaining |
| 09 | `09_string.html` | String | Template literal, method, `split`/`join`, regex dasar |
| 10 | `10_scope_closure.html` | Scope & closure | Block scope, closure, IIFE, state privat |

### 02 - DOM & Browser

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 11 | `11_mengenal_dom.html` | Mengenal DOM | Node, document, querySelector, elemen vs node |
| 12 | `12_event.html` | Event | `addEventListener`, event object, event delegation |
| 13 | `13_manipulasi_dom.html` | Manipulasi DOM | `createElement`, append, remove, classList, dataset |
| 14 | `14_form_validasi.html` | Form & validasi | Membaca nilai, validasi, pesan error |
| 15 | `15_error_handling.html` | Error handling | try/catch/finally, throw, pesan ramah |
| 16 | `16_async_fetch.html` | Async & fetch | Promise, async/await, fetch, state loading/error |
| 17 | `17_storage.html` | Storage | localStorage, sessionStorage, cookie, JSON |
| 18 | `18_oop_class.html` | OOP class | Class, constructor, method, static, inheritance |
| 19 | `19_module.html` | ES module | import/export, modul terpisah, butuh server lokal |
| 20 | `20_prototype.html` | Prototype & this | Prototype chain, `this`, `bind`, class lebih aman |

### 03 - Proyek

| No | File | Proyek | Yang dilatih |
|----|------|--------|--------------|
| 21 | `21_proyek_todo.html` | To-Do List | State array, render, event delegation, localStorage |
| 22 | `22_proyek_kalkulator.html` | Kalkulator | Keypad, operator precedence, riwayat |
| 23 | `23_proyek_kuis.html` | Aplikasi kuis | Soal pilihan ganda, skor, progress bar, review |
| 24 | `24_proyek_galeri.html` | Galeri foto | Grid kartu, filter, pencarian, lightbox |

## Cara Membuka Materi

### Cara paling cepat
Buka `index.html` di browser (klik dua kali), lalu pilih materi.

Atau lewat PowerShell:

```powershell
Start-Process .\index.html
```

### Server lokal (dibutuhkan untuk materi 19)

Materi **19 (ES Module)** tidak bisa dibuka lewat `file://` karena browser
memblokir module dari `file://` demi keamanan. Jalankan server lokal:

```powershell
cd "B:\Data\Latihan Koding\JS"
python -m http.server 8000
```

Lalu buka `http://localhost:8000/`.

Materi lain **boleh** dibuka langsung tanpa server, tapi server lokal tetap
disarankan: alamat di address bar jadi `http://localhost` seperti kondisi nyata.

## Alat Bantu yang Dipakai

| Alat | Kegunaan |
|------|----------|
| Browser (Chrome/Edge/Firefox) | Menjalankan demo, membuka DevTools |
| DevTools -> Console (`F12`) | Melihat output `console.log` dan pesan error |
| VS Code + Live Server | Editor + preview otomatis |
| Node.js (opsional) | Menjalankan file `.js` terpisah di terminal |

## Konvensi Setiap File

1. **Komentar banner** di atas file: nomor, topik, prasyarat, dan peta bagian.
2. **Bagian 1..N**: satu konsep per bagian, dijelaskan sebelum demo.
3. **Demo live** di kotak bergaris putus-putus: itulah hasil render asli.
4. **Blok kode** ditampilkan terpisah agar tag-nya terlihat (di-escape).
5. **Kotak catatan/peringatan** untuk hal yang sering salah.
6. **Blok LATIHAN** di akhir: tugas bertingkat, tanpa jawaban.
7. Satu file = satu halaman utuh yang bisa dibuka sendiri.
8. Halaman materi memakai `../assets/materi.css`; proyek punya `<style>` sendiri.
9. Teks memakai Bahasa Indonesia; nama fungsi dan method tetap bahasa Inggris.

## Cara Belajar yang Disarankan

1. Buka materi, baca banner dan tujuan.
2. **Klik demo-nya.** Lihat apa yang terjadi sebelum membaca kodenya.
3. Buka DevTools -> **Console** untuk melihat output `console.log`.
4. Ubah satu baris kode, simpan, muat ulang (Live Server otomatis refresh).
5. Sengaja buat kesalahan: salah nama variabel, lupa `const`, salah kurung.
   Baca pesan error di Console — itu bagian dari belajar.
6. Kerjakan `LATIHAN`. Simpan jawaban di file baru, jangan menimpa materi.
7. Sebelum lanjut, pastikan bisa menjelaskan **kenapa** kode itu ditulis
   begitu, bukan hanya hafal sintaksnya.

Urutan cepat sesuai tujuan:

- **Ingin cepat bisa bikin website interaktif:** 01 -> 07 -> 11 -> 13 -> 21
- **Ingin paham JavaScript dengan benar:** selesaikan 01-10 dengan teliti
- **Ingin siap kerja sebagai frontend:** 01-20, lalu 21-24, lalu PHP

## Progress

Centang setelah materi dibuka, demnya dicoba, dan latihannya dikerjakan.

- [ ] `01_dasar` (10 materi)
- [ ] `02_dom` (10 materi)
- [ ] `03_proyek` (4 proyek)
- [ ] Semua aplikasi proyek jalan tanpa error di Console
- [ ] `node --check` tidak menemukan error di file JS yang kamu tulis

## Catatan

- **Tanpa framework.** Semua materi memakai JavaScript murni. Library
  (React, jQuery, dan sejenisnya)learned setelah kurikulum ini.
- **Materi 16** memakai `fetch` ke API publik dengan **fallback lokal**, jadi
  tetap bisa dicoba tanpa internet.
- **Materi 19** wajib lewat server lokal.
- Materi ditulis untuk kejelasan belajar. Untuk proyek nyata, tambahkan
  pengujian di beberapa browser, aksesibilitas, dan code review.
