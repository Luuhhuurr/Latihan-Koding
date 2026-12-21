/*
 * =============================================================================
 * MATERI 33 - PROYEK 1: CLI TO-DO + JSON
 * =============================================================================
 *
 * PRASYARAT : materi 15 (class & record), 16 (List), 18 (exception),
 *             22 (file I/O), 23 (JSON manual)
 * ESTIMASI  : 90 menit
 * FILE      : 04_proyek/33_proyek_cli_todo.java
 *
 * PETA BAGIAN:
 *   1. Model Todo & validasi judul
 *   2. State TodoStore: tambah, selesai, hapus, daftar
 *   3. Serializer & parser JSON manual (escape/unescape)
 *   4. Mode CLI: tambah | daftar | selesai <id> | hapus <id>
 *   5. Mode demo: folder sementara + pembersihan
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 04_proyek/33_proyek_cli_todo.java
 *   java -cp out ProyekCliTodo                          (mode demo)
 *   java -cp out ProyekCliTodo tambah "Belajar Java"
 *   java -cp out ProyekCliTodo daftar
 *   java -cp out ProyekCliTodo selesai 1
 *   java -cp out ProyekCliTodo hapus 2
 *
 * File data: `todo.json` (bisa diganti lewat env TODO_FILE).
 *
 * CATATAN:
 *   Karena nama file diawali angka, class bersifat package-private (tanpa
 *   `public`); method `main` tetap public static. Parser JSON di sini sengaja
 *   minimal: hanya membaca format yang ditulis sendiri oleh `toJson()`. Judul
 *   yang memuat tanda kutip atau backslash di-escape saat disimpan lalu
 *   di-unescape saat dibaca ulang. Mode demo memakai folder sementara dan
 *   membersihkannya di `finally`, supaya repo tetap bersih.
 * =============================================================================
 */

import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.Iterator;
import java.util.List;
import java.util.stream.Stream;

class ProyekCliTodo {
    // -------------------------------------------------------------------------
    // 1. Model Todo & validasi judul
    // -------------------------------------------------------------------------
    // Class pembantu tidak boleh public: satu file hanya boleh ada satu class
    // dengan nama sesuai nama file. Field `done` boleh berubah, judul tidak.
    static final class Todo {
        final int id;
        final String judul;
        boolean done;

        Todo(int id, String judul, boolean done) {
            this.id = id;
            this.judul = judul;
            this.done = done;
        }
    }

    // -------------------------------------------------------------------------
    // 2. State TodoStore: tambah, selesai, hapus, daftar
    // -------------------------------------------------------------------------
    // Seluruh todo disimpan di List. `nextId` terus naik supaya id tidak
    // dipakai ulang walaupun todo dihapus.
    static final class TodoStore {
        final Path path;
        final List<Todo> items = new ArrayList<>();
        int nextId = 1;

        TodoStore(Path path) {
            this.path = path;
        }

        // Judul wajib diisi dan dibatasi 80 karakter agar file tetap rapi.
        Todo tambah(String judulMentah) {
            String judul = judulMentah == null ? "" : judulMentah.trim();
            if (judul.isEmpty()) {
                throw new IllegalArgumentException("judul tidak boleh kosong");
            }
            if (judul.length() > 80) {
                throw new IllegalArgumentException("judul maksimal 80 karakter");
            }
            Todo todo = new Todo(nextId++, judul, false);
            items.add(todo);
            return todo;
        }

        Todo selesai(int id) {
            for (Todo t : items) {
                if (t.id == id) {
                    t.done = true;
                    return t;
                }
            }
            throw new IllegalArgumentException("todo " + id + " tidak ditemukan");
        }

        Todo hapus(int id) {
            Iterator<Todo> it = items.iterator();
            while (it.hasNext()) {
                Todo t = it.next();
                if (t.id == id) {
                    it.remove();
                    return t;
                }
            }
            throw new IllegalArgumentException("todo " + id + " tidak ditemukan");
        }

        // Urutkan berdasarkan id supaya tampilan tidak berubah-ubah.
        List<Todo> daftar() {
            List<Todo> hasil = new ArrayList<>(items);
            hasil.sort(Comparator.comparingInt(t -> t.id));
            return hasil;
        }

        // ---------------------------------------------------------------------
        // 3. Serializer & parser JSON manual
        // ---------------------------------------------------------------------
        // Format satu baris: {"id": 1, "judul": "...", "done": false}
        // `Json.escape` menjaga tanda kutip/backslash tidak merusak JSON.
        String toJson() {
            List<Todo> urut = daftar();
            StringBuilder sb = new StringBuilder("[\n");
            for (int i = 0; i < urut.size(); i++) {
                Todo t = urut.get(i);
                String koma = (i + 1 < urut.size()) ? "," : "";
                sb.append("  {\"id\": ").append(t.id)
                        .append(", \"judul\": \"").append(Json.escape(t.judul))
                        .append("\", \"done\": ").append(t.done)
                        .append('}').append(koma).append('\n');
            }
            return sb.append("]\n").toString();
        }

        void simpan() throws IOException {
            Files.writeString(path, toJson(), StandardCharsets.UTF_8);
        }

        // File belum ada = state kosong, bukan error.
        static TodoStore muat(Path path) throws IOException {
            TodoStore store = new TodoStore(path);
            if (!Files.exists(path)) {
                return store;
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
                int id = Integer.parseInt(Json.field(inner, "id").trim());
                String judul = Json.field(inner, "judul");
                boolean done = Boolean.parseBoolean(Json.field(inner, "done").trim());
                store.items.add(new Todo(id, judul, done));
                store.nextId = Math.max(store.nextId, id + 1);
            }
            return store;
        }
    }

    // -------------------------------------------------------------------------
    // 3. Helper JSON: escape, unescape, dan baca field
    // -------------------------------------------------------------------------
    // Ini bukan parser JSON lengkap. Cukup untuk format sederhana yang kita
    // tulis sendiri, tanpa dependency eksternal.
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
            int i = mulai + 1; // lewati tanda kutip pembuka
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
    // 4. Mode CLI
    // -------------------------------------------------------------------------
    // Setiap perintah membaca file, mengubah state, lalu menyimpan kembali.
    static void cli(String[] args) throws IOException {
        Path path = Path.of(System.getenv().getOrDefault("TODO_FILE", "todo.json"));
        TodoStore store = TodoStore.muat(path);

        switch (args[0]) {
            case "tambah" -> {
                if (args.length < 2) {
                    throw new IllegalArgumentException("pakai: tambah <judul>");
                }
                String judul = String.join(" ", Arrays.copyOfRange(args, 1, args.length));
                Todo t = store.tambah(judul);
                store.simpan();
                System.out.println("ditambah: [" + t.id + "] " + t.judul);
            }
            case "daftar" -> {
                for (Todo t : store.daftar()) {
                    System.out.printf("%d. [%s] %s%n", t.id, t.done ? "x" : " ", t.judul);
                }
            }
            case "selesai" -> {
                if (args.length != 2) {
                    throw new IllegalArgumentException("pakai: selesai <id>");
                }
                Todo t = store.selesai(Integer.parseInt(args[1]));
                store.simpan();
                System.out.println("selesai: [" + t.id + "] " + t.judul);
            }
            case "hapus" -> {
                if (args.length != 2) {
                    throw new IllegalArgumentException("pakai: hapus <id>");
                }
                Todo t = store.hapus(Integer.parseInt(args[1]));
                store.simpan();
                System.out.println("dihapus: [" + t.id + "] " + t.judul);
            }
            default -> throw new IllegalArgumentException("perintah tidak dikenal: " + args[0]
                    + "\npakai: tambah <judul> | daftar | selesai <id> | hapus <id>");
        }
    }

    // -------------------------------------------------------------------------
    // 5. Mode demo: folder sementara + pembersihan
    // -------------------------------------------------------------------------
    static void demo() throws IOException {
        Path dir = Path.of(System.getProperty("java.io.tmpdir"),
                "java_proyek33_" + ProcessHandle.current().pid());
        try {
            hapusRekursif(dir);
            Files.createDirectories(dir);
            Path file = dir.resolve("todo.json");
            TodoStore store = TodoStore.muat(file);

            System.out.println("=== MODE DEMO (folder sementara) ===");
            store.tambah("Belajar Java dasar");
            store.tambah("Tulis parser JSON \"mini\"");
            store.tambah("Simpan ke C:\\data\\todo");

            System.out.println("\n-- validasi judul --");
            try {
                store.tambah("   ");
            } catch (IllegalArgumentException e) {
                System.out.println("  judul kosong -> " + e.getMessage());
            }

            System.out.println("\n-- daftar sebelum diubah --");
            for (Todo t : store.daftar()) {
                System.out.printf("  %d. [%s] %s%n", t.id, t.done ? "x" : " ", t.judul);
            }

            System.out.println("\n-- selesai & hapus --");
            store.selesai(2);
            store.hapus(1);
            for (Todo t : store.daftar()) {
                System.out.printf("  %d. [%s] %s%n", t.id, t.done ? "x" : " ", t.judul);
            }

            store.simpan();
            System.out.println("\n-- JSON tersimpan --");
            System.out.print(store.toJson());

            TodoStore dimuat = TodoStore.muat(file);
            System.out.println("-- dimuat ulang --");
            System.out.println("  jumlah todo : " + dimuat.daftar().size());
            System.out.println("  judul id 2  : " + dimuat.daftar().get(0).judul);
            System.out.println("  judul id 3  : " + dimuat.daftar().get(1).judul);
            if (dimuat.daftar().size() != 2) {
                throw new AssertionError("jumlah todo berubah setelah dimuat ulang");
            }
        } finally {
            hapusRekursif(dir);
            System.out.println("\n  folder sementara dibersihkan: " + !Files.exists(dir));
        }
    }

    // Hapus folder beserta isinya; urutan terbalik supaya file dihapus lebih dulu.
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
// 1. [Mudah]    Tambahkan perintah `bersihkan` yang menghapus semua todo lalu
//               menyimpan file JSON kosong (`[]`).
// 2. [Mudah]    Ubah validasi judul: tolak judul yang hanya memuat spasi dan
//               batasi panjangnya menjadi 50 karakter.
// 3. [Sedang]   Tambahkan perintah `cari KATA` yang mencocokkan judul secara
//               case-insensitive dan mencetak hasil yang sudah terurut.
// 4. [Sedang]   Simpan juga field `dibuat` berisi tanggal ISO (`LocalDate.now()`),
//               lalu baca kembali field tersebut tanpa memakai library eksternal.
// 5. [Tantangan] Ganti penyimpanan satu objek per baris menjadi satu baris JSON
//               utuh, lalu tulis parser yang memisahkan objek dengan mengikuti
//               tanda kutip (bukan `split(",")`), supaya koma di dalam judul aman.
// =============================================================================
