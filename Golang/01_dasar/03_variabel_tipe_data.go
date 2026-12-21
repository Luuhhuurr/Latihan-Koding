// =============================================================================
// MATERI 03 - VARIABEL, KONSTANTA & TIPE DATA
// =============================================================================
//
// PRASYARAT : materi 01 (hello world)
// ESTIMASI  : 35 menit
// FILE      : 01_dasar/03_variabel_tipe_data.go
//
// PETA BAGIAN:
//   1. Deklarasi var dan :=
//   2. Zero value (nilai default Go)
//   3. Tipe data dasar
//   4. Konstanta dan iota
//   5. Konversi tipe (tidak ada konversi implisit)
//   6. Scope dan shadowing
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 01_dasar/03_variabel_tipe_data.go
//
// CATATAN:
//   Go adalah bahasa bertipe statis: tipe variabel ditentukan saat compile
//   dan tidak bisa berubah. Go TIDAK mengonversi tipe secara otomatis,
//   bahkan int ke int64 harus ditulis eksplisit.
// =============================================================================

package main

import "fmt"

const NamaKurikulum = "Golang" // konstanta di level package

// Tipe buatan sendiri berbasis tipe dasar
type Nilai int

func main() {
	// -------------------------------------------------------------------------
	// 1. Deklarasi variabel
	// -------------------------------------------------------------------------
	// Bentuk lengkap: var nama tipe = nilai
	var nama string = "Rina"
	var umur int = 21

	// Bentuk pendek di dalam fungsi: := (tipe disimpulkan compiler)
	tinggi := 170.5
	aktif := true

	fmt.Println("=== Variabel ===")
	fmt.Printf("Nama   : %s (tipe %T)\n", nama, nama)
	fmt.Printf("Umur   : %d (tipe %T)\n", umur, umur)
	fmt.Printf("Tinggi : %.1f (tipe %T)\n", tinggi, tinggi)
	fmt.Printf("Aktif  : %t (tipe %T)\n", aktif, aktif)

	// Banyak variabel sekaligus
	var x, y int = 10, 20
	fmt.Println("x + y =", x+y)

	// := tidak bisa dipakai di luar fungsi (level package harus pakai var/const)

	// -------------------------------------------------------------------------
	// 2. Zero value: variabel tanpa nilai awal tetap punya nilai default
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Zero value ===")
	var (
		kosongString string
		kosongInt    int
		kosongFloat  float64
		kosongBool   bool
		kosongPtr    *int
	)
	fmt.Printf("%q (string), %d (int), %v (float64), %v (bool), %v (pointer)\n",
		kosongString, kosongInt, kosongFloat, kosongBool, kosongPtr)

	// -------------------------------------------------------------------------
	// 3. Tipe data dasar
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Tipe data dasar ===")
	var bulat8 int8 = 127
	var bulat16 int16 = 32000
	var bulat32 int32 = 2_000_000
	var bulat64 int64 = 9_000_000_000
	var bulatUmum int = 42
	var pecahan32 float32 = 3.14
	var pecahan64 float64 = 3.141592653589793
	var huruf byte = 'A'  // byte = uint8
	var simbol rune = '中' // rune = int32 (karakter Unicode)
	fmt.Printf("int8=%d int16=%d int32=%d int64=%d int=%d\n",
		bulat8, bulat16, bulat32, bulat64, bulatUmum)
	fmt.Printf("float32=%v float64=%v\n", pecahan32, pecahan64)
	fmt.Printf("byte=%c (%d) rune=%c (%d)\n", huruf, huruf, simbol, simbol)

	// Tipe turunan
	skor := Nilai(90)
	fmt.Printf("skor=%d tipe=%T\n", skor, skor)

	// -------------------------------------------------------------------------
	// 4. Konstanta dan iota
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Konstanta ===")
	const PI = 3.14159
	const MaksSkor = 100
	fmt.Println("PI =", PI, "| MaksSkor =", MaksSkor)
	fmt.Println("NamaKurikulum =", NamaKurikulum)

	// iota: penghitung otomatis untuk blok const
	const (
		StatusBaru = iota // 0
		StatusProses
		StatusSelesai
		StatusBatal
	)
	fmt.Println("StatusBaru   :", StatusBaru)
	fmt.Println("StatusProses :", StatusProses)
	fmt.Println("StatusSelesai:", StatusSelesai)
	fmt.Println("StatusBatal  :", StatusBatal)

	// -------------------------------------------------------------------------
	// 5. Konversi tipe harus eksplisit
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Konversi tipe ===")
	a := 10
	b := 3
	fmt.Println("a / b            =", a/b, "(pembagian bulat)")
	fmt.Println("float64(a) / b   =", float64(a)/float64(b))
	nilaiDesimal := 3.99
	fmt.Println("int(3.99)        =", int(nilaiDesimal), "(dipotong, bukan dibulatkan)")
	// fmt.Println(a + nilaiDesimal) // ERROR: mismatched types int and float64

	// -------------------------------------------------------------------------
	// 6. Scope dan shadowing
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Scope & shadowing ===")
	nama = "Rina (luar)"
	if true {
		nama := "Rina (dalam)" // variabel BARU, menutupi yang luar
		fmt.Println("di dalam if :", nama)
	}
	fmt.Println("di luar if  :", nama)
}

// =============================================================================
// LATIHAN:
//   1. Buat variabel untuk data dirimu (nama, umur, kota, status mahasiswa),
//      lalu tampilkan semuanya dengan fmt.Printf dan verb yang tepat.
//   2. Deklarasikan variabel tanpa nilai lalu cetak zero value-nya untuk tipe
//      string, int, bool, dan float64.
//   3. Buat blok const dengan iota untuk hari kerja (Senin=1 sampai Jumat=5)
//      tanpa menulis angka satu per satu.
//   4. Hitung rata-rata dari tiga nilai int. Pastikan hasilnya desimal dengan
//      mengonversi ke float64.
//   5. Buat dua variabel `x` di dalam dan di luar blok if. Cetak keduanya dan
//      jelaskan kenapa nilainya bisa berbeda.
// =============================================================================
