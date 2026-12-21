/*
 * =============================================================================
 * MATERI 30 - HTTP DASAR DENGAN HTTPSERVER
 * =============================================================================
 *
 * PRASYARAT : materi 10 (String), materi 18 (exception & try-with-resources)
 * ESTIMASI  : 55 menit
 * FILE      : 03_lanjutan/30_http_dasar.java
 *
 * PETA BAGIAN:
 *   1. HttpServer (modul jdk.httpserver) dan port sementara
 *   2. Handler /health
 *   3. Parsing query dan handler /angka
 *   4. JSON manual dan handler /echo
 *   5. Menguji server dengan HttpClient
 *   6. stop(0) di blok finally
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 03_lanjutan/30_http_dasar.java
 *   java -cp out HttpDasar
 *
 * CATATAN:
 *   `com.sun.net.httpserver` adalah bagian dari JDK (modul jdk.httpserver),
 *   bukan dependency eksternal. Bind ke `127.0.0.1` port `0` supaya sistem
 *   memberi port bebas dan tidak bentrok. Klien memakai HttpClient (java.net.http).
 *   Server WAJIB dihentikan di `finally` dengan server.stop(0), kalau tidak
 *   program tidak akan keluar karena thread server masih hidup.
 * =============================================================================
 */

import com.sun.net.httpserver.HttpExchange;
import com.sun.net.httpserver.HttpServer;
import java.io.IOException;
import java.io.OutputStream;
import java.net.InetSocketAddress;
import java.net.URI;
import java.net.URLDecoder;
import java.net.URLEncoder;
import java.net.http.HttpClient;
import java.net.http.HttpRequest;
import java.net.http.HttpResponse;
import java.nio.charset.StandardCharsets;
import java.util.LinkedHashMap;
import java.util.Map;

class HttpDasar {
    // Menulis response JSON sederhana. Content-Length diambil dari panjang
    // byte UTF-8, bukan panjang karakter, supaya teks Indonesia tidak putus.
    private static void json(HttpExchange exchange, int status, String body) throws IOException {
        byte[] data = body.getBytes(StandardCharsets.UTF_8);
        exchange.getResponseHeaders().set("Content-Type", "application/json; charset=utf-8");
        exchange.sendResponseHeaders(status, data.length);
        try (OutputStream os = exchange.getResponseBody()) {
            os.write(data);
        }
    }

    // Query string dipecah menjadi pasangan kunci=nilai. URLDecoder mengubah
    // '%20' dan '+' kembali jadi spasi serta memulihkan karakter UTF-8.
    private static Map<String, String> query(String raw) {
        Map<String, String> hasil = new LinkedHashMap<>();
        if (raw == null || raw.isEmpty()) {
            return hasil;
        }
        for (String pasangan : raw.split("&")) {
            int posisi = pasangan.indexOf('=');
            String kunci = posisi < 0 ? pasangan : pasangan.substring(0, posisi);
            String nilai = posisi < 0 ? "" : pasangan.substring(posisi + 1);
            hasil.put(URLDecoder.decode(kunci, StandardCharsets.UTF_8),
                    URLDecoder.decode(nilai, StandardCharsets.UTF_8));
        }
        return hasil;
    }

    // JSON ditulis manual: minimal escape backslash, tanda kutip, dan kontrol
    // baris. Untuk aplikasi nyata gunakan library JSON yang sudah teruji.
    private static String jsonString(String teks) {
        return "\"" + teks
                .replace("\\", "\\\\")
                .replace("\"", "\\\"")
                .replace("\n", "\\n")
                .replace("\r", "\\r")
                .replace("\t", "\\t") + "\"";
    }

    // Satu permintaan GET dicetak: target, status, dan body. Port tidak dicetak
    // supaya output tetap deterministik walaupun port-nya dipilih sistem.
    private static void get(HttpClient client, URI uri) {
        try {
            HttpRequest request = HttpRequest.newBuilder(uri).GET().build();
            HttpResponse<String> response = client.send(request,
                    HttpResponse.BodyHandlers.ofString(StandardCharsets.UTF_8));
            String target = uri.getRawPath()
                    + (uri.getRawQuery() == null ? "" : "?" + uri.getRawQuery());
            System.out.println("  GET " + target + " -> " + response.statusCode());
            System.out.println("  body: " + response.body());
        } catch (Exception e) {
            System.out.println("  GET gagal: " + e.getClass().getSimpleName());
        }
    }

    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. HttpServer & port sementara
        // ---------------------------------------------------------------------
        // HttpServer.create(alamat, backlog). Port 0 berarti "pilihkan port
        // bebas apa saja". Kita tidak mencetak nomor port agar output stabil.
        System.out.println("=== 1. HttpServer ===");
        System.out.println("  modul: jdk.httpserver (bawaan JDK)");
        System.out.println("  bind : 127.0.0.1:0 (port dipilih sistem)");
        HttpServer server;
        try {
            server = HttpServer.create(new InetSocketAddress("127.0.0.1", 0), 0);
        } catch (IOException e) {
            System.out.println("  gagal membuat server: " + e.getMessage());
            return;
        }

        // ---------------------------------------------------------------------
        // 2. Handler /health
        // ---------------------------------------------------------------------
        // createContext(path, handler) memetakan path ke pengolah. Handler
        // menerima HttpExchange (request + response). Method selain GET ditolak
        // dengan status 405.
        server.createContext("/health", exchange -> {
            if (!"GET".equals(exchange.getRequestMethod())) {
                json(exchange, 405, "{\"error\":\"metode tidak didukung\"}");
                return;
            }
            json(exchange, 200, "{\"status\":\"ok\"}");
        });

        // ---------------------------------------------------------------------
        // 3. Parsing query dan handler /angka
        // ---------------------------------------------------------------------
        // Contoh: /angka?nilai=7. Parameter yang hilang atau bukan angka
        // menghasilkan 400 + pesan error, bukan exception yang membunuh server.
        server.createContext("/angka", exchange -> {
            Map<String, String> parameter = query(exchange.getRequestURI().getRawQuery());
            String teks = parameter.get("nilai");
            if (teks == null) {
                json(exchange, 400, "{\"error\":\"parameter nilai wajib ada\"}");
                return;
            }
            try {
                int nilai = Integer.parseInt(teks);
                json(exchange, 200,
                        "{\"nilai\":" + nilai + ",\"kali2\":" + (nilai * 2) + "}");
            } catch (NumberFormatException e) {
                json(exchange, 400, "{\"error\":\"nilai bukan angka\"}");
            }
        });

        // ---------------------------------------------------------------------
        // 4. JSON manual dan handler /echo
        // ---------------------------------------------------------------------
        // /echo?pesan=... mengembalikan pesan yang sama. Nilai query sudah
        // di-decode, lalu di-escape lagi saat ditulis ke dalam string JSON.
        server.createContext("/echo", exchange -> {
            Map<String, String> parameter = query(exchange.getRequestURI().getRawQuery());
            String pesan = parameter.getOrDefault("pesan", "");
            json(exchange, 200, "{\"pesan\":" + jsonString(pesan) + "}");
        });

        // ---------------------------------------------------------------------
        // 5. Uji dengan HttpClient
        // ---------------------------------------------------------------------
        // HttpClient.newHttpClient() cukup untuk satu permintaan. Kita kirim
        // empat GET berurutan: sukses, angka, angka invalid, dan echo.
        try {
            server.start();
            System.out.println("\n=== 5. Uji dengan HttpClient ===");
            System.out.println("  server aktif: " + (server.getAddress().getPort() > 0));
            HttpClient client = HttpClient.newHttpClient();
            String alamat = "http://127.0.0.1:" + server.getAddress().getPort();

            get(client, URI.create(alamat + "/health"));
            get(client, URI.create(alamat + "/angka?nilai=7"));
            get(client, URI.create(alamat + "/angka?nilai=ops"));
            String pesan = "halo dunia \"Java\"";
            String terenkripsi = URLEncoder.encode(pesan, StandardCharsets.UTF_8);
            get(client, URI.create(alamat + "/echo?pesan=" + terenkripsi));
        } finally {
            // -----------------------------------------------------------------
            // 6. stop(0) di finally
            // -----------------------------------------------------------------
            // stop(0) menutup server segera. finally menjamin ini terjadi
            // walaupun ada exception saat menguji, sehingga JVM bisa keluar.
            server.stop(0);
            System.out.println("\n=== 6. stop(0) ===");
            System.out.println("  server dihentikan di finally sebelum program selesai.");
        }
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tambahkan handler /versi yang mengembalikan {"versi":1}.
// 2. [Mudah]    Ubah /angka supaya menghasilkan kali3, lalu uji dengan nilai=4.
// 3. [Sedang]   Tambahkan handler /jumlah?a=3&b=9 yang mengembalikan hasil
//               penjumlahan, lengkap dengan validasi parameter wajib.
// 4. [Sedang]   Kirim satu POST ke /echo memakai HttpClient.newBuilder() dan
//               BodyPublishers.ofString(...), lalu baca body-nya.
// 5. [Tantangan] Buat handler /tabel yang mengembalikan array JSON manual dari
//               dua baris data, lalu uji bahwa klien menerima status 200.
// =============================================================================
