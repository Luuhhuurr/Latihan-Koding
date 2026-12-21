// =============================================================================
// MATERI 33 - PROYEK 1: CLI TO-DO LIST + PERSISTENSI JSON
// =============================================================================
//
// PRASYARAT : materi 09 (ownership), 12 (method), 14 (Option/Result),
//             15 (Vec), 16 (String), 26 (file I/O), 27 (JSON manual)
// ESTIMASI  : 90 menit
// FILE      : 04_proyek/33_proyek_cli_todo.rs
//
// PETA BAGIAN:
//   1. Model data Todo & serialisasi JSON manual
//   2. Parser JSON manual (tanpa crate eksternal)
//   3. Operasi tambah, selesai, hapus, dan render daftar
//   4. Mode demo: folder sementara, pembersihan di akhir
//   5. Mode CLI: std::env::args & error handling
//   +  Latihan
//
// CARA MENJALANKAN (dari folder Rust/):
//   rustc --edition 2021 04_proyek/33_proyek_cli_todo.rs -o 33_proyek_cli_todo
//   .\33_proyek_cli_todo                              (mode demo)
//   .\33_proyek_cli_todo tambah "Belajar Rust"
//   .\33_proyek_cli_todo daftar
//   .\33_proyek_cli_todo selesai 1
//   .\33_proyek_cli_todo hapus 2
//
// Data CLI disimpan di `todo.json` (bisa diubah lewat env TODO_FILE).
// CATATAN:
//   - Hanya standard library; JSON ditulis & di-parse sendiri. Parser di sini
//     mengikuti format yang ditulis `to_json` (satu object per baris).
//   - Mode demo memakai folder sementara di std::env::temp_dir() dan
//     menghapusnya lagi sebelum program selesai.
// =============================================================================

use std::io::ErrorKind;
use std::path::{Path, PathBuf};
use std::time::{SystemTime, UNIX_EPOCH};
use std::{env, fs, process};

// -----------------------------------------------------------------------------
// BAGIAN 1: Model data & serialisasi JSON manual
// -----------------------------------------------------------------------------
#[derive(Clone)]
struct Todo {
    id: u32,
    title: String,
    done: bool,
}

struct TodoList {
    path: PathBuf,
    items: Vec<Todo>,
    next_id: u32,
}

fn escape_json(text: &str) -> String {
    let mut out = String::with_capacity(text.len());
    for ch in text.chars() {
        match ch {
            '"' => out.push_str("\\\""),
            '\\' => out.push_str("\\\\"),
            '\n' => out.push_str("\\n"),
            '\r' => out.push_str("\\r"),
            '\t' => out.push_str("\\t"),
            c if c.is_control() => out.push_str(&format!("\\u{:04x}", c as u32)),
            c => out.push(c),
        }
    }
    out
}

impl TodoList {
    fn to_json(&self) -> String {
        if self.items.is_empty() {
            return "[]\n".to_string();
        }
        let mut out = String::from("[\n");
        for (index, todo) in self.items.iter().enumerate() {
            let comma = if index + 1 < self.items.len() {
                ","
            } else {
                ""
            };
            out.push_str(&format!(
                "  {{\"id\": {}, \"title\": \"{}\", \"done\": {}}}{comma}\n",
                todo.id,
                escape_json(&todo.title),
                todo.done
            ));
        }
        out.push_str("]\n");
        out
    }
}

// -----------------------------------------------------------------------------
// BAGIAN 2: Parser JSON manual (khusus format file to-do)
// -----------------------------------------------------------------------------
fn unescape_json(raw: &str) -> Result<(String, &str), String> {
    let mut out = String::new();
    let mut chars = raw.char_indices();
    while let Some((index, ch)) = chars.next() {
        match ch {
            '"' => return Ok((out, &raw[index + 1..])),
            '\\' => {
                let esc = chars.next().map(|(_, c)| c).ok_or("escape tidak lengkap")?;
                match esc {
                    '"' => out.push('"'),
                    '\\' => out.push('\\'),
                    '/' => out.push('/'),
                    'n' => out.push('\n'),
                    'r' => out.push('\r'),
                    't' => out.push('\t'),
                    other => return Err(format!("escape tidak didukung: \\{other}")),
                }
            }
            other => out.push(other),
        }
    }
    Err("string JSON tidak ditutup".to_string())
}

fn parse_line(raw: &str) -> Result<Todo, String> {
    let trimmed = raw.trim();
    let line = trimmed.strip_suffix(',').unwrap_or(trimmed).trim();
    let inner = line
        .strip_prefix('{')
        .and_then(|text| text.strip_suffix('}'))
        .ok_or("setiap baris harus berupa object JSON")?;
    let id_part = inner.split_once("\"id\":").ok_or("field id wajib ada")?.1;
    let id_text = id_part.split(',').next().unwrap_or(id_part).trim();
    let id: u32 = id_text
        .parse()
        .map_err(|_| format!("id tidak valid: {id_text}"))?;
    let title_part = inner
        .split_once("\"title\":")
        .ok_or("field title wajib ada")?
        .1
        .trim_start();
    let title_raw = title_part.strip_prefix('"').ok_or("title harus string")?;
    let (title, rest) = unescape_json(title_raw)?;
    let rest = rest
        .trim_start()
        .strip_prefix(',')
        .ok_or("diharapkan koma setelah title")?;
    let done_text = rest
        .trim_start()
        .strip_prefix("\"done\":")
        .ok_or("field done wajib ada")?
        .trim();
    let done = match done_text {
        "true" => true,
        "false" => false,
        other => return Err(format!("done harus true/false, ditemukan: {other}")),
    };
    Ok(Todo { id, title, done })
}

fn parse_todos(content: &str) -> Result<Vec<Todo>, String> {
    let trimmed = content.trim();
    let inner = trimmed
        .strip_prefix('[')
        .and_then(|text| text.strip_suffix(']'))
        .ok_or("file harus berupa array JSON: [ ... ]")?;
    let mut items = Vec::new();
    for line in inner.lines().map(str::trim).filter(|line| !line.is_empty()) {
        items.push(parse_line(line)?);
    }
    Ok(items)
}

// -----------------------------------------------------------------------------
// BAGIAN 3: Operasi tambah, selesai, hapus, dan render daftar
// -----------------------------------------------------------------------------
impl TodoList {
    fn load(path: &Path) -> Result<Self, String> {
        let content = match fs::read_to_string(path) {
            Ok(content) => content,
            Err(err) if err.kind() == ErrorKind::NotFound => "[]".to_string(),
            Err(err) => return Err(format!("gagal membaca {}: {err}", path.display())),
        };
        let items = if content.trim().is_empty() {
            Vec::new()
        } else {
            parse_todos(&content)
                .map_err(|err| format!("JSON rusak di {}: {err}", path.display()))?
        };
        let next_id = items.iter().map(|todo| todo.id).max().unwrap_or(0) + 1;
        let path = path.to_path_buf();
        Ok(Self {
            path,
            items,
            next_id,
        })
    }

    fn save(&self) -> Result<(), String> {
        if let Some(parent) = self.path.parent() {
            if !parent.as_os_str().is_empty() {
                fs::create_dir_all(parent)
                    .map_err(|err| format!("gagal membuat folder {}: {err}", parent.display()))?;
            }
        }
        fs::write(&self.path, self.to_json())
            .map_err(|err| format!("gagal menulis {}: {err}", self.path.display()))
    }

    fn add(&mut self, raw_title: &str) -> Result<Todo, String> {
        let title = raw_title.trim();
        if title.is_empty() {
            return Err("judul tidak boleh kosong".to_string());
        }
        if title.chars().count() > 80 {
            return Err("judul maksimal 80 karakter".to_string());
        }
        if title.chars().any(char::is_control) {
            return Err("judul tidak boleh mengandung karakter kontrol".to_string());
        }
        let todo = Todo {
            id: self.next_id,
            title: title.to_string(),
            done: false,
        };
        self.items.push(todo.clone());
        self.next_id += 1;
        if let Err(err) = self.save() {
            self.items.pop();
            self.next_id -= 1;
            return Err(err);
        }
        Ok(todo)
    }

    fn complete(&mut self, id: u32) -> Result<(), String> {
        let index = self.find_index(id)?;
        if self.items[index].done {
            return Err(format!("tugas #{id} sudah selesai"));
        }
        self.items[index].done = true;
        if let Err(err) = self.save() {
            self.items[index].done = false;
            return Err(err);
        }
        Ok(())
    }

    fn remove(&mut self, id: u32) -> Result<Todo, String> {
        let index = self.find_index(id)?;
        let removed = self.items.remove(index);
        if let Err(err) = self.save() {
            self.items.insert(index, removed);
            return Err(err);
        }
        Ok(removed)
    }

    fn find_index(&self, id: u32) -> Result<usize, String> {
        self.items
            .iter()
            .position(|todo| todo.id == id)
            .ok_or_else(|| format!("tugas #{id} tidak ditemukan"))
    }

    fn render(&self) -> String {
        if self.items.is_empty() {
            return "  (belum ada tugas)\n".to_string();
        }
        let mut out = format!(
            "  {:<4} {:<6} {}\n  ----------------------------------------\n",
            "ID", "STATUS", "JUDUL"
        );
        for todo in &self.items {
            let status = if todo.done { "[x]" } else { "[ ]" };
            out.push_str(&format!("  {:<4} {:<6} {}\n", todo.id, status, todo.title));
        }
        let selesai = self.items.iter().filter(|todo| todo.done).count();
        out.push_str(&format!(
            "  Total: {} tugas ({} selesai, {} belum)\n",
            self.items.len(),
            selesai,
            self.items.len() - selesai
        ));
        out
    }
}

// -----------------------------------------------------------------------------
// BAGIAN 4: Mode demo: folder sementara, pembersihan di akhir
// -----------------------------------------------------------------------------
fn run_demo() -> Result<(), String> {
    println!("=== Mode demo: CLI To-Do List ===");
    let nanos = SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .map(|duration| duration.as_nanos())
        .unwrap_or(0);
    let dir = env::temp_dir().join(format!("rust_todo_demo_{}_{nanos}", process::id()));
    fs::create_dir_all(&dir).map_err(|err| format!("gagal membuat folder sementara: {err}"))?;
    // Pembersihan dijalankan setelah demo selesai, termasuk saat error.
    let result = demo_with_file(dir.join("todo.json"));
    let _ = fs::remove_dir_all(&dir);
    result
}

fn demo_with_file(file: PathBuf) -> Result<(), String> {
    let mut list = TodoList::load(&file)?;

    println!("\n[BAGIAN 1] Tambah tugas & validasi input");
    let titles = [
        "Belajar Rust",
        "Kerjakan latihan 33",
        "Baca dokumentasi std::fs",
    ];
    for title in titles {
        let todo = list.add(title)?;
        println!("  tambah \"{title}\" -> #{}", todo.id);
    }
    if let Err(err) = list.add("   ") {
        println!("  tambah judul kosong -> ditolak: {err}");
    }

    println!("\n[BAGIAN 2] Daftar setelah tambah");
    print!("{}", list.render());

    println!("\n[BAGIAN 3] Tandai selesai & hapus");
    list.complete(1)?;
    println!("  selesai 1 -> tugas #1 ditandai selesai");
    if let Err(err) = list.complete(1) {
        println!("  selesai 1 lagi -> ditolak: {err}");
    }
    let removed = list.remove(2)?;
    println!("  hapus 2 -> #{} \"{}\" dihapus", removed.id, removed.title);
    if let Err(err) = list.remove(99) {
        println!("  hapus 99 -> ditolak: {err}");
    }

    // `load` membaca ulang dari disk, bukan memakai variabel `list`.
    println!("\n[BAGIAN 4] Muat ulang dari file JSON (bukti persistensi)");
    print!("{}", TodoList::load(&file)?.render());

    let content = fs::read_to_string(&file).map_err(|err| format!("gagal membaca JSON: {err}"))?;
    println!("\n[BAGIAN 5] Isi file JSON ({} byte)", content.len());
    print!("{content}");

    println!("\n[BAGIAN 6] Parser manual menolak JSON tidak lengkap");
    match parse_todos("[{\"id\": 1, \"title\": \"Tanpa done\"}]") {
        Ok(_) => println!("  (tidak diharapkan)"),
        Err(err) => println!("  parse -> error: {err}"),
    }
    println!("\nSelesai. Folder sementara sudah dibersihkan.");
    Ok(())
}

// -----------------------------------------------------------------------------
// BAGIAN 5: Mode CLI: std::env::args & error handling
// -----------------------------------------------------------------------------
const USAGE: &str = "pemakaian:\n  tambah <judul>\n  daftar\n  selesai <id>\n  hapus <id>";

fn parse_id(arg: Option<&String>, usage: &str) -> Result<u32, String> {
    let raw = arg.ok_or_else(|| format!("pemakaian: {usage}"))?;
    let id: u32 = raw
        .parse()
        .map_err(|_| "ID harus bilangan bulat positif".to_string())?;
    if id == 0 {
        return Err("ID harus bilangan bulat positif".to_string());
    }
    Ok(id)
}

fn run_cli(args: &[String]) -> Result<(), String> {
    let file = env::var_os("TODO_FILE")
        .map(PathBuf::from)
        .unwrap_or_else(|| PathBuf::from("todo.json"));
    let mut list = TodoList::load(&file)?;
    match args[0].as_str() {
        "tambah" => {
            if args.len() < 2 {
                return Err("pemakaian: tambah <judul>".to_string());
            }
            // Gabungkan sisa argumen supaya judul multi-kata tetap jalan.
            let todo = list.add(&args[1..].join(" "))?;
            println!("Ditambahkan: #{} {}", todo.id, todo.title);
        }
        "daftar" => print!("{}", list.render()),
        "selesai" => {
            let id = parse_id(args.get(1), "selesai <id>")?;
            list.complete(id)?;
            println!("Tugas #{id} ditandai selesai.");
        }
        "hapus" => {
            let id = parse_id(args.get(1), "hapus <id>")?;
            let removed = list.remove(id)?;
            println!("Dihapus: #{} {}", removed.id, removed.title);
        }
        other => return Err(format!("perintah tidak dikenal: {other}")),
    }
    Ok(())
}

fn main() {
    let args: Vec<String> = env::args().skip(1).collect();
    let result = if args.is_empty() {
        run_demo()
    } else {
        run_cli(&args)
    };
    if let Err(err) = result {
        eprintln!("error: {err}");
        if !args.is_empty() {
            eprintln!("{USAGE}");
        }
        process::exit(1);
    }
}

// =============================================================================
// LATIHAN:
//   1. (Mudah) Tambahkan perintah `batal <id>` untuk membatalkan status selesai.
//   2. (Mudah) Tambahkan perintah `bersihkan` untuk menghapus semua tugas selesai.
//   3. (Sedang) Tambahkan filter `daftar selesai` dan `daftar belum`.
//   4. (Sedang) Tambahkan prioritas (rendah/sedang/tinggi) beserta validasinya,
//      lalu urutkan daftar berdasarkan prioritas dan ID.
//   5. (Tantangan) Pecah program menjadi modul `model`, `json`, dan `cli`,
//      lalu tulis unit test untuk parser dan operasinya.
// =============================================================================
