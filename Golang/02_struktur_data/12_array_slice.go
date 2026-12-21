// =============================================================================
// MATERI 12 - ARRAY & SLICE
// =============================================================================
//
// PRASYARAT : materi 07 (perulangan), materi 08 (range)
// ESTIMASI  : 40 menit
// FILE      : 02_struktur_data/12_array_slice.go
//
// PETA BAGIAN:
//   1. Array: ukuran tetap, dikirim sebagai salinan
//   2. Slice: fleksibel, dibangun di atas array
//   3. make, len, cap, dan append
//   4. Subslice & jebakan berbagi backing array
//   5. copy dan menghapus elemen
//   6. Slice 2 dimensi & package slices
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 02_struktur_data/12_array_slice.go
//
// CATATAN:
//   Di Go, "array" dan "slice" berbeda. Sehari-hari kamu hampir selalu pakai
//   slice ([]T), bukan array ([N]T).
// =============================================================================

package main

import (
	"fmt"
	"slices"
)

func ubahArray(a [5]int) {
	a[0] = 999
}

func ubahSlice(s []int) {
	if len(s) > 0 {
		s[0] = 999
	}
}

func main() {
	// -------------------------------------------------------------------------
	// 1. Array
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. Array ===")
	var arr [5]int
	arr[0] = 10
	arr[4] = 50
	fmt.Println("array:", arr, "panjang:", len(arr), "tipe:", fmt.Sprintf("%T", arr))

	// Literal array; [...] menghitung panjang otomatis
	hari := [...]string{"Sen", "Sel", "Rab", "Kam", "Jum"}
	fmt.Println("hari:", hari)

	// Array dikirim sebagai salinan penuh
	salinan := arr
	salinan[0] = 1
	fmt.Println("arr asli   :", arr)
	fmt.Println("salinan    :", salinan)

	ubahArray(arr)
	fmt.Println("setelah ubahArray:", arr, "(tidak berubah)")

	// -------------------------------------------------------------------------
	// 2. Slice
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. Slice ===")
	var kosong []int
	fmt.Println("slice nil   :", kosong, "len:", len(kosong), "cap:", cap(kosong), "== nil:", kosong == nil)

	angka := []int{5, 3, 8, 1}
	fmt.Println("angka       :", angka, "len:", len(angka), "cap:", cap(angka))

	// Slice dikirim sebagai header (menunjuk backing array yang sama)
	ubahSlice(angka)
	fmt.Println("setelah ubahSlice:", angka, "(berubah)")

	// -------------------------------------------------------------------------
	// 3. make, append, len, cap
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. make & append ===")
	nilai := make([]int, 3, 5) // len 3 (semua 0), cap 5
	fmt.Println("make([]int, 3, 5):", nilai, "len:", len(nilai), "cap:", cap(nilai))

	nilai = append(nilai, 10)
	nilai = append(nilai, 20)
	fmt.Println("setelah append 2x:", nilai, "len:", len(nilai), "cap:", cap(nilai))

	nilai = append(nilai, 30)
	fmt.Println("append melewati cap -> alokasi array baru:", nilai, "len:", len(nilai), "cap:", cap(nilai))

	// append beberapa sekaligus
	buah := []string{"apel"}
	buah = append(buah, "jeruk", "mangga")
	buah = append(buah, []string{"pisang", "anggur"}...)
	fmt.Println("buah:", buah)

	// JANGAN lupa menampung hasil append
	// append(buah, "x") // hasilnya dibuang jika tidak di-assign

	// -------------------------------------------------------------------------
	// 4. Subslice
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. Subslice ===")
	data := []int{0, 1, 2, 3, 4, 5}
	potong := data[1:4] // index 1,2,3 (index akhir eksklusif)
	fmt.Println("data[1:4] =", potong, "len:", len(potong), "cap:", cap(potong))

	// Subslice berbagi backing array dengan data!
	potong[0] = 100
	fmt.Println("setelah potong[0]=100, data:", data)

	// Salinan penuh: pakai slices.Clone (atau copy)
	klon := slices.Clone(data)
	klon[0] = -1
	fmt.Println("data aman:", data, "| klon:", klon)

	// Full slice expression membatasi cap agar append tidak menimpa data asli
	aman := data[1:4:4]
	aman = append(aman, 77)
	fmt.Println("aman setelah append:", aman, "| data:", data)

	// -------------------------------------------------------------------------
	// 5. copy dan menghapus elemen
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 5. copy & hapus ===")
	src := []int{1, 2, 3, 4}
	dst := make([]int, 2)
	n := copy(dst, src) // menyalin sebanyak min(len(dst), len(src))
	fmt.Println("copy:", dst, "jumlah elemen disalin:", n)

	// Menghapus index ke-2 (nilai 3) dengan tetap menjaga urutan
	angka2 := []int{10, 20, 30, 40, 50}
	i := 2
	angka2 = append(angka2[:i], angka2[i+1:]...)
	fmt.Println("setelah hapus index 2:", angka2)

	// Menghapus dengan urutan dipertahankan memakai slices.Delete (Go 1.21+)
	if slices.Contains(angka2, 40) {
		angka2 = slices.DeleteFunc(angka2, func(v int) bool { return v == 40 })
	}
	fmt.Println("setelah hapus nilai 40:", angka2)

	// -------------------------------------------------------------------------
	// 6. Slice 2 dimensi & package slices
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 6. Slice 2D & package slices ===")
	matriks := [][]int{
		{1, 2, 3},
		{4, 5, 6},
	}
	for _, baris := range matriks {
		fmt.Println(" ", baris)
	}

	acak := []int{5, 2, 9, 1, 7}
	slices.Sort(acak)
	fmt.Println("slices.Sort:", acak)
	fmt.Println("slices.Contains(9):", slices.Contains(acak, 9))
	fmt.Println("slices.Index(7):", slices.Index(acak, 7))
	fmt.Println("slices.Max:", slices.Max(acak))

	// Filter manual (sebelum materi generics, kita tulis langsung)
	genap := []int{}
	for _, v := range acak {
		if v%2 == 0 {
			genap = append(genap, v)
		}
	}
	fmt.Println("filter genap:", genap)
}

// =============================================================================
// LATIHAN:
//   1. Buat slice berisi 5 nama teman, lalu cetak nama pertama, terakhir, dan
//      jumlah elemennya.
//   2. Buat fungsi `jumlah(s []int) int` dan `rataRata(s []int) float64`.
//   3. Hapus semua nilai ganjil dari slice []int{1,2,3,4,5,6,7,8} tanpa
//      membuat slice baru (in-place).
//   4. Balik urutan elemen slice in-place (tanpa slice baru).
//   5. Buat matriks 3x3, lalu buat transpose-nya memakai slice 2 dimensi.
//   6. Jelaskan kenapa `slices.Clone` lebih aman daripada `s[1:3]` ketika kamu
//      berniat membuat salinan independen.
// =============================================================================
