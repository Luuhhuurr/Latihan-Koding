// =============================================================================
// PROYEK 33 - APLIKASI CLI TO-DO LIST + PENYIMPANAN JSON
// =============================================================================
//
// PRASYARAT : materi 07, 12, 13, 14, 17, 24, 25, 31
// ESTIMASI  : 90 menit
// FILE      : 04_proyek/33_proyek_cli_todo.go
//
// PETA BAGIAN:
//   1. Model data & penyimpanan JSON
//   2. Operasi tambah, selesai, hapus, daftar
//   3. Perintah CLI (os.Args)
//   4. Mode demo (tanpa argumen)
//   5. Pengujian manual di terminal
//   +  Latihan pengembangan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 04_proyek/33_proyek_cli_todo.go              (mode demo)
//   go run 04_proyek/33_proyek_cli_todo.go tambah "Belajar Go"
//   go run 04_proyek/33_proyek_cli_todo.go daftar
//   go run 04_proyek/33_proyek_cli_todo.go selesai 1
//   go run 04_proyek/33_proyek_cli_todo.go hapus 2
//
// Data disimpan di `todo.json` (bisa diubah lewat env TODO_FILE).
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

type Tugas struct {
	ID      int    `json:"id"`
	Judul   string `json:"judul"`
	Selesai bool   `json:"selesai"`
}

type DaftarTugas struct {
	file   string
	tugas  []Tugas
	nextID int
}

func NewDaftarTugas(file string) (*DaftarTugas, error) {
	d := &DaftarTugas{file: file, nextID: 1}
	data, err := os.ReadFile(file)
	if os.IsNotExist(err) {
		return d, nil // file belum ada: mulai kosong
	}
	if err != nil {
		return nil, fmt.Errorf("membaca %s: %w", file, err)
	}
	if len(data) == 0 {
		return d, nil
	}
	if err := json.Unmarshal(data, &d.tugas); err != nil {
		return nil, fmt.Errorf("JSON %s rusak: %w", file, err)
	}
	for _, t := range d.tugas {
		if t.ID >= d.nextID {
			d.nextID = t.ID + 1
		}
	}
	return d, nil
}

func (d *DaftarTugas) Simpan() error {
	data, err := json.MarshalIndent(d.tugas, "", "  ")
	if err != nil {
		return err
	}
	if err := os.MkdirAll(filepath.Dir(d.file), 0755); err != nil && filepath.Dir(d.file) != "." {
		return err
	}
	return os.WriteFile(d.file, data, 0644)
}

func (d *DaftarTugas) Tambah(judul string) (Tugas, error) {
	judul = strings.TrimSpace(judul)
	if judul == "" {
		return Tugas{}, fmt.Errorf("judul tidak boleh kosong")
	}
	t := Tugas{ID: d.nextID, Judul: judul}
	d.nextID++
	d.tugas = append(d.tugas, t)
	return t, d.Simpan()
}

func (d *DaftarTugas) CariIndex(id int) int {
	return slices.IndexFunc(d.tugas, func(t Tugas) bool { return t.ID == id })
}

func (d *DaftarTugas) Selesai(id int) error {
	i := d.CariIndex(id)
	if i < 0 {
		return fmt.Errorf("tugas dengan ID %d tidak ditemukan", id)
	}
	d.tugas[i].Selesai = true
	return d.Simpan()
}

func (d *DaftarTugas) Hapus(id int) error {
	i := d.CariIndex(id)
	if i < 0 {
		return fmt.Errorf("tugas dengan ID %d tidak ditemukan", id)
	}
	d.tugas = slices.Delete(d.tugas, i, i+1)
	return d.Simpan()
}

func (d *DaftarTugas) Tampilkan() {
	if len(d.tugas) == 0 {
		fmt.Println("  (belum ada tugas)")
		return
	}
	fmt.Printf("  %-4s %-30s %s\n", "ID", "JUDUL", "STATUS")
	fmt.Println("  " + strings.Repeat("-", 44))
	for _, t := range d.tugas {
		status := "[ ]"
		if t.Selesai {
			status = "[x]"
		}
		fmt.Printf("  %-4d %-30s %s\n", t.ID, t.Judul, status)
	}
}

func jalankanDemo() {
	fmt.Println("=== Mode demo To-Do List ===")
	dir, err := os.MkdirTemp("", "todo-demo-*")
	if err != nil {
		fmt.Println("gagal membuat folder sementara:", err)
		return
	}
	defer os.RemoveAll(dir)
	file := filepath.Join(dir, "todo.json")

	d, err := NewDaftarTugas(file)
	if err != nil {
		fmt.Println("error:", err)
		return
	}

	for _, judul := range []string{"Belajar Go", "Kerjakan latihan 12", "Baca dokumentasi net/http"} {
		t, err := d.Tambah(judul)
		if err != nil {
			fmt.Println("tambah gagal:", err)
		} else {
			fmt.Printf("Tambah: #%d %s\n", t.ID, t.Judul)
		}
	}
	fmt.Println("\nDaftar setelah tambah:")
	d.Tampilkan()

	if err := d.Selesai(1); err != nil {
		fmt.Println("selesai gagal:", err)
	}
	if err := d.Hapus(2); err != nil {
		fmt.Println("hapus gagal:", err)
	}

	// Muat ulang dari file untuk membuktikan persistensi
	d2, err := NewDaftarTugas(file)
	if err != nil {
		fmt.Println("muat ulang gagal:", err)
		return
	}
	fmt.Println("\nDaftar setelah ID 1 selesai, ID 2 dihapus (dimuat ulang dari JSON):")
	d2.Tampilkan()
	fmt.Println("\nIsi JSON tersimpan:")
	data, _ := os.ReadFile(file)
	fmt.Println(string(data))
}

func main() {
	file := os.Getenv("TODO_FILE")
	if file == "" {
		file = "todo.json"
	}

	if len(os.Args) < 2 {
		jalankanDemo()
		return
	}

	d, err := NewDaftarTugas(file)
	if err != nil {
		fmt.Fprintln(os.Stderr, "error:", err)
		os.Exit(1)
	}

	perintah := os.Args[1]
	switch perintah {
	case "tambah":
		if len(os.Args) < 3 {
			fmt.Fprintln(os.Stderr, "pemakaian: tambah <judul>")
			os.Exit(1)
		}
		t, err := d.Tambah(strings.Join(os.Args[2:], " "))
		if err != nil {
			fmt.Fprintln(os.Stderr, "error:", err)
			os.Exit(1)
		}
		fmt.Printf("Ditambahkan: #%d %s\n", t.ID, t.Judul)
	case "daftar":
		d.Tampilkan()
	case "selesai":
		if len(os.Args) < 3 {
			fmt.Fprintln(os.Stderr, "pemakaian: selesai <id>")
			os.Exit(1)
		}
		id, err := strconv.Atoi(os.Args[2])
		if err != nil {
			fmt.Fprintln(os.Stderr, "ID harus angka")
			os.Exit(1)
		}
		if err := d.Selesai(id); err != nil {
			fmt.Fprintln(os.Stderr, "error:", err)
			os.Exit(1)
		}
		fmt.Printf("Tugas #%d ditandai selesai.\n", id)
	case "hapus":
		if len(os.Args) < 3 {
			fmt.Fprintln(os.Stderr, "pemakaian: hapus <id>")
			os.Exit(1)
		}
		id, err := strconv.Atoi(os.Args[2])
		if err != nil {
			fmt.Fprintln(os.Stderr, "ID harus angka")
			os.Exit(1)
		}
		if err := d.Hapus(id); err != nil {
			fmt.Fprintln(os.Stderr, "error:", err)
			os.Exit(1)
		}
		fmt.Printf("Tugas #%d dihapus.\n", id)
	default:
		fmt.Fprintf(os.Stderr, "perintah tidak dikenal: %s\n", perintah)
		fmt.Fprintln(os.Stderr, "perintah: tambah | daftar | selesai | hapus")
		os.Exit(1)
	}
}

// =============================================================================
// LATIHAN PENGEMBANGAN:
//   1. Tambahkan perintah `batal <id>` untuk mengembalikan tugas menjadi belum
//      selesai.
//   2. Tambahkan perintah `bersihkan` untuk menghapus semua tugas yang selesai.
//   3. Tambahkan filter `daftar selesai` dan `daftar belum`.
//   4. Tambahkan prioritas (rendah/sedang/tinggi) dan urutkan daftar
//      berdasarkan prioritas lalu ID.
//   5. Pecah proyek ini menjadi beberapa file package (model, penyimpanan, cli)
//      dalam folder sendiri dan tulis unit test untuk operasinya.
// =============================================================================
