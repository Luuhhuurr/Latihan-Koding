// =============================================================================
// MATERI 08 - RANGE (MENELUSURI SLICE, ARRAY, STRING, MAP)
// =============================================================================
//
// PRASYARAT : materi 07 (perulangan)
// ESTIMASI  : 30 menit
// FILE      : 01_dasar/08_range.go
//
// PETA BAGIAN:
//   1. range pada slice
//   2. Mengabaikan index atau value dengan _
//   3. range pada array
//   4. range pada string (byte vs rune)
//   5. range pada map (urutan acak!)
//   6. range pada angka (Go 1.22+) dan channel
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 01_dasar/08_range.go
//
// CATATAN:
//   `for i, v := range x` memberi index (atau key) dan salinan nilai.
//   Mengubah v TIDAK mengubah elemen aslinya. Untuk mengubah slice, pakai
//   indeks: untuk i := range x { x[i] = ... }
// =============================================================================

package main

import (
	"fmt"
	"sort"
)

func main() {
	// -------------------------------------------------------------------------
	// 1. range pada slice
	// -------------------------------------------------------------------------
	fmt.Println("=== range pada slice ===")
	buah := []string{"apel", "jeruk", "mangga", "pisang"}
	for i, nama := range buah {
		fmt.Printf("  [%d] %s\n", i, nama)
	}

	// Nilai v adalah salinan; mengubahnya tidak mengubah slice
	for _, nama := range buah {
		nama = "diubah" // hanya mengubah salinan lokal
		fmt.Println("  salinan diubah menjadi:", nama)
	}
	fmt.Println("slice setelah mencoba mengubah v:", buah)

	// Untuk mengubah elemen, pakai indeks
	for i := range buah {
		buah[i] = fmt.Sprintf("%d. %s", i+1, buah[i])
	}
	fmt.Println("setelah diubah lewat indeks:", buah)

	// -------------------------------------------------------------------------
	// 2. _ (blank identifier)
	// -------------------------------------------------------------------------
	fmt.Println("\n=== hanya indeks / hanya nilai ===")
	for i := range buah {
		fmt.Print(i, " ")
	}
	fmt.Println()

	total := 0
	for _, n := range []int{10, 20, 30, 40} {
		total += n
	}
	fmt.Println("total nilai:", total)

	// -------------------------------------------------------------------------
	// 3. range pada array
	// -------------------------------------------------------------------------
	fmt.Println("\n=== range pada array ===")
	nilai := [5]int{70, 85, 90, 65, 80}
	for i, n := range nilai {
		fmt.Printf("  nilai[%d] = %d\n", i, n)
	}

	// Array adalah nilai (value), bukan referensi
	salinan := nilai
	salinan[0] = 0
	fmt.Println("array asli   :", nilai)
	fmt.Println("array salinan:", salinan)

	// -------------------------------------------------------------------------
	// 4. range pada string: index byte vs rune
	// -------------------------------------------------------------------------
	fmt.Println("\n=== range pada string ===")
	teks := "Go é中"
	fmt.Printf("Panjang byte: %d\n", len(teks))
	for i, r := range teks {
		// i adalah indeks BYTE awal rune; r adalah rune (int32)
		fmt.Printf("  byte index %d -> %c (U+%04X)\n", i, r, r)
	}
	fmt.Println("Perhatikan: indeks melompat (0,1,2,3,5) karena é dan 中 memakai lebih dari satu byte.")

	// -------------------------------------------------------------------------
	// 5. range pada map: urutan TIDAK dijamin
	// -------------------------------------------------------------------------
	fmt.Println("\n=== range pada map ===")
	stok := map[string]int{
		"apel":   12,
		"jeruk":  8,
		"mangga": 5,
	}
	for k, v := range stok {
		fmt.Printf("  %s = %d\n", k, v)
	}
	fmt.Println("Urutan di atas bisa berubah setiap program dijalankan.")

	// Kalau butuh urutan stabil, urutkan key-nya dulu
	keys := make([]string, 0, len(stok))
	for k := range stok {
		keys = append(keys, k)
	}
	sort.Strings(keys)
	fmt.Print("Urutan terurut: ")
	for _, k := range keys {
		fmt.Printf("%s=%d ", k, stok[k])
	}
	fmt.Println()

	// -------------------------------------------------------------------------
	// 6. range pada angka (Go 1.22+) dan channel
	// -------------------------------------------------------------------------
	fmt.Println("\n=== range pada angka (Go 1.22+) ===")
	for i := range 3 {
		fmt.Print(i, " ")
	}
	fmt.Println("(0 1 2)")

	// range pada channel membaca sampai channel ditutup (dibahas di materi 28)
	ch := make(chan string, 2)
	ch <- "halo"
	ch <- "channel"
	close(ch)
	for pesan := range ch {
		fmt.Println("dari channel:", pesan)
	}
}

// =============================================================================
// LATIHAN:
//   1. Diberikan slice []int{4, 7, 2, 9, 10, 3}, cetak hanya nilai genap
//      beserta indeksnya memakai range.
//   2. Hitung rata-rata dan nilai tertinggi dari slice di atas dalam satu
//      kali perulangan range.
//   3. Tampilkan setiap karakter dan index byte dari string "Halo, 世界!"
//      memakai range lalu bandingkan dengan len(string).
//   4. Buat map nama->nilai untuk 4 siswa, lalu cetak berurutan berdasarkan
//      nama (sort key-nya dulu).
//   5. Tulis fungsi yang mengubah semua elemen slice []int menjadi kuadratnya.
//      Jelaskan kenapa harus memakai indeks, bukan variabel range.
// =============================================================================
