# =============================================================================
# MATERI 32 - HTTP DASAR (urllib & http.server)
# =============================================================================
#
# PRASYARAT : materi 25 (JSON), materi 29 (threading)
# ESTIMASI  : 45 menit
# FILE      : 03_lanjutan/32_http_dasar.py
#
# PETA BAGIAN:
#   1. urllib.parse: urlencode, parse_qs, urlsplit
#   2. Handler JSON dengan BaseHTTPRequestHandler
#   3. ThreadingHTTPServer di port 0 pada thread daemon
#   4. Request GET dan POST dengan urllib.request
#   5. Demo otomatis: jalankan, minta, lalu matikan
#   6. Mode --server (opsional) dan entry point
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 03_lanjutan/32_http_dasar.py
#
# CATATAN:
#   Demo berjalan offline dan berhenti sendiri; tidak ada input() atau hang.
#   Mode --server sengaja memblokir sampai Ctrl+C, dan hanya dipakai manual.
# =============================================================================

import argparse
import json
import threading
import urllib.parse
import urllib.request
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

HOST = "127.0.0.1"
# Lewati proxy sistem supaya request ke localhost selalu langsung.
PEMBUKA = urllib.request.build_opener(urllib.request.ProxyHandler({}))


# -----------------------------------------------------------------------------
# 1. urllib.parse: urlencode, parse_qs, urlsplit
# -----------------------------------------------------------------------------
def demo_urllib_parse():
    print("=== 1. urllib.parse ===")
    parameter = {"nama": "Andi Budi", "umur": 12}
    kueri = urllib.parse.urlencode(parameter)
    print("urlencode :", kueri)
    print("parse_qs  :", urllib.parse.parse_qs(kueri))
    pecahan = urllib.parse.urlsplit(
        "http://localhost:8000/sapa?nama=Andi#bagian"
    )
    print("urlsplit  : path =", pecahan.path,
          "| query =", pecahan.query, "| fragment =", pecahan.fragment)
    # CATATAN: parse_qs selalu mengembalikan dict berisi list nilai.


# -----------------------------------------------------------------------------
# 2. Handler JSON dengan BaseHTTPRequestHandler
# -----------------------------------------------------------------------------
class Handler(BaseHTTPRequestHandler):
    """Server minimal: GET /sehat, GET /sapa, POST /echo."""

    def _kirim_json(self, status, isi):
        data = json.dumps(isi, sort_keys=True).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        url = urllib.parse.urlsplit(self.path)
        kueri = urllib.parse.parse_qs(url.query)
        if url.path == "/sehat":
            self._kirim_json(200, {"status": "ok", "path": url.path})
        elif url.path == "/sapa":
            nama = kueri.get("nama", ["dunia"])[0]
            self._kirim_json(200, {"nama": nama, "sapaan": "Halo " + nama})
        else:
            self._kirim_json(404, {"error": "tidak ditemukan",
                                   "path": url.path})

    def do_POST(self):
        panjang = int(self.headers.get("Content-Length", 0))
        mentah = self.rfile.read(panjang).decode("utf-8")
        isi = json.loads(mentah) if mentah else {}
        if self.path.split("?")[0] == "/echo":
            self._kirim_json(201, {"diterima": isi, "jumlah": len(isi)})
        else:
            self._kirim_json(404, {"error": "tidak ditemukan"})

    def log_message(self, fmt, *args):
        # Jangan cetak dari thread server: output tetap bersih/deterministik.
        pass


# -----------------------------------------------------------------------------
# 3. ThreadingHTTPServer di port 0 pada thread daemon
# -----------------------------------------------------------------------------
def mulai_server():
    """Port 0 = pilih port bebas; nomor port tidak dicetak."""
    server = ThreadingHTTPServer((HOST, 0), Handler)
    utas = threading.Thread(target=server.serve_forever, daemon=True)
    utas.start()
    return server, utas


# -----------------------------------------------------------------------------
# 4. Request GET dan POST dengan urllib.request
# -----------------------------------------------------------------------------
def minta(method, url, isi=None):
    badan = None
    header = {}
    if isi is not None:
        badan = json.dumps(isi, sort_keys=True).encode("utf-8")
        header["Content-Type"] = "application/json"
    permintaan = urllib.request.Request(
        url, data=badan, headers=header, method=method
    )
    with PEMBUKA.open(permintaan, timeout=3) as respons:
        hasil = json.loads(respons.read().decode("utf-8"))
        return respons.status, hasil


# -----------------------------------------------------------------------------
# 5. Demo otomatis: jalankan, minta, lalu matikan
# -----------------------------------------------------------------------------
def demo():
    demo_urllib_parse()

    print("\n=== 2. Handler JSON (BaseHTTPRequestHandler) ===")
    print("  GET  /sehat         -> status + path")
    print("  GET  /sapa?nama=...  -> sapaan dari query string")
    print("  POST /echo          -> JSON body dikirim balik")
    print("CATATAN: json.dumps(sort_keys=True) membuat urutan kunci tetap.")

    print("\n=== 3. ThreadingHTTPServer di port 0 (daemon) ===")
    server, utas = mulai_server()
    port = server.server_address[1]
    dasar = "http://{}:{}".format(HOST, port)
    print("server berjalan di thread daemon:", utas.daemon)
    try:
        print("\n=== 4. GET dan POST dengan urllib.request ===")
        status, sehat = minta("GET", dasar + "/sehat")
        print("GET  /sehat         :", status, json.dumps(
            sehat, sort_keys=True))
        status, sapa = minta("GET", dasar + "/sapa?nama=Andi%20Budi")
        print("GET  /sapa?nama=... :", status, json.dumps(
            sapa, sort_keys=True))
        status, echo = minta("POST", dasar + "/echo", {"b": 2, "a": 1})
        print("POST /echo          :", status, json.dumps(
            echo, sort_keys=True))
    finally:
        print("\n=== 5. shutdown() dan server_close() di finally ===")
        server.shutdown()
        server.server_close()
        utas.join(timeout=2)
        print("socket sudah ditutup:", server.socket.fileno() == -1)

    print("\n=== 6. Selesai ===")
    print("Semua request selesai offline; tidak ada thread yang tertinggal.")
    # TIPS: selalu pasang shutdown()/server_close() di finally agar tidak hang.


# -----------------------------------------------------------------------------
# 6. Mode --server (opsional) dan entry point
# -----------------------------------------------------------------------------
def main():
    parser = argparse.ArgumentParser(
        description="Dasar HTTP: demo otomatis atau server sungguhan."
    )
    parser.add_argument(
        "--server",
        action="store_true",
        help="jalankan server sungguhan di port 8765 (Ctrl+C untuk berhenti)",
    )
    args = parser.parse_args()

    # Mode sungguhan: `python 03_lanjutan/32_http_dasar.py --server`.
    if args.server:
        server = ThreadingHTTPServer((HOST, 8765), Handler)
        print("Server sungguhan: http://{}:8765/sehat".format(HOST))
        print("Tekan Ctrl+C untuk berhenti.")
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            print("\nserver dihentikan oleh pengguna")
        finally:
            server.server_close()
        return

    demo()


if __name__ == "__main__":
    main()


# =============================================================================
# LATIHAN:
#   1. Tambahkan endpoint GET /tambah?a=3&b=4 yang mengembalikan JSON
#      {"hasil": 7}. Coba lewat urllib.request dengan query dari urlencode.
#   2. Ubah /echo agar menolak body bukan JSON dengan status 400 dan pesan
#      {"error": "body harus JSON"}.
#   3. Buat fungsi `get_json(url)` yang mengembalikan (status, dict) dan
#      menangani HTTPError menjadi (kode, {"error": pesan}).
#   4. Kirim POST /echo dua kali dengan kunci berbeda, lalu cek bahwa
#      sort_keys=True menghasilkan urutan kunci yang sama.
#   5. Ganti Handler.log_message agar mencetak ke stderr hanya pada mode
#      --server, dan tetap diam pada demo otomatis.
#   6. Bandingkan ThreadingHTTPServer dengan HTTPServer: coba request bersamaan
#      dari 3 thread dan jelaskan mengapa yang pertama lebih responsif.
# =============================================================================
