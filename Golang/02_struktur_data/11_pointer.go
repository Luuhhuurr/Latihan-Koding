// =============================================================================
// MATERI 11 - POINTER
// =============================================================================
//
// PRASYARAT : materi 03 (tipe data), materi 09 (fungsi)
// ESTIMASI  : 35 menit
// FILE      : 02_struktur_data/11_pointer.go
//
// PETA BAGIAN:
//   1. Alamat memori: operator &
//   2. Dereferensi: operator *
//   3. Pointer sebagai parameter fungsi (pass by pointer)
//   4. Pointer nil dan pengecekannya
//   5. new() dan pointer ke struct
//   6. Kenapa Go tidak punya pointer arithmetic
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 02_struktur_data/11_pointer.go
//
// CATATAN:
//   Pointer menyimpan ALAMAT memori. Alamat memori bisa berbeda setiap
//   program dijalankan, jadi fokus pada perubahan nilainya, bukan angka
//   alamatnya.
// =============================================================================

package main

import "fmt"

type Akun struct {
	Nama  string
	Saldo int
	Aktif bool
}

// Mengubah lewat pointer: pemanggil ikut berubah
func tambahSaldo(akun *Akun, jumlah int) {
	akun.Saldo += jumlah // Go otomatis menulis (*akun).Saldo
}

// Tanpa pointer: hanya mengubah salinan
func tambahSaldoSalah(akun Akun, jumlah int) {
	akun.Saldo += jumlah
	fmt.Println("  di dalam fungsi (salinan):", akun.Saldo)
}

func tukar(a, b *int) {
	*a, *b = *b, *a
}

func main() {
	// -------------------------------------------------------------------------
	// 1 & 2. Alamat memori dan dereferensi
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. Operator & dan * ===")
	nilai := 42
	alamat := &nilai // alamat = *int
	fmt.Println("nilai        :", nilai)
	fmt.Printf("tipe alamat  : %T\n", alamat)
	fmt.Println("isi alamat   :", *alamat) // dereferensi
	fmt.Println("lokasi memori:", alamat)

	*alamat = 100 // mengubah nilai lewat pointer
	fmt.Println("nilai setelah *alamat = 100:", nilai)

	// -------------------------------------------------------------------------
	// 3. Pointer sebagai parameter
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. Pointer vs value pada parameter ===")
	akun := Akun{Nama: "Rina", Saldo: 50_000, Aktif: true}
	fmt.Println("sebelum        :", akun.Saldo)

	tambahSaldoSalah(akun, 10_000)
	fmt.Println("setelah versi value:", akun.Saldo)

	tambahSaldo(&akun, 10_000)
	fmt.Println("setelah pointer    :", akun.Saldo)

	// Swap dua variabel lewat pointer
	a, b := 3, 7
	tukar(&a, &b)
	fmt.Println("tukar(3,7) ->", a, b)

	// -------------------------------------------------------------------------
	// 4. Pointer nil
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. Pointer nil ===")
	var p *int
	fmt.Println("p == nil?", p == nil)
	// fmt.Println(*p) // PANIC: nil pointer dereference! Jangan dilakukan.

	if p != nil {
		fmt.Println("nilai:", *p)
	} else {
		fmt.Println("pointer masih nil, aman untuk tidak didereferensi")
	}

	// -------------------------------------------------------------------------
	// 5. new() dan pointer ke struct
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. new() ===")
	angka := new(int) // *int menunjuk ke nilai zero (0)
	fmt.Println("*angka awal:", *angka)
	*angka = 7
	fmt.Println("*angka sekarang:", *angka)

	// Struct literal dengan & langsung menghasilkan pointer
	produk := &struct {
		Nama  string
		Harga int
	}{Nama: "Kopi", Harga: 15000}
	fmt.Printf("%s: Rp%d\n", produk.Nama, produk.Harga)

	// Field struct pointer diakses dengan titik (tanpa bintang)
	akun2 := &Akun{Nama: "Budi", Saldo: 0}
	akun2.Saldo = 25_000 // sama dengan (*akun2).Saldo = 25_000
	tambahSaldo(akun2, 5_000)
	fmt.Println("akun2:", akun2.Nama, "saldo", akun2.Saldo)

	// -------------------------------------------------------------------------
	// 6. Pointer arithmetic tidak ada di Go
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 5. Catatan pointer di Go ===")
	fmt.Println("- Tidak ada aritmetika pointer (p++ atau p + 1 tidak ada).")
	fmt.Println("- Gunakan slice untuk mengakses kumpulan data secara berurutan.")
	fmt.Println("- Go punya garbage collector; tidak perlu free() manual.")
}

// =============================================================================
// LATIHAN:
//   1. Buat fungsi `gandakan(n *int)` yang mengalikan nilai yang ditunjuk
//      dengan 2. Panggil pada sebuah variabel dan tampilkan hasilnya.
//   2. Buat fungsi `reset(akun *Akun)` yang mengosongkan saldo dan menonaktifkan
//      akun. Buktikan perubahan terlihat di pemanggil.
//   3. Buat pointer ke slice lalu `append` lewat pointer tersebut. Apa yang
//      terjadi? Jelaskan kenapa slice jarang dikirim sebagai pointer.
//   4. Tulis fungsi yang menerima `*string` dan mengubah isinya menjadi huruf
//      kapital. Gunakan strings.ToUpper.
//   5. Jelaskan perbedaan hasil antara mengirim Akun dengan `Akun` dan `*Akun`
//      ketika fungsi mengubah field-nya.
// =============================================================================
