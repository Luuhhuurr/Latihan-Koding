// =============================================================================
// MATERI 05 - INPUT, OUTPUT & FORMAT (fmt, bufio, strconv)
// =============================================================================
//
// PRASYARAT : materi 03 (variabel & tipe data), materi 04 (operator)
// ESTIMASI  : 35 menit
// FILE      : 01_dasar/05_input_output_fmt.go
//
// PETA BAGIAN:
//   1. fmt.Print, Println, Printf
//   2. Verb format yang paling penting
//   3. Lebar dan presisi (width & precision)
//   4. fmt.Sprintf: format menjadi string
//   5. Membaca input dengan bufio.Scanner
//   6. Konversi string <-> angka dengan strconv
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 01_dasar/05_input_output_fmt.go
//
// CATATAN:
//   Demo input di file ini memakai strings.NewReader supaya bisa dijalankan
//   tanpa menunggu ketikan. Di program nyata, ganti dengan os.Stdin:
//       scanner := bufio.NewScanner(os.Stdin)
// =============================================================================

package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"
)

func main() {
	// -------------------------------------------------------------------------
	// 1. Tiga fungsi cetak dasar
	// -------------------------------------------------------------------------
	fmt.Print("Print: tanpa baris baru otomatis. ")
	fmt.Print("Masih baris yang sama.\n")
	fmt.Println("Println: menambah baris baru dan spasi antar argumen.")
	fmt.Println("Println:", "dua", "argumen", 123)
	fmt.Printf("Printf: format %s berumur %d tahun, IPK %.2f\n", "Sari", 21, 3.75)

	// -------------------------------------------------------------------------
	// 2. Verb format yang sering dipakai
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Verb format ===")
	var (
		nama    = "Budi"
		umur    = 22
		ipk     = 3.456
		aktif   = true
		catatan = "belajar Go"
	)
	fmt.Printf("%s  -> string\n", nama)
	fmt.Printf("%d  -> bilangan bulat desimal\n", umur)
	fmt.Printf("%f  -> float bawaan (6 angka di belakang koma)\n", ipk)
	fmt.Printf("%.2f  -> float 2 angka di belakang koma\n", ipk)
	fmt.Printf("%t  -> boolean\n", aktif)
	fmt.Printf("%q  -> string dengan tanda kutip\n", catatan)
	fmt.Printf("%v  -> nilai apa adanya\n", []int{1, 2, 3})
	fmt.Printf("%T  -> tipe data\n", ipk)
	fmt.Printf("%x  -> heksadesimal; %b -> biner; %o -> oktal\n", 255, 10, 64)
	fmt.Printf("%%  -> tanda persen literal, diskon 10%%\n")

	// -------------------------------------------------------------------------
	// 3. Lebar (width), rata kanan/kiri, dan padding
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Tabel dengan lebar tetap ===")
	fmt.Printf("%-10s %5s %10s\n", "Produk", "Qty", "Harga")
	fmt.Printf("%-10s %5d %10d\n", "Kopi", 2, 15000)
	fmt.Printf("%-10s %5d %10d\n", "Roti", 10, 8000)
	fmt.Printf("%-10s %5d %10d\n", "Teh", 1, 5000)
	// Tanda minus (-) membuat rata kiri. Angka 10 adalah lebar minimal.
	fmt.Printf("\nNol di depan: %05d  |  +%d  |  %+d\n", 42, 7, 7)

	// -------------------------------------------------------------------------
	// 4. Sprintf: format menjadi string, bukan langsung dicetak
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Sprintf ===")
	pesan := fmt.Sprintf("Halo %s, skormu %d/100", nama, 88)
	fmt.Println("Hasil Sprintf:", pesan)
	fmt.Println("Panjang pesan:", len(pesan))

	// Sprint / Sprintln juga mengembalikan string
	gabung := fmt.Sprint("A", "B", 1, 2)
	fmt.Println("Sprint:", gabung)

	// -------------------------------------------------------------------------
	// 5. Membaca input baris per baris dengan bufio.Scanner
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Membaca input (simulasi) ===")
	// Simulasi input: di program nyata pakai os.Stdin
	input := "Sari\n21\nJakarta\n"
	scanner := bufio.NewScanner(strings.NewReader(input))

	var data [3]string
	for i := 0; i < len(data) && scanner.Scan(); i++ {
		data[i] = scanner.Text()
	}
	fmt.Println("Baris 1 (nama) :", data[0])
	fmt.Println("Baris 2 (umur) :", data[1])
	fmt.Println("Baris 3 (kota) :", data[2])

	if err := scanner.Err(); err != nil {
		fmt.Fprintln(os.Stderr, "gagal membaca input:", err)
	}

	// -------------------------------------------------------------------------
	// 6. Konversi string <-> angka dengan strconv
	// -------------------------------------------------------------------------
	fmt.Println("\n=== strconv ===")
	umurStr := data[1]
	umurAngka, err := strconv.Atoi(umurStr)
	if err != nil {
		fmt.Println("gagal konversi:", err)
	} else {
		fmt.Printf("Atoi(%q) = %d, tahun depan umurnya %d\n", umurStr, umurAngka, umurAngka+1)
	}

	// string -> float64
	nilai, _ := strconv.ParseFloat("88.5", 64)
	fmt.Println("ParseFloat(\"88.5\") =", nilai)

	// angka -> string
	fmt.Println("Itoa(2025) =", strconv.Itoa(2025), "| tipe:", fmt.Sprintf("%T", strconv.Itoa(2025)))

	// Konversi yang gagal mengembalikan error, bukan panic
	if _, err := strconv.Atoi("abc"); err != nil {
		fmt.Println("Atoi(\"abc\") gagal seperti seharusnya:", err)
	}

	// String ke boolean
	ok, _ := strconv.ParseBool("true")
	fmt.Println("ParseBool(\"true\") =", ok)
}

// =============================================================================
// LATIHAN:
//   1. Buat tabel data 4 siswa (nama, nilai) dengan kolom rata kiri dan angka
//      rata kanan memakai fmt.Printf.
//   2. Minta input nama dan tahun lahir (simulasikan dengan strings.NewReader),
//      lalu hitung umur dan tampilkan dengan satu kalimat Sprintf.
//   3. Buat program yang membaca dua angka dari input, menjumlahkannya, dan
//      menangani error jika input bukan angka.
//   4. Tampilkan angka 255 dalam desimal, biner, oktal, dan heksadesimal dalam
//      satu baris.
//   5. Format angka 1234567.891 menjadi "1,234,567.89" tanpa mengubah nilainya
//      (petunjuk: Sprintf dengan lebar dan presisi, lalu pikirkan koma ribuan).
// =============================================================================
