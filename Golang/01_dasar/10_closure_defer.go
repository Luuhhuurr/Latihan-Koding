// =============================================================================
// MATERI 10 - CLOSURE & DEFER
// =============================================================================
//
// PRASYARAT : materi 09 (fungsi)
// ESTIMASI  : 35 menit
// FILE      : 01_dasar/10_closure_defer.go
//
// PETA BAGIAN:
//   1. Closure: fungsi yang menangkap variabel luar
//   2. Factory function & state privat
//   3. Hati-hati variabel loop di closure
//   4. defer: menjalankan kode saat fungsi selesai
//   5. Urutan LIFO & argumen defer dievaluasi langsung
//   6. Pola defer untuk membersihkan resource
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 01_dasar/10_closure_defer.go
// =============================================================================

package main

import (
	"fmt"
	"strings"
)

func main() {
	// -------------------------------------------------------------------------
	// 1. Closure dasar
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. Closure dasar ===")
	pesan := "Halo"
	ucapkan := func(nama string) {
		fmt.Println(pesan + ", " + nama)
	}
	ucapkan("Rina")
	pesan = "Selamat pagi"
	ucapkan("Budi") // closure melihat nilai variabel TERKINI

	// -------------------------------------------------------------------------
	// 2. Factory function: setiap counter punya state sendiri
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. Counter dengan closure ===")
	buatCounter := func() func() int {
		hitung := 0 // variabel ini "hidup" selama closure masih dipakai
		return func() int {
			hitung++
			return hitung
		}
	}

	counterA := buatCounter()
	counterB := buatCounter()
	fmt.Println("A:", counterA(), counterA(), counterA())
	fmt.Println("B:", counterB())
	fmt.Println("A lagi:", counterA()) // state A tetap miliknya sendiri

	// Akumulator dengan parameter
	buatPenambah := func(basis int) func(int) int {
		return func(n int) int {
			return basis + n
		}
	}
	tambah10 := buatPenambah(10)
	fmt.Println("tambah10(5)  =", tambah10(5))
	fmt.Println("tambah10(20) =", tambah10(20))

	// -------------------------------------------------------------------------
	// 3. Variabel loop di closure
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. Closure di dalam loop ===")
	// Sejak Go 1.22, variabel range per-iterasi adalah variabel baru.
	fungsi := make([]func() int, 3)
	for i := 0; i < 3; i++ {
		fungsi[i] = func() int { return i }
	}
	fmt.Println("hasil:", fungsi[0](), fungsi[1](), fungsi[2]())
	// Di Go < 1.22 hasilnya 3 3 3 karena i dipakai bersama. go.mod kita 1.22+.

	// -------------------------------------------------------------------------
	// 4. defer: dijadwalkan saat fungsi selesai
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. defer ===")
	contohDefer()

	// -------------------------------------------------------------------------
	// 5. LIFO dan evaluasi argumen defer
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 5. Urutan LIFO & argumen defer ===")
	func() {
		for i := 1; i <= 3; i++ {
			defer fmt.Println("  defer ke-", i)
		}
		fmt.Println("  body fungsi selesai, defer dijalankan terbalik:")
	}()

	nilai := 100
	func() {
		defer fmt.Println("  argumen defer dievaluasi saat defer ditulis:", nilai)
		nilai = 200
		fmt.Println("  nilai di dalam body sekarang:", nilai)
	}()

	// -------------------------------------------------------------------------
	// 6. Pola membersihkan resource
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 6. Pola defer untuk resource ===")
	fmt.Println(bacaData())

	// defer juga dipakai saat mengunci mutex: mu.Lock(); defer mu.Unlock()
	fmt.Println("defer tetap jalan walau fungsi return lebih awal.")
}

func contohDefer() {
	defer fmt.Println("  [defer] selesai di akhir contohDefer")
	fmt.Println("  langkah 1")
	fmt.Println("  langkah 2")
	// Output: langkah 1, langkah 2, lalu pesan defer.
}

func bacaData() string {
	var log []string
	tutup := func() {
		log = append(log, "resource ditutup")
	}
	defer tutup()

	log = append(log, "buka resource")
	log = append(log, "baca data")
	log = append(log, "olah data")
	return strings.Join(log, " -> ")
}

// =============================================================================
// LATIHAN:
//   1. Buat closure `buatPengali(k int) func(int) int` lalu pakai untuk
//      membuat pengali 2 dan pengali 5.
//   2. Buat closure yang menyimpan total belanja; setiap kali dipanggil dengan
//      harga, total bertambah dan dikembalikan.
//   3. Jelaskan dengan kata-katamu kenapa counterA dan counterB tidak saling
//      memengaruhi.
//   4. Buat fungsi yang memakai tiga defer dan tunjukkan urutan eksekusinya.
//   5. Buat fungsi `durasiRataRata` yang memakai defer untuk mencatat selesai
//      di akhir, lalu mengembalikan hasil perhitungan.
// =============================================================================
