// =============================================================================
// MATERI 02 - GO MOD, TOOLING, DAN MENJALANKAN PROGRAM
// =============================================================================
//
// PRASYARAT : materi 01 (hello world)
// ESTIMASI  : 30 menit
// FILE      : 01_dasar/02_go_mod_tooling.go
//
// PETA BAGIAN:
//   1. Perintah go yang wajib dikenal
//   2. File go.mod dan module
//   3. Struktur folder proyek Go
//   4. Informasi lingkungan saat program berjalan
//   5. go fmt, go vet, dan membaca pesan error
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 01_dasar/02_go_mod_tooling.go
//
// CATATAN:
//   Kurikulum ini memakai satu module `latihankoding/golang` di folder
//   Golang/. Semua file materi dijalankan satu per satu dengan go run.
// =============================================================================

package main

import (
	"fmt"
	"runtime"
)

func main() {
	// -------------------------------------------------------------------------
	// 1. Perintah utama Go
	// -------------------------------------------------------------------------
	fmt.Println("=== Perintah Go yang sering dipakai ===")
	perintah := []struct {
		Perintah string
		Fungsi   string
	}{
		{"go run file.go", "compile lalu langsung jalankan file"},
		{"go build file.go", "compile menjadi executable (.exe di Windows)"},
		{"go test ./...", "menjalankan semua unit test di module"},
		{"go fmt ./...", "merapikan format kode secara otomatis"},
		{"go vet ./...", "mencari kesalahan logika umum tanpa menjalankan program"},
		{"go mod init nama", "membuat file go.mod untuk module baru"},
		{"go mod tidy", "merapikan daftar dependency di go.mod"},
		{"go doc fmt.Println", "melihat dokumentasi package/fungsi dari terminal"},
	}
	for i, p := range perintah {
		fmt.Printf("%2d. %-22s -> %s\n", i+1, p.Perintah, p.Fungsi)
	}

	// -------------------------------------------------------------------------
	// 2. Apa itu go.mod?
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Isi go.mod kurikulum ini ===")
	fmt.Println("module latihankoding/golang")
	fmt.Println("go 1.22")
	fmt.Println("Module adalah nama induk yang menaungi package-package di folder ini.")

	// -------------------------------------------------------------------------
	// 3. Struktur folder
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Struktur folder Golang/ ===")
	fmt.Println("Golang/")
	fmt.Println("  go.mod")
	fmt.Println("  01_dasar/")
	fmt.Println("  02_struktur_data/")
	fmt.Println("  03_lanjutan/")
	fmt.Println("  04_proyek/")
	fmt.Println("Setiap folder adalah package; file materi ini berada di package main.")

	// -------------------------------------------------------------------------
	// 4. Informasi lingkungan
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Lingkungan program ini ===")
	fmt.Println("Versi Go   :", runtime.Version())
	fmt.Println("Sistem     :", runtime.GOOS)
	fmt.Println("Arsitektur :", runtime.GOARCH)
	fmt.Println("Jumlah CPU :", runtime.NumCPU())
	fmt.Println("Jumlah goroutine aktif:", runtime.NumGoroutine())

	// -------------------------------------------------------------------------
	// 5. Kenapa tidak ada titik koma?
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Aturan sintaks singkat ===")
	fmt.Println("- Tidak perlu titik koma di akhir baris.")
	fmt.Println("- Kurung kurawal buka { harus di baris yang sama dengan deklarasi.")
	fmt.Println("- Format resmi memakai TAB untuk indentasi; jalankan `go fmt`.")
	fmt.Println("- Variabel/import yang tidak dipakai dianggap error oleh compiler.")
}

// =============================================================================
// LATIHAN:
//   1. Jalankan `go version` di terminal, lalu bandingkan hasilnya dengan baris
//      "Versi Go" pada output program ini.
//   2. Jalankan `go doc fmt.Println` dan tulis ulang fungsinya dengan kalimatmu.
//   3. Buat folder baru `latihan-02`, jalankan `go mod init latihan`, lalu buat
//      file main.go yang mencetak namamu. Jalankan dengan `go run .`.
//   4. Sengaja tambahkan import yang tidak dipakai (misalnya "os"), jalankan
//      `go run`, lalu catat pesan error compiler-nya.
//   5. Jalankan `gofmt -d 01_dasar/02_go_mod_tooling.go`. Kenapa outputnya
//      kosong? Coba ubah indentasi satu baris dan jalankan lagi.
// =============================================================================
