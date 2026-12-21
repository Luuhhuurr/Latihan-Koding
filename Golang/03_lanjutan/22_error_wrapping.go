// =============================================================================
// MATERI 22 - ERROR WRAPPING (errors.Is, errors.As, errors.Join)
// =============================================================================
//
// PRASYARAT : materi 17 (error handling dasar)
// ESTIMASI  : 35 menit
// FILE      : 03_lanjutan/22_error_wrapping.go
//
// PETA BAGIAN:
//   1. Sentinel error dengan errors.New
//   2. Membungkus error dengan %w
//   3. errors.Is: memeriksa error di rantai
//   4. errors.As: mengambil tipe error tertentu
//   5. errors.Join: menggabungkan beberapa error
//   6. Kapan membungkus vs membuat error baru
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 03_lanjutan/22_error_wrapping.go
//
// CATATAN:
//   %w (bukan %v) yang membuat error bisa di-unwrap. Tanpa %w, rantai error
//   putus dan errors.Is / errors.As tidak akan menemukannya.
// =============================================================================

package main

import (
	"errors"
	"fmt"
	"strconv"
)

// -----------------------------------------------------------------------------
// 1. Sentinel error: variabel error yang bisa dibandingkan
// -----------------------------------------------------------------------------
var (
	ErrTidakDitemukan = errors.New("data tidak ditemukan")
	ErrTidakValid     = errors.New("data tidak valid")
)

// -----------------------------------------------------------------------------
// Custom error untuk errors.As
// -----------------------------------------------------------------------------
type ErrorValidasi struct {
	Field string
	Pesan string
	Baris int
}

func (e *ErrorValidasi) Error() string {
	return fmt.Sprintf("validasi gagal di %s (baris %d): %s", e.Field, e.Baris, e.Pesan)
}

// -----------------------------------------------------------------------------
// Lapisan-lapisan fungsi yang membungkus error
// -----------------------------------------------------------------------------
func cariUser(id string) (string, error) {
	if id == "" {
		return "", ErrTidakDitemukan
	}
	if id == "bad" {
		return "", fmt.Errorf("mencari user %q: %w", id, ErrTidakValid)
	}
	return "Rina", nil
}

func ambilProfil(id string) (string, error) {
	user, err := cariUser(id)
	if err != nil {
		// Membungkus dengan konteks, tetap mempertahankan error asli
		return "", fmt.Errorf("ambilProfil: %w", err)
	}
	return "Profil " + user, nil
}

func validasiBaris(baris int, teks string) error {
	if teks == "" {
		return &ErrorValidasi{Field: "teks", Pesan: "kosong", Baris: baris}
	}
	if _, err := strconv.Atoi(teks); err != nil {
		return fmt.Errorf("baris %d: %w", baris, &ErrorValidasi{
			Field: "teks", Pesan: "harus angka", Baris: baris,
		})
	}
	return nil
}

func main() {
	// -------------------------------------------------------------------------
	// 1-2. Membungkus error
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. Membungkus error ===")
	_, err := ambilProfil("bad")
	fmt.Println("pesan error:", err)

	// -------------------------------------------------------------------------
	// 3. errors.Is
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. errors.Is ===")
	fmt.Println("err == ErrTidakValid         :", err == ErrTidakValid)          // false!
	fmt.Println("errors.Is(err, ErrTidakValid):", errors.Is(err, ErrTidakValid)) // true

	_, errKosong := ambilProfil("")
	fmt.Println("errors.Is(errKosong, ErrTidakDitemukan):", errors.Is(errKosong, ErrTidakDitemukan))
	fmt.Println("errors.Is(err, ErrTidakDitemukan)     :", errors.Is(err, ErrTidakDitemukan))

	// Unwrap manual satu lapis
	fmt.Println("Unwrap(err):", errors.Unwrap(err))

	// -------------------------------------------------------------------------
	// 4. errors.As
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. errors.As ===")
	err = validasiBaris(3, "abc")
	fmt.Println("error:", err)

	var ev *ErrorValidasi
	if errors.As(err, &ev) {
		fmt.Printf("ketemu ErrorValidasi: field=%s baris=%d pesan=%s\n", ev.Field, ev.Baris, ev.Pesan)
	}

	// Jika error tidak cocok, errors.As mengembalikan false
	err = errors.New("error lain")
	var ev2 *ErrorValidasi
	fmt.Println("errors.As pada error lain:", errors.As(err, &ev2))

	// -------------------------------------------------------------------------
	// 5. errors.Join (Go 1.20+)
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. errors.Join ===")
	err1 := fmt.Errorf("nama: %w", &ErrorValidasi{Field: "nama", Pesan: "wajib diisi", Baris: 1})
	err2 := fmt.Errorf("umur: %w", &ErrorValidasi{Field: "umur", Pesan: "minimal 17", Baris: 2})
	errGabung := errors.Join(err1, err2)
	fmt.Println("gabungan:\n", errGabung)

	fmt.Println("Is ErrTidakDitemukan?", errors.Is(errGabung, ErrTidakDitemukan))
	fmt.Println("errors.Join(nil, nil) == nil?", errors.Join(nil, nil) == nil)

	// -------------------------------------------------------------------------
	// 6. Pola ringkas
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 5. Ringkasan ===")
	fmt.Println("errors.New      : membuat error sederhana (sentinel).")
	fmt.Println("fmt.Errorf %w   : menambah konteks tanpa memutus rantai.")
	fmt.Println("errors.Is       : cek apakah error (atau bungkusnya) == sentinel.")
	fmt.Println("errors.As       : ambil error bertipe tertentu dari rantai.")
	fmt.Println("errors.Join     : gabungkan beberapa error menjadi satu.")
}

// =============================================================================
// LATIHAN:
//   1. Buat sentinel error `ErrStokKosong` dan `ErrJumlahNegatif`. Buat fungsi
//      `kurangiStok(stok, jumlah int) (int, error)` yang mengembalikannya.
//   2. Bungkus error dari latihan 1 dengan konteks nama barang memakai %w,
//      lalu periksa dengan errors.Is dari pemanggil.
//   3. Buat custom error `ErrorDiskon{Minimal int}` dan gunakan errors.As
//      untuk mengambil nilai Minimal-nya.
//   4. Buat fungsi validasi form yang mengembalikan errors.Join dari semua
//      kesalahan field (minimal 3 field).
//   5. Jelaskan bedanya `fmt.Errorf("x: %v", err)` dan `fmt.Errorf("x: %w", err)`
//      serta akibatnya pada errors.Is.
// =============================================================================
