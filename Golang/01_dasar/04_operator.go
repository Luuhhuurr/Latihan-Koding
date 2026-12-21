// =============================================================================
// MATERI 04 - OPERATOR
// =============================================================================
//
// PRASYARAT : materi 03 (variabel & tipe data)
// ESTIMASI  : 30 menit
// FILE      : 01_dasar/04_operator.go
//
// PETA BAGIAN:
//   1. Operator aritmetika
//   2. Operator perbandingan
//   3. Operator logika
//   4. Operator bitwise
//   5. Operator penugasan (assignment)
//   6. Prioritas operator
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 01_dasar/04_operator.go
// =============================================================================

package main

import "fmt"

func main() {
	// -------------------------------------------------------------------------
	// 1. Aritmetika
	// -------------------------------------------------------------------------
	fmt.Println("=== Aritmetika ===")
	a, b := 17, 5
	fmt.Printf("%d + %d = %d\n", a, b, a+b)
	fmt.Printf("%d - %d = %d\n", a, b, a-b)
	fmt.Printf("%d * %d = %d\n", a, b, a*b)
	fmt.Printf("%d / %d = %d (pembagian bulat)\n", a, b, a/b)
	fmt.Printf("%d %% %d = %d (sisa bagi)\n", a, b, a%b)
	fmt.Printf("float64(%d) / %d = %.2f\n", a, b, float64(a)/float64(b))

	// Operator ++ dan -- hanya sebagai statement, bukan ekspresi.
	// Tidak ada ++x di Go, dan x++ tidak bisa dipakai di dalam ekspresi.
	penghitung := 0
	penghitung++
	penghitung++
	fmt.Println("penghitung setelah ++ dua kali:", penghitung)

	// String juga bisa digabung dengan +
	fmt.Println("Go" + " " + "lang" + " " + string(rune('!')))

	// -------------------------------------------------------------------------
	// 2. Perbandingan (hasilnya bool)
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Perbandingan ===")
	fmt.Println("a == b :", a == b)
	fmt.Println("a != b :", a != b)
	fmt.Println("a > b  :", a > b)
	fmt.Println("a < b  :", a < b)
	fmt.Println("a >= 17:", a >= 17)
	fmt.Println("a <= 16:", a <= 16)

	// Perbandingan string membandingkan leksikografis (urutan kamus)
	fmt.Println(`"apel" < "jeruk" :`, "apel" < "jeruk")

	// -------------------------------------------------------------------------
	// 3. Logika
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Logika ===")
	benar, salah := true, false
	fmt.Println("true && false :", benar && salah)
	fmt.Println("true || false :", benar || salah)
	fmt.Println("!true         :", !benar)

	// Short-circuit: sisi kanan tidak dievaluasi jika sudah pasti hasilnya
	funcDipanggil := false
	cek := func() bool {
		funcDipanggil = true
		return true
	}
	_ = salah && cek()
	fmt.Println("AND short-circuit, fungsi dipanggil?", funcDipanggil) // false
	_ = benar || cek()
	fmt.Println("OR short-circuit, fungsi dipanggil? ", funcDipanggil) // masih false

	// -------------------------------------------------------------------------
	// 4. Bitwise
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Bitwise ===")
	p, q := 12, 10 // 12 = 1100, 10 = 1010 (biner)
	fmt.Printf("p & q  (AND)  = %d (%04b)\n", p&q, p&q)
	fmt.Printf("p | q  (OR)   = %d (%04b)\n", p|q, p|q)
	fmt.Printf("p ^ q  (XOR)  = %d (%04b)\n", p^q, p^q)
	fmt.Printf("p &^ q (AND NOT) = %d (%04b)\n", p&^q, p&^q)
	fmt.Printf("p << 1 (geser kiri)  = %d\n", p<<1)
	fmt.Printf("p >> 1 (geser kanan) = %d\n", p>>1)

	// -------------------------------------------------------------------------
	// 5. Penugasan
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Penugasan ===")
	n := 10
	n += 5
	fmt.Println("n += 5  ->", n)
	n -= 3
	fmt.Println("n -= 3  ->", n)
	n *= 2
	fmt.Println("n *= 2  ->", n)
	n /= 4
	fmt.Println("n /= 4  ->", n)
	n %= 4
	fmt.Println("n %= 4  ->", n)

	// -------------------------------------------------------------------------
	// 6. Prioritas operator
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Prioritas ===")
	fmt.Println("2 + 3 * 4     =", 2+3*4)                                          // 14
	fmt.Println("(2 + 3) * 4   =", (2+3)*4)                                        // 20
	fmt.Println("10 - 2 - 3    =", 10-2-3)                                         // 5, kiri ke kanan
	fmt.Println("benar || salah && salah =", contohPrioritas(benar, salah, salah)) // true, && lebih tinggi
}

// contohPrioritas dipisah ke fungsi agar nilai boolean tidak dianggap konstan
// oleh compiler/vet saat demonstrasi prioritas operator.
func contohPrioritas(a, b, c bool) bool {
	return a || b && c
}

// =============================================================================
// LATIHAN:
//   1. Hitung luas dan keliling lingkaran dengan jari-jari 7. Gunakan
//      konstanta PI dan tampilkan dua angka di belakang koma.
//   2. Buat program yang mengecek apakah sebuah tahun kabisat memakai
//      operator logika && dan ||.
//   3. Tukar isi dua variabel (a dan b) TANPA variabel ketiga. Gunakan
//      operator aritmetika atau bitwise XOR.
//   4. Tampilkan hasil `12 & 10`, `12 | 10`, `12 ^ 10` dalam biner memakai
//      fmt.Printf dengan verb %b.
//   5. Tulis ekspresi `10 - 2 * 3 + 4 / 2`. Hitung manual dulu, lalu buktikan
//      dengan program. Tambahkan tanda kurung agar hasilnya 12.
// =============================================================================
