// =============================================================================
// MATERI 17 - ERROR HANDLING DASAR
// =============================================================================
//
// PRASYARAT : materi 09 (fungsi)
// ESTIMASI  : 35 menit
// FILE      : 02_struktur_data/17_error_handling.go
//
// PETA BAGIAN:
//   1. error adalah nilai biasa
//   2. Mengembalikan error dari fungsi
//   3. errors.New dan fmt.Errorf
//   4. Custom error type (method Error())
//   5. Pola pemakaian error yang benar
//   6. Kenapa Go tidak memakai try/catch
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 02_struktur_data/17_error_handling.go
//
// CATATAN:
//   Di Go, error bukan exception. Fungsi yang bisa gagal mengembalikan error
//   sebagai nilai return terakhir, dan pemanggil WAJIB memeriksanya:
//       hasil, err := fungsi()
//       if err != nil { ... }
// =============================================================================

package main

import (
	"errors"
	"fmt"
	"strconv"
	"strings"
)

// -----------------------------------------------------------------------------
// 2. Fungsi yang mengembalikan error
// -----------------------------------------------------------------------------
func bagi(a, b float64) (float64, error) {
	if b == 0 {
		return 0, errors.New("pembagian dengan nol tidak diperbolehkan")
	}
	return a / b, nil
}

func parseUmur(s string) (int, error) {
	umur, err := strconv.Atoi(strings.TrimSpace(s))
	if err != nil {
		return 0, fmt.Errorf("umur %q bukan angka: %w", s, err)
	}
	if umur < 0 || umur > 150 {
		return 0, fmt.Errorf("umur %d di luar rentang wajar", umur)
	}
	return umur, nil
}

// -----------------------------------------------------------------------------
// 4. Custom error type
// -----------------------------------------------------------------------------
type ValidationError struct {
	Field  string
	Alasan string
}

func (e *ValidationError) Error() string {
	return fmt.Sprintf("validasi gagal pada %s: %s", e.Field, e.Alasan)
}

func validasiUser(nama string, umur int) error {
	if strings.TrimSpace(nama) == "" {
		return &ValidationError{Field: "nama", Alasan: "tidak boleh kosong"}
	}
	if umur < 17 {
		return &ValidationError{Field: "umur", Alasan: "minimal 17 tahun"}
	}
	return nil
}

func main() {
	// -------------------------------------------------------------------------
	// 1. error adalah nilai biasa
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. error adalah nilai ===")
	var err error // tipe interface error, zero value nil
	fmt.Println("err == nil?", err == nil)

	// -------------------------------------------------------------------------
	// 2. Memeriksa error
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. Mengembalikan & memeriksa error ===")
	hasil, err := bagi(10, 2)
	if err != nil {
		fmt.Println("error:", err)
	} else {
		fmt.Println("10 / 2 =", hasil)
	}

	hasil, err = bagi(10, 0)
	if err != nil {
		fmt.Println("10 / 0 error:", err)
		fmt.Println("hasil tetap zero value:", hasil)
	}

	// -------------------------------------------------------------------------
	// 3. errors.New & fmt.Errorf
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. errors.New & fmt.Errorf ===")
	for _, input := range []string{"21", "abc", "-3", "200"} {
		umur, err := parseUmur(input)
		if err != nil {
			fmt.Printf("input %-4q -> error: %v\n", input, err)
			continue
		}
		fmt.Printf("input %-4q -> umur: %d\n", input, umur)
	}

	// errors.Unwrap melihat error asli yang dibungkus dengan %w
	_, err = parseUmur("abc")
	fmt.Println("err.Error():", err.Error())
	fmt.Println("errors.Unwrap(err):", errors.Unwrap(err))

	// -------------------------------------------------------------------------
	// 4. Custom error type
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. Custom error type ===")
	err = validasiUser("", 20)
	fmt.Println("error:", err)

	// Memeriksa tipe error tertentu dengan errors.As (detail di materi 22)
	var ve *ValidationError
	if errors.As(err, &ve) {
		fmt.Printf("field bermasalah: %s (%s)\n", ve.Field, ve.Alasan)
	}

	err = validasiUser("Rina", 16)
	fmt.Println("error:", err)
	fmt.Println("validasi valid?", validasiUser("Rina", 21) == nil)

	// -------------------------------------------------------------------------
	// 5. Pola pemakaian error
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 5. Pola yang benar ===")
	// Jangan pernah mengabaikan error kecuali kamu yakin alasannya:
	//   hasil, _ := bagi(1, 0) // buruk untuk fungsi yang bisa gagal
	//
	// Kembalikan error ke pemanggil jika fungsi ini juga bisa gagal:
	//   if err != nil { return fmt.Errorf("konteks: %w", err) }
	//
	// Beri pesan error yang memberi tahu APA yang gagal dan NILAI apa:
	fmt.Println("Contoh pesan baik:", fmt.Errorf("gagal membaca konfigurasi %q: %w", "app.yaml", errors.New("file tidak ditemukan")))
}

// =============================================================================
// LATIHAN:
//   1. Buat fungsi `akarKuadrat(x float64) (float64, error)` yang
//      mengembalikan error jika x negatif.
//   2. Buat fungsi `konversiNilai(huruf string) (int, error)` untuk A=90, B=80,
//      C=70, selain itu error.
//   3. Buat custom error `StokHabisError` dengan field NamaBarang, lalu pakai
//      di fungsi `beli(nama string, stok int) error`.
//   4. Buat fungsi `parseTanggal(s string) (int, int, int, error)` untuk format
//      "DD-MM-YYYY" memakai strings.Split dan strconv.
//   5. Tulis program yang membaca slice string berisi angka dan kata, tampilkan
//      mana yang berhasil dikonversi dan mana yang error.
// =============================================================================
