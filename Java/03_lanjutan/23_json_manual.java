/*
 * =============================================================================
 * MATERI 23 - JSON MANUAL TANPA LIBRARY
 * =============================================================================
 *
 * PRASYARAT : materi 15 (enum & record), materi 17 (Map), materi 18 (exception)
 * ESTIMASI  : 60 menit
 * FILE      : 03_lanjutan/23_json_manual.java
 *
 * PETA BAGIAN:
 *   1. Model data: record, enum, dan Map terurut
 *   2. Serializer manual + escaping
 *   3. Parser recursive-descent: nilai primitif
 *   4. Parser recursive-descent: object & array
 *   5. Round-trip dan penanganan error
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 03_lanjutan/23_json_manual.java
 *   java -cp out JsonManual
 *
 * CATATAN:
 *   Ini penulisan JSON dari nol dengan standard library saja: tidak ada
 *   Jackson/Gson. Serializer harus meng-escape `"` `\` dan karakter kontrol;
 *   parser memakai recursive-descent (setiap aturan grammar jadi satu method).
 *   `TreeMap` dipakai supaya urutan kunci deterministik. Parser di sini sengaja
 *   minimal: belum menangani angka sangat besar, Unicode surrogate, atau duplikat
 *   kunci. Untuk produksi, gunakan library JSON yang terawat.
 * =============================================================================
 */

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Locale;
import java.util.Map;
import java.util.TreeMap;

class JsonManual {
    enum Status {
        AKTIF, NONAKTIF
    }

    record Buku(String judul, int tahun, Status status) {
    }

    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. Model data & Map terurut
        // ---------------------------------------------------------------------
        // Nilai JSON dipetakan ke tipe Java: object -> Map<String,Object>,
        // array -> List<Object>, string -> String, angka -> Long/Double,
        // boolean -> Boolean, null -> null. TreeMap mengurutkan kunci.
        System.out.println("=== 1. Model data & Map terurut ===");
        TreeMap<String, Object> objek = new TreeMap<>();
        objek.put("nama", "Buku Harian");
        objek.put("tahun", 2026L);
        objek.put("aktif", true);
        objek.put("kosong", null);
        System.out.println("  kunci terurut : " + objek.keySet());
        Buku buku = new Buku("Pemrograman Java", 2026, Status.AKTIF);
        System.out.println("  record        : " + buku);
        System.out.println("  enum          : " + Status.AKTIF);

        // ---------------------------------------------------------------------
        // 2. Serializer manual + escaping
        // ---------------------------------------------------------------------
        // Di dalam string JSON, tanda kutip, backslash, dan kontrol seperti
        // newline harus ditulis sebagai escape sequence. Tanpa itu, JSON rusak.
        System.out.println("\n=== 2. Serializer manual & escaping ===");
        String khusus = "a\"b\\c\nd\te";
        System.out.println("  teks asli  : " + khusus.replace("\n", "\\n").replace("\t", "\\t"));
        System.out.println("  JSON string: " + tulis(khusus));
        System.out.println("  JSON objek : " + tulis(objek));
        System.out.println("  JSON buku  : " + tulis(buku));
        // Arrays.asList mengizinkan null; List.of tidak mengizinkan null.
        System.out.println("  JSON array : "
                + tulis(Arrays.asList("satu", 2L, false, null)));

        // ---------------------------------------------------------------------
        // 3. Parser: nilai primitif
        // ---------------------------------------------------------------------
        // recursive-descent: method `nilai()` melihat karakter pertama, lalu
        // menyerahkan ke method yang sesuai (string, angka, literal, object, array).
        System.out.println("\n=== 3. Parser: nilai primitif ===");
        for (String teks : List.of("\"halo\\ndunia\"", "42", "-3.5",
                "true", "false", "null")) {
            Object hasil = baca(teks);
            String tampil = hasil == null ? "null"
                    : hasil.toString().replace("\n", "\\n").replace("\t", "\\t");
            System.out.println("  " + teks + " -> " + tampil
                    + " (" + namaTipe(hasil) + ")");
        }

        // ---------------------------------------------------------------------
        // 4. Parser: object & array
        // ---------------------------------------------------------------------
        // Object diparsing menjadi TreeMap, array menjadi ArrayList. Keduanya
        // bisa bersarang karena `nilai()` dipanggil lagi secara rekursif.
        System.out.println("\n=== 4. Parser: object & array ===");
        String teksObjek = "{\"b\":2,\"a\":[1,true,null,\"x\"]}";
        Object hasilObjek = baca(teksObjek);
        System.out.println("  input  : " + teksObjek);
        System.out.println("  hasil  : " + hasilObjek);
        System.out.println("  tipe   : " + namaTipe(hasilObjek));
        System.out.println("  kunci  : " + ((Map<?, ?>) hasilObjek).keySet());

        // ---------------------------------------------------------------------
        // 5. Round-trip & penanganan error
        // ---------------------------------------------------------------------
        // Round-trip: tulis objek -> parse -> tulis lagi. Kedua JSON harus sama
        // persis. Input rusak dilempar sebagai IllegalArgumentException supaya
        // pemanggil bisa menangani dengan try/catch.
        System.out.println("\n=== 5. Round-trip & error handling ===");
        TreeMap<String, Object> asal = new TreeMap<>();
        asal.put("daftar", List.of("satu", "dua"));
        asal.put("jumlah", 3L);
        asal.put("buku", buku);
        String jsonAwal = tulis(asal);
        Object kembali = baca(jsonAwal);
        String jsonAkhir = tulis(kembali);
        System.out.println("  JSON     : " + jsonAwal);
        System.out.println("  round-trip cocok : " + jsonAwal.equals(jsonAkhir));
        System.out.println("  kunci hasil      : " + ((Map<?, ?>) kembali).keySet());

        for (String rusak : List.of("{\"a\": }", "\"abc", "[1, 2", "{\"a\" 1}")) {
            try {
                baca(rusak);
                System.out.println("  " + rusak + " -> tidak error (aneh)");
            } catch (IllegalArgumentException e) {
                System.out.println("  " + rusak + " -> " + e.getMessage());
            }
        }
    }

    private static String tulis(Object nilai) {
        StringBuilder hasil = new StringBuilder();
        tulisKe(nilai, hasil);
        return hasil.toString();
    }

    private static Object baca(String teks) {
        return new Parser(teks).parse();
    }

    private static String namaTipe(Object nilai) {
        return nilai == null ? "null" : nilai.getClass().getSimpleName();
    }

    private static void tulisKe(Object nilai, StringBuilder hasil) {
        if (nilai == null) {
            hasil.append("null");
        } else if (nilai instanceof String s) {
            tulisString(s, hasil);
        } else if (nilai instanceof Boolean b) {
            hasil.append(b.booleanValue());
        } else if (nilai instanceof Number n) {
            hasil.append(n.toString());
        } else if (nilai instanceof Enum<?> e) {
            tulisString(e.name(), hasil);
        } else if (nilai instanceof Buku b) {
            TreeMap<String, Object> peta = new TreeMap<>();
            peta.put("judul", b.judul());
            peta.put("status", b.status());
            peta.put("tahun", b.tahun());
            tulisKe(peta, hasil);
        } else if (nilai instanceof Map<?, ?> peta) {
            TreeMap<String, Object> terurut = new TreeMap<>();
            for (Map.Entry<?, ?> entry : peta.entrySet()) {
                terurut.put(String.valueOf(entry.getKey()), entry.getValue());
            }
            hasil.append('{');
            boolean pertama = true;
            for (Map.Entry<String, Object> entry : terurut.entrySet()) {
                if (!pertama) {
                    hasil.append(',');
                }
                pertama = false;
                tulisString(entry.getKey(), hasil);
                hasil.append(':');
                tulisKe(entry.getValue(), hasil);
            }
            hasil.append('}');
        } else if (nilai instanceof List<?> daftar) {
            hasil.append('[');
            for (int i = 0; i < daftar.size(); i++) {
                if (i > 0) {
                    hasil.append(',');
                }
                tulisKe(daftar.get(i), hasil);
            }
            hasil.append(']');
        } else {
            throw new IllegalArgumentException(
                    "tipe belum didukung: " + nilai.getClass().getSimpleName());
        }
    }

    private static void tulisString(String s, StringBuilder hasil) {
        hasil.append('"');
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            switch (c) {
                case '"' -> hasil.append("\\\"");
                case '\\' -> hasil.append("\\\\");
                case '\n' -> hasil.append("\\n");
                case '\r' -> hasil.append("\\r");
                case '\t' -> hasil.append("\\t");
                case '\b' -> hasil.append("\\b");
                case '\f' -> hasil.append("\\f");
                default -> {
                    if (c < 0x20) {
                        hasil.append(String.format(Locale.ROOT, "\\u%04x", (int) c));
                    } else {
                        hasil.append(c);
                    }
                }
            }
        }
        hasil.append('"');
    }

    private static final class Parser {
        private final String teks;
        private int pos;

        Parser(String teks) {
            this.teks = teks;
        }

        Object parse() {
            lewatiSpasi();
            Object hasil = nilai();
            lewatiSpasi();
            if (pos != teks.length()) {
                throw new IllegalArgumentException("teks sisa di posisi " + pos);
            }
            return hasil;
        }

        private void lewatiSpasi() {
            while (pos < teks.length() && Character.isWhitespace(teks.charAt(pos))) {
                pos++;
            }
        }

        private Object nilai() {
            lewatiSpasi();
            if (pos >= teks.length()) {
                throw new IllegalArgumentException("nilai hilang di posisi " + pos);
            }
            char c = teks.charAt(pos);
            return switch (c) {
                case '{' -> objek();
                case '[' -> larik();
                case '"' -> string();
                case 't' -> literal("true", Boolean.TRUE);
                case 'f' -> literal("false", Boolean.FALSE);
                case 'n' -> literal("null", null);
                default -> angka();
            };
        }

        private Object literal(String kata, Object nilai) {
            if (!teks.startsWith(kata, pos)) {
                throw new IllegalArgumentException("harap '" + kata + "' di posisi " + pos);
            }
            pos += kata.length();
            return nilai;
        }

        private String string() {
            harap('"');
            StringBuilder hasil = new StringBuilder();
            while (pos < teks.length()) {
                char c = teks.charAt(pos++);
                if (c == '"') {
                    return hasil.toString();
                }
                if (c == '\\') {
                    if (pos >= teks.length()) {
                        throw new IllegalArgumentException("escape terputus");
                    }
                    char e = teks.charAt(pos++);
                    switch (e) {
                        case '"' -> hasil.append('"');
                        case '\\' -> hasil.append('\\');
                        case '/' -> hasil.append('/');
                        case 'b' -> hasil.append('\b');
                        case 'f' -> hasil.append('\f');
                        case 'n' -> hasil.append('\n');
                        case 'r' -> hasil.append('\r');
                        case 't' -> hasil.append('\t');
                        case 'u' -> {
                            if (pos + 4 > teks.length()) {
                                throw new IllegalArgumentException("\\u terputus");
                            }
                            String hex = teks.substring(pos, pos + 4);
                            try {
                                hasil.append((char) Integer.parseInt(hex, 16));
                            } catch (NumberFormatException ex) {
                                throw new IllegalArgumentException("hex tidak valid: " + hex);
                            }
                            pos += 4;
                        }
                        default -> throw new IllegalArgumentException(
                                "escape tidak dikenal: \\" + e);
                    }
                } else {
                    if (c < 0x20) {
                        throw new IllegalArgumentException("karakter kontrol mentah di string");
                    }
                    hasil.append(c);
                }
            }
            throw new IllegalArgumentException("string tidak ditutup");
        }

        private Object angka() {
            int awal = pos;
            while (pos < teks.length()) {
                char c = teks.charAt(pos);
                if ((c >= '0' && c <= '9') || c == '-' || c == '+' || c == '.'
                        || c == 'e' || c == 'E') {
                    pos++;
                } else {
                    break;
                }
            }
            if (awal == pos) {
                throw new IllegalArgumentException("angka diharapkan di posisi " + pos);
            }
            String token = teks.substring(awal, pos);
            try {
                if (token.indexOf('.') < 0 && token.indexOf('e') < 0
                        && token.indexOf('E') < 0) {
                    return Long.valueOf(token);
                }
                return Double.valueOf(token);
            } catch (NumberFormatException e) {
                throw new IllegalArgumentException("angka tidak valid: " + token);
            }
        }

        private Map<String, Object> objek() {
            harap('{');
            Map<String, Object> hasil = new TreeMap<>();
            lewatiSpasi();
            if (pos < teks.length() && teks.charAt(pos) == '}') {
                pos++;
                return hasil;
            }
            while (true) {
                lewatiSpasi();
                if (pos >= teks.length() || teks.charAt(pos) != '"') {
                    throw new IllegalArgumentException(
                            "kunci object harus string di posisi " + pos);
                }
                String kunci = string();
                lewatiSpasi();
                harap(':');
                hasil.put(kunci, nilai());
                lewatiSpasi();
                if (pos >= teks.length()) {
                    throw new IllegalArgumentException("object tidak ditutup");
                }
                char c = teks.charAt(pos++);
                if (c == '}') {
                    return hasil;
                }
                if (c != ',') {
                    throw new IllegalArgumentException(
                            "koma atau '}' diharapkan di posisi " + (pos - 1));
                }
            }
        }

        private List<Object> larik() {
            harap('[');
            List<Object> hasil = new ArrayList<>();
            lewatiSpasi();
            if (pos < teks.length() && teks.charAt(pos) == ']') {
                pos++;
                return hasil;
            }
            while (true) {
                hasil.add(nilai());
                lewatiSpasi();
                if (pos >= teks.length()) {
                    throw new IllegalArgumentException("array tidak ditutup");
                }
                char c = teks.charAt(pos++);
                if (c == ']') {
                    return hasil;
                }
                if (c != ',') {
                    throw new IllegalArgumentException(
                            "koma atau ']' diharapkan di posisi " + (pos - 1));
                }
            }
        }

        private void harap(char c) {
            if (pos >= teks.length() || teks.charAt(pos) != c) {
                throw new IllegalArgumentException("harap '" + c + "' di posisi " + pos);
            }
            pos++;
        }
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Serialize `Map.of("kota", "Bandung")` dan cetak JSON-nya.
// 2. [Mudah]    Parse string JSON `"a\\tb"` lalu cetak panjang hasilnya.
// 3. [Sedang]   Tambahkan dukungan escape `\\uXXXX` pada serializer: karakter
//               kontrol < 0x20 memakai bentuk `\\u00xx` (petunjuk: sudah ada di
//               `tulisString`, tinggal uji dengan karakter `\u0001`).
// 4. [Sedang]   Buat method `boolean sama(Object a, Object b)` yang membandingkan
//               dua nilai hasil parse secara rekursif, lalu uji round-trip.
// 5. [Tantangan] Perbaiki parser agar menolak angka seperti `01` dan `1.` sesuai
//               aturan JSON, lalu tambahkan contoh errornya ke demo bagian 5.
// =============================================================================
