// =============================================================================
// MATERI 35 - PROYEK 3: REST API BUKU
// =============================================================================
//
// PRASYARAT : materi 26 (file I/O tidak dipakai di sini, konsep Result),
//             30 (thread & Mutex), 32 (HTTP dasar), 23 (error)
// ESTIMASI  : 120 menit
// FILE      : 04_proyek/35_proyek_rest_api.rs
//
// PETA BAGIAN:
//   1. Model Buku & state bersama Arc<Mutex<BTreeMap<..>>>
//   2. Parser JSON minimal & response helper
//   3. Router CRUD: GET, POST, PUT, DELETE + status code
//   4. Mode demo: server di port 0, tes via TcpStream, lalu matikan
//   5. Mode server sungguhan: `--port 8080`
//   +  Latihan
//
// CARA MENJALANKAN (dari folder Rust/):
//   rustc --edition 2021 04_proyek/35_proyek_rest_api.rs -o 35_proyek_rest_api
//   .\35_proyek_rest_api                 (demo otomatis, selesai sendiri)
//   .\35_proyek_rest_api --port 8080     (server; buka http://localhost:8080/buku)
//
// CATATAN:
//   REST di sini memakai TcpListener mentah (tanpa crate) seperti materi 32.
//   State dibungkus Arc<Mutex<..>> karena tiap request bisa dilayani thread
//   berbeda. BTreeMap menjaga urutan id saat dikembalikan sebagai JSON.
//   Demo memakai port 0 dan berhenti setelah 7 request; tidak ada port yang
//   ditinggalkan terbuka.
// =============================================================================

use std::collections::BTreeMap;
use std::env;
use std::io::{self, BufRead, BufReader, Read, Write};
use std::net::{SocketAddr, TcpListener, TcpStream};
use std::sync::atomic::{AtomicU32, Ordering};
use std::sync::{Arc, Mutex};
use std::thread;

// -----------------------------------------------------------------------------
// 1. Model & state bersama
// -----------------------------------------------------------------------------
#[derive(Clone, Debug)]
struct Buku {
    judul: String,
    penulis: String,
}

type Toko = Arc<Mutex<BTreeMap<u32, Buku>>>;

fn escape_json(text: &str) -> String {
    let mut out = String::new();
    for ch in text.chars() {
        match ch {
            '"' => out.push_str("\\\""),
            '\\' => out.push_str("\\\\"),
            '\n' => out.push_str("\\n"),
            c => out.push(c),
        }
    }
    out
}

fn unescape_json(raw: &str) -> Option<(String, &str)> {
    let mut out = String::new();
    let mut chars = raw.char_indices();
    while let Some((index, ch)) = chars.next() {
        match ch {
            '"' => return Some((out, &raw[index + 1..])),
            '\\' => {
                let esc = chars.next()?.1;
                match esc {
                    '"' => out.push('"'),
                    '\\' => out.push('\\'),
                    'n' => out.push('\n'),
                    other => out.push(other),
                }
            }
            c => out.push(c),
        }
    }
    None
}

fn ambil_field(inner: &str, key: &str) -> Option<String> {
    let penanda = format!("\"{key}\":");
    let after = inner.split_once(&penanda)?.1.trim_start();
    let rest = after.strip_prefix('"')?;
    unescape_json(rest).map(|(value, _)| value)
}

// -----------------------------------------------------------------------------
// 2. Parser request & response helper
// -----------------------------------------------------------------------------
struct Request {
    method: String,
    path: String,
    body: String,
}

fn baca_request(stream: &TcpStream) -> io::Result<Request> {
    let mut reader = BufReader::new(stream.try_clone()?);
    let mut baris_awal = String::new();
    if reader.read_line(&mut baris_awal)? == 0 {
        return Err(io::Error::new(
            io::ErrorKind::UnexpectedEof,
            "request kosong",
        ));
    }
    let mut bagian = baris_awal.trim().split_whitespace();
    let method = bagian.next().unwrap_or("").to_string();
    let path = bagian.next().unwrap_or("").to_string();

    let mut panjang = 0usize;
    loop {
        let mut baris = String::new();
        if reader.read_line(&mut baris)? == 0 || baris == "\r\n" || baris == "\n" {
            break;
        }
        if let Some((nama, nilai)) = baris.split_once(':') {
            if nama.eq_ignore_ascii_case("content-length") {
                panjang = nilai.trim().parse().unwrap_or(0);
            }
        }
    }
    let mut buffer = vec![0u8; panjang];
    if panjang > 0 {
        reader.read_exact(&mut buffer)?;
    }
    Ok(Request {
        method,
        path,
        body: String::from_utf8_lossy(&buffer).into_owned(),
    })
}

fn alasan(status: u16) -> &'static str {
    match status {
        200 => "OK",
        201 => "Created",
        204 => "No Content",
        400 => "Bad Request",
        404 => "Not Found",
        _ => "Internal Server Error",
    }
}

fn kirim_response(mut stream: TcpStream, status: u16, body: &str) -> io::Result<()> {
    let response = format!(
        "HTTP/1.1 {} {}\r\nContent-Type: application/json\r\nContent-Length: {}\r\nConnection: close\r\n\r\n{}",
        status,
        alasan(status),
        body.as_bytes().len(),
        body
    );
    stream.write_all(response.as_bytes())?;
    stream.flush()
}

fn buku_json(id: u32, b: &Buku) -> String {
    format!(
        "{{\"id\": {}, \"judul\": \"{}\", \"penulis\": \"{}\"}}",
        id,
        escape_json(&b.judul),
        escape_json(&b.penulis)
    )
}

fn daftar_json(toko: &Toko) -> String {
    let db = toko.lock().expect("mutex ter-poison");
    let items: Vec<String> = db.iter().map(|(id, b)| buku_json(*id, b)).collect();
    format!("[{}]", items.join(", "))
}

// -----------------------------------------------------------------------------
// 3. Router CRUD
// -----------------------------------------------------------------------------
fn tangani(req: &Request, toko: &Toko, next_id: &AtomicU32) -> (u16, String) {
    // GET /buku -> daftar semua
    if req.method == "GET" && req.path == "/buku" {
        return (200, daftar_json(toko));
    }

    // POST /buku -> buat buku baru
    if req.method == "POST" && req.path == "/buku" {
        let judul = ambil_field(&req.body, "judul").unwrap_or_default();
        let penulis = ambil_field(&req.body, "penulis").unwrap_or_default();
        if judul.is_empty() || penulis.is_empty() {
            return (
                400,
                "{\"error\":\"judul dan penulis wajib ada\"}".to_string(),
            );
        }
        let id = next_id.fetch_add(1, Ordering::SeqCst);
        let buku = Buku { judul, penulis };
        let json = buku_json(id, &buku);
        toko.lock().expect("mutex ter-poison").insert(id, buku);
        return (201, json);
    }

    // Rute dengan id: /buku/{id}
    if let Some(id_text) = req.path.strip_prefix("/buku/") {
        let Ok(id) = id_text.parse::<u32>() else {
            return (404, "{\"error\":\"id bukan angka\"}".to_string());
        };

        match req.method.as_str() {
            "GET" => {
                let db = toko.lock().expect("mutex ter-poison");
                return match db.get(&id) {
                    Some(b) => (200, buku_json(id, b)),
                    None => (404, "{\"error\":\"buku tidak ditemukan\"}".to_string()),
                };
            }
            "PUT" => {
                let judul = ambil_field(&req.body, "judul");
                let penulis = ambil_field(&req.body, "penulis");
                let mut db = toko.lock().expect("mutex ter-poison");
                let Some(buku) = db.get_mut(&id) else {
                    return (404, "{\"error\":\"buku tidak ditemukan\"}".to_string());
                };
                if let Some(value) = judul {
                    if value.is_empty() {
                        return (400, "{\"error\":\"judul kosong\"}".to_string());
                    }
                    buku.judul = value;
                }
                if let Some(value) = penulis {
                    if value.is_empty() {
                        return (400, "{\"error\":\"penulis kosong\"}".to_string());
                    }
                    buku.penulis = value;
                }
                return (200, buku_json(id, buku));
            }
            "DELETE" => {
                let dihapus = toko.lock().expect("mutex ter-poison").remove(&id).is_some();
                return if dihapus {
                    (204, String::new())
                } else {
                    (404, "{\"error\":\"buku tidak ditemukan\"}".to_string())
                };
            }
            _ => return (405, "{\"error\":\"method tidak didukung\"}".to_string()),
        }
    }

    (404, "{\"error\":\"rute tidak ditemukan\"}".to_string())
}

fn jalankan_server(listener: TcpListener, toko: Toko, batas: Option<usize>) {
    let next_id = AtomicU32::new(3); // demo mengisi id 1 & 2
    let mut dilayani = 0usize;
    for koneksi in listener.incoming() {
        let stream = match koneksi {
            Ok(s) => s,
            Err(_) => break,
        };
        if let Ok(req) = baca_request(&stream) {
            let (status, body) = tangani(&req, &toko, &next_id);
            if kirim_response(stream, status, &body).is_err() {
                break;
            }
        }
        dilayani += 1;
        if batas.is_some_and(|maks| dilayani >= maks) {
            break;
        }
    }
}

// -----------------------------------------------------------------------------
// 4 & 5. Klien tes, demo, dan mode server
// -----------------------------------------------------------------------------
fn request(addr: SocketAddr, method: &str, path: &str, body: &str) -> String {
    let raw = if body.is_empty() {
        format!("{method} {path} HTTP/1.1\r\nHost: 127.0.0.1\r\nConnection: close\r\n\r\n")
    } else {
        format!(
            "{method} {path} HTTP/1.1\r\nHost: 127.0.0.1\r\nContent-Length: {}\r\nConnection: close\r\n\r\n{body}",
            body.as_bytes().len()
        )
    };
    let mut stream = TcpStream::connect(addr).expect("gagal terhubung");
    stream.write_all(raw.as_bytes()).expect("gagal kirim");
    let mut response = String::new();
    stream.read_to_string(&mut response).expect("gagal baca");
    response
}

fn tampilkan(label: &str, raw: &str) {
    let status = raw.lines().next().unwrap_or("(kosong)");
    let isi = raw.split("\r\n\r\n").nth(1).unwrap_or("");
    println!("  {label}");
    println!("    <- {status}");
    if !isi.is_empty() {
        println!("    <- {isi}");
    }
}

fn isi_awal(toko: &Toko) {
    let mut db = toko.lock().expect("mutex ter-poison");
    db.insert(
        1,
        Buku {
            judul: "Rust dasar".to_string(),
            penulis: "Anonim".to_string(),
        },
    );
    db.insert(
        2,
        Buku {
            judul: "Ownership".to_string(),
            penulis: "Anonim".to_string(),
        },
    );
}

fn demo() {
    let listener = TcpListener::bind("127.0.0.1:0").expect("gagal bind port 0");
    let addr = listener.local_addr().expect("gagal baca alamat");
    let toko: Toko = Arc::new(Mutex::new(BTreeMap::new()));
    isi_awal(&toko);

    println!("=== MODE DEMO: REST API di http://{addr} ===");
    let server_toko = Arc::clone(&toko);
    let jumlah = 7;
    let server = thread::spawn(move || jalankan_server(listener, server_toko, Some(jumlah)));

    let kasus: Vec<(&str, &str, &str, &str)> = vec![
        ("1. daftar awal", "GET", "/buku", ""),
        (
            "2. buat buku",
            "POST",
            "/buku",
            "{\"judul\": \"Rust lanjutan\", \"penulis\": \"Budi\"}",
        ),
        ("3. ambil id 3", "GET", "/buku/3", ""),
        (
            "4. ubah id 1",
            "PUT",
            "/buku/1",
            "{\"judul\": \"Rust dasar edisi 2\"}",
        ),
        ("5. daftar setelah ubah", "GET", "/buku", ""),
        ("6. hapus id 2", "DELETE", "/buku/2", ""),
        ("7. ambil id 2 (404)", "GET", "/buku/2", ""),
    ];

    for (label, method, path, body) in &kasus {
        let raw = request(addr, method, path, body);
        tampilkan(label, &raw);
    }

    server.join().expect("server panik");
    println!("\n=== STATE AKHIR ===");
    println!("  {}", daftar_json(&toko));
    println!("\nserver demo dimatikan setelah {} request.", kasus.len());
}

fn main() {
    let args: Vec<String> = env::args().skip(1).collect();
    if args.len() == 2 && args[0] == "--port" {
        let port: u16 = args[1].parse().expect("port harus angka 0..65535");
        let listener = TcpListener::bind(("127.0.0.1", port)).expect("gagal bind port");
        let toko: Toko = Arc::new(Mutex::new(BTreeMap::new()));
        isi_awal(&toko);
        println!("server sungguhan di http://127.0.0.1:{port}/buku (Ctrl+C untuk stop)");
        jalankan_server(listener, toko, None); // None = layani tanpa batas
    } else {
        demo();
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tambahkan rute `GET /` yang mengembalikan daftar endpoint
//               dalam JSON (tanpa mengubah rute yang sudah ada).
// 2. [Mudah]    Beri status 400 jika `POST /buku` menerima JSON tanpa tanda
//               kurung kurawal, bukan sekadar field kosong.
// 3. [Sedang]   Tambahkan `PATCH /buku/{id}` yang hanya mengubah field yang
//               dikirim, lalu bedakan dengan PUT di dokumentasi komentar.
// 4. [Sedang]   Ganti `Mutex<BTreeMap>` dengan `RwLock<BTreeMap>` supaya
//               pembaca paralel; jelaskan perubahan yang perlu dilakukan di
//               `tangani()` agar tetap konsisten?
// 5. [Tantangan] Satu thread per koneksi: di `jalankan_server`, spawn thread
//               untuk tiap `TcpStream`, kumpulkan JoinHandle, lalu join semua
//               saat batas tercapai. Pastikan state tetap aman.
// =============================================================================
