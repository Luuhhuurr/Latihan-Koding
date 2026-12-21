// =============================================================================
// MATERI 26 - HTTP DASAR (net/http, handler, routing, JSON API)
// =============================================================================
//
// PRASYARAT : materi 19 (interface), materi 25 (JSON)
// ESTIMASI  : 45 menit
// FILE      : 03_lanjutan/26_http_dasar.go
//
// PETA BAGIAN:
//   1. Handler & http.ResponseWriter / *http.Request
//   2. ServeMux: routing dengan method & path parameter (Go 1.22+)
//   3. Mengirim respons JSON
//   4. Membaca query string & request body JSON
//   5. Menguji handler dengan httptest (tanpa membuka port)
//   6. Menjalankan server sungguhan dengan http.ListenAndServe
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 03_lanjutan/26_http_dasar.go
//
// CATATAN:
//   File ini memakai httptest supaya demo langsung selesai tanpa membuka
//   port. Untuk server sungguhan, lihat komentar di bagian 6.
// =============================================================================

package main

import (
	"encoding/json"
	"fmt"
	"io"
	"net/http"
	"net/http/httptest"
	"strings"
)

type Buku struct {
	ID    int    `json:"id"`
	Judul string `json:"judul"`
	Stok  int    `json:"stok"`
}

// data sederhana di memori (tanpa database)
var daftarBuku = []Buku{
	{ID: 1, Judul: "Pemrograman Go", Stok: 5},
	{ID: 2, Judul: "Struktur Data", Stok: 3},
}

func newMux() *http.ServeMux {
	mux := http.NewServeMux()

	// Handler dengan pattern method + path (Go 1.22+)
	mux.HandleFunc("GET /buku", func(w http.ResponseWriter, r *http.Request) {
		tulisJSON(w, http.StatusOK, daftarBuku)
	})

	// Path parameter {id} diambil dengan r.PathValue("id")
	mux.HandleFunc("GET /buku/{id}", func(w http.ResponseWriter, r *http.Request) {
		id := r.PathValue("id")
		for _, b := range daftarBuku {
			if fmt.Sprint(b.ID) == id {
				tulisJSON(w, http.StatusOK, b)
				return
			}
		}
		tulisJSON(w, http.StatusNotFound, map[string]string{"error": "buku tidak ditemukan"})
	})

	// Query string: /cari?judul=go
	mux.HandleFunc("GET /cari", func(w http.ResponseWriter, r *http.Request) {
		q := r.URL.Query().Get("judul")
		var cocok []Buku
		for _, b := range daftarBuku {
			if strings.Contains(strings.ToLower(b.Judul), strings.ToLower(q)) {
				cocok = append(cocok, b)
			}
		}
		tulisJSON(w, http.StatusOK, map[string]any{
			"query": q,
			"hasil": cocok,
		})
	})

	// POST dengan body JSON
	mux.HandleFunc("POST /buku", func(w http.ResponseWriter, r *http.Request) {
		defer r.Body.Close()
		body, err := io.ReadAll(r.Body)
		if err != nil {
			tulisJSON(w, http.StatusBadRequest, map[string]string{"error": "gagal membaca body"})
			return
		}
		var baru Buku
		if err := json.Unmarshal(body, &baru); err != nil {
			tulisJSON(w, http.StatusBadRequest, map[string]string{"error": "JSON tidak valid"})
			return
		}
		if strings.TrimSpace(baru.Judul) == "" {
			tulisJSON(w, http.StatusUnprocessableEntity, map[string]string{"error": "judul wajib diisi"})
			return
		}
		baru.ID = len(daftarBuku) + 1
		daftarBuku = append(daftarBuku, baru)
		tulisJSON(w, http.StatusCreated, baru)
	})

	return mux
}

// tulisJSON mengatur header Content-Type lalu meng-encode data
func tulisJSON(w http.ResponseWriter, status int, data any) {
	w.Header().Set("Content-Type", "application/json; charset=utf-8")
	w.WriteHeader(status)
	_ = json.NewEncoder(w).Encode(data)
}

func main() {
	mux := newMux()

	// -------------------------------------------------------------------------
	// 1. Handler dasar
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. Handler & ResponseWriter ===")
	halo := http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		fmt.Fprintf(w, "Halo dari %s %s\n", r.Method, r.URL.Path)
	})
	rec := httptest.NewRecorder()
	halo.ServeHTTP(rec, httptest.NewRequest(http.MethodGet, "/", nil))
	fmt.Println("status:", rec.Code)
	fmt.Print("body  : ", rec.Body.String())
	fmt.Println("Header Content-Type:", rec.Header().Get("Content-Type"))

	// -------------------------------------------------------------------------
	// 2-4. Menguji routing & JSON memakai httptest
	// -------------------------------------------------------------------------
	fmt.Println("=== 2. GET /buku ===")
	rec = jalankan(mux, http.MethodGet, "/buku", "")
	fmt.Println("status:", rec.Code)
	fmt.Println("body  :", strings.TrimSpace(rec.Body.String()))

	fmt.Println("\n=== 3. GET /buku/1 ===")
	rec = jalankan(mux, http.MethodGet, "/buku/1", "")
	fmt.Println("status:", rec.Code, "| body:", strings.TrimSpace(rec.Body.String()))

	fmt.Println("\n=== 4. GET /buku/99 (tidak ada) ===")
	rec = jalankan(mux, http.MethodGet, "/buku/99", "")
	fmt.Println("status:", rec.Code, "| body:", strings.TrimSpace(rec.Body.String()))

	fmt.Println("\n=== 5. GET /cari?judul=go ===")
	rec = jalankan(mux, http.MethodGet, "/cari?judul=go", "")
	fmt.Println("status:", rec.Code, "| body:", strings.TrimSpace(rec.Body.String()))

	fmt.Println("\n=== 6. POST /buku ===")
	rec = jalankan(mux, http.MethodPost, "/buku", `{"judul":"Belajar HTTP","stok":7}`)
	fmt.Println("status:", rec.Code, "| body:", strings.TrimSpace(rec.Body.String()))

	fmt.Println("\n=== 7. POST /buku dengan JSON rusak ===")
	rec = jalankan(mux, http.MethodPost, "/buku", `{"judul":`)
	fmt.Println("status:", rec.Code, "| body:", strings.TrimSpace(rec.Body.String()))

	// Method yang tidak terdaftar -> ServeMux otomatis 405
	fmt.Println("\n=== 8. DELETE /buku (tidak terdaftar) ===")
	rec = jalankan(mux, http.MethodDelete, "/buku", "")
	fmt.Println("status:", rec.Code)

	// -------------------------------------------------------------------------
	// 6. Server sungguhan
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 6. Menjalankan server sungguhan ===")
	fmt.Println("Untuk menjalankan server, ganti/tambahkan baris ini di main():")
	fmt.Println(`  http.ListenAndServe(":8080", newMux())`)
	fmt.Println("Lalu buka di browser:")
	fmt.Println("  http://localhost:8080/buku")
	fmt.Println("  http://localhost:8080/buku/1")
	fmt.Println("  http://localhost:8080/cari?judul=go")
	fmt.Println("Atau lewat terminal:")
	fmt.Println(`  curl http://localhost:8080/buku`)
	fmt.Println(`  curl -X POST -d "{\"judul\":\"Buku Baru\",\"stok\":2}" http://localhost:8080/buku`)
}

func jalankan(h http.Handler, method, target, body string) *httptest.ResponseRecorder {
	var reader io.Reader
	if body != "" {
		reader = strings.NewReader(body)
	}
	req := httptest.NewRequest(method, target, reader)
	if body != "" {
		req.Header.Set("Content-Type", "application/json")
	}
	rec := httptest.NewRecorder()
	h.ServeHTTP(rec, req)
	return rec
}

// =============================================================================
// LATIHAN:
//   1. Tambahkan endpoint `PUT /buku/{id}` yang memperbarui stok buku.
//   2. Tambahkan endpoint `DELETE /buku/{id}` yang menghapus buku dan
//      mengembalikan 204 No Content.
//   3. Buat endpoint `GET /sehat` yang mengembalikan `{"status":"ok"}`.
//   4. Tambahkan validasi: stok tidak boleh negatif; kembalikan 400 dengan
//      pesan JSON yang jelas.
//   5. Jalankan server sungguhan di port 8080 lalu uji semua endpoint memakai
//      curl atau browser. Catat status code tiap respons.
// =============================================================================
