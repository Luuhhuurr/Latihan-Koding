// =============================================================================
// MATERI 31 - SORTING & SEARCHING
// =============================================================================
//
// PRASYARAT : materi 12 (slice), materi 14 (struct), materi 09 (fungsi)
// ESTIMASI  : 35 menit
// FILE      : 03_lanjutan/31_sorting_searching.go
//
// PETA BAGIAN:
//   1. sort.Ints / sort.Strings (cara lama)
//   2. slices.Sort & slices.SortFunc (Go 1.21+, disarankan)
//   3. Mengurutkan struct dengan beberapa kriteria
//   4. sort.SliceStable & menjaga urutan yang sama
//   5. Binary search: slices.BinarySearch & sort.Search
//   6. Mencari nilai custom (lower bound)
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 03_lanjutan/31_sorting_searching.go
// =============================================================================

package main

import (
	"cmp"
	"fmt"
	"slices"
	"sort"
)

type Siswa struct {
	Nama  string
	Kelas string
	Nilai int
}

func main() {
	// -------------------------------------------------------------------------
	// 1. sort.Ints / sort.Strings
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. sort.Ints / Strings ===")
	angka := []int{5, 2, 9, 1, 7}
	sort.Ints(angka)
	fmt.Println("ascending :", angka)
	sort.Sort(sort.Reverse(sort.IntSlice(angka)))
	fmt.Println("descending:", angka)

	nama := []string{"Rina", "Budi", "Sari", "Andi"}
	sort.Strings(nama)
	fmt.Println("nama:", nama)

	// -------------------------------------------------------------------------
	// 2. slices.Sort & slices.SortFunc
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. slices.Sort & SortFunc ===")
	data := []int{42, 7, 19, 3, 88}
	slices.Sort(data)
	fmt.Println("slices.Sort:", data)

	// SortFunc memakai cmp.Compare untuk hasil -1/0/1
	type Produk struct {
		Nama  string
		Harga int
	}
	produk := []Produk{
		{"Kopi", 25000},
		{"Teh", 12000},
		{"Roti", 18000},
		{"Air", 5000},
	}
	slices.SortFunc(produk, func(a, b Produk) int {
		return cmp.Compare(a.Harga, b.Harga)
	})
	fmt.Println("produk termurah dulu:")
	for _, p := range produk {
		fmt.Printf("  %-5s Rp%d\n", p.Nama, p.Harga)
	}

	// -------------------------------------------------------------------------
	// 3. Mengurutkan struct dengan beberapa kriteria
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. Multi-kriteria ===")
	siswa := []Siswa{
		{"Rina", "X", 90},
		{"Budi", "XI", 85},
		{"Sari", "X", 85},
		{"Andi", "XI", 90},
		{"Dewi", "X", 78},
	}
	slices.SortFunc(siswa, func(a, b Siswa) int {
		// Urutkan kelas ascending, lalu nilai descending, lalu nama ascending
		if c := cmp.Compare(a.Kelas, b.Kelas); c != 0 {
			return c
		}
		if c := cmp.Compare(b.Nilai, a.Nilai); c != 0 {
			return c
		}
		return cmp.Compare(a.Nama, b.Nama)
	})
	for _, s := range siswa {
		fmt.Printf("  %-3s %-5s %d\n", s.Kelas, s.Nama, s.Nilai)
	}

	// -------------------------------------------------------------------------
	// 4. Stable sort
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. SortStable ===")
	// SortFunc stabil sejak Go 1.20? Gunakan sort.SliceStable untuk contoh klasik.
	type Item struct {
		Kategori string
		Nama     string
	}
	item := []Item{
		{"buah", "apel"},
		{"sayur", "wortel"},
		{"buah", "jeruk"},
		{"sayur", "bayam"},
		{"buah", "mangga"},
	}
	sort.SliceStable(item, func(i, j int) bool {
		return item[i].Kategori < item[j].Kategori
	})
	fmt.Println("stabil (buah tetap berurutan apel, jeruk, mangga):")
	for _, it := range item {
		fmt.Printf("  %-5s %s\n", it.Kategori, it.Nama)
	}

	// -------------------------------------------------------------------------
	// 5. Binary search
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 5. Binary search ===")
	terurut := []int{2, 5, 8, 12, 16, 23, 38, 56, 72, 91}
	idx, ditemukan := slices.BinarySearch(terurut, 23)
	fmt.Printf("cari 23 -> index %d, ditemukan=%v\n", idx, ditemukan)
	idx, ditemukan = slices.BinarySearch(terurut, 20)
	fmt.Printf("cari 20 -> index %d (posisi sisip), ditemukan=%v\n", idx, ditemukan)

	// sort.Search untuk kondisi custom
	// Cari index pertama dengan nilai >= target (lower bound)
	target := 20
	pos := sort.Search(len(terurut), func(i int) bool {
		return terurut[i] >= target
	})
	fmt.Printf("lower bound %d -> index %d (nilai %d)\n", target, pos, terurut[pos])

	// Binary search pada struct terurut berdasarkan Nama
	urutNama := []Siswa{
		{"Andi", "XI", 90},
		{"Budi", "XI", 85},
		{"Dewi", "X", 78},
		{"Rina", "X", 90},
	}
	i, ada := slices.BinarySearchFunc(urutNama, "Dewi", func(s Siswa, nama string) int {
		return cmp.Compare(s.Nama, nama)
	})
	fmt.Println("cari Dewi:", i, ada, urutNama[i])

	// -------------------------------------------------------------------------
	// 6. Catatan kompleksitas
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 6. Catatan ===")
	fmt.Println("Sort   : O(n log n)")
	fmt.Println("Binary : O(log n), WAJIB data sudah terurut!")
	fmt.Println("Cari linear (scan) : O(n), boleh data acak.")
}

// =============================================================================
// LATIHAN:
//   1. Urutkan slice string nama buah tanpa membedakan huruf besar/kecil.
//   2. Buat slice 5 siswa lalu urutkan berdasarkan nilai tertinggi.
//   3. Urutkan produk berdasarkan harga, jika sama urutkan berdasarkan nama.
//   4. Buat fungsi `cariSiswa(daftar []Siswa, nama string) int` yang memakai
//      slices.BinarySearchFunc pada data yang sudah terurut.
//   5. Diberikan slice terurut []int{1,3,5,7,9}, cari jumlah elemen yang
//      nilainya <= 6 memakai sort.Search.
// =============================================================================
