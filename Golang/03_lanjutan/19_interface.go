// =============================================================================
// MATERI 19 - INTERFACE
// =============================================================================
//
// PRASYARAT : materi 15 (method), materi 18 (embedding)
// ESTIMASI  : 40 menit
// FILE      : 03_lanjutan/19_interface.go
//
// PETA BAGIAN:
//   1. Interface: kontrak berisi daftar method
//   2. Implementasi implisit (tanpa kata kunci implements)
//   3. Polimorfisme: satu interface banyak tipe
//   4. Interface kosong (any) & type assertion singkat
//   5. fmt.Stringer & error sebagai interface bawaan
//   6. Jebakan: interface nil vs pointer nil
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 03_lanjutan/19_interface.go
//
// CATATAN:
//   Tipe di Go memenuhi interface secara OTOMATIS jika punya semua method
//   yang diminta. Tidak ada deklarasi "implements".
// =============================================================================

package main

import (
	"fmt"
	"math"
)

// -----------------------------------------------------------------------------
// 1. Definisi interface
// -----------------------------------------------------------------------------
type Bentuk interface {
	Luas() float64
	Keliling() float64
	Nama() string
}

// -----------------------------------------------------------------------------
// 2. Tipe-tipe yang memenuhi Bentuk (implisit)
// -----------------------------------------------------------------------------
type Persegi struct {
	Sisi float64
}

func (p Persegi) Luas() float64     { return p.Sisi * p.Sisi }
func (p Persegi) Keliling() float64 { return 4 * p.Sisi }
func (p Persegi) Nama() string      { return "persegi" }

type Lingkaran struct {
	JariJari float64
}

func (l Lingkaran) Luas() float64     { return math.Pi * l.JariJari * l.JariJari }
func (l Lingkaran) Keliling() float64 { return 2 * math.Pi * l.JariJari }
func (l Lingkaran) Nama() string      { return "lingkaran" }

type Segitiga struct {
	Alas, Tinggi        float64
	SisiA, SisiB, SisiC float64
}

func (s Segitiga) Luas() float64     { return 0.5 * s.Alas * s.Tinggi }
func (s Segitiga) Keliling() float64 { return s.SisiA + s.SisiB + s.SisiC }
func (s Segitiga) Nama() string      { return "segitiga" }

// Fungsi yang bekerja dengan interface apa pun yang memenuhi Bentuk
func cetakBentuk(b Bentuk) {
	fmt.Printf("%-10s luas=%8.2f keliling=%8.2f\n", b.Nama(), b.Luas(), b.Keliling())
}

// Interface kecil lebih baik: cukup butuh method String()
type PemberiNama interface {
	Nama() string
}

func sapa(x PemberiNama) string {
	return "Halo, aku " + x.Nama()
}

// -----------------------------------------------------------------------------
// 4. Interface kosong: any = interface{}
// -----------------------------------------------------------------------------
func jelaskan(x any) string {
	// type switch singkat (detail di materi 20)
	switch v := x.(type) {
	case int:
		return fmt.Sprintf("int %d", v)
	case string:
		return fmt.Sprintf("string %q", v)
	case bool:
		return fmt.Sprintf("bool %v", v)
	case []int:
		return fmt.Sprintf("slice int %v", v)
	default:
		return fmt.Sprintf("tipe lain (%T)", v)
	}
}

// -----------------------------------------------------------------------------
// 5. Interface bawaan: Stringer
// -----------------------------------------------------------------------------
type Nilai int

func (n Nilai) String() string {
	label := []string{"nol", "satu", "dua", "tiga", "empat"}
	if n >= 0 && int(n) < len(label) {
		return label[n]
	}
	return fmt.Sprintf("%d", int(n))
}

func main() {
	// -------------------------------------------------------------------------
	// 1-3. Polimorfisme
	// -------------------------------------------------------------------------
	fmt.Println("=== Polimorfisme dengan interface ===")
	bentuk := []Bentuk{
		Persegi{Sisi: 5},
		Lingkaran{JariJari: 7},
		Segitiga{Alas: 6, Tinggi: 4, SisiA: 3, SisiB: 4, SisiC: 5},
	}
	luasTotal := 0.0
	for _, b := range bentuk {
		cetakBentuk(b)
		luasTotal += b.Luas()
	}
	fmt.Printf("total luas semua bentuk: %.2f\n", luasTotal)

	// -------------------------------------------------------------------------
	// 2. Implementasi implisit: dicek saat compile
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Implementasi implisit ===")
	// Variabel interface bisa menampung tipe konkret apa pun yang memenuhi
	var b Bentuk = Persegi{Sisi: 3}
	fmt.Println("b:", b.Nama(), "| tipe dinamis:", fmt.Sprintf("%T", b))

	// Interface kecil bisa dipenuhi oleh tipe yang punya method tersebut
	fmt.Println(sapa(Persegi{Sisi: 1}))
	fmt.Println(sapa(Lingkaran{JariJari: 1}))

	// -------------------------------------------------------------------------
	// 4. Interface kosong (any)
	// -------------------------------------------------------------------------
	fmt.Println("\n=== any (interface kosong) ===")
	data := []any{42, "Go", true, []int{1, 2, 3}, 3.14}
	for _, d := range data {
		fmt.Printf("  %T -> %s\n", d, jelaskan(d))
	}

	// -------------------------------------------------------------------------
	// 5. fmt.Stringer & error
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Stringer ===")
	fmt.Println("Nilai(3)   :", Nilai(3))
	fmt.Printf("Nilai(1)   : %v | %s\n", Nilai(1), Nilai(1))

	// error juga sebuah interface bawaan:
	var err error = fmt.Errorf("contoh error")
	fmt.Println("error sebagai interface:", err.Error())

	// -------------------------------------------------------------------------
	// 6. Jebakan interface nil
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Jebakan nil interface ===")
	var iface any
	fmt.Println("var iface any -> iface == nil?", iface == nil)

	var p *int // pointer nil
	// Memasukkan pointer nil ke any membuat interface TIDAK nil
	iface = p
	fmt.Println("berisi pointer nil -> iface == nil?", iface == nil)
	fmt.Printf("tipe di dalam: %T, nilai: %v\n", iface, iface)
	fmt.Println("Selalu kembalikan nil literal untuk error, bukan pointer nil.")
}

// =============================================================================
// LATIHAN:
//   1. Buat interface `Hewan` dengan method `Suara() string` dan `Nama() string`.
//      Implementasikan pada `Anjing`, `Kucing`, dan `Sapi`.
//   2. Buat fungsi `buatSuaraSemua(h []Hewan)` yang mencetak nama dan suaranya.
//   3. Buat interface `Penghitung` dengan method `Hitung() int`. Implementasikan
//      pada beberapa tipe (misalnya string yang mengembalikan panjang).
//   4. Buat tipe `Uang int` yang mengimplementasikan fmt.Stringer dengan format
//      "Rp10.000" (petunjuk: gunakan strconv + pemisah ribuan sederhana).
//   5. Jelaskan kenapa interface kecil (1-2 method) lebih disarankan daripada
//      interface besar di Go.
// =============================================================================
