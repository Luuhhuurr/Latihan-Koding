// =============================================================================
// MATERI 23 - PANIC & RECOVER
// =============================================================================
//
// PRASYARAT : materi 10 (defer), materi 17 (error handling)
// ESTIMASI  : 30 menit
// FILE      : 03_lanjutan/23_panic_recover.go
//
// PETA BAGIAN:
//   1. Apa itu panic?
//   2. recover: menangkap panic di dalam defer
//   3. Pola aman: fungsi pembungkus yang recover
//   4. Re-panic jika tidak bisa ditangani
//   5. Kapan panic dipakai (dan tidak dipakai)
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 03_lanjutan/23_panic_recover.go
//
// CATATAN:
//   Di Go, kesalahan yang bisa dipulihkan seharusnya dikembalikan sebagai
//   `error`. panic hanya untuk bug programmer atau kondisi mustahil, bukan
//   untuk validasi input biasa.
// =============================================================================

package main

import (
	"errors"
	"fmt"
)

// -----------------------------------------------------------------------------
// 2. recover di dalam defer
// -----------------------------------------------------------------------------
func amanBagi(a, b int) (hasil int, err error) {
	// recover() hanya bekerja jika dipanggil LANGSUNG di dalam defer
	// (atau fungsi yang dipanggil defer) saat panic terjadi.
	defer func() {
		if r := recover(); r != nil {
			err = fmt.Errorf("terjadi panic saat membagi %d/%d: %v", a, b, r)
		}
	}()

	// Fungsi yang panic saat runtime (pembagian bulat dengan 0)
	return a / b, nil
}

// -----------------------------------------------------------------------------
// 3. Pembungkus yang mengubah panic menjadi error
// -----------------------------------------------------------------------------
func harusPositif(n int) int {
	if n < 0 {
		panic("angka harus positif")
	}
	return n
}

func cobaPositif(n int) (angka int, err error) {
	defer func() {
		if r := recover(); r != nil {
			angka = 0
			err = fmt.Errorf("input %d ditolak: %v", n, r)
		}
	}()
	return harusPositif(n), nil
}

// -----------------------------------------------------------------------------
// 4. Re-panic setelah dicatat
// -----------------------------------------------------------------------------
func prosesRisiko() {
	defer func() {
		if r := recover(); r != nil {
			fmt.Println("  [log] panic dicatat:", r)
			panic(r) // lempar lagi supaya pemanggil tahu
		}
	}()
	panic("sesuatu yang fatal")
}

func main() {
	// -------------------------------------------------------------------------
	// 1. Menangkap panic memakai defer + recover
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. recover pada panic ===")
	hasil, err := amanBagi(10, 2)
	fmt.Println("10 / 2 =", hasil, "err:", err)

	hasil, err = amanBagi(10, 0)
	fmt.Println("10 / 0 =", hasil, "err:", err)

	// Tanpa recover, panic menghentikan program:
	// fmt.Println(10 / 0) // panic: runtime error: integer divide by zero

	// -------------------------------------------------------------------------
	// 2. panic eksplisit yang disengaja
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. panic terkendali ===")
	fmt.Println("harusPositif(5) =", harusPositif(5))
	n, err := cobaPositif(-3)
	fmt.Println("cobaPositif(-3) =", n, "err:", err)

	// Nilai panic bisa bertipe apa saja, bukan hanya string
	func() {
		defer func() {
			if r := recover(); r != nil {
				fmt.Printf("  panic ditangkap, tipe %T, nilai: %v\n", r, r)
			}
		}()
		panic(errors.New("error sebagai nilai panic"))
	}()

	// -------------------------------------------------------------------------
	// 3. Re-panic
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. re-panic ===")
	func() {
		defer func() {
			if r := recover(); r != nil {
				fmt.Println("  ditangkap di lapisan luar:", r)
			}
		}()
		prosesRisiko()
	}()

	// -------------------------------------------------------------------------
	// 4. Kapan pakai panic?
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. Kapan panic dipakai? ===")
	fmt.Println("- Error input pengguna / file / jaringan -> kembalikan error.")
	fmt.Println("- Bug programmer (indeks mustahil, state rusak) -> boleh panic.")
	fmt.Println("- Library sebaiknya tidak panic ke pemanggil; ubah ke error.")
	fmt.Println("- recover berguna di batas aplikasi: HTTP handler, worker goroutine.")
}

// =============================================================================
// LATIHAN:
//   1. Buat fungsi `bagiAman(a, b int) (float64, error)` yang mengubah panic
//      pembagian nol menjadi error.
//   2. Buat fungsi `akses(s []int, i int) (int, error)` yang menangkap panic
//      index out of range menjadi error.
//   3. Buat fungsi `jalankanAman(f func()) (err error)` yang menjalankan f dan
//      mengubah panic apa pun menjadi error.
//   4. Buat program yang memanggil 3 fungsi berisiko di dalam satu loop;
//      panic di satu fungsi dicatat, tetapi loop tetap lanjut.
//   5. Jelaskan kenapa `recover()` yang dipanggil di luar defer (misalnya di
//      body fungsi biasa) tidak menangkap apa pun.
// =============================================================================
