// =============================================================================
// MATERI 20 - TYPE ASSERTION & TYPE SWITCH
// =============================================================================
//
// PRASYARAT : materi 19 (interface)
// ESTIMASI  : 30 menit
// FILE      : 03_lanjutan/20_type_switch_assertion.go
//
// PETA BAGIAN:
//   1. Type assertion aman (value, ok)
//   2. Type assertion langsung (bisa panic)
//   3. Type switch
//   4. Memeriksa banyak tipe dari []any
//   5. Pola aman: kembalikan ke interface / error
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 03_lanjutan/20_type_switch_assertion.go
//
// CATATAN:
//   Type assertion mengambil nilai KONKRET dari variabel interface.
//   Bentuk `v, ok := x.(T)` TIDAK panic jika gagal; ok bernilai false.
// =============================================================================

package main

import (
	"fmt"
	"strconv"
)

type Teks string

func (t Teks) String() string { return string(t) }

func cetakSemua(data []any) {
	for i, item := range data {
		switch v := item.(type) {
		case nil:
			fmt.Printf("%d. nil\n", i)
		case int:
			fmt.Printf("%d. int: %d (kuadrat=%d)\n", i, v, v*v)
		case float64:
			fmt.Printf("%d. float64: %.2f\n", i, v)
		case string:
			fmt.Printf("%d. string: %q (len=%d)\n", i, v, len(v))
		case bool:
			fmt.Printf("%d. bool: %v\n", i, v)
		case []int:
			fmt.Printf("%d. []int: %v (jumlah=%d)\n", i, v, jumlah(v))
		case fmt.Stringer:
			fmt.Printf("%d. Stringer: %s\n", i, v.String())
		default:
			fmt.Printf("%d. tipe tak dikenal: %T\n", i, v)
		}
	}
}

func jumlah(s []int) int {
	t := 0
	for _, n := range s {
		t += n
	}
	return t
}

// Contoh: fungsi yang menerima nilai dari JSON (sering berupa float64!)
// sehingga perlu type switch untuk menangani angka dengan benar.
func keInt(x any) (int, error) {
	switch v := x.(type) {
	case int:
		return v, nil
	case int64:
		return int(v), nil
	case float64:
		return int(v), nil
	case string:
		return strconv.Atoi(v)
	default:
		return 0, fmt.Errorf("tidak bisa mengonversi %T ke int", x)
	}
}

func main() {
	// -------------------------------------------------------------------------
	// 1. Type assertion aman
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. Type assertion (value, ok) ===")
	var x any = "halo"
	s, ok := x.(string)
	fmt.Printf("x.(string)  -> %q, ok=%v\n", s, ok)

	n, ok := x.(int)
	fmt.Printf("x.(int)     -> %d, ok=%v (zero value bila gagal)\n", n, ok)

	// -------------------------------------------------------------------------
	// 2. Type assertion langsung
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. Type assertion langsung ===")
	// y := x.(int) // PANIC: interface conversion: interface {} is string, not int
	// Selalu gunakan bentuk (value, ok) jika tipe tidak pasti.
	fmt.Println("Bentuk (value, ok) adalah cara yang aman.")

	// -------------------------------------------------------------------------
	// 3. Type switch
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. Type switch ===")
	nilai := []any{10, 3.5, "Go", true, nil, []int{1, 2, 3}, Teks("kustom")}
	cetakSemua(nilai)

	// -------------------------------------------------------------------------
	// 4. Type switch dengan beberapa tipe dalam satu case
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. Beberapa tipe dalam satu case ===")
	data := []any{int8(1), int16(2), int32(3), int64(4), uint(5), float32(1.5)}
	for _, d := range data {
		switch v := d.(type) {
		case int8, int16, int32, int64, uint:
			fmt.Printf("  %T termasuk bilangan bulat: %v\n", v, v)
		case float32, float64:
			fmt.Printf("  %T termasuk bilangan pecahan: %v\n", v, v)
		}
	}

	// -------------------------------------------------------------------------
	// 5. Pola praktis: normalisasi tipe
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 5. keInt() ===")
	masukan := []any{42, float64(7.9), "123", int64(9), true}
	for _, m := range masukan {
		hasil, err := keInt(m)
		if err != nil {
			fmt.Printf("  %v (%T) -> error: %v\n", m, m, err)
			continue
		}
		fmt.Printf("  %v (%T) -> %d\n", m, m, hasil)
	}

	// Catatan penting: angka dari encoding/json selalu float64
	// saat di-unmarshal ke any.
}

// =============================================================================
// LATIHAN:
//   1. Buat fungsi `deskripsi(x any) string` memakai type switch yang
//      menjelaskan tipe dan nilainya.
//   2. Buat fungsi `keFloat(x any) (float64, error)` yang menerima int,
//      float64, atau string angka.
//   3. Buat slice `[]any` berisi minimal 6 nilai berbeda tipe, lalu cetak
//      ringkasan jumlah tiap tipe (int, string, bool, lainnya).
//   4. Buat tipe `ID int` dan `Nama string`; simpan ke []any lalu ambil
//      kembali dengan type assertion aman.
//   5. Jelaskan kenapa `x.(T)` tanpa `ok` berbahaya, dan kapan kamu boleh
//      memakainya.
// =============================================================================
