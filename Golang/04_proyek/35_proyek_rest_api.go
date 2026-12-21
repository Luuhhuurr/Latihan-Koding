// =============================================================================
// PROYEK 35 - REST API CRUD BUKU (net/http + JSON)
// =============================================================================
//
// PRASYARAT : materi 12, 14, 21, 25, 26, 30
// ESTIMASI  : 100 menit
// FILE      : 04_proyek/35_proyek_rest_api.go
//
// PETA BAGIAN:
//   1. Model & penyimpanan in-memory yang aman (RWMutex)
//   2. Routing REST: GET, POST, PUT, DELETE
//   3. Validasi input & kode status HTTP
//   4. Middleware logging sederhana
//   5. Mode demo (-demo) memakai httptest
//   6. Menjalankan server & mencoba dengan curl
//   +  Latihan pengembangan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 04_proyek/35_proyek_rest_api.go -demo    (uji otomatis, langsung selesai)
//   go run 04_proyek/35_proyek_rest_api.go          (server di :8080)
//
// Endpoint:
//   GET    /buku
//   GET    /buku/{id}
//   POST   /buku
//   PUT    /buku/{id}
//   DELETE /buku/{id}
// =============================================================================

package main

import (
	"encoding/json"
	"flag"
	"fmt"
	"io"
	"log"
	"net/http"
	"net/http/httptest"
	"os"
	"strconv"
	"strings"
	"sync"
	"time"
)

type Buku struct {
	ID      int    `json:"id"`
	Judul   string `json:"judul"`
	Penulis string `json:"penulis"`
	Stok    int    `json:"stok"`
}

type TokoBuku struct {
	mu     sync.RWMutex
	items  map[int]Buku
	nextID int
}

func NewTokoBuku() *TokoBuku {
	return &TokoBuku{items: make(map[int]Buku), nextID: 1}
}

func (t *TokoBuku) Seed() {
	t.Tambah(Buku{Judul: "Pemrograman Go", Penulis: "Tim Latihan", Stok: 5})
	t.Tambah(Buku{Judul: "Struktur Data", Penulis: "Andi", Stok: 3})
}

func (t *TokoBuku) Tambah(b Buku) Buku {
	t.mu.Lock()
	defer t.mu.Unlock()
	b.ID = t.nextID
	t.nextID++
	t.items[b.ID] = b
	return b
}

func (t *TokoBuku) Semua() []Buku {
	t.mu.RLock()
	defer t.mu.RUnlock()
	hasil := make([]Buku, 0, len(t.items))
	for _, b := range t.items {
		hasil = append(hasil, b)
	}
	// urutkan berdasarkan ID (insertion sort sederhana agar tanpa import tambahan)
	for i := 1; i < len(hasil); i++ {
		for j := i; j > 0 && hasil[j-1].ID > hasil[j].ID; j-- {
			hasil[j-1], hasil[j] = hasil[j], hasil[j-1]
		}
	}
	return hasil
}

func (t *TokoBuku) Ambil(id int) (Buku, bool) {
	t.mu.RLock()
	defer t.mu.RUnlock()
	b, ok := t.items[id]
	return b, ok
}

func (t *TokoBuku) Ubah(id int, b Buku) (Buku, bool) {
	t.mu.Lock()
	defer t.mu.Unlock()
	if _, ok := t.items[id]; !ok {
		return Buku{}, false
	}
	b.ID = id
	t.items[id] = b
	return b, true
}

func (t *TokoBuku) Hapus(id int) bool {
	t.mu.Lock()
	defer t.mu.Unlock()
	if _, ok := t.items[id]; !ok {
		return false
	}
	delete(t.items, id)
	return true
}

func tulisJSON(w http.ResponseWriter, status int, data any) {
	w.Header().Set("Content-Type", "application/json; charset=utf-8")
	w.WriteHeader(status)
	_ = json.NewEncoder(w).Encode(data)
}

func tulisError(w http.ResponseWriter, status int, pesan string) {
	tulisJSON(w, status, map[string]string{"error": pesan})
}

func bacaBuku(r *http.Request) (Buku, error) {
	defer r.Body.Close()
	// Batasi ukuran body agar tidak dibanjiri data raksasa
	body := io.LimitReader(r.Body, 1<<20)
	var b Buku
	dec := json.NewDecoder(body)
	dec.DisallowUnknownFields()
	if err := dec.Decode(&b); err != nil {
		return Buku{}, fmt.Errorf("body JSON tidak valid: %w", err)
	}
	b.Judul = strings.TrimSpace(b.Judul)
	b.Penulis = strings.TrimSpace(b.Penulis)
	if b.Judul == "" {
		return Buku{}, fmt.Errorf("judul wajib diisi")
	}
	if b.Stok < 0 {
		return Buku{}, fmt.Errorf("stok tidak boleh negatif")
	}
	return b, nil
}

func newHandler(toko *TokoBuku) http.Handler {
	mux := http.NewServeMux()

	mux.HandleFunc("GET /buku", func(w http.ResponseWriter, r *http.Request) {
		tulisJSON(w, http.StatusOK, map[string]any{"data": toko.Semua()})
	})

	mux.HandleFunc("GET /buku/{id}", func(w http.ResponseWriter, r *http.Request) {
		id, err := strconv.Atoi(r.PathValue("id"))
		if err != nil {
			tulisError(w, http.StatusBadRequest, "ID harus angka")
			return
		}
		b, ok := toko.Ambil(id)
		if !ok {
			tulisError(w, http.StatusNotFound, "buku tidak ditemukan")
			return
		}
		tulisJSON(w, http.StatusOK, map[string]any{"data": b})
	})

	mux.HandleFunc("POST /buku", func(w http.ResponseWriter, r *http.Request) {
		b, err := bacaBuku(r)
		if err != nil {
			tulisError(w, http.StatusBadRequest, err.Error())
			return
		}
		baru := toko.Tambah(b)
		tulisJSON(w, http.StatusCreated, map[string]any{"data": baru})
	})

	mux.HandleFunc("PUT /buku/{id}", func(w http.ResponseWriter, r *http.Request) {
		id, err := strconv.Atoi(r.PathValue("id"))
		if err != nil {
			tulisError(w, http.StatusBadRequest, "ID harus angka")
			return
		}
		b, err := bacaBuku(r)
		if err != nil {
			tulisError(w, http.StatusBadRequest, err.Error())
			return
		}
		hasil, ok := toko.Ubah(id, b)
		if !ok {
			tulisError(w, http.StatusNotFound, "buku tidak ditemukan")
			return
		}
		tulisJSON(w, http.StatusOK, map[string]any{"data": hasil})
	})

	mux.HandleFunc("DELETE /buku/{id}", func(w http.ResponseWriter, r *http.Request) {
		id, err := strconv.Atoi(r.PathValue("id"))
		if err != nil {
			tulisError(w, http.StatusBadRequest, "ID harus angka")
			return
		}
		if !toko.Hapus(id) {
			tulisError(w, http.StatusNotFound, "buku tidak ditemukan")
			return
		}
		w.WriteHeader(http.StatusNoContent)
	})

	return loggingMiddleware(mux)
}

// Middleware: membungkus handler untuk mencatat method, path, status, durasi
func loggingMiddleware(next http.Handler) http.Handler {
	return http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		mulai := time.Now()
		next.ServeHTTP(w, r)
		log.Printf("%s %s selesai dalam %v", r.Method, r.URL.Path, time.Since(mulai).Round(time.Millisecond))
	})
}

func jalankanDemo() {
	fmt.Println("=== Mode demo REST API (httptest) ===")
	toko := NewTokoBuku()
	toko.Seed()
	h := newHandler(toko)

	req := func(method, target, body string) {
		var reader io.Reader
		if body != "" {
			reader = strings.NewReader(body)
		}
		r := httptest.NewRequest(method, target, reader)
		if body != "" {
			r.Header.Set("Content-Type", "application/json")
		}
		w := httptest.NewRecorder()
		h.ServeHTTP(w, r)
		fmt.Printf("\n%s %s -> %d\n", method, target, w.Code)
		if w.Body.Len() > 0 {
			fmt.Print(strings.TrimSpace(w.Body.String()) + "\n")
		}
	}

	req("GET", "/buku", "")
	req("GET", "/buku/1", "")
	req("POST", "/buku", `{"judul":"Belajar HTTP","penulis":"Rina","stok":7}`)
	req("POST", "/buku", `{"judul":"","stok":1}`)
	req("PUT", "/buku/1", `{"judul":"Pemrograman Go Edisi 2","penulis":"Tim Latihan","stok":10}`)
	req("DELETE", "/buku/2", "")
	req("DELETE", "/buku/2", "")
	req("GET", "/buku/99", "")
}

func main() {
	demo := flag.Bool("demo", false, "jalankan uji handler tanpa membuka port")
	addr := flag.String("addr", ":8080", "alamat server")
	flag.Parse()

	if *demo {
		jalankanDemo()
		return
	}

	toko := NewTokoBuku()
	toko.Seed()
	h := newHandler(toko)

	fmt.Printf("Server berjalan di http://localhost%s\n", *addr)
	fmt.Println("Coba dengan curl:")
	fmt.Printf("  curl http://localhost%s/buku\n", *addr)
	fmt.Printf("  curl -X POST -H \"Content-Type: application/json\" -d \"{\\\"judul\\\":\\\"Buku Baru\\\",\\\"penulis\\\":\\\"Sari\\\",\\\"stok\\\":4}\" http://localhost%s/buku\n", *addr)
	fmt.Println("Tekan Ctrl+C untuk berhenti.")
	server := &http.Server{
		Addr:              *addr,
		Handler:           h,
		ReadHeaderTimeout: 5 * time.Second,
	}
	if err := server.ListenAndServe(); err != nil && err != http.ErrServerClosed {
		fmt.Fprintln(os.Stderr, "server error:", err)
		os.Exit(1)
	}
}

// =============================================================================
// LATIHAN PENGEMBANGAN:
//   1. Tambahkan endpoint pencarian `GET /buku?judul=go` (query parameter).
//   2. Tambahkan field `tahun` dan validasi tahun harus 1900..sekarang.
//   3. Ganti penyimpanan in-memory dengan file JSON agar data bertahan setelah
//      server dimatikan.
//   4. Tambahkan endpoint `PATCH /buku/{id}/stok` untuk menambah/mengurangi
//      stok saja.
//   5. Tulis unit test handler memakai httptest untuk semua endpoint, termasuk
//      kasus error 400/404.
// =============================================================================
