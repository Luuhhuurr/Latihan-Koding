// =============================================================================
// MATERI 32 - PENGUJIAN (UNIT TEST & TABLE-DRIVEN TEST)
// =============================================================================
//
// PRASYARAT : materi 09 (fungsi), materi 17 (error handling)
// ESTIMASI  : 40 menit
// FILE      : 03_lanjutan/32_pengujian.go
//
// PETA BAGIAN:
//   1. Kenapa perlu unit test
//   2. Aturan file _test.go & package testing
//   3. Table-driven test
//   4. Menguji error & kasus batas
//   5. Menjalankan go test (verbose, cover, race)
//   6. Demo pengujian manual di file ini
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 03_lanjutan/32_pengujian.go
//   go test -v ./03_lanjutan/contoh_pengujian
//   go test -cover ./03_lanjutan/contoh_pengujian
//
// CATATAN:
//   File test di Go berakhiran _test.go, berada di folder package yang sama,
//   dan TIDAK ikut ter-compile saat `go run` / `go build` biasa.
//   File test asli ada di folder contoh_pengujian/.
// =============================================================================

package main

import (
	"fmt"
	"strings"

	kalkulator "latihankoding/golang/03_lanjutan/contoh_pengujian"
)

// jalankanKasus mensimulasikan table-driven test tanpa package testing,
// supaya kamu bisa melihat polanya saat file ini dijalankan dengan go run.
type kasusTambah struct {
	nama  string
	a, b  int
	ingin int
}

func main() {
	fmt.Println("=== 1. Lokasi file test asli ===")
	fmt.Println("  Golang/03_lanjutan/contoh_pengujian/kalkulator.go")
	fmt.Println("  Golang/03_lanjutan/contoh_pengujian/kalkulator_test.go")
	fmt.Println("Jalankan: go test -v ./03_lanjutan/contoh_pengujian")

	// -------------------------------------------------------------------------
	// 2 & 3. Table-driven test (versi manual)
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. Table-driven test (simulasi) ===")
	kasus := []kasusTambah{
		{"positif + positif", 2, 3, 5},
		{"negatif + positif", -1, 1, 0},
		{"nol + nol", 0, 0, 0},
		{"besar", 100000, 250000, 350000},
	}
	lulus, gagal := 0, 0
	for _, k := range kasus {
		hasil := kalkulator.Tambah(k.a, k.b)
		if hasil == k.ingin {
			lulus++
			fmt.Printf("  PASS  %-20s Tambah(%d,%d) = %d\n", k.nama, k.a, k.b, hasil)
		} else {
			gagal++
			fmt.Printf("  FAIL  %-20s dapat %d, ingin %d\n", k.nama, hasil, k.ingin)
		}
	}
	fmt.Printf("  ringkasan: %d lulus, %d gagal\n", lulus, gagal)

	// -------------------------------------------------------------------------
	// 4. Menguji error & kasus batas
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. Menguji error ===")
	if _, err := kalkulator.Bagi(10, 2); err != nil {
		fmt.Println("  FAIL: 10/2 seharusnya tidak error")
	} else {
		fmt.Println("  PASS: 10/2 tidak error")
	}
	if _, err := kalkulator.Bagi(10, 0); err == nil {
		fmt.Println("  FAIL: 10/0 seharusnya error")
	} else {
		fmt.Println("  PASS: 10/0 mengembalikan error:", err)
	}

	fmt.Println("\n=== 4. Kasus batas lainnya ===")
	fmt.Printf("  BalikKata(\"\")      = %q\n", kalkulator.BalikKata(""))
	fmt.Printf("  BalikKata(\"Go\")    = %q\n", kalkulator.BalikKata("Go"))
	fmt.Printf("  BalikKata(\"café\")  = %q\n", kalkulator.BalikKata("café"))
	fmt.Println("  Palindrom(\"katak\") =", kalkulator.Palindrom("katak"))

	// -------------------------------------------------------------------------
	// 5. Perintah go test yang penting
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 5. Perintah go test ===")
	perintah := []string{
		"go test ./...",
		"go test -v ./03_lanjutan/contoh_pengujian",
		"go test -run TestTambah ./03_lanjutan/contoh_pengujian",
		"go test -cover ./03_lanjutan/contoh_pengujian",
		"go test -race ./03_lanjutan/contoh_pengujian",
		"go test -bench=. ./03_lanjutan/contoh_pengujian",
	}
	for i, p := range perintah {
		fmt.Printf("  %d. %s\n", i+1, p)
	}
	fmt.Println("\n" + strings.Repeat("=", 50))
	fmt.Println("Isi contoh_pengujian/kalkulator_test.go (ringkas):")
	fmt.Printf("%s\n", `  func TestTambah(t *testing.T) {
      kasus := []struct{ nama string; a, b, ingin int }{
          {"positif", 2, 3, 5},
          {"nol", 0, 0, 0},
      }
      for _, k := range kasus {
          t.Run(k.nama, func(t *testing.T) {
              if got := Tambah(k.a, k.b); got != k.ingin {
                  t.Errorf("Tambah(%d,%d) = %d, ingin %d", k.a, k.b, got, k.ingin)
              }
          })
      }
  }
`)
}

// =============================================================================
// LATIHAN:
//   1. Buka contoh_pengujian/kalkulator_test.go, tambahkan kasus uji untuk
//      fungsi Bagi (termasuk pembagian dengan nol) dan BalikKata.
//   2. Jalankan `go test -v` lalu `go test -cover`. Berapa persen cakupan?
//   3. Buat file package baru `latihan-32/stringutil` dengan fungsi
//      HitungVokal(s string) int beserta file _test.go table-driven.
//   4. Tambahkan benchmark sederhana `BenchmarkTambah` memakai b.N.
//   5. Buat test yang sengaja gagal, catat format pesan error dari go test,
//      lalu perbaiki.
// =============================================================================
