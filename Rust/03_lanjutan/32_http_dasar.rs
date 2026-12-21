// =============================================================================
// MATERI 32 - HTTP DASAR (TcpListener & TcpStream)
// =============================================================================
//
// PRASYARAT : materi 30 (thread), 31 (channel konkurensi), 16 (String)
// ESTIMASI  : 60 menit
// FILE      : 03_lanjutan/32_http_dasar.rs
//
// PETA BAGIAN:
//   1. HTTP itu teks: request line, header, body
//   2. TcpListener di 127.0.0.1:0 (port sementara)
//   3. Router sederhana: GET /, /health, /angka, POST /echo
//   4. Membuat response dengan status code & Content-Length
//   5. Tes lokal dengan TcpStream lalu server dimatikan
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 03_lanjutan/32_http_dasar.rs -o 32_http_dasar
//   .\32_http_dasar
//   (tanpa argumen: demo lokal otomatis, selesai dengan sendirinya)
//
// CATATAN:
//   File ini TIDAK memakai crate HTTP; ia membangun request/response dari
//   TcpStream mentah supaya jelas bahwa HTTP adalah protokol teks. Port `0`
//   membuat OS memilih port bebas, jadi demo tidak bentrok dengan aplikasi lain.
//   Server dihentikan setelah jumlah request tertentu, lalu thread di-join.
// =============================================================================

use std::io::{self, BufRead, BufReader, Read, Write};
use std::net::{SocketAddr, TcpListener, TcpStream};
use std::thread;

// -----------------------------------------------------------------------------
// 1. HTTP itu teks
// -----------------------------------------------------------------------------
// Contoh request mentah:
//   GET /health HTTP/1.1\r\n
//   Host: 127.0.0.1\r\n
//   Connection: close\r\n
//   \r\n
// Header dipisah header-terminator "\r\n\r\n". Body besarnya dinyatakan
// dengan header Content-Length (dalam byte, bukan karakter).
#[derive(Debug)]
struct Request {
    method: String,
    path: String,
    body: String,
}

fn baca_request(stream: &TcpStream) -> io::Result<Request> {
    let mut reader = BufReader::new(stream.try_clone()?);

    let mut request_line = String::new();
    if reader.read_line(&mut request_line)? == 0 {
        return Err(io::Error::new(
            io::ErrorKind::UnexpectedEof,
            "request kosong",
        ));
    }
    let mut bagian = request_line.trim().split_whitespace();
    let method = bagian.next().unwrap_or("").to_string();
    let path = bagian.next().unwrap_or("").to_string();

    let mut content_length = 0usize;
    loop {
        let mut baris = String::new();
        if reader.read_line(&mut baris)? == 0 || baris == "\r\n" || baris == "\n" {
            break; // header selesai
        }
        if let Some((nama, nilai)) = baris.split_once(':') {
            if nama.eq_ignore_ascii_case("content-length") {
                content_length = nilai.trim().parse().unwrap_or(0);
            }
        }
    }

    let mut buffer = vec![0u8; content_length];
    if content_length > 0 {
        reader.read_exact(&mut buffer)?;
    }
    Ok(Request {
        method,
        path,
        body: String::from_utf8_lossy(&buffer).into_owned(),
    })
}

// -----------------------------------------------------------------------------
// 2 & 3. TcpListener + router
// -----------------------------------------------------------------------------
fn alasan(status: u16) -> &'static str {
    match status {
        200 => "OK",
        201 => "Created",
        400 => "Bad Request",
        404 => "Not Found",
        405 => "Method Not Allowed",
        _ => "Unknown",
    }
}

fn tangani(req: &Request) -> (u16, String, &'static str) {
    match (req.method.as_str(), req.path.as_str()) {
        ("GET", "/") => (
            200,
            "{\"pesan\":\"selamat datang di server Rust\"}".to_string(),
            "application/json",
        ),
        ("GET", "/health") => (
            200,
            "{\"status\":\"sehat\"}".to_string(),
            "application/json",
        ),
        ("GET", "/angka") => (200, "[1,2,3,4,5]".to_string(), "application/json"),
        ("POST", "/echo") => {
            if req.body.is_empty() {
                (
                    400,
                    "{\"error\":\"body kosong\"}".to_string(),
                    "application/json",
                )
            } else {
                (
                    201,
                    format!("{{\"echo\": \"{}\"}}", req.body),
                    "application/json",
                )
            }
        }
        (_, "/echo") => (
            405,
            "{\"error\":\"method salah\"}".to_string(),
            "application/json",
        ),
        _ => (
            404,
            "{\"error\":\"tidak ditemukan\"}".to_string(),
            "application/json",
        ),
    }
}

fn jalankan_server(listener: TcpListener, batas: Option<usize>) {
    let mut dilayani = 0usize;
    for koneksi in listener.incoming() {
        let stream = match koneksi {
            Ok(s) => s,
            Err(_) => break,
        };
        if let Ok(req) = baca_request(&stream) {
            let (status, body, content_type) = tangani(&req);
            let mut stream = stream;
            let response = format!(
                "HTTP/1.1 {} {}\r\nContent-Type: {}\r\nContent-Length: {}\r\nConnection: close\r\n\r\n{}",
                status,
                alasan(status),
                content_type,
                body.as_bytes().len(),
                body
            );
            if stream.write_all(response.as_bytes()).is_err() {
                break;
            }
            let _ = stream.flush();
        }
        dilayani += 1;
        if batas.is_some_and(|maks| dilayani >= maks) {
            break; // cukup untuk demo -> thread selesai
        }
    }
}

// -----------------------------------------------------------------------------
// 4 & 5. Response & klien lokal
// -----------------------------------------------------------------------------
fn kirim(addr: SocketAddr, raw: &str) -> String {
    let mut stream = TcpStream::connect(addr).expect("gagal terhubung ke server demo");
    stream
        .write_all(raw.as_bytes())
        .expect("gagal mengirim request");
    let mut response = String::new();
    stream
        .read_to_string(&mut response)
        .expect("gagal membaca response");
    response
}

fn request(method: &str, path: &str, body: &str) -> String {
    if body.is_empty() {
        format!("{method} {path} HTTP/1.1\r\nHost: 127.0.0.1\r\nConnection: close\r\n\r\n")
    } else {
        format!(
            "{method} {path} HTTP/1.1\r\nHost: 127.0.0.1\r\nContent-Length: {}\r\nConnection: close\r\n\r\n{body}",
            body.as_bytes().len()
        )
    }
}

fn tampilkan_response(response: &str) {
    let status = response.lines().next().unwrap_or("(kosong)");
    let body = response.split("\r\n\r\n").nth(1).unwrap_or("").trim();
    println!("  <- {status}");
    println!("     body: {body}");
}

fn main() {
    // Bind ke port 0: sistem memilih port bebas.
    let listener = TcpListener::bind("127.0.0.1:0").expect("gagal bind");
    let addr = listener.local_addr().expect("gagal membaca alamat");
    println!("server demo di http://{addr}");

    let jumlah_request = 5;
    let server = thread::spawn(move || jalankan_server(listener, Some(jumlah_request)));

    let kasus = [
        request("GET", "/", ""),
        request("GET", "/health", ""),
        request("GET", "/angka", ""),
        request("POST", "/echo", "halo Rust"),
        request("GET", "/tidak-ada", ""),
    ];

    println!("\n=== Tes request via TcpStream ===");
    for raw in &kasus {
        let response = kirim(addr, raw);
        tampilkan_response(&response);
    }

    server.join().expect("server thread panik");
    println!("\nserver dimatikan setelah {} request.", kasus.len());
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tambahkan rute `GET /waktu` yang mengembalikan JSON berisi
//               angka tetap (mis. `"detik": 42`) agar output deterministik.
// 2. [Mudah]    Ubah `alasan()` supaya mengembalikan `String` dan menangani
//               status 500, lalu uji lewat rute baru `/error`.
// 3. [Sedang]   Tambahkan header `Server: rust-dasar/1.0` pada semua response
//               dan cetak header tersebut di klien.
// 4. [Sedang]   Buat rute `POST /tambah` dengan body `{"a":2,"b":3}`; parse
//               dua angka itu (cukup dengan `split`) lalu kembalikan hasil jumlah.
// 5. [Tantangan] Buat versi server yang melayani banyak klien sekaligus:
//               spawn satu thread per koneksi, kirim 4 request paralel dari main,
//               lalu kumpulkan statusnya dan urutkan sebelum dicetak.
// =============================================================================
