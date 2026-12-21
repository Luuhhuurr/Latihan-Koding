/*
 * =============================================================================
 * MATERI 35 - PROYEK 3: REST API BUKU
 * =============================================================================
 *
 * PRASYARAT : materi 18 (exception), 23 (JSON manual), 26 (thread),
 *             27 (konkurensi), 30 (HttpServer & HttpClient)
 * ESTIMASI  : 120 menit
 * FILE      : 04_proyek/35_proyek_rest_api.java
 *
 * PETA BAGIAN:
 *   1. Model Buku & state bersama ConcurrentHashMap + AtomicInteger
 *   2. Parser JSON minimal & helper response
 *   3. Router CRUD: GET, POST, PUT, DELETE + status code
 *   4. Mode demo: server di port 0, tes via HttpClient, lalu stop(0)
 *   5. Mode server sungguhan: --port 8080
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 04_proyek/35_proyek_rest_api.java
 *   java -cp out ProyekRestApi                  (demo otomatis, selesai sendiri)
 *   java -cp out ProyekRestApi --port 8080      (server; buka /buku di browser)
 *
 * CATATAN:
 *   REST memakai `com.sun.net.httpserver.HttpServer` dari JDK (tanpa framework).
 *   State dibungkus ConcurrentHashMap karena tiap request bisa dilayani thread
 *   berbeda; `AtomicInteger` memberi id unik. Kunci diurutkan sebelum dicetak.
 *   Demo memakai `127.0.0.1:0`, mengirim 7 request dengan `HttpClient`, lalu
 *   memanggil `server.stop(0)` di `finally`. Tidak ada port yang ditinggalkan.
 * =============================================================================
 */

import com.sun.net.httpserver.HttpExchange;
import com.sun.net.httpserver.HttpHandler;
import com.sun.net.httpserver.HttpServer;
import java.io.IOException;
import java.io.OutputStream;
import java.net.InetSocketAddress;
import java.net.URI;
import java.net.http.HttpClient;
import java.net.http.HttpRequest;
import java.net.http.HttpResponse;
import java.nio.charset.StandardCharsets;
import java.util.List;

class ProyekRestApi {
    // -------------------------------------------------------------------------
    // 1. Model Buku & state bersama
    // -------------------------------------------------------------------------
    // record cocok untuk Buku karena nilainya tidak diubah, melainkan diganti.
    static record Buku(String judul, String penulis) {
    }

    static record Respons(int status, String body) {
    }

    static record Kasus(String label, String method, String path, String body) {
    }

    static final class Toko {
        final java.util.concurrent.ConcurrentHashMap<Integer, Buku> db =
                new java.util.concurrent.ConcurrentHashMap<>();
        final java.util.concurrent.atomic.AtomicInteger nextId =
                new java.util.concurrent.atomic.AtomicInteger(3);

        void isiAwal() {
            db.put(1, new Buku("Java dasar", "Anonim"));
            db.put(2, new Buku("Concurrency", "Anonim"));
        }

        // ConcurrentHashMap tidak terurut: urutkan kunci sebelum dikembalikan.
        String daftarJson() {
            StringBuilder sb = new StringBuilder("[");
            boolean pertama = true;
            for (int id : db.keySet().stream().sorted().toList()) {
                if (!pertama) {
                    sb.append(", ");
                }
                pertama = false;
                sb.append(bukuJson(id, db.get(id)));
            }
            return sb.append(']').toString();
        }

        Respons tidakAda() {
            return new Respons(404, "{\"error\":\"buku tidak ditemukan\"}");
        }

        // ---------------------------------------------------------------------
        // 3. Router CRUD
        // ---------------------------------------------------------------------
        Respons tangani(String method, String path, String body) {
            if (path.equals("/buku")) {
                return switch (method) {
                    case "GET" -> new Respons(200, daftarJson());
                    case "POST" -> buat(body);
                    default -> new Respons(405, "{\"error\":\"method tidak didukung\"}");
                };
            }

            if (path.startsWith("/buku/")) {
                String teksId = path.substring("/buku/".length());
                int id;
                try {
                    id = Integer.parseInt(teksId);
                } catch (NumberFormatException e) {
                    return new Respons(404, "{\"error\":\"id bukan angka\"}");
                }
                return switch (method) {
                    case "GET" -> {
                        Buku b = db.get(id);
                        yield b == null ? tidakAda() : new Respons(200, bukuJson(id, b));
                    }
                    case "PUT" -> ubah(id, body);
                    case "DELETE" -> db.remove(id) != null
                            ? new Respons(204, "")
                            : tidakAda();
                    default -> new Respons(405, "{\"error\":\"method tidak didukung\"}");
                };
            }
            return new Respons(404, "{\"error\":\"rute tidak ditemukan\"}");
        }

        Respons buat(String body) {
            String judul = ambilField(body, "judul");
            String penulis = ambilField(body, "penulis");
            if (judul == null || penulis == null || judul.isBlank() || penulis.isBlank()) {
                return new Respons(400, "{\"error\":\"judul dan penulis wajib ada\"}");
            }
            int id = nextId.getAndIncrement();
            Buku b = new Buku(judul, penulis);
            db.put(id, b);
            return new Respons(201, bukuJson(id, b));
        }

        // PUT mengubah field yang dikirim; field yang absen dibiarkan.
        Respons ubah(int id, String body) {
            Buku lama = db.get(id);
            if (lama == null) {
                return tidakAda();
            }
            String judul = ambilField(body, "judul");
            String penulis = ambilField(body, "penulis");
            if (judul == null && penulis == null) {
                return new Respons(400, "{\"error\":\"tidak ada field yang diubah\"}");
            }
            if (judul != null && judul.isBlank()) {
                return new Respons(400, "{\"error\":\"judul kosong\"}");
            }
            if (penulis != null && penulis.isBlank()) {
                return new Respons(400, "{\"error\":\"penulis kosong\"}");
            }
            Buku baru = new Buku(judul == null ? lama.judul() : judul,
                    penulis == null ? lama.penulis() : penulis);
            db.put(id, baru);
            return new Respons(200, bukuJson(id, baru));
        }
    }

    // -------------------------------------------------------------------------
    // 2. Parser JSON minimal & helper response
    // -------------------------------------------------------------------------
    // Cukup untuk body {"judul": "...", "penulis": "..."} tanpa library.
    static String escapeJson(String teks) {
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

    static String unescapeJson(String raw, int mulai) {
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

    static String bacaField(String body, String key) {
        String penanda = "\"" + key + "\":";
        int pos = body.indexOf(penanda);
        if (pos < 0) {
            throw new IllegalArgumentException("field " + key + " hilang");
        }
        int i = pos + penanda.length();
        while (i < body.length() && Character.isWhitespace(body.charAt(i))) {
            i++;
        }
        if (i < body.length() && body.charAt(i) == '"') {
            return unescapeJson(body, i);
        }
        int akhir = i;
        while (akhir < body.length() && body.charAt(akhir) != ',' && body.charAt(akhir) != '}') {
            akhir++;
        }
        return body.substring(i, akhir).trim();
    }

    // Field absen dibedakan dari field kosong, supaya PUT bisa 400.
    static String ambilField(String body, String key) {
        try {
            return bacaField(body, key);
        } catch (IllegalArgumentException e) {
            return null;
        }
    }

    static String bukuJson(int id, Buku b) {
        return "{\"id\": " + id + ", \"judul\": \"" + escapeJson(b.judul())
                + "\", \"penulis\": \"" + escapeJson(b.penulis()) + "\"}";
    }

    static void tanganiExchange(HttpExchange exchange, Toko toko) throws IOException {
        try {
            String method = exchange.getRequestMethod();
            String path = exchange.getRequestURI().getPath();
            String body = new String(exchange.getRequestBody().readAllBytes(), StandardCharsets.UTF_8);
            Respons res = toko.tangani(method, path, body);
            if (res.status() == 204) {
                exchange.sendResponseHeaders(204, -1); // -1 = tidak ada body
            } else {
                byte[] out = res.body().getBytes(StandardCharsets.UTF_8);
                exchange.getResponseHeaders().add("Content-Type", "application/json; charset=utf-8");
                exchange.sendResponseHeaders(res.status(), out.length);
                try (OutputStream os = exchange.getResponseBody()) {
                    os.write(out);
                }
            }
        } finally {
            exchange.close();
        }
    }

    static HttpServer buatServer(int port, Toko toko) throws IOException {
        HttpServer server = HttpServer.create(new InetSocketAddress("127.0.0.1", port), 0);
        // Satu context "/" suffices; routing CRUD dilakukan di `tangani`.
        HttpHandler handler = exchange -> tanganiExchange(exchange, toko);
        server.createContext("/", handler);
        return server;
    }

    // -------------------------------------------------------------------------
    // 4. Mode demo: server port 0 + 7 request via HttpClient
    // -------------------------------------------------------------------------
    static void demo() throws IOException, InterruptedException {
        Toko toko = new Toko();
        toko.isiAwal();
        HttpServer server = buatServer(0, toko);
        int port = server.getAddress().getPort();
        String base = "http://127.0.0.1:" + port;

        System.out.println("=== MODE DEMO: REST API di " + base + " ===");
        server.start();
        try {
            HttpClient client = HttpClient.newHttpClient();
            List<Kasus> kasus = List.of(
                    new Kasus("1. daftar awal", "GET", "/buku", ""),
                    new Kasus("2. buat buku", "POST", "/buku",
                            "{\"judul\": \"Java lanjutan\", \"penulis\": \"Budi\"}"),
                    new Kasus("3. POST invalid (400)", "POST", "/buku",
                            "{\"judul\": \"\", \"penulis\": \"\"}"),
                    new Kasus("4. ambil id 3", "GET", "/buku/3", ""),
                    new Kasus("5. ubah id 1", "PUT", "/buku/1",
                            "{\"judul\": \"Java dasar edisi 2\"}"),
                    new Kasus("6. hapus id 2", "DELETE", "/buku/2", ""),
                    new Kasus("7. ambil id 2 (404)", "GET", "/buku/2", ""));

            for (Kasus k : kasus) {
                HttpRequest.BodyPublisher publisher = (k.method().equals("GET") || k.method().equals("DELETE"))
                        ? HttpRequest.BodyPublishers.noBody()
                        : HttpRequest.BodyPublishers.ofString(k.body(), StandardCharsets.UTF_8);
                HttpRequest req = HttpRequest.newBuilder(URI.create(base + k.path()))
                        .method(k.method(), publisher)
                        .build();
                HttpResponse<String> res = client.send(req, HttpResponse.BodyHandlers.ofString());
                System.out.println("  " + k.label());
                System.out.println("    <- " + res.statusCode());
                if (!res.body().isBlank()) {
                    System.out.println("    <- " + res.body());
                }
            }
        } finally {
            server.stop(0);
        }

        System.out.println("\n=== STATE AKHIR ===");
        System.out.println("  " + toko.daftarJson());
        System.out.println("\nserver demo dimatikan setelah 7 request.");
        System.out.println("Status didukung: 200, 201, 204, 400, 404, 405.");
    }

    // -------------------------------------------------------------------------
    // 5. Mode server sungguhan
    // -------------------------------------------------------------------------
    static void jalankanServer(int port) throws IOException {
        Toko toko = new Toko();
        toko.isiAwal();
        HttpServer server = buatServer(port, toko);
        server.start();
        System.out.println("server sungguhan di http://127.0.0.1:" + port
                + "/buku (Ctrl+C untuk stop)");
        // Thread dispatcher HttpServer bukan daemon, jadi program tetap hidup.
    }

    public static void main(String[] args) {
        try {
            if (args.length == 2 && args[0].equals("--port")) {
                jalankanServer(Integer.parseInt(args[1]));
            } else {
                demo();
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
// 1. [Mudah]    Tambahkan rute `GET /` yang mengembalikan daftar endpoint
//               dalam JSON tanpa mengubah rute yang sudah ada.
// 2. [Mudah]    Beri status 400 jika `POST /buku` menerima JSON tanpa kurung
//               kurawal, bukan sekadar field kosong.
// 3. [Sedang]   Tambahkan `PATCH /buku/{id}` yang hanya mengubah field yang
//               dikirim, lalu jelaskan bedanya dengan PUT di komentar.
// 4. [Sedang]   Ganti ConcurrentHashMap dengan Collections.synchronizedMap
//               (TreeMap) dan bandingkan performa serta urutan keluarannya.
// 5. [Tantangan] Set executor berupa thread pool pada server, kirim 7 request
//               secara paralel dari demo, lalu pastikan id tetap unik dan
//               state konsisten sebelum `server.stop(0)`.
// =============================================================================
