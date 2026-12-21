// =============================================================================
// MATERI 09 - FUNGSI
// =============================================================================
//
// PRASYARAT : materi 03, 04, 06, 07
// ESTIMASI  : 40 menit
// FILE      : 01_dasar/09_fungsi.go
//
// PETA BAGIAN:
//   1. Fungsi dasar: parameter & return
//   2. Parameter bertipe sama & multiple return
//   3. Named return
//   4. Variadic function
//   5. Fungsi sebagai nilai (first-class function)
//   6. Fungsi tingkat tinggi & rekursi
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 01_dasar/09_fungsi.go
//
// CATATAN:
//   Semua argumen di Go dikirim BY VALUE (salinan). Untuk mengubah nilai
//   pemanggil, kirim pointer atau slice/map (yang berisi referensi).
// =============================================================================

package main

import (
	"fmt"
	"strings"
)

// -----------------------------------------------------------------------------
// 1. Fungsi dasar
// -----------------------------------------------------------------------------
func luasPersegiPanjang(panjang, lebar int) int {
	return panjang * lebar
}

// Fungsi tanpa return
func cetakJudul(judul string) {
	fmt.Println("=== " + judul + " ===")
}

// -----------------------------------------------------------------------------
// 2. Multiple return
// -----------------------------------------------------------------------------
func bagi(a, b int) (int, int, error) {
	if b == 0 {
		return 0, 0, fmt.Errorf("tidak bisa membagi dengan nol")
	}
	return a / b, a % b, nil
}

func minMax(angka ...int) (int, int) {
	if len(angka) == 0 {
		return 0, 0
	}
	min, max := angka[0], angka[0]
	for _, n := range angka[1:] {
		if n < min {
			min = n
		}
		if n > max {
			max = n
		}
	}
	return min, max
}

// -----------------------------------------------------------------------------
// 3. Named return: variabel hasil dideklarasikan di tanda tangan fungsi
// -----------------------------------------------------------------------------
func statistik(angka []int) (total int, rataRata float64) {
	if len(angka) == 0 {
		return 0, 0 // return kosong tetap memakai nilai named return
	}
	for _, n := range angka {
		total += n
	}
	rataRata = float64(total) / float64(len(angka))
	return // sama dengan return total, rataRata
}

// -----------------------------------------------------------------------------
// 4. Variadic: parameter terakhir bisa menerima banyak argumen
// -----------------------------------------------------------------------------
func jumlahkan(angka ...int) int {
	total := 0
	for _, n := range angka {
		total += n
	}
	return total
}

// -----------------------------------------------------------------------------
// 5. Fungsi sebagai nilai & parameter
// -----------------------------------------------------------------------------
func terapkan(angka []int, f func(int) int) []int {
	hasil := make([]int, len(angka))
	for i, n := range angka {
		hasil[i] = f(n)
	}
	return hasil
}

func kaliDua(n int) int { return n * 2 }

// -----------------------------------------------------------------------------
// 6. Rekursi
// -----------------------------------------------------------------------------
func faktorial(n int) int {
	if n <= 1 {
		return 1
	}
	return n * faktorial(n-1)
}

func main() {
	cetakJudul("1. Fungsi dasar")
	fmt.Println("Luas 5 x 3 =", luasPersegiPanjang(5, 3))

	cetakJudul("2. Multiple return")
	hasilBagi, sisa, err := bagi(17, 5)
	fmt.Printf("17 / 5 = %d sisa %d (err=%v)\n", hasilBagi, sisa, err)
	_, _, err = bagi(10, 0)
	fmt.Println("10 / 0 error:", err)

	// Mengabaikan nilai yang tidak dipakai dengan _
	min, max := minMax(7, 3, 9, 1, 5)
	fmt.Printf("min=%d max=%d\n", min, max)

	cetakJudul("3. Named return")
	total, rata := statistik([]int{70, 80, 90})
	fmt.Printf("total=%d rata-rata=%.2f\n", total, rata)

	cetakJudul("4. Variadic")
	fmt.Println("jumlahkan() =", jumlahkan())
	fmt.Println("jumlahkan(1,2,3,4) =", jumlahkan(1, 2, 3, 4))
	slice := []int{10, 20, 30}
	fmt.Println("jumlahkan(slice...) =", jumlahkan(slice...))

	cetakJudul("5. Fungsi sebagai nilai")
	fmt.Println("luasPersegiPanjang dipanggil lewat variabel:")
	luas := luasPersegiPanjang
	fmt.Println("  luas(4, 6) =", luas(4, 6))

	// Literal fungsi (anonymous function)
	sapa := func(nama string) string {
		return "Halo, " + strings.ToUpper(nama)
	}
	fmt.Println(sapa("rina"))

	// Callback ke fungsi lain
	hasil := terapkan([]int{1, 2, 3, 4}, kaliDua)
	fmt.Println("terapkan kaliDua:", hasil)
	fmt.Println("terapkan kuadrat:", terapkan([]int{1, 2, 3, 4}, func(n int) int { return n * n }))

	cetakJudul("6. Rekursi")
	fmt.Println("5! =", faktorial(5))
	fmt.Println("7! =", faktorial(7))
}

// =============================================================================
// LATIHAN:
//   1. Buat fungsi `luasLingkaran(r float64) float64` dan `kelilingLingkaran`,
//      lalu panggil untuk r = 7 dan r = 14.
//   2. Buat fungsi `tukar(a, b int) (int, int)` yang mengembalikan dua nilai
//      sudah ditukar. Jelaskan kenapa tidak bisa mengubah argumen langsung.
//   3. Buat fungsi variadic `hitungRataRata(nilai ...float64) float64` yang
//      mengembalikan 0 jika tidak ada argumen.
//   4. Buat fungsi `filter(angka []int, syarat func(int) bool) []int` yang
//      mengembalikan elemen yang memenuhi syarat. Pakai untuk mengambil
//      bilangan genap dari []int{1, 2, 3, 4, 5, 6}.
//   5. Buat fungsi rekursif `fibonacci(n int) int` dan tampilkan 10 suku
//      pertama Fibonacci.
// =============================================================================
