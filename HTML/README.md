# Belajar & Latihan HTML

Folder ini adalah kurikulum belajar **HTML dari nol sampai siap membuat
website**, disusun sebagai file materi mandiri. Setiap file adalah halaman
HTML utuh: berisi penjelasan, demo yang **langsung dirender browser**, kode
yang bisa dibaca, dan latihan di bagian akhir.

Total: **18 materi** dalam 2 section, plus **3 proyek** bertingkat
(profil, data + form, dan website multi-halaman).

> HTML bukan bahasa pemrograman. HTML adalah **bahasa markup**: kita memberi
> *makna* pada isi (ini judul, ini paragraf, ini tombol) lalu browser
> menampilkannya. Logika/if/loop baru muncul saat belajar JavaScript.

## Struktur

| Folder | Materi | Fokus |
|--------|--------|-------|
| `01_dasar` | 01-13 | Cara kerja web, struktur dokumen, heading & paragraf, format teks, link, gambar, list, tabel, `div`/`span`, entity, audio/video, form dasar, form lanjutan |
| `02_semantik` | 14-18 | Layout semantik, metadata & SEO, aksesibilitas, iframe/embed, best practice & validasi |
| `03_proyek` | 19-21 | **Proyek 1:** halaman profil, **Proyek 2:** tabel data + form, **Proyek 3:** website multi-halaman |

Peta materi lengkap ada di bawah dan di `index.html` (buka dengan browser).

## Peta Materi

### 01 - Dasar

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 01 | `01_cara_kerja_web.html` | Cara kerja web | Client/server, request/response, anatomi URL, peran HTML/CSS/JS, DevTools |
| 02 | `02_struktur_dokumen.html` | Struktur dokumen | `DOCTYPE`, `html`, `head`, `body`, `title`, `meta`, anatomi tag, nesting, komentar |
| 03 | `03_heading_paragraf.html` | Heading & paragraf | `h1`-`h6`, hierarki judul, `p`, `br`, `hr`, whitespace |
| 04 | `04_format_teks.html` | Format teks | `strong`, `em`, `mark`, `del`/`ins`, `sub`/`sup`, `code`, `kbd`, `abbr`, `blockquote`, `time` |
| 05 | `05_link.html` | Link | `a`, `href`, path relatif/absolut, anchor `#id`, `mailto`, `tel`, `download`, `target` |
| 06 | `06_gambar.html` | Gambar | `img`, `alt`, `width`/`height`, `figure`, `picture`, `srcset`, format file, `loading` |
| 07 | `07_list.html` | List | `ul`, `ol`, `li`, list bersarang, `dl`/`dt`/`dd`, kapan memakai yang mana |
| 08 | `08_tabel.html` | Tabel | `caption`, `thead`/`tbody`/`tfoot`, `th`/`td`, `scope`, `colspan`/`rowspan` |
| 09 | `09_div_span.html` | `div` & `span` | Block vs inline, container umum, `class`/`id`, global attributes, `data-*` |
| 10 | `10_karakter_entity.html` | Entity & karakter | UTF-8, `&amp;`, `&lt;`, `&copy;`, `&nbsp;`, emoji, entity numerik |
| 11 | `11_audio_video.html` | Audio & video | `audio`, `video`, `source`, `controls`, `poster`, `track`, kebijakan autoplay |
| 12 | `12_form_dasar.html` | Form dasar | `form`, `action`/`method`, `input`, `label`, `button`, `fieldset`, GET vs POST |
| 13 | `13_form_lanjutan.html` | Form lanjutan | `select`, `textarea`, checkbox/radio, file, `datalist`, validasi HTML5, `output` |

### 02 - Semantik, metadata, aksesibilitas

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 14 | `14_semantik_layout.html` | Layout semantik | `header`, `nav`, `main`, `section`, `article`, `aside`, `footer`, landmark |
| 15 | `15_metadata_seo.html` | Metadata & SEO | `description`, `viewport`, canonical, favicon, Open Graph, JSON-LD |
| 16 | `16_aksesibilitas.html` | Aksesibilitas | Alt, label, keyboard, focus, skip link, kontras, ARIA, heading order |
| 17 | `17_iframe_embed.html` | Iframe & embed | `iframe`, `srcdoc`, `sandbox`, `loading`, YouTube/Maps, `object`/`embed` |
| 18 | `18_best_practice.html` | Best practice | Validasi, penamaan file, struktur folder, path, kode usang, checklist review |

### 03 - Proyek

| No | File | Proyek | Yang dilatih |
|----|------|--------|--------------|
| 19 | `19_proyek_profil.html` | Halaman profil | Semua dasar: struktur, teks, gambar, list, tabel, form, semantic, CSS minimal |
| 20 | `20_proyek_data_form.html` | Tabel data + form | Tabel aksesibel, filter, form validasi, ringkasan data, semantic layout |
| 21 | `21_proyek_website/index.html` | Website 3 halaman | Navigasi antar file, path relatif, CSS bersama, `aria-current`, halaman kontak |

File pendukung: `02_semantik/contoh-layout.html` adalah halaman utuh yang
dipakai sebagai contoh di materi 14 dan sebagai isi demo `iframe` di materi 17.

## Cara Membuka Materi

### Cara paling cepat

Buka `index.html` di browser (klik dua kali), lalu pilih materi.

Atau lewat PowerShell:

```powershell
Start-Process .\index.html
```

### Cara yang disarankan (VS Code)

1. Buka folder `HTML` di VS Code.
2. Install ekstensi **Live Server** (Ritwick Dey).
3. Klik kanan file materi -> **Open with Live Server**.
4. Browser otomatis refresh setiap file disimpan.

### Server lokal tanpa ekstensi

```powershell
cd "B:\Data\Latihan Koding\HTML"
python -m http.server 8000
```

Lalu buka `http://localhost:8000/`.

> Materi ini sengaja tidak memakai JavaScript, `fetch`, atau module, jadi
> membuka file langsung (`file://`) juga aman. Server lokal berguna untuk
> membiasakan diri dengan alamat `http://localhost`.

## Alat Bantu yang Dipakai

| Alat | Kegunaan |
|------|----------|
| Browser (Chrome/Edge/Firefox) | Menjalankan halaman dan membuka DevTools |
| DevTools (`F12` / `Ctrl+Shift+I`) | Melihat struktur elemen, mengubah HTML sementara, cek console & network |
| [validator.w3.org](https://validator.w3.org/) | Memeriksa apakah HTML valid |
| VS Code + Live Server | Editor + preview otomatis |
| Folder `assets/` | Gambar, audio, video, dan CSS bersama untuk demo |

## Konvensi Setiap File

1. **Komentar banner** di atas file: nomor, topik, prasyarat, dan peta bagian.
2. **Bagian 1..N**: satu konsep per bagian, dijelaskan sebelum demo.
3. **Demo live** di kotak bergaris putus-putus: itulah hasil render asli.
4. **Blok kode** ditampilkan terpisah agar tag-nya terlihat (di-escape).
5. **Kotak catatan/peringatan** untuk hal yang sering salah.
6. **Blok LATIHAN** di akhir: tugas bertingkat, tanpa jawaban.
7. Satu file = satu halaman utuh yang bisa dibuka sendiri.
8. Halaman materi memakai `../assets/materi.css`; proyek punya CSS sendiri.
9. Teks memakai Bahasa Indonesia; nama tag/atribut tetap bahasa Inggris.

## Cara Belajar yang Disarankan

1. Buka materi, baca banner dan tujuan.
2. **Lihat halaman, lalu lihat sumbernya** (`Ctrl+U`) dan cocokkan.
3. Buka DevTools -> **Elements**, klik elemen, ubah teks/atributnya
   sementara. Refresh untuk mengembalikan.
4. Ubah satu hal di file (teks, `href`, `alt`, urutan tag), simpan, amati.
5. Sengaja buat kesalahan: lupa tutup tag, salah path gambar, `href` salah.
   Baca pesan di DevTools -> Console/Network.
6. Kerjakan `LATIHAN`. Simpan jawaban di file baru, jangan menimpa materi.
7. Sebelum lanjut, pastikan bisa menjelaskan **kenapa** tag itu dipilih,
   bukan hanya hafal namanya.

Urutan cepat sesuai tujuan:

- **Ingin cepat bisa membuat halaman:** 01 -> 13 -> 19
- **Ingin halaman rapi & mudah dirawat:** 14 -> 18
- **Ingin siap bikin portofolio:** 01 -> 18 -> 19 -> 21
- **Ingin membangun aplikasi web:** selesaikan semua, lalu lanjut CSS & JavaScript

## Progress

Centang setelah materi dibuka, demonya dicoba, dan latihannya dikerjakan.

- [ ] `01_dasar` (13 materi)
- [ ] `02_semantik` (5 materi)
- [ ] `03_proyek` (3 proyek)
- [ ] Website multi-halaman bisa dibuka dari `21_proyek_website/index.html`
- [ ] Semua file lolos validator W3C (kecuali demo yang sengaja salah)

## Catatan

- **CSS bukan fokus kurikulum ini.** File `assets/materi.css` hanya untuk
  mempercantik halaman materi, dan proyek memakai CSS seperlunya agar hasilnya
  tidak polos. CSS dibahas mendalam di kurikulum terpisah.
- **Form tidak punya server.** Form demo memakai `action` yang menunjuk
  anchor di halaman itu sendiri (`#...`) supaya tidak mengirim data ke
  internet. Cara data dikirim (GET/POST) tetap dijelaskan.
- **Video/audio demo** memakai file lokal di `assets/`, jadi tetap jalan
  tanpa internet. Ukurannya kecil dan hanya contoh.
- **Tag usang** seperti `<center>`, `<font>`, `<marquee>`, dan `bgcolor`
  hanya ditampilkan sebagai peringatan, bukan untuk dipakai.
- Materi ditulis untuk kejelasan belajar. Untuk proyek nyata, tambahkan
  validasi, uji di beberapa browser, dan code review.
