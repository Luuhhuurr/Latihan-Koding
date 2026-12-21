// =============================================================================
// MATERI 27 - JSON MANUAL (PARSER & SERIALIZER)
// =============================================================================
//
// PRASYARAT : enum & pattern matching, Result & error handling, BTreeMap
// ESTIMASI  : 45 menit
// FILE      : 03_lanjutan/27_json.rs
//
// PETA BAGIAN:
//   1. Enum Json: model data JSON
//   2. Parser rekursif descent: literal, angka, string, array, object
//   3. Akses field dengan aman memakai Option
//   4. Serializer Json -> string + escape karakter
//   5. Demo parse, akses, serialize ulang, roundtrip
//   6. Menangani JSON tidak valid
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Rust
//   rustc --edition 2021 03_lanjutan/27_json.rs -o 27_json
//   .\27_json
//
// CATATAN:
//   Standard library Rust belum menyediakan JSON. Di proyek nyata pakai crate
//   `serde` + `serde_json`; modul kecil ini ditulis manual supaya konsep
//   parser rekursif descent terlihat jelas. Object memakai BTreeMap agar
//   urutan kunci saat serialize selalu terurut dan output deterministik.
// =============================================================================

use std::collections::BTreeMap;

// -----------------------------------------------------------------------------
// 1. Model data JSON
// -----------------------------------------------------------------------------
#[derive(Debug, Clone, PartialEq)]
enum Json {
    Null,
    Bool(bool),
    Number(f64),
    String(String),
    Array(Vec<Json>),
    Object(BTreeMap<String, Json>),
}

impl Json {
    // -------------------------------------------------------------------------
    // 3. Akses field & konversi dengan aman (Option, bukan panic)
    // -------------------------------------------------------------------------
    fn get(&self, key: &str) -> Option<&Json> {
        match self {
            Json::Object(map) => map.get(key),
            _ => None,
        }
    }

    fn as_str(&self) -> Option<&str> {
        match self {
            Json::String(text) => Some(text),
            _ => None,
        }
    }

    fn as_f64(&self) -> Option<f64> {
        match self {
            Json::Number(value) => Some(*value),
            _ => None,
        }
    }

    fn as_bool(&self) -> Option<bool> {
        match self {
            Json::Bool(value) => Some(*value),
            _ => None,
        }
    }

    fn as_array(&self) -> Option<&[Json]> {
        match self {
            Json::Array(items) => Some(items),
            _ => None,
        }
    }

    fn is_null(&self) -> bool {
        matches!(self, Json::Null)
    }

    // -------------------------------------------------------------------------
    // 4. Serializer: Json -> teks JSON
    // -------------------------------------------------------------------------
    fn to_json_string(&self) -> String {
        let mut out = String::new();
        self.write_to(&mut out);
        out
    }

    fn write_to(&self, out: &mut String) {
        match self {
            Json::Null => out.push_str("null"),
            Json::Bool(true) => out.push_str("true"),
            Json::Bool(false) => out.push_str("false"),
            Json::Number(value) => {
                if value.is_finite() {
                    out.push_str(&value.to_string());
                } else {
                    out.push_str("null"); // NaN/Infinity tidak dikenal JSON
                }
            }
            Json::String(text) => write_escaped(out, text),
            Json::Array(items) => {
                out.push('[');
                for (index, item) in items.iter().enumerate() {
                    if index > 0 {
                        out.push(',');
                    }
                    item.write_to(out);
                }
                out.push(']');
            }
            Json::Object(entries) => {
                out.push('{');
                for (index, (key, value)) in entries.iter().enumerate() {
                    if index > 0 {
                        out.push(',');
                    }
                    write_escaped(out, key);
                    out.push(':');
                    value.write_to(out);
                }
                out.push('}');
            }
        }
    }
}

// Escape string JSON: kutip, backslash, newline, tab, dan control character.
fn write_escaped(out: &mut String, text: &str) {
    out.push('"');
    for ch in text.chars() {
        match ch {
            '"' => out.push_str("\\\""),
            '\\' => out.push_str("\\\\"),
            '\n' => out.push_str("\\n"),
            '\r' => out.push_str("\\r"),
            '\t' => out.push_str("\\t"),
            '\u{0008}' => out.push_str("\\b"),
            '\u{000C}' => out.push_str("\\f"),
            c if (c as u32) < 0x20 => out.push_str(&format!("\\u{:04x}", c as u32)),
            c => out.push(c),
        }
    }
    out.push('"');
}

// -----------------------------------------------------------------------------
// 2. Parser rekursif descent
//    Satu fungsi per jenis nilai; posisi dibaca dari kiri ke kanan.
// -----------------------------------------------------------------------------
struct Parser {
    chars: Vec<char>,
    pos: usize,
}

impl Parser {
    fn new(input: &str) -> Self {
        Self {
            chars: input.chars().collect(),
            pos: 0,
        }
    }

    fn parse(mut self) -> Result<Json, String> {
        let value = self.parse_value()?;
        self.skip_whitespace();
        if self.pos < self.chars.len() {
            return Err(self.error("ada karakter tersisa setelah nilai JSON"));
        }
        Ok(value)
    }

    fn peek(&self) -> Option<char> {
        self.chars.get(self.pos).copied()
    }

    fn bump(&mut self) -> Option<char> {
        let ch = self.peek();
        if ch.is_some() {
            self.pos += 1;
        }
        ch
    }

    fn skip_whitespace(&mut self) {
        while matches!(self.peek(), Some(' ' | '\n' | '\r' | '\t')) {
            self.pos += 1;
        }
    }

    fn error(&self, message: &str) -> String {
        format!("JSON tidak valid di posisi {}: {}", self.pos, message)
    }

    fn expect(&mut self, expected: char) -> Result<(), String> {
        match self.bump() {
            Some(ch) if ch == expected => Ok(()),
            Some(ch) => Err(self.error(&format!("diharapkan '{}', ditemukan '{}'", expected, ch))),
            None => Err(self.error(&format!("diharapkan '{}', tetapi input habis", expected))),
        }
    }

    fn parse_value(&mut self) -> Result<Json, String> {
        self.skip_whitespace();
        match self.peek() {
            Some('{') => self.parse_object(),
            Some('[') => self.parse_array(),
            Some('"') => self.parse_string().map(Json::String),
            Some('t') => self.parse_literal("true", Json::Bool(true)),
            Some('f') => self.parse_literal("false", Json::Bool(false)),
            Some('n') => self.parse_literal("null", Json::Null),
            Some(ch) if ch == '-' || ch.is_ascii_digit() => self.parse_number(),
            Some(ch) => Err(self.error(&format!("karakter tidak terduga '{}'", ch))),
            None => Err(self.error("nilai tidak ditemukan")),
        }
    }

    fn parse_literal(&mut self, literal: &str, value: Json) -> Result<Json, String> {
        for expected in literal.chars() {
            if self.bump() != Some(expected) {
                return Err(self.error(&format!("diharapkan literal '{}'", literal)));
            }
        }
        Ok(value)
    }

    fn parse_string(&mut self) -> Result<String, String> {
        self.expect('"')?;
        let mut out = String::new();
        loop {
            match self.bump() {
                Some('"') => return Ok(out),
                Some('\\') => match self.bump() {
                    Some('"') => out.push('"'),
                    Some('\\') => out.push('\\'),
                    Some('/') => out.push('/'),
                    Some('b') => out.push('\u{0008}'),
                    Some('f') => out.push('\u{000C}'),
                    Some('n') => out.push('\n'),
                    Some('r') => out.push('\r'),
                    Some('t') => out.push('\t'),
                    Some('u') => {
                        let mut code = self.parse_hex4()?;
                        // Surrogate pair UTF-16: \uD83D\uDE00 -> satu karakter
                        if (0xD800..=0xDBFF).contains(&code) {
                            self.expect('\\')?;
                            self.expect('u')?;
                            let low = self.parse_hex4()?;
                            if !(0xDC00..=0xDFFF).contains(&low) {
                                return Err(self.error("surrogate pair tidak valid"));
                            }
                            code = 0x10000 + ((code - 0xD800) << 10) + (low - 0xDC00);
                        }
                        let ch = char::from_u32(code)
                            .ok_or_else(|| self.error("kode unicode tidak valid"))?;
                        out.push(ch);
                    }
                    Some(other) => {
                        return Err(self.error(&format!("escape tidak dikenal: \\{}", other)))
                    }
                    None => return Err(self.error("escape tidak lengkap")),
                },
                Some(ch) if (ch as u32) < 0x20 => {
                    return Err(self.error("control character di dalam string"))
                }
                Some(ch) => out.push(ch),
                None => return Err(self.error("string tidak ditutup")),
            }
        }
    }

    fn parse_hex4(&mut self) -> Result<u32, String> {
        let mut value = 0u32;
        for _ in 0..4 {
            let ch = self
                .bump()
                .ok_or_else(|| self.error("escape \\u tidak lengkap"))?;
            let digit = ch
                .to_digit(16)
                .ok_or_else(|| self.error("digit hex tidak valid pada \\u"))?;
            value = value * 16 + digit;
        }
        Ok(value)
    }

    fn parse_number(&mut self) -> Result<Json, String> {
        let start = self.pos;
        if self.peek() == Some('-') {
            self.pos += 1;
        }
        match self.peek() {
            Some('0') => self.pos += 1,
            Some(ch) if ch.is_ascii_digit() => {
                while matches!(self.peek(), Some(c) if c.is_ascii_digit()) {
                    self.pos += 1;
                }
            }
            _ => return Err(self.error("angka tidak valid")),
        }
        if self.peek() == Some('.') {
            self.pos += 1;
            if !matches!(self.peek(), Some(c) if c.is_ascii_digit()) {
                return Err(self.error("diharapkan digit setelah '.'"));
            }
            while matches!(self.peek(), Some(c) if c.is_ascii_digit()) {
                self.pos += 1;
            }
        }
        if matches!(self.peek(), Some('e' | 'E')) {
            self.pos += 1;
            if matches!(self.peek(), Some('+' | '-')) {
                self.pos += 1;
            }
            if !matches!(self.peek(), Some(c) if c.is_ascii_digit()) {
                return Err(self.error("diharapkan digit pada eksponen"));
            }
            while matches!(self.peek(), Some(c) if c.is_ascii_digit()) {
                self.pos += 1;
            }
        }
        let text: String = self.chars[start..self.pos].iter().collect();
        let value = text
            .parse::<f64>()
            .map_err(|_| self.error("angka tidak dapat dibaca"))?;
        Ok(Json::Number(value))
    }

    fn parse_array(&mut self) -> Result<Json, String> {
        self.expect('[')?;
        let mut items = Vec::new();
        self.skip_whitespace();
        if self.peek() == Some(']') {
            self.pos += 1;
            return Ok(Json::Array(items));
        }
        loop {
            items.push(self.parse_value()?);
            self.skip_whitespace();
            match self.bump() {
                Some(',') => continue,
                Some(']') => return Ok(Json::Array(items)),
                Some(ch) => {
                    return Err(self.error(&format!("diharapkan ',' atau ']', ditemukan '{}'", ch)))
                }
                None => return Err(self.error("array tidak ditutup")),
            }
        }
    }

    fn parse_object(&mut self) -> Result<Json, String> {
        self.expect('{')?;
        let mut map = BTreeMap::new();
        self.skip_whitespace();
        if self.peek() == Some('}') {
            self.pos += 1;
            return Ok(Json::Object(map));
        }
        loop {
            self.skip_whitespace();
            if self.peek() != Some('"') {
                return Err(self.error("key object harus string"));
            }
            let key = self.parse_string()?;
            self.skip_whitespace();
            self.expect(':')?;
            let value = self.parse_value()?;
            map.insert(key, value);
            self.skip_whitespace();
            match self.bump() {
                Some(',') => continue,
                Some('}') => return Ok(Json::Object(map)),
                Some(ch) => {
                    return Err(self.error(&format!("diharapkan ',' atau '}}', ditemukan '{}'", ch)))
                }
                None => return Err(self.error("object tidak ditutup")),
            }
        }
    }
}

fn parse_json(input: &str) -> Result<Json, String> {
    Parser::new(input).parse()
}

fn main() {
    // -------------------------------------------------------------------------
    // 5. Demo: parse, akses field, serialize ulang
    // -------------------------------------------------------------------------
    let source = r#"{"name":"Budi \"Si Coder\"","age":21,"active":true,"scores":[90,85.5,78],"address":{"city":"Bandung","postal_code":"40123"},"note":null}"#;
    let data = parse_json(source).expect("JSON source harus valid");

    println!("=== 1. Parse string JSON ===");
    println!("name        : {:?}", data.get("name"));
    println!("age         : {:?}", data.get("age").and_then(Json::as_f64));
    println!(
        "active      : {:?}",
        data.get("active").and_then(Json::as_bool)
    );
    println!(
        "scores[1]   : {:?}",
        data.get("scores")
            .and_then(Json::as_array)
            .and_then(|items| items.get(1))
            .and_then(Json::as_f64)
    );
    println!(
        "address.city: {:?}",
        data.get("address")
            .and_then(|address| address.get("city"))
            .and_then(Json::as_str)
    );
    println!(
        "note is null: {}",
        data.get("note").map(Json::is_null).unwrap_or(false)
    );

    println!("\n=== 2. Akses aman dengan Option ===");
    println!("get(\"missing\")       : {:?}", data.get("missing"));
    println!(
        "get(\"age\").as_str    : {:?}",
        data.get("age").and_then(Json::as_str)
    );
    println!(
        "get(\"name\").as_str() : {:?}",
        data.get("name").and_then(Json::as_str)
    );

    println!("\n=== 3. Serialize kembali (kunci terurut) ===");
    let serialized = data.to_json_string();
    println!("{}", serialized);
    println!(
        "roundtrip sama? {}",
        parse_json(&serialized).unwrap() == data
    );

    println!("\n=== 4. Escape string ===");
    let original = "Baris 1\n\"kutip\" \\ slash \t tab \u{1F600}".to_string();
    let encoded = Json::String(original.clone()).to_json_string();
    println!("asli    : {:?}", original);
    println!("json    : {}", encoded);
    println!(
        "roundtrip sama? {}",
        parse_json(&encoded).unwrap() == Json::String(original)
    );

    println!("\n=== 5. JSON tidak valid ===");
    for broken in [
        "{\"name\": }",
        "[1, 2,]",
        "{\"a\": 1} extra",
        "\"belum ditutup",
    ] {
        match parse_json(broken) {
            Ok(value) => println!("{:?} -> valid: {:?}", broken, value),
            Err(message) => println!("{:?} -> Err: {}", broken, message),
        }
    }

    // Spot-check agar demo ini sekaligus teruji saat dijalankan.
    assert_eq!(data.get("age").and_then(Json::as_f64), Some(21.0));
    assert_eq!(parse_json(&serialized).unwrap(), data);
    assert!(parse_json("{\"name\": }").is_err());
}

// =============================================================================
// LATIHAN:
//   1. Tambahkan method `Json::to_pretty_string(&self, indent: usize)` yang
//      mencetak object/array bertingkat dengan baris baru dan spasi indentasi.
//   2. Tambahkan dukungan escape `\uXXXX` untuk menulis ulang karakter
//      non-ASCII menjadi bentuk `\uXXXX` saat serialize.
//   3. Buat fungsi `Json::set(&mut self, key: &str, value: Json) -> bool` yang
//      hanya berhasil jika `self` adalah Object.
//   4. Uji parser dengan angka sulit: `-0`, `1e10`, `1.5E-3`, `0.0`, dan
//      pastikan `01`, `1.`, serta `--1` ditolak.
//   5. Buat struct `Book { title, author, pages }` dengan method
//      `from_json(&Json) -> Result<Book, String>` dan `to_json(&self) -> Json`.
// =============================================================================
