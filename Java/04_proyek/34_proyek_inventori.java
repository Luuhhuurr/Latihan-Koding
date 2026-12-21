/*
 * =============================================================================
 * MATERI 34 - PROYEK 2: SISTEM INVENTORI
 * =============================================================================
 *
 * PRASYARAT : materi 11 (class & enkapsulasi), 17 (TreeMap), 18 (exception),
 *             22 (file I/O), 23 (JSON manual), 29 (sorting)
 * ESTIMASI  : 90 menit
 * FILE      : 04_proyek/34_proyek_inventori.java
 *
 * PETA BAGIAN:
 *   1. Model Barang & Inventori (TreeMap -> kode selalu terurut)
 *   2. Validasi: tambah, ubah stok, hapus
 *   3. Serialisasi & parser JSON manual
 *   4. Laporan: sorting multi-kriteria & total nilai
 *   5. Mode CLI & mode demo (folder sementara + pembersihan)
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 04_proyek/34_proyek_inventori.java
 *   java -cp out ProyekInventori                          (mode demo)
 *   java -cp out ProyekInventori tambah P01 Pensil 12 2500
 *   java -cp out ProyekInventori stok P01 -3
 *   java -cp out ProyekInventori daftar
 *   java -cp out ProyekInventori laporan
 *   java -cp out ProyekInventori hapus P01
 *
 * File data: `inventori.json` (bisa diganti lewat env INVENTORI_FILE).
 *
 * CATATAN:
 *   TreeMap dipilih supaya iterasi per kode sudah terurut dan output
 *   deterministik tanpa sort tambahan. Parser JSON hanya membaca format yang
 *   ditulis sendiri oleh `toJson()`. Stok tidak boleh minus dan harga harus
 *   lebih dari nol. Mode demo memakai folder sementara dan membersihkannya di
 *   `finally`; mode CLI memakai file di folder kerja (atau env INVENTORI_FILE).
 * =============================================================================
 */

import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;
import java.util.Map;
import java.util.TreeMap;
import java.util.stream.Stream;

class ProyekInventori {
    // -------------------------------------------------------------------------
    // 1 & 2. Model Barang, Inventori, dan operasi dengan validasi
    // -------------------------------------------------------------------------
    // Class pembantu tidak public karena nama file diawali angka. Stok boleh
    // berubah, tetapi kode, nama, dan harga tidak.
    static final class Barang {
        final String kode;
        final String nama;
        int stok;
        final long harga;

        Barang(String kode, String nama, int stok, long harga) {
            this.kode = kode;
            this.nama = nama;
            this.stok = stok;
            this.harga = harga;
        }
    }

    static final class Inventori {
        final Path path;
        final TreeMap<String, Barang> items = new TreeMap<>();

        Inventori(Path path) {
            this.path = path;
        }

        Barang tambah(String kode, String nama, int stok, long harga) {
            if (kode == null || kode.isBlank() || nama == null || nama.isBlank()) {
                throw new IllegalArgumentException("kode dan nama wajib diisi");
            }
            if (harga <= 0) {
                throw new IllegalArgumentException("harga harus lebih dari 0");
            }
            if (stok < 0) {
                throw new IllegalArgumentException("stok tidak boleh negatif");
            }
            if (items.containsKey(kode)) {
                throw new IllegalArgumentException("kode " + kode + " sudah ada");
            }
            Barang b = new Barang(kode.trim(), nama.trim(), stok, harga);
            items.put(b.kode, b);
            return b;
        }

        // Delta negatif menurunkan stok; sisa stok tidak boleh minus.
        int ubahStok(String kode, int delta) {
            Barang b = items.get(kode);
            if (b == null) {
                throw new IllegalArgumentException("kode " + kode + " tidak ditemukan");
            }
            long baru = (long) b.stok + delta;
            if (baru < 0) {
                throw new IllegalArgumentException("stok tidak boleh negatif (sisa " + b.stok + ")");
            }
            b.stok = (int) baru;
            return b.stok;
        }

        Barang hapus(String kode) {
            Barang b = items.remove(kode);
            if (b == null) {
                throw new IllegalArgumentException("kode " + kode + " tidak ditemukan");
            }
            return b;
        }

        long nilaiTotal() {
            long total = 0;
            for (Barang b : items.values()) {
                total += (long) b.stok * b.harga;
            }
            return total;
        }

        // ---------------------------------------------------------------------
        // 3. Serialisasi & parser JSON manual
        // ---------------------------------------------------------------------
        // TreeMap sudah urut menurut kode, jadi JSON juga deterministik.
        String toJson() {
            StringBuilder sb = new StringBuilder("[\n");
            int indeks = 0;
            for (Map.Entry<String, Barang> e : items.entrySet()) {
                Barang b = e.getValue();
                String koma = (indeks + 1 < items.size()) ? "," : "";
                sb.append("  {\"kode\": \"").append(Json.escape(b.kode))
                        .append("\", \"nama\": \"").append(Json.escape(b.nama))
                        .append("\", \"stok\": ").append(b.stok)
                        .append(", \"harga\": ").append(b.harga)
                        .append('}').append(koma).append('\n');
                indeks++;
            }
            return sb.append("]\n").toString();
        }

        void simpan() throws IOException {
            Files.writeString(path, toJson(), StandardCharsets.UTF_8);
        }

        static Inventori muat(Path path) throws IOException {
            Inventori inv = new Inventori(path);
            if (!Files.exists(path)) {
                return inv;
            }
            for (String baris : Files.readAllLines(path, StandardCharsets.UTF_8)) {
                String b = baris.trim();
                if (b.endsWith(",")) {
                    b = b.substring(0, b.length() - 1).trim();
                }
                if (!b.startsWith("{") || !b.endsWith("}")) {
                    continue; // lewati "[" dan "]"
                }
                String inner = b.substring(1, b.length() - 1);
                String kode = Json.field(inner, "kode");
                String nama = Json.field(inner, "nama");
                int stok = Integer.parseInt(Json.field(inner, "stok").trim());
                long harga = Long.parseLong(Json.field(inner, "harga").trim());
                inv.items.put(kode, new Barang(kode, nama, stok, harga));
            }
            return inv;
        }

        // ---------------------------------------------------------------------
        // 4. Laporan: urutkan stok ascending, lalu kode ascending
        // ---------------------------------------------------------------------
        List<Barang> laporan() {
            List<Barang> hasil = new ArrayList<>(items.values());
            hasil.sort(Comparator.comparingInt((Barang b) -> b.stok).thenComparing(b -> b.kode));
            return hasil;
        }
    }

    // -------------------------------------------------------------------------
    // 3. Helper JSON: escape, unescape, dan baca field
    // -------------------------------------------------------------------------
    // Parser minimal ini hanya mengenali format yang ditulis `toJson()`,
    // sehingga cukup untuk proyek tanpa library pihak ketiga.
    static final class Json {
        private Json() {
        }

        static String escape(String teks) {
            StringBuilder out = new StringBuilder();
            for (int i = 0; i < teks.length(); i++) {
                char c = teks.charAt(i);
                switch (c) {
                    case '"' -> out.append("\\\"");
                    case '\\' -> out.append("\\\\");
                    case '\n' -> out.append("\\n");
                    case '\t' -> out.append("\\t");
                    case '\r' -> out.append("\\r");
                    default -> out.append(c);
                }
            }
            return out.toString();
        }

        static String unescape(String raw, int mulai) {
            StringBuilder out = new StringBuilder();
            int i = mulai + 1;
            while (i < raw.length()) {
                char c = raw.charAt(i);
                if (c == '"') {
                    return out.toString();
                }
                if (c == '\\' && i + 1 < raw.length()) {
                    char e = raw.charAt(i + 1);
                    switch (e) {
                        case '"' -> out.append('"');
                        case '\\' -> out.append('\\');
                        case 'n' -> out.append('\n');
                        case 't' -> out.append('\t');
                        case 'r' -> out.append('\r');
                        default -> out.append(e);
                    }
                    i += 2;
                } else {
                    out.append(c);
                    i++;
                }
            }
            throw new IllegalArgumentException("string JSON tidak ditutup");
        }

        static String field(String inner, String key) {
            String penanda = "\"" + key + "\":";
            int pos = inner.indexOf(penanda);
            if (pos < 0) {
                throw new IllegalArgumentException("field " + key + " hilang");
            }
            int i = pos + penanda.length();
            while (i < inner.length() && Character.isWhitespace(inner.charAt(i))) {
                i++;
            }
            if (i < inner.length() && inner.charAt(i) == '"') {
                return unescape(inner, i);
            }
            int akhir = i;
            while (akhir < inner.length() && inner.charAt(akhir) != ',' && inner.charAt(akhir) != '}') {
                akhir++;
            }
            return inner.substring(i, akhir).trim();
        }
    }

    // -------------------------------------------------------------------------
    // 4 & 5. Cetak laporan, mode CLI, mode demo
    // -------------------------------------------------------------------------
    static void cetakLaporan(Inventori inv) {
        System.out.printf("  %-4s | %-14s | %4s | %6s | %10s%n", "kode", "nama", "stok", "harga", "nilai");
        System.out.println("  -----+----------------+------+--------+------------");
        for (Barang b : inv.laporan()) {
            System.out.printf("  %-4s | %-14s | %4d | %6d | %10d%n",
                    b.kode, b.nama, b.stok, b.harga, (long) b.stok * b.harga);
        }
        System.out.println("  TOTAL NILAI : " + inv.nilaiTotal());
    }

    static void cli(String[] args) throws IOException {
        Path path = Path.of(System.getenv().getOrDefault("INVENTORI_FILE", "inventori.json"));
        Inventori inv = Inventori.muat(path);

        switch (args[0]) {
            case "tambah" -> {
                if (args.length != 5) {
                    throw new IllegalArgumentException("pakai: tambah KODE NAMA STOK HARGA");
                }
                Barang b = inv.tambah(args[1], args[2],
                        Integer.parseInt(args[3]), Long.parseLong(args[4]));
                inv.simpan();
                System.out.println("ditambah: " + b.kode + " (" + b.nama + ")");
            }
            case "stok" -> {
                if (args.length != 3) {
                    throw new IllegalArgumentException("pakai: stok KODE DELTA");
                }
                int sisa = inv.ubahStok(args[1], Integer.parseInt(args[2]));
                inv.simpan();
                System.out.println("stok " + args[1] + " sekarang " + sisa);
            }
            case "hapus" -> {
                if (args.length != 2) {
                    throw new IllegalArgumentException("pakai: hapus KODE");
                }
                Barang b = inv.hapus(args[1]);
                inv.simpan();
                System.out.println("dihapus: " + b.kode + " (" + b.nama + ")");
            }
            case "daftar" -> {
                // TreeMap sudah terurut menurut kode, tidak perlu sort lagi.
                for (Barang b : inv.items.values()) {
                    System.out.printf("%s | %s | stok %d | %d%n", b.kode, b.nama, b.stok, b.harga);
                }
            }
            case "laporan" -> cetakLaporan(inv);
            default -> throw new IllegalArgumentException("perintah tidak dikenal: " + args[0]
                    + "\npakai: tambah KODE NAMA STOK HARGA | stok KODE DELTA | hapus KODE"
                    + " | daftar | laporan");
        }
    }

    static void demo() throws IOException {
        Path dir = Path.of(System.getProperty("java.io.tmpdir"),
                "java_proyek34_" + ProcessHandle.current().pid());
        try {
            hapusRekursif(dir);
            Files.createDirectories(dir);
            Path file = dir.resolve("inventori.json");
            Inventori inv = Inventori.muat(file);

            System.out.println("=== MODE DEMO (folder sementara) ===");
            inv.tambah("P01", "Pensil", 12, 2500);
            inv.tambah("B01", "Buku", 4, 15000);
            inv.tambah("R01", "Penggaris", 30, 3000);

            System.out.println("\n-- validasi --");
            System.out.println("  duplikat      : " + pesan(() -> inv.tambah("P01", "Duplikat", 1, 100)));
            System.out.println("  harga 0       : " + pesan(() -> inv.tambah("X01", "Gratis", 1, 0)));
            System.out.println("  stok minus    : " + pesan(() -> inv.ubahStok("B01", -99)));
            System.out.println("  ubah stok P01 : " + inv.ubahStok("P01", -3));

            System.out.println("\n-- laporan sebelum disimpan --");
            cetakLaporan(inv);

            inv.simpan();
            System.out.println("\n-- JSON tersimpan --");
            System.out.print(inv.toJson());

            Inventori dimuat = Inventori.muat(file);
            System.out.println("-- dimuat ulang --");
            System.out.println("  jumlah barang : " + dimuat.items.size());
            System.out.println("  nilai total   : " + dimuat.nilaiTotal());
            if (dimuat.items.size() != 3 || dimuat.nilaiTotal() != inv.nilaiTotal()) {
                throw new AssertionError("data berubah setelah dimuat ulang");
            }
        } finally {
            hapusRekursif(dir);
            System.out.println("\n  folder sementara dibersihkan: " + !Files.exists(dir));
        }
    }

    // Jalankan aksi dan ambil pesan errornya untuk ditampilkan di demo.
    static String pesan(Runnable aksi) {
        try {
            aksi.run();
            return "ok";
        } catch (IllegalArgumentException e) {
            return e.getMessage();
        }
    }

    static void hapusRekursif(Path root) throws IOException {
        if (!Files.exists(root)) {
            return;
        }
        try (Stream<Path> walk = Files.walk(root)) {
            List<Path> paths = walk.sorted(Comparator.reverseOrder()).toList();
            for (Path p : paths) {
                Files.deleteIfExists(p);
            }
        }
    }

    public static void main(String[] args) {
        try {
            if (args.length == 0) {
                demo();
            } else {
                cli(args);
            }
        } catch (Exception e) {
            System.err.println("Error: " + e.getMessage());
            System.exit(1);
        }
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tambahkan perintah `cari NAMA` yang mencocokkan nama secara
//               case-insensitive lalu mencetak barang yang cocok.
// 2. [Mudah]    Tambahkan validasi pada `tambah`: stok maksimal 10.000.
// 3. [Sedang]   Ubah `laporan()` menjadi harga tertinggi dulu, lalu kode
//               ascending sebagai kriteria kedua, dan bandingkan outputnya.
// 4. [Sedang]   Tambahkan perintah `restok MIN` yang menaikkan stok semua
//               barang di bawah MIN sebanyak 10 lalu menyimpan file.
// 5. [Tantangan] Ganti TreeMap dengan HashMap dan pertahankan output urut
//               dengan mengumpulkan values lalu `sort` berdasarkan kode.
//               Jelaskan trade-off keduanya di komentar.
// =============================================================================
