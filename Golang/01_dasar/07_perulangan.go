// =============================================================================
// MATERI 07 - PERULANGAN (for, break, continue, label)
// =============================================================================
//
// PRASYARAT : materi 06 (percabangan)
// ESTIMASI  : 35 menit
// FILE      : 01_dasar/07_perulangan.go
//
// PETA BAGIAN:
//   1. for tiga bagian (gaya C)
//   2. for "while" (hanya kondisi)
//   3. for tak terbatas + break
//   4. continue dan label
//   5. Perulangan bersarang (nested loop)
//   6. Pola umum: FizzBuzz dan tabel perkalian
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 01_dasar/07_perulangan.go
//
// CATATAN:
//   Go hanya punya SATU kata kunci perulangan: `for`. Tidak ada while atau
//   do-while; keduanya ditulis dengan bentuk for yang berbeda.
// =============================================================================

package main

import "fmt"

func main() {
	// -------------------------------------------------------------------------
	// 1. for dengan inisialisasi; kondisi; post
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. for gaya C ===")
	for i := 0; i < 5; i++ {
		fmt.Print(i, " ")
	}
	fmt.Println()

	// Hitung mundur
	for i := 5; i > 0; i-- {
		fmt.Print(i, " ")
	}
	fmt.Println()

	// Langkah lebih dari 1
	for i := 0; i <= 20; i += 5 {
		fmt.Print(i, " ")
	}
	fmt.Println()

	// -------------------------------------------------------------------------
	// 2. for "while": hanya kondisi
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. for kondisi saja (while) ===")
	angka := 1
	for angka <= 16 {
		fmt.Print(angka, " ")
		angka *= 2
	}
	fmt.Println()

	// -------------------------------------------------------------------------
	// 3. for tak terbatas + break
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. for tak terbatas + break ===")
	hitungan := 0
	for {
		hitungan++
		if hitungan == 4 {
			fmt.Println("berhenti di hitungan", hitungan)
			break
		}
	}
	fmt.Println("nilai hitungan setelah loop:", hitungan)

	// -------------------------------------------------------------------------
	// 4. continue dan label
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. continue: cetak bilangan ganjil ===")
	for i := 1; i <= 10; i++ {
		if i%2 == 0 {
			continue // lewati sisa body, lanjut ke iterasi berikutnya
		}
		fmt.Print(i, " ")
	}
	fmt.Println()

	// label: untuk break/continue dari loop bersarang
	fmt.Println("\n=== label pada nested loop ===")
cari:
	for baris := 1; baris <= 3; baris++ {
		for kolom := 1; kolom <= 3; kolom++ {
			if baris == 2 && kolom == 2 {
				fmt.Printf("  ketemu (%d,%d), keluar dari kedua loop\n", baris, kolom)
				break cari
			}
			fmt.Printf("  (%d,%d)\n", baris, kolom)
		}
	}

	// -------------------------------------------------------------------------
	// 5. Nested loop: segitiga bintang
	// -------------------------------------------------------------------------
	fmt.Println("\n=== segitiga bintang ===")
	for baris := 1; baris <= 5; baris++ {
		for kolom := 1; kolom <= baris; kolom++ {
			fmt.Print("* ")
		}
		fmt.Println()
	}

	// -------------------------------------------------------------------------
	// 6. Pola umum
	// -------------------------------------------------------------------------
	fmt.Println("\n=== FizzBuzz 1..15 ===")
	for i := 1; i <= 15; i++ {
		switch {
		case i%15 == 0:
			fmt.Print("FizzBuzz ")
		case i%3 == 0:
			fmt.Print("Fizz ")
		case i%5 == 0:
			fmt.Print("Buzz ")
		default:
			fmt.Print(i, " ")
		}
	}
	fmt.Println()

	fmt.Println("\n=== tabel perkalian 1..5 ===")
	for i := 1; i <= 5; i++ {
		for j := 1; j <= 5; j++ {
			fmt.Printf("%3d ", i*j)
		}
		fmt.Println()
	}
}

// =============================================================================
// LATIHAN:
//   1. Cetak bilangan genap dari 2 sampai 20 memakai for.
//   2. Hitung jumlah 1 + 2 + ... + 100 dengan loop, lalu bandingkan dengan
//      rumus n*(n+1)/2.
//   3. Buat pola segitiga terbalik bintang 5 baris.
//   4. Buat tabel perkalian 3x4, tapi lewati baris ke-2 memakai continue.
//   5. Cari bilangan prima pertama yang lebih besar dari 100 memakai loop +
//      label, lalu hentikan pencarian dengan break.
// =============================================================================
