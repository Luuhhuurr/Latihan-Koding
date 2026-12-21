// =============================================================================
// MATERI 01 - HELLO WORLD & STRUKTUR DASAR PROGRAM GO
// =============================================================================
//
// PRASYARAT : tidak ada (titik awal kurikulum Go)
// ESTIMASI  : 25 menit
// FILE      : 01_dasar/01_hello_world.go
//
// PETA BAGIAN:
//   1. Go itu apa
//   2. Struktur dasar program Go
//   3. Komentar dan statement
//   4. fmt.Println dan fmt.Print
//   5. Fungsi pertama buatan sendiri
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 01_dasar/01_hello_world.go
//
// CATATAN:
//   Program Go adalah file teks berekstensi .go dengan package main dan
//   fungsi main(). Tidak ada titik koma di akhir baris; compiler Go
//   menyisipkannya otomatis di akhir baris.
// =============================================================================

package main

import "fmt"

// sapaan adalah fungsi buatan sendiri.
// Format: func nama(parameter tipe) tipeKembalian { ... }
func sapaan(nama string) string {
	return "Halo, " + nama + "! Selamat belajar Go."
}

// main adalah pintu masuk program. Go selalu mulai dari sini.
func main() {
	// -------------------------------------------------------------------------
	// 1. Mencetak teks ke terminal
	// -------------------------------------------------------------------------
	fmt.Println("Halo, Dunia! Selamat datang di belajar Go.")
	fmt.Println("Nama saya Mahasiswa IT")
	fmt.Println("Jurusan: Teknik Informatika")

	// -------------------------------------------------------------------------
	// 2. fmt.Print tidak menambah baris baru otomatis
	// -------------------------------------------------------------------------
	fmt.Print("Baris ini ")
	fmt.Print("digabung ")
	fmt.Println("menjadi satu baris")

	// fmt.Println dengan beberapa argumen memberi spasi otomatis
	fmt.Println("Total harga:", 10000+5000, "(tambah PPN 10%)")

	// -------------------------------------------------------------------------
	// 3. Escape sequence di dalam string
	// -------------------------------------------------------------------------
	fmt.Println("\nEscape sequence:")
	fmt.Println("  \\  -> backslash")
	fmt.Println("  \n  -> baris baru (seperti di awal baris ini)")
	fmt.Println("  \t  -> tab")
	fmt.Println("  \"  -> tanda kutip ganda")

	// -------------------------------------------------------------------------
	// 4. Memanggil fungsi buatan sendiri
	// -------------------------------------------------------------------------
	fmt.Println()
	fmt.Println(sapaan("Rina"))
	fmt.Println(sapaan("Budi"))

	// -------------------------------------------------------------------------
	// 5. Karakter dan kode Unicode-nya
	// -------------------------------------------------------------------------
	fmt.Println("\nKode Unicode huruf 'A':", 'A')
	fmt.Printf("Karakter dari kode 65 : %c\n", 65)

	// Program selesai otomatis setelah main() selesai.
	// Tidak perlu return 0 seperti di C++.
}

// =============================================================================
// LATIHAN:
//   1. Ubah teks sapaan menjadi namamu sendiri, lalu jalankan ulang.
//   2. Buat fungsi baru `perkenalan(nama string, umur int) string` yang
//      mengembalikan satu kalimat perkenalan, lalu panggil di main().
//   3. Tampilkan kode Unicode untuk huruf 'Z' dan karakter dari kode 97.
//   4. Hapus `package main` atau `func main()` lalu jalankan. Catat pesan
//      error dari compiler Go dan jelaskan artinya dengan kalimatmu sendiri.
//   5. Jelaskan kenapa `fmt.Print("Halo")` diikuti `fmt.Print("Dunia")` tidak
//      sama hasilnya dengan `fmt.Println("Halo")` diikuti `fmt.Println("Dunia")`.
// =============================================================================
