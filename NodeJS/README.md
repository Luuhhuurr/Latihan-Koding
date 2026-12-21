# Belajar & Latihan Node.js

Kurikulum **Node.js dari nol** dengan **Node 24** dan **standard library saja**:
dari `console` dan modul ESM sampai HTTP server, worker thread, REST API tanpa
framework, dan 4 proyek utuh. Setiap file `.js` mandiri, bisa dijalankan langsung,
dan berisi penjelasan + latihan.

Total: **32 materi inti** + **4 proyek** (36 file).

> Tidak ada `npm install`. Semua modul yang dipakai berasal dari standard
> library Node (`node:fs`, `node:http`, `node:path`, `node:test`, dll).

## Struktur

| Folder | Materi | Fokus |
|--------|--------|-------|
| `01_dasar` | 01-10 | Hello Node, tooling & npm, modul ESM, argv/env, path/URL, console/util, event loop, error, Buffer, stream |
| `02_standar` | 11-18 | File system, EventEmitter, HTTP server, fetch, URL, child process, os |
| `03_lanjutan` | 19-32 | Promise/async, worker thread, stream lanjutan, crypto, zlib, net socket, testing, debugging, package, env, shutdown, REST, persistensi, CLI tools |
| `04_proyek` | 33-36 | CLI to-do, inventori, REST API buku, worker threads |

## Peta Materi

### 01 - Dasar

| No | File | Topik |
|----|------|-------|
| 01 | `01_hello_node.js` | Hello Node, REPL, `console`, `process.argv`, event loop |
| 02 | `02_tooling_node_npm.js` | `node`, `npm`, `package.json`, ESM vs CommonJS |
| 03 | `03_modul_esm.js` | `export`/`import`, modul `node:*`, dynamic import |
| 04 | `04_process_argv_env.js` | `process.argv`, `env`, `cwd()`, `exitCode` |
| 05 | `05_path_file_url.js` | `node:path`, `import.meta.url`, `fileURLToPath` |
| 06 | `06_console_util.js` | `console.*`, `node:util` format/inspect/debug |
| 07 | `07_timer_event_loop.js` | `setTimeout`, `setInterval`, microtask, event loop |
| 08 | `08_error_handling.js` | `try/catch`, `Error`, uncaught error, exit code |
| 09 | `09_buffer_encoding.js` | `Buffer`, UTF-8, hex, base64 |
| 10 | `10_stream_dasar.js` | `createReadStream`, `pipe`, event `data/end/error` |

### 02 - Standar

| No | File | Topik |
|----|------|-------|
| 11 | `11_fs_sync_async.js` | `node:fs` callback & promise, `readFile`/`writeFile` |
| 12 | `12_fs_lanjutan.js` | `mkdir`, `readdir`, `stat`, `rename`, `unlink`, cleanup |
| 13 | `13_event_emitter.js` | `EventEmitter`, `on/once/emit/off` |
| 14 | `14_http_server.js` | `node:http` server, request/response, routing |
| 15 | `15_http_client_fetch.js` | `fetch`, status, JSON, `AbortController` |
| 16 | `16_url_query.js` | `URL`, `URLSearchParams`, encoding |
| 17 | `17_child_process.js` | `exec`/`spawn`, argumen aman, exit status |
| 18 | `18_os_sistem.js` | `node:os`, platform, CPU, `tmpdir`, uptime |

### 03 - Lanjutan

| No | File | Topik |
|----|------|-------|
| 19 | `19_promise_async.js` | Promise, `async/await`, `Promise.all/allSettled` |
| 20 | `20_worker_threads.js` | `node:worker_threads`, message passing, join |
| 21 | `21_stream_lanjutan.js` | `pipeline`, Transform, backpressure |
| 22 | `22_crypto.js` | `node:crypto`, hash, HMAC, random UUID |
| 23 | `23_zlib.js` | gzip/gunzip, kompresi deterministik |
| 24 | `24_net_socket.js` | `node:net`, TCP echo server/client, port 0 |
| 25 | `25_testing_node_test.js` | `node:test`, `node:assert`, subtest |
| 26 | `26_debugging.js` | `--inspect`, `console.trace`, warning, stack trace |
| 27 | `27_npm_package.js` | `package.json`, scripts, lockfile, dependency offline |
| 28 | `28_konfigurasi_env.js` | Parser `.env` manual, prioritas env, default |
| 29 | `29_logging_shutdown.js` | Signal handling, graceful shutdown, log berlevel |
| 30 | `30_rest_tanpa_framework.js` | Router REST manual, status code, validasi |
| 31 | `31_persistensi_json.js` | Atomic write (temp + rename), lock sederhana |
| 32 | `32_cli_tools.js` | Arg parser, stdin/stdout pipe, exit code |

### 04 - Proyek

| No | File | Proyek |
|----|------|--------|
| 33 | `33_proyek_cli_todo.js` | CLI to-do + JSON |
| 34 | `34_proyek_inventori.js` | Inventori + laporan + JSON |
| 35 | `35_proyek_rest_api.js` | REST API buku (`node:http`) |
| 36 | `36_proyek_task_worker.js` | Worker threads + task queue |

## Cara Menjalankan

Dari folder `NodeJS/`:

```powershell
cd "B:\Data\Latihan Koding\NodeJS"
node 01_dasar/01_hello_node.js
node 01_dasar/01_hello_node.js satu dua tiga
```

Di Linux/macOS sama saja. Cek versi dengan `node --version` (butuh Node 24+).

Catatan:

- Semua file memakai **ESM** (`import`). Node 24 mendeteksi sintaks modul pada
  file `.js`, jadi `package.json` tidak wajib. Materi 02/03 menjelaskan
  perbedaan ESM dan CommonJS serta peran `"type": "module"`. Ikuti perintah di
  banner tiap file.
- Proyek 33, 34, 36 tanpa argumen menjalankan demo dengan folder sementara
  yang dibersihkan sendiri. Contoh:

  ```powershell
  node 04_proyek/33_proyek_cli_todo.js tambah "Belajar Node"
  node 04_proyek/33_proyek_cli_todo.js daftar
  node 04_proyek/36_proyek_task_worker.js --workers 2 --jobs 8
  ```

- Proyek 35 memakai `127.0.0.1:0` saat demo dan menutup server sebelum exit.
  Untuk server sungguhan: `node 04_proyek/35_proyek_rest_api.js --port 8080`.
- Semua program harus berhenti sendiri (timer di-clear, worker di-join,
  server di-close). Tidak ada input blocking di demo.

## Konvensi Setiap File

1. Banner komentar: MATERI, PRASYARAT, ESTIMASI, FILE, PETA BAGIAN, CARA
   MENJALANKAN, CATATAN.
2. Bagian bernomor, penjelasan Bahasa Indonesia sebelum kode.
3. Output berlabel `=== n. Judul ===`, deterministik (hasil diurutkan).
4. Berkas sementara di `os.tmpdir()` dan dibersihkan di `finally`.
5. Blok `LATIHAN`: 5 tugas (2 Mudah, 2 Sedang, 1 Tantangan), tanpa jawaban.
6. Indentasi 4 spasi.

## Cara Belajar

Jalankan → baca komentar → ubah satu nilai → kerjakan LATIHAN → jelaskan
mengapa. Urutan cepat: **dasar** 01-10 → **standar** 11-18 → **backend** 19,
25, 30, 35 → **konkurensi** 20, 36 → **proyek** 33-36.

## Progress

- [ ] `01_dasar` (10 materi)
- [ ] `02_standar` (8 materi)
- [ ] `03_lanjutan` (14 materi)
- [ ] `04_proyek` (4 proyek)

## Catatan

- 100% offline, tanpa dependency npm.
- Materi 25 memakai reporter `dot` agar laporan test deterministik; materi
  server menyembunyikan nomor port sementara.
- Tidak ada berkas data atau server yang tertinggal setelah demo.
- Bisa dipasangkan dengan jalur TypeScript: versi bertipe dari pola yang sama.
