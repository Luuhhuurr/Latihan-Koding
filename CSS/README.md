# Belajar & Latihan CSS

Folder ini adalah kurikulum belajar **CSS dari nol sampai bisa membuat
tampilan web yang rapi, responsif, dan enak dibaca**. Disusun sebagai file
materi mandiri: setiap file adalah halaman HTML utuh berisi penjelasan, demo
CSS yang **langsung terlihat berubah di browser**, kode yang bisa disalin, dan
latihan di bagian akhir.

Total: **20 materi** dalam 2 section, plus **3 proyek** bertingkat
(landing page, dashboard admin, katalog produk).

> CSS adalah **bahasa deskripsi tampilan**. HTML menentukan *isi* dan
> *makna*, CSS menentukan *bagaimana* itu terlihat. JavaScript (kurikulum
> terpisah) menentukan *perilaku*.

## Struktur

| Folder | Materi | Fokus |
|--------|--------|-------|
| `01_dasar` | 01-10 | Cara kerja CSS, memasang CSS, selector, cascade & spesifisitas, warna, tipografi, box model, margin/padding/border, display, position |
| `02_layout` | 11-20 | Flexbox, Grid, responsif, variabel & tema, pseudo class/element, stacking & z-index, transisi & animasi, float & clearfix, styling form, CSS yang rapi |
| `03_proyek` | 21-23 | **Proyek 1:** landing page, **Proyek 2:** dashboard admin, **Proyek 3:** katalog + filter + lightbox |

Peta materi lengkap ada di bawah dan di `index.html` (buka dengan browser).

## Peta Materi

### 01 - Dasar

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 01 | `01_cara_kerja_css.html` | Cara kerja CSS | Style sheet, cascade, hubungan HTML–CSS–browser |
| 02 | `02_memasang_css.html` | Memasang CSS | Inline, internal, eksternal; `<link>`, `<style>`, `<style>` di head |
| 03 | `03_selector.html` | Selector | Tipe, class, id, grup, attribute, hierarchical |
| 04 | `04_cascade_spesifisitas.html` | Cascade & spesifisitas | Urutan override, hitungan specificity, `!important` |
| 05 | `05_warna.html` | Warna | Hex, `rgb()`, `hsl()`, opacity, `currentColor` |
| 06 | `06_tipografi.html` | Tipografi | `font-family`, ukuran, `line-height`, spacing, `text-align` |
| 07 | `07_box_model.html` | Box model | Content, padding, border, margin, `box-sizing` |
| 08 | `08_margin_padding_border.html` | Spasi & garis | Shorthand, margin collapse, outline, `border-radius` |
| 09 | `09_display.html` | Display | `block`, `inline`, `inline-block`, `none` |
| 10 | `10_position.html` | Position | `static`, `relative`, `absolute`, `fixed`, `sticky` |

### 02 - Layout & Polish

| No | File | Topik | Inti materi |
|----|------|-------|-------------|
| 11 | `11_flexbox.html` | Flexbox | Sumbu utama/lintas, alignment, grow/shrink/basis |
| 12 | `12_grid.html` | CSS Grid | Track, template, area, `auto-fit` vs `auto-fill` |
| 13 | `13_responsive.html` | Responsif | Media query, mobile-first, `clamp()`, container query |
| 14 | `14_variabel_tema.html` | Variabel & tema | Custom property, dark mode, token warna |
| 15 | `15_pseudo.html` | Pseudo | `:hover`, `:nth-child()`, `::before`, `::after` |
| 16 | `16_stacking_zindex.html` | Stacking | Stacking context, `z-index`, overflow |
| 17 | `17_transisi_animasi.html` | Transisi & animasi | `transition`, `@keyframes`, `transform`, reduced-motion |
| 18 | `18_float_clearfix.html` | Float & clearfix | Cara lama, masalahnya, kenapa flex/grid mengalahkannya |
| 19 | `19_styling_form.html` | Styling form | Input, tombol, focus ring, state validasi |
| 20 | `20_css_rapi.html` | CSS yang rapi | BEM, penamaan, cascade layers, biaya selector |

### 03 - Proyek

| No | File | Proyek | Yang dilatih |
|----|------|--------|--------------|
| 21 | `21_proyek_landing_page.html` | Landing page | Hero, section fitur, harga, CTA, tipografi dan spasi |
| 22 | `22_proyek_dashboard.html` | Dashboard admin | Grid area, sidebar sticky, kartu statistik, responsif |
| 23 | `23_proyek_katalog.html` | Katalog produk | Grid kartu, filter kategori, lightbox, tema |

## Cara Membuka Materi

### Cara paling cepat
Buka `index.html` di browser (klik dua kali), lalu pilih materi.

Atau lewat PowerShell:

```powershell
Start-Process .\index.html
```

### Cara yang disarankan (VS Code)

1. Buka folder `CSS` di VS Code.
2. Install ekstensi **Live Server** (Ritwick Dey).
3. Klik kanan file materi -> **Open with Live Server**.
4. Browser otomatis refresh setiap file disimpan.

> Materi responsif (13) jauh lebih mudah kalau jendela browser bisa
> dikecilkan. Live Server membantu karena halaman langsung menyesuaikan.

## Alat Bantu yang Dipakai

| Alat | Kegunaan |
|------|----------|
| Browser (Chrome/Edge/Firefox) | Merender demo CSS dan membuka DevTools |
| DevTools (`F12` / `Ctrl+Shift+I`) | Mengubah CSS sementara, cek computed style, simulasi layar kecil |
| VS Code + Live Server | Editor + preview otomatis |
| Folder `assets/` | CSS bersama (`materi.css`) dan favicon |

## Konvensi Setiap File

1. **Komentar banner** di atas file: nomor, topik, prasyarat, dan peta bagian.
2. **Bagian 1..N**: satu konsep per bagian, dijelaskan sebelum demo.
3. **Demo live** di kotak bergaris putus-putus: itulah hasil render asli.
4. **Blok kode** ditampilkan terpisah agar tag-nya terlihat (di-escape).
5. **Kotak catatan/peringatan** untuk hal yang sering salah.
6. **Blok LATIHAN** di akhir: tugas bertingkat, tanpa jawaban.
7. Satu file = satu halaman utuh yang bisa dibuka sendiri.
8. Halaman materi memakai `../assets/materi.css`; proyek punya `<style>` sendiri.
9. Teks memakai Bahasa Indonesia; nama property tetap bahasa Inggris.

## Cara Belajar yang Disarankan

1. Buka materi, baca banner dan tujuan.
2. **Lihat hasilnya, lalu lihat kodenya** (`Ctrl+U`) dan cocokkan.
3. Buka DevTools -> **Elements**, klik elemen, ubah property CSS-nya
   sementara. Refresh untuk mengembalikan.
4. Ubah satu nilai di file (warna, ukuran, spacing), simpan, amati perubahannya.
5. Sengaja buat kesalahan: salah ketik property, lupa kurung, salah satuan.
   Baca pesan di DevTools -> Console.
6. Kerjakan `LATIHAN`. Simpan jawaban di file baru, jangan menimpa materi.
7. Sebelum lanjut, pastikan bisa menjelaskan **kenapa** nilai itu dipakai,
   bukan hanya hafal namanya.

Urutan cepat sesuai tujuan:

- **Ingin cepat bisa bikin halaman:** 01 -> 10 -> 19 -> 21
- **Ingin rapi & mudah dirawat:** 03 -> 04 -> 12 -> 20
- **Ingin bisa kerja sebagai frontend:** selesaikan semua, lalu lanjut JS

## Progress

Centang setelah materi dibuka, demnya dicoba, dan latihannya dikerjakan.

- [ ] `01_dasar` (10 materi)
- [ ] `02_layout` (10 materi)
- [ ] `03_proyek` (3 proyek)
- [ ] Landing page, dashboard, dan katalog bisa dibuka langsung di browser
- [ ] Semua halaman lolos validasi W3C (kecuali demo yang sengaja salah)

## Catatan

- **File materi tidak ditimpa.** Jawaban latihan disimpan sebagai file baru.
- **Demo sengaja memakai kelas kustom** (mis. `.kotak-demo`), bukan kelas milik
  halaman materi, supaya efek CSS yang dibahas tidak tertutup style dasar.
- Materi ditulis untuk kejelasan belajar. Untuk proyek nyata, tambahkan
  pengujian di beberapa browser, aksesibilitas, dan code review.
