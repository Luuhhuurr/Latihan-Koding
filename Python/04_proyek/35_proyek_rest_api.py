# =============================================================================
# MATERI 35 - PROYEK 3: REST API BUKU
# =============================================================================
#
# PRASYARAT : materi 25 (JSON), materi 26 (http.server), materi 28 (threading)
# ESTIMASI  : 90 menit
# FILE      : 04_proyek/35_proyek_rest_api.py
#
# PETA BAGIAN:
#   1. Penyimpanan in-memory TokoBuku
#   2. Validasi payload & penulisan response JSON
#   3. Handler http.server & routing REST
#   4. Mode server dengan argparse
#   5. Mode demo dengan urllib.request
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 04_proyek/35_proyek_rest_api.py
#   python 04_proyek/35_proyek_rest_api.py --server --port 8080
#
# CATATAN:
#   Demo memakai port 0 lalu shutdown()/server_close() di finally: tidak hang.
#   Semua response JSON memakai sort_keys=True agar output deterministik.
# =============================================================================

# -----------------------------------------------------------------------------
# 1. Penyimpanan in-memory TokoBuku
# -----------------------------------------------------------------------------

import argparse
import json
import sys
import threading
import urllib.error
import urllib.request
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import urlsplit

BATAS_BODY = 1 << 20  # 1 MiB, cukup untuk demo ini
KUNCI_DIIZINKAN = "GET, POST, PUT, DELETE"


def validasi_id(nilai: object) -> int:
    """Id buku harus bilangan bulat positif."""
    try:
        task_id = int(str(nilai).strip())
    except (TypeError, ValueError):
        raise ValueError("ID harus bilangan bulat positif") from None
    if task_id < 1:
        raise ValueError("ID harus lebih besar dari 0")
    return task_id


class TokoBuku:
    """Data buku disimpan di memori; kunci dictionary = id buku."""

    def __init__(self) -> None:
        self._data: dict[int, dict] = {}
        self._next_id = 1
        self._lock = threading.Lock()

    def seed(self) -> None:
        """Isi awal agar demo tidak mulai dari toko kosong."""
        self.tambah(
            {
                "judul": "Pemrograman Python",
                "penulis": "Tim Latihan",
                "stok": 5,
            }
        )
        self.tambah(
            {"judul": "Struktur Data", "penulis": "Andi", "stok": 3}
        )

    def tambah(self, payload: dict) -> dict:
        with self._lock:
            buku = {"id": self._next_id, **payload}
            self._next_id += 1
            self._data[buku["id"]] = buku
            return dict(buku)

    def semua(self) -> list[dict]:
        with self._lock:
            return [dict(self._data[key]) for key in sorted(self._data)]

    def ambil(self, task_id: int) -> dict | None:
        with self._lock:
            buku = self._data.get(task_id)
            return dict(buku) if buku is not None else None

    def ubah(self, task_id: int, payload: dict) -> dict | None:
        with self._lock:
            if task_id not in self._data:
                return None
            buku = {"id": task_id, **payload}
            self._data[task_id] = buku
            return dict(buku)

    def hapus(self, task_id: int) -> dict | None:
        with self._lock:
            buku = self._data.pop(task_id, None)
            return dict(buku) if buku is not None else None


# -----------------------------------------------------------------------------
# 2. Validasi payload & penulisan response JSON
# -----------------------------------------------------------------------------

def validasi_payload(data: object) -> dict:
    """Pastikan body POST/PUT memuat judul, penulis, dan stok yang sah."""
    if not isinstance(data, dict):
        raise ValueError("payload harus berupa objek JSON")
    judul = data.get("judul")
    penulis = data.get("penulis")
    stok = data.get("stok")
    if not isinstance(judul, str) or not judul.strip():
        raise ValueError("judul wajib diisi")
    if not isinstance(penulis, str) or not penulis.strip():
        raise ValueError("penulis wajib diisi")
    if type(stok) is not int or stok < 0:
        raise ValueError("stok harus bilangan bulat >= 0")
    return {"judul": judul.strip(), "penulis": penulis.strip(), "stok": stok}


def buat_handler(toko: TokoBuku) -> type[BaseHTTPRequestHandler]:
    """Buat kelas handler yang memakai toko tertentu (tanpa global)."""

    class BukuHandler(BaseHTTPRequestHandler):
        server_version = "BukuAPI/1.0"

        def do_GET(self) -> None:
            self._layani()

        def do_POST(self) -> None:
            self._layani()

        def do_PUT(self) -> None:
            self._layani()

        def do_DELETE(self) -> None:
            self._layani()

        def send_error(
            self,
            code: int,
            message: str | None = None,
            explain: str | None = None,
        ) -> None:
            # PERINGATAN: method tanpa handler menghasilkan 501; ubah ke 405.
            if code == 501:
                self._kirim(
                    405,
                    {"error": "method tidak diizinkan"},
                    {"Allow": KUNCI_DIIZINKAN},
                )
            else:
                super().send_error(code, message, explain)

        def log_message(self, format: str, *args: object) -> None:
            """Diamkan log default agar output demo tetap rapi."""
            return

        def _kirim(
            self,
            status: int,
            data: object | None = None,
            header_tambahan: dict[str, str] | None = None,
        ) -> None:
            isi = (
                b""
                if data is None
                else json.dumps(
                    data, sort_keys=True, ensure_ascii=False
                ).encode("utf-8")
            )
            self.send_response(status)
            if data is not None:
                self.send_header(
                    "Content-Type", "application/json; charset=utf-8"
                )
            self.send_header("Content-Length", str(len(isi)))
            for kunci, nilai in (header_tambahan or {}).items():
                self.send_header(kunci, nilai)
            self.end_headers()
            if isi and self.command != "HEAD":
                self.wfile.write(isi)

        def _baca_payload(self) -> dict:
            try:
                panjang = int(self.headers.get("Content-Length", "0"))
            except (TypeError, ValueError):
                raise ValueError("Content-Length tidak valid") from None
            if panjang < 1 or panjang > BATAS_BODY:
                raise ValueError("ukuran body harus 1..1048576 byte")
            try:
                data = json.loads(self.rfile.read(panjang).decode("utf-8"))
            except (UnicodeDecodeError, json.JSONDecodeError):
                raise ValueError("body harus JSON yang valid") from None
            return validasi_payload(data)

        def _layani(self) -> None:
            bagian = urlsplit(self.path).path.strip("/").split("/")
            if bagian[0] != "buku":
                self._kirim(404, {"error": "endpoint tidak ditemukan"})
                return

            if len(bagian) == 1:
                if self.command == "GET":
                    self._kirim(200, {"data": toko.semua()})
                elif self.command == "POST":
                    try:
                        payload = self._baca_payload()
                    except ValueError as exc:
                        self._kirim(400, {"error": str(exc)})
                        return
                    self._kirim(201, {"data": toko.tambah(payload)})
                else:
                    self._kirim(
                        405,
                        {"error": "method tidak diizinkan di /buku"},
                        {"Allow": "GET, POST"},
                    )
                return

            if len(bagian) == 2:
                try:
                    task_id = validasi_id(bagian[1])
                except ValueError as exc:
                    self._kirim(400, {"error": str(exc)})
                    return

                if self.command == "GET":
                    buku = toko.ambil(task_id)
                    if buku is None:
                        self._kirim(404, {"error": "buku tidak ditemukan"})
                    else:
                        self._kirim(200, {"data": buku})
                elif self.command == "PUT":
                    try:
                        payload = self._baca_payload()
                    except ValueError as exc:
                        self._kirim(400, {"error": str(exc)})
                        return
                    buku = toko.ubah(task_id, payload)
                    if buku is None:
                        self._kirim(404, {"error": "buku tidak ditemukan"})
                    else:
                        self._kirim(200, {"data": buku})
                elif self.command == "DELETE":
                    buku = toko.hapus(task_id)
                    if buku is None:
                        self._kirim(404, {"error": "buku tidak ditemukan"})
                    else:
                        self._kirim(
                            200, {"data": buku, "pesan": "buku dihapus"}
                        )
                else:
                    self._kirim(
                        405,
                        {"error": "method tidak diizinkan di /buku/{id}"},
                        {"Allow": "GET, PUT, DELETE"},
                    )
                return

            # TIPS: path dengan segmen lebih banyak dianggap tidak dikenal.
            self._kirim(404, {"error": "endpoint tidak ditemukan"})

    return BukuHandler


# -----------------------------------------------------------------------------
# 4. Mode server dengan argparse
# -----------------------------------------------------------------------------

def main(argv: list[str] | None = None) -> int:
    """Tanpa argumen jalankan demo; --server menyalakan server sungguhan."""
    argumen = list(sys.argv[1:] if argv is None else argv)
    if not argumen:
        jalankan_demo()
        return 0

    parser = argparse.ArgumentParser(
        description="REST API buku memakai http.server (standard library)."
    )
    parser.add_argument(
        "--server", action="store_true", help="jalankan server sungguhan"
    )
    parser.add_argument("--port", type=int, default=8080, help="port server")
    args = parser.parse_args(argumen)

    if not args.server:
        jalankan_demo()
        return 0
    if not 1 <= args.port <= 65535:
        print("Error: port harus antara 1 sampai 65535", file=sys.stderr)
        return 1

    toko = TokoBuku()
    toko.seed()
    alamat = ("127.0.0.1", args.port)
    server = ThreadingHTTPServer(alamat, buat_handler(toko))
    print(f"Server berjalan di http://127.0.0.1:{args.port}")
    print("Coba: curl http://127.0.0.1:{}/buku".format(args.port))
    print("Tekan Ctrl+C untuk berhenti.")
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nServer dihentikan dengan Ctrl+C.")
    finally:
        server.server_close()
    return 0


# -----------------------------------------------------------------------------
# 5. Mode demo dengan urllib.request
# -----------------------------------------------------------------------------

def kirim_permintaan(
    base: str, method: str, path: str, payload: dict | None = None
) -> tuple[int, object]:
    """Kirim satu request; kembalikan (status, body JSON yang sudah diurai)."""
    data = None
    header = {}
    if payload is not None:
        teks = json.dumps(payload, sort_keys=True, ensure_ascii=False)
        data = teks.encode("utf-8")
        header["Content-Type"] = "application/json"
    request = urllib.request.Request(
        base + path, data=data, headers=header, method=method
    )
    try:
        with urllib.request.urlopen(request, timeout=3) as respons:
            status = respons.status
            teks = respons.read().decode("utf-8")
    except urllib.error.HTTPError as exc:
        status = exc.code
        teks = exc.read().decode("utf-8")
    isi = json.loads(teks) if teks.strip() else {}
    return status, isi


def jalankan_demo() -> None:
    """Server di port 0 pada thread daemon, dimatikan di blok finally."""
    print("=== MODE DEMO: REST API Buku (ThreadingHTTPServer) ===")
    toko = TokoBuku()
    toko.seed()
    server = ThreadingHTTPServer(("127.0.0.1", 0), buat_handler(toko))
    utas = threading.Thread(target=server.serve_forever, daemon=True)
    utas.start()
    try:
        base = "http://127.0.0.1:{}".format(server.server_address[1])
        contoh = (
            ("GET", "/buku", None),
            ("GET", "/buku/1", None),
            (
                "POST",
                "/buku",
                {"judul": "Belajar HTTP", "penulis": "Rina", "stok": 7},
            ),
            ("POST", "/buku", {"judul": "", "penulis": "Rina", "stok": 1}),
            (
                "PUT",
                "/buku/1",
                {"judul": "Python Edisi 2", "penulis": "Tim", "stok": 10},
            ),
            (
                "PUT",
                "/buku/99",
                {"judul": "Tak Ada", "penulis": "Andi", "stok": 1},
            ),
            ("DELETE", "/buku/2", None),
            ("DELETE", "/buku/2", None),
            ("GET", "/buku/abc", None),
            ("PATCH", "/buku", {"stok": 1}),
            ("GET", "/tidak-ada", None),
            ("GET", "/buku", None),
        )
        for method, path, payload in contoh:
            status, isi = kirim_permintaan(base, method, path, payload)
            print(f"\n{method} {path} -> {status}")
            teks = json.dumps(
                isi, sort_keys=True, ensure_ascii=False, indent=2
            )
            print(teks)
    finally:
        # CATATAN: shutdown() harus dipanggil dari thread selain serve_forever.
        server.shutdown()
        server.server_close()
        utas.join(timeout=2)
    print("\nDemo selesai; server dimatikan (shutdown + server_close).")


if __name__ == "__main__":
    raise SystemExit(main())
# =============================================================================
# LATIHAN:
#   1. Tambahkan endpoint GET /buku?judul=python untuk pencarian berdasarkan
#      query parameter.
#   2. Tambahkan field `tahun` dan validasi rentang tahun yang masuk akal.
#   3. Ganti penyimpanan in-memory dengan file JSON agar data tetap ada setelah
#      server dimatikan.
#   4. Tambahkan endpoint PATCH /buku/{id}/stok untuk menambah/mengurangi stok.
#   5. Tulis unit test untuk semua endpoint, termasuk status 400/404/405.
# =============================================================================
