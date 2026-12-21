// =============================================================================
// MATERI 15 - METHOD & RECEIVER
// =============================================================================
//
// PRASYARAT : materi 14 (struct), materi 11 (pointer)
// ESTIMASI  : 35 menit
// FILE      : 02_struktur_data/15_method_receiver.go
//
// PETA BAGIAN:
//   1. Method dengan value receiver
//   2. Method dengan pointer receiver (mengubah state)
//   3. Kapan pakai value vs pointer receiver
//   4. Constructor function (New...)
//   5. Method pada tipe non-struct & Stringer
//   6. Method chaining
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 02_struktur_data/15_method_receiver.go
//
// CATATAN:
//   Method adalah fungsi yang punya receiver (parameter sebelum nama fungsi).
//   Value receiver bekerja pada salinan; pointer receiver bekerja pada asli.
// =============================================================================

package main

import (
	"fmt"
	"strings"
)

// -----------------------------------------------------------------------------
// Struct dengan method
// -----------------------------------------------------------------------------
type Rekening struct {
	Pemilik string
	Saldo   int
	Riwayat []string
}

// 1. Value receiver: hanya membaca, tidak mengubah struct asli
func (r Rekening) CekSaldo() int {
	return r.Saldo
}

func (r Rekening) Info() string {
	return fmt.Sprintf("%s: Rp%d", r.Pemilik, r.Saldo)
}

// 2. Pointer receiver: bisa mengubah field struct asli
func (r *Rekening) Setor(jumlah int) {
	if jumlah <= 0 {
		return
	}
	r.Saldo += jumlah
	r.Riwayat = append(r.Riwayat, fmt.Sprintf("setor %d", jumlah))
}

func (r *Rekening) Tarik(jumlah int) bool {
	if jumlah <= 0 || jumlah > r.Saldo {
		return false
	}
	r.Saldo -= jumlah
	r.Riwayat = append(r.Riwayat, fmt.Sprintf("tarik %d", jumlah))
	return true
}

// 4. Constructor: fungsi yang mengembalikan struct siap pakai
func NewRekening(pemilik string, saldoAwal int) *Rekening {
	if saldoAwal < 0 {
		saldoAwal = 0
	}
	return &Rekening{
		Pemilik: pemilik,
		Saldo:   saldoAwal,
		Riwayat: []string{},
	}
}

// 5. Method pada tipe non-struct + Stringer
type Suhu float64 // celcius

func (s Suhu) Fahrenheit() float64 {
	return float64(s)*9/5 + 32
}

// Implementasi fmt.Stringer: mengubah cara fmt mencetak nilai
func (r Rekening) String() string {
	return fmt.Sprintf("Rekening(%s, Rp%d)", r.Pemilik, r.Saldo)
}

// 6. Method chaining: method mengembalikan pointer ke dirinya sendiri
type Query struct {
	Bagian []string
}

func (q *Query) Select(kolom string) *Query {
	q.Bagian = append(q.Bagian, "SELECT "+kolom)
	return q
}

func (q *Query) From(tabel string) *Query {
	q.Bagian = append(q.Bagian, "FROM "+tabel)
	return q
}

func (q *Query) Where(kondisi string) *Query {
	q.Bagian = append(q.Bagian, "WHERE "+kondisi)
	return q
}

func (q *Query) Build() string {
	return strings.Join(q.Bagian, " ")
}

func main() {
	// -------------------------------------------------------------------------
	// 1. Value receiver
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. Value receiver ===")
	r1 := Rekening{Pemilik: "Rina", Saldo: 100_000}
	fmt.Println("CekSaldo:", r1.CekSaldo())
	fmt.Println("Info    :", r1.Info())

	// -------------------------------------------------------------------------
	// 2. Pointer receiver
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. Pointer receiver ===")
	r1.Setor(50_000)
	fmt.Println("setelah setor 50.000:", r1.Info())
	berhasil := r1.Tarik(30_000)
	fmt.Println("tarik 30.000 berhasil?", berhasil, "| saldo:", r1.CekSaldo())
	berhasil = r1.Tarik(500_000)
	fmt.Println("tarik 500.000 berhasil?", berhasil, "| saldo tetap:", r1.CekSaldo())
	fmt.Println("riwayat:", r1.Riwayat)

	// Go otomatis mengubah r1 menjadi &r1 saat memanggil pointer receiver
	// selama r1 addressable.

	// -------------------------------------------------------------------------
	// 3. Kenapa value receiver pada setor tidak bekerja?
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. Bukti value receiver menyalin ===")
	r2 := Rekening{Pemilik: "Budi", Saldo: 10_000}
	salinan := r2
	salinan.Saldo = 999 // mengubah salinan, bukan r2
	fmt.Println("r2 saldo:", r2.Saldo, "| salinan saldo:", salinan.Saldo)

	// -------------------------------------------------------------------------
	// 4. Constructor
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. Constructor ===")
	r3 := NewRekening("Sari", -5)
	fmt.Println("saldo awal negatif dinormalkan:", r3.Info())
	r3.Setor(20_000)
	fmt.Println("setelah setor:", *r3)

	// -------------------------------------------------------------------------
	// 5. Method pada tipe non-struct & Stringer
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 5. Method tipe lain & Stringer ===")
	s := Suhu(30)
	fmt.Printf("%.0f°C = %.1f°F\n", float64(s), s.Fahrenheit())

	fmt.Println("String() otomatis dipakai fmt:", r1)
	fmt.Printf("%v | %s\n", r1, r1)

	// -------------------------------------------------------------------------
	// 6. Method chaining
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 6. Method chaining ===")
	q := (&Query{}).
		Select("nama, harga").
		From("produk").
		Where("harga > 10000")
	fmt.Println(q.Build())
}

// =============================================================================
// LATIHAN:
//   1. Buat struct `PersegiPanjang` (Panjang, Lebar) dengan method Luas()
//      dan Keliling() memakai value receiver.
//   2. Tambahkan method `Skala(faktor float64)` dengan pointer receiver yang
//      mengalikan panjang dan lebar.
//   3. Buat struct `Keranjang` dengan method `Tambah(nama string, harga int)`
//      dan `Total() int` (pointer receiver). Uji dengan 3 barang.
//   4. Buat tipe `Hari int` dengan method `Nama() string` (1=Senin, ...).
//      Implementasikan juga fmt.Stringer.
//   5. Buat builder sederhana untuk kalimat: `Kalimat("Halo").Tambah("dunia").
//      Tanda("!")` yang menghasilkan string "Halo dunia!".
// =============================================================================
