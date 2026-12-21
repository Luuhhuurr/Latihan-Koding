// =============================================================================
// MATERI 21 - GENERICS (TYPE PARAMETER)
// =============================================================================
//
// PRASYARAT : materi 09 (fungsi), materi 19 (interface), materi 12 (slice)
// ESTIMASI  : 40 menit
// FILE      : 03_lanjutan/21_generics.go
//
// PETA BAGIAN:
//   1. Fungsi generik pertama
//   2. Constraint: any, comparable, dan union
//   3. Tipe dasar kustom dengan ~ (tilde)
//   4. Generic type (struct generik)
//   5. Kapan generics dipakai / tidak dipakai
//   6. Perbandingan dengan interface{} & code duplication
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 03_lanjutan/21_generics.go
//
// CATATAN:
//   Generics hadir sejak Go 1.18. Tipe parameter ditulis dalam kurung siku:
//   func Nama[T constraint](param T) T
// =============================================================================

package main

import (
	"fmt"
	"slices"
)

// -----------------------------------------------------------------------------
// 1. Fungsi generik
// -----------------------------------------------------------------------------
func Maks[T int | float64 | string](a, b T) T {
	if a > b {
		return a
	}
	return b
}

// -----------------------------------------------------------------------------
// 2. Constraint bernama
// -----------------------------------------------------------------------------
// comparable: tipe yang bisa dibandingkan dengan == dan !=
func Sama[T comparable](a, b T) bool {
	return a == b
}

// Number: union tipe angka bawaan
type Number interface {
	~int | ~int64 | ~float32 | ~float64
}

func Jumlah[T Number](angka []T) T {
	var total T
	for _, n := range angka {
		total += n
	}
	return total
}

// -----------------------------------------------------------------------------
// 3. Tilde (~): menerima tipe turunan juga
// -----------------------------------------------------------------------------
type Celsius float64

// Dengan ~float64, Celsius ikut memenuhi Number.

// -----------------------------------------------------------------------------
// 4. Generic type
// -----------------------------------------------------------------------------
type Tumpukan[T any] struct {
	item []T
}

func (t *Tumpukan[T]) Dorong(v T) {
	t.item = append(t.item, v)
}

func (t *Tumpukan[T]) Ambil() (T, bool) {
	var kosong T
	if len(t.item) == 0 {
		return kosong, false
	}
	akhir := len(t.item) - 1
	v := t.item[akhir]
	t.item = t.item[:akhir]
	return v, true
}

func (t *Tumpukan[T]) Kosong() bool {
	return len(t.item) == 0
}

// -----------------------------------------------------------------------------
// 5. Helper generik yang berguna
// -----------------------------------------------------------------------------
func Filter[T any](s []T, syarat func(T) bool) []T {
	hasil := make([]T, 0, len(s))
	for _, v := range s {
		if syarat(v) {
			hasil = append(hasil, v)
		}
	}
	return hasil
}

func Map[T, U any](s []T, f func(T) U) []U {
	hasil := make([]U, len(s))
	for i, v := range s {
		hasil[i] = f(v)
	}
	return hasil
}

func Indeks[T comparable](s []T, target T) int {
	for i, v := range s {
		if v == target {
			return i
		}
	}
	return -1
}

func main() {
	// -------------------------------------------------------------------------
	// 1. Fungsi generik
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. Maks generik ===")
	fmt.Println("Maks(3, 7)        =", Maks(3, 7))
	fmt.Println("Maks(2.5, 1.8)    =", Maks(2.5, 1.8))
	fmt.Println("Maks(\"apel\",\"jeruk\") =", Maks("apel", "jeruk"))

	// -------------------------------------------------------------------------
	// 2. Constraint comparable & Number
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. Constraint ===")
	fmt.Println("Sama(1, 1)      :", Sama(1, 1))
	fmt.Println("Sama(1, 2)      :", Sama(1, 2))
	fmt.Println("Sama(\"a\", \"a\")  :", Sama("a", "a"))

	fmt.Println("Jumlah int      :", Jumlah([]int{1, 2, 3, 4}))
	fmt.Println("Jumlah float64  :", Jumlah([]float64{1.5, 2.5, 3.0}))

	// -------------------------------------------------------------------------
	// 3. Tilde ~ pada tipe kustom
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. Tipe kustom dengan ~ ===")
	suhu := []Celsius{20.5, 22.0, 19.5}
	fmt.Printf("Jumlah suhu: %.1f°C\n", Jumlah(suhu))

	// -------------------------------------------------------------------------
	// 4. Generic type: Tumpukan
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. Tumpukan generik ===")
	angka := &Tumpukan[int]{}
	angka.Dorong(1)
	angka.Dorong(2)
	angka.Dorong(3)
	for !angka.Kosong() {
		v, _ := angka.Ambil()
		fmt.Print(v, " ")
	}
	fmt.Println()

	kata := Tumpukan[string]{}
	kata.Dorong("halo")
	kata.Dorong("dunia")
	v, ok := kata.Ambil()
	fmt.Println("ambil kata:", v, ok)

	kosong := Tumpukan[float64]{}
	_, ok = kosong.Ambil()
	fmt.Println("ambil dari kosong ok?", ok)

	// -------------------------------------------------------------------------
	// 5. Filter, Map, Indeks
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 5. Filter & Map ===")
	genap := Filter([]int{1, 2, 3, 4, 5, 6}, func(n int) bool { return n%2 == 0 })
	fmt.Println("genap:", genap)

	panjang := Map([]string{"go", "golang", "gopher"}, func(s string) int { return len(s) })
	fmt.Println("panjang kata:", panjang)

	fmt.Println("Indeks:", Indeks([]string{"a", "b", "c"}, "b"))
	fmt.Println("slice.Contains (std):", slices.Contains([]int{1, 2, 3}, 2))

	// -------------------------------------------------------------------------
	// 6. Kapan dipakai?
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 6. Kapan pakai generics? ===")
	fmt.Println("- Struktur data / algoritma yang sama untuk banyak tipe (stack, filter, map).")
	fmt.Println("- Jangan dipakai jika cukup interface sederhana atau hanya 2 tipe konkret.")
	fmt.Println("- Constraint sebaiknya sekecil mungkin (interface kecil).")
}

// =============================================================================
// LATIHAN:
//   1. Buat fungsi generik `Min[T int|float64|string](a, b T) T`.
//   2. Buat fungsi `Balik[T any](s []T) []T` yang mengembalikan slice terbalik
//      tanpa mengubah slice asli.
//   3. Buat tipe generik `Antrean[T any]` (FIFO) dengan method Dorong, Ambil,
//      dan Kosong.
//   4. Buat fungsi generik `Unik[T comparable](s []T) []T` yang membuang
//      duplikat sambil mempertahankan urutan.
//   5. Buat constraint `BisaDiurutkan` berisi tipe int, int64, float64, dan
//      string, lalu buat fungsi `Terbesar[T BisaDiurutkan](s []T) (T, bool)`.
// =============================================================================
