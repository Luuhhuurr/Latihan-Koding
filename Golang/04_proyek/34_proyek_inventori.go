// =============================================================================
// PROYEK 34 - SISTEM INVENTORI SEDERHANA (STRUCT, MAP, JSON)
// =============================================================================
//
// PRASYARAT : materi 13 (map), 14 (struct), 15 (method), 25 (json), 31 (sort)
// ESTIMASI  : 90 menit
// FILE      : 04_proyek/34_proyek_inventori.go
//
// PETA BAGIAN:
//   1. Model Produk & gudang
//   2. CRUD: tambah, cari, ubah stok, hapus
//   3. Laporan: nilai stok, stok menipis, urut harga
//   4. Persistensi JSON
//   5. Mode demo & perintah CLI
//   +  Latihan pengembangan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 04_proyek/34_proyek_inventori.go          (mode demo)
//   go run 04_proyek/34_proyek_inventori.go tambah "Kopi" 45000 10
//   go run 04_proyek/34_proyek_inventori.go daftar
//   go run 04_proyek/34_proyek_inventori.go stok 1 +5
//   go run 04_proyek/34_proyek_inventori.go hapus 2
//
// Data disimpan di `produk.json` (bisa diubah lewat env INVENTORI_FILE).
// =============================================================================

package main

import (
	"encoding/json"
	"fmt"
	"os"
	"path/filepath"
	"slices"
	"strconv"
	"strings"
)

type Produk struct {
	ID    int    `json:"id"`
	Nama  string `json:"nama"`
	Harga int    `json:"harga"`
	Stok  int    `json:"stok"`
}

func (p Produk) Nilai() int {
	return p.Harga * p.Stok
}

type Gudang struct {
	file   string
	produk map[int]Produk
	nextID int
}

func NewGudang(file string) (*Gudang, error) {
	g := &Gudang{file: file, produk: make(map[int]Produk), nextID: 1}
	data, err := os.ReadFile(file)
	if os.IsNotExist(err) {
		return g, nil
	}
	if err != nil {
		return nil, err
	}
	if len(data) == 0 {
		return g, nil
	}
	var daftar []Produk
	if err := json.Unmarshal(data, &daftar); err != nil {
		return nil, fmt.Errorf("JSON rusak: %w", err)
	}
	for _, p := range daftar {
		g.produk[p.ID] = p
		if p.ID >= g.nextID {
			g.nextID = p.ID + 1
		}
	}
	return g, nil
}

func (g *Gudang) Simpan() error {
	daftar := g.UrutID()
	data, err := json.MarshalIndent(daftar, "", "  ")
	if err != nil {
		return err
	}
	dir := filepath.Dir(g.file)
	if dir != "." {
		if err := os.MkdirAll(dir, 0755); err != nil {
			return err
		}
	}
	return os.WriteFile(g.file, data, 0644)
}

func (g *Gudang) Tambah(nama string, harga, stok int) (Produk, error) {
	nama = strings.TrimSpace(nama)
	if nama == "" {
		return Produk{}, fmt.Errorf("nama produk wajib diisi")
	}
	if harga < 0 || stok < 0 {
		return Produk{}, fmt.Errorf("harga dan stok tidak boleh negatif")
	}
	p := Produk{ID: g.nextID, Nama: nama, Harga: harga, Stok: stok}
	g.nextID++
	g.produk[p.ID] = p
	return p, g.Simpan()
}

func (g *Gudang) UbahStok(id, delta int) (Produk, error) {
	p, ok := g.produk[id]
	if !ok {
		return Produk{}, fmt.Errorf("produk #%d tidak ditemukan", id)
	}
	if p.Stok+delta < 0 {
		return Produk{}, fmt.Errorf("stok tidak cukup (sisa %d)", p.Stok)
	}
	p.Stok += delta
	g.produk[id] = p
	return p, g.Simpan()
}

func (g *Gudang) Hapus(id int) error {
	if _, ok := g.produk[id]; !ok {
		return fmt.Errorf("produk #%d tidak ditemukan", id)
	}
	delete(g.produk, id)
	return g.Simpan()
}

func (g *Gudang) UrutID() []Produk {
	daftar := make([]Produk, 0, len(g.produk))
	for _, p := range g.produk {
		daftar = append(daftar, p)
	}
	slices.SortFunc(daftar, func(a, b Produk) int { return a.ID - b.ID })
	return daftar
}

func (g *Gudang) Tampilkan() {
	daftar := g.UrutID()
	if len(daftar) == 0 {
		fmt.Println("  (gudang kosong)")
		return
	}
	fmt.Printf("  %-4s %-20s %10s %6s %12s\n", "ID", "NAMA", "HARGA", "STOK", "NILAI")
	fmt.Println("  " + strings.Repeat("-", 58))
	total := 0
	for _, p := range daftar {
		total += p.Nilai()
		fmt.Printf("  %-4d %-20s %10d %6d %12d\n", p.ID, p.Nama, p.Harga, p.Stok, p.Nilai())
	}
	fmt.Println("  " + strings.Repeat("-", 58))
	fmt.Printf("  %-4s %-20s %10s %6s %12d\n", "", "TOTAL", "", "", total)
}

func (g *Gudang) StokMenipis(batas int) []Produk {
	var hasil []Produk
	for _, p := range g.produk {
		if p.Stok <= batas {
			hasil = append(hasil, p)
		}
	}
	slices.SortFunc(hasil, func(a, b Produk) int {
		if a.Stok != b.Stok {
			return a.Stok - b.Stok
		}
		return strings.Compare(a.Nama, b.Nama)
	})
	return hasil
}

func jalankanDemo() {
	fmt.Println("=== Mode demo Inventori ===")
	dir, err := os.MkdirTemp("", "inventori-demo-*")
	if err != nil {
		fmt.Println("error:", err)
		return
	}
	defer os.RemoveAll(dir)
	file := filepath.Join(dir, "produk.json")

	g, err := NewGudang(file)
	if err != nil {
		fmt.Println("error:", err)
		return
	}
	awal := []struct {
		nama        string
		harga, stok int
	}{
		{"Kopi Arabika", 45000, 12},
		{"Roti Tawar", 15000, 4},
		{"Teh Hijau", 12000, 20},
		{"Gula Pasir", 14000, 2},
	}
	for _, a := range awal {
		if _, err := g.Tambah(a.nama, a.harga, a.stok); err != nil {
			fmt.Println("gagal tambah:", err)
		}
	}

	fmt.Println("\nDaftar produk:")
	g.Tampilkan()

	fmt.Println("\nTransaksi: jual Kopi 2, tambah stok Roti 5")
	if p, err := g.UbahStok(1, -2); err == nil {
		fmt.Printf("  stok %s sekarang %d\n", p.Nama, p.Stok)
	}
	if p, err := g.UbahStok(2, 5); err == nil {
		fmt.Printf("  stok %s sekarang %d\n", p.Nama, p.Stok)
	}
	if _, err := g.UbahStok(4, -10); err != nil {
		fmt.Println("  transaksi ditolak:", err)
	}

	fmt.Println("\nStok menipis (<= 5):")
	for _, p := range g.StokMenipis(5) {
		fmt.Printf("  %-12s sisa %d\n", p.Nama, p.Stok)
	}

	fmt.Println("\nDaftar akhir:")
	g.Tampilkan()
}

func main() {
	file := os.Getenv("INVENTORI_FILE")
	if file == "" {
		file = "produk.json"
	}
	if len(os.Args) < 2 {
		jalankanDemo()
		return
	}
	g, err := NewGudang(file)
	if err != nil {
		fmt.Fprintln(os.Stderr, "error:", err)
		os.Exit(1)
	}
	switch os.Args[1] {
	case "tambah":
		if len(os.Args) != 5 {
			fmt.Fprintln(os.Stderr, "pemakaian: tambah <nama> <harga> <stok>")
			os.Exit(1)
		}
		harga, _ := strconv.Atoi(os.Args[3])
		stok, _ := strconv.Atoi(os.Args[4])
		p, err := g.Tambah(os.Args[2], harga, stok)
		if err != nil {
			fmt.Fprintln(os.Stderr, "error:", err)
			os.Exit(1)
		}
		fmt.Printf("Ditambahkan #%d %s\n", p.ID, p.Nama)
	case "daftar":
		g.Tampilkan()
	case "stok":
		if len(os.Args) != 4 {
			fmt.Fprintln(os.Stderr, "pemakaian: stok <id> <+n|-n>")
			os.Exit(1)
		}
		id, _ := strconv.Atoi(os.Args[2])
		delta, err := strconv.Atoi(os.Args[3])
		if err != nil {
			fmt.Fprintln(os.Stderr, "delta harus angka, contoh +5 atau -2")
			os.Exit(1)
		}
		p, err := g.UbahStok(id, delta)
		if err != nil {
			fmt.Fprintln(os.Stderr, "error:", err)
			os.Exit(1)
		}
		fmt.Printf("Stok %s sekarang %d\n", p.Nama, p.Stok)
	case "hapus":
		id, _ := strconv.Atoi(os.Args[2])
		if err := g.Hapus(id); err != nil {
			fmt.Fprintln(os.Stderr, "error:", err)
			os.Exit(1)
		}
		fmt.Printf("Produk #%d dihapus\n", id)
	}
}

// =============================================================================
// LATIHAN PENGEMBANGAN:
//   1. Tambahkan perintah `cari <kata>` yang mencari produk berdasarkan nama.
//   2. Tambahkan laporan produk dengan nilai stok terbesar (top 3).
//   3. Tambahkan kategori produk dan perintah `kategori <nama>`.
//   4. Buat riwayat transaksi (masuk/keluar) dan simpan di file terpisah.
//   5. Tambahkan unit test untuk Tambah, UbahStok, Hapus, dan StokMenipis.
// =============================================================================
