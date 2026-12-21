// =============================================================================
// MATERI 14 - STRUCT
// =============================================================================
//
// PRASYARAT : materi 03 (tipe data), materi 11 (pointer)
// ESTIMASI  : 35 menit
// FILE      : 02_struktur_data/14_struct.go
//
// PETA BAGIAN:
//   1. Mendefinisikan dan membuat struct
//   2. Struct literal: named vs positional
//   3. Field, zero value, dan perbandingan struct
//   4. Struct bersarang (nested)
//   5. Anonymous struct
//   6. Struct sebagai key map & slice of struct
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 02_struktur_data/14_struct.go
//
// CATATAN:
//   Struct adalah tipe data gabungan yang dikirim BY VALUE (disalin). Kalau
//   ingin mengubah field lewat fungsi, kirim pointer ke struct (&x).
// =============================================================================

package main

import "fmt"

// Definisi struct
type Mahasiswa struct {
	ID     int
	Nama   string
	Umur   int
	IPK    float64
	Alamat Alamat
	Aktif  bool
}

type Alamat struct {
	Jalan string
	Kota  string
	Kode  string
}

func main() {
	// -------------------------------------------------------------------------
	// 1. Zero value & field access
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. Zero value struct ===")
	var m1 Mahasiswa
	fmt.Printf("m1 = %+v\n", m1) // %+v menampilkan nama field

	// -------------------------------------------------------------------------
	// 2. Struct literal
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. Struct literal ===")
	// Named fields (disarankan: jelas dan tahan perubahan urutan)
	m2 := Mahasiswa{
		ID:     1,
		Nama:   "Rina",
		Umur:   21,
		IPK:    3.75,
		Aktif:  true,
		Alamat: Alamat{Jalan: "Jl. Merdeka 1", Kota: "Bandung", Kode: "40111"},
	}
	fmt.Printf("m2 = %+v\n", m2)
	fmt.Println("Nama:", m2.Nama, "| Kota:", m2.Alamat.Kota)

	// Positional (semua field harus diisi sesuai urutan)
	m3 := Mahasiswa{2, "Budi", 22, 3.4, Alamat{"Jl. Sudirman 2", "Jakarta", "10210"}, true}
	fmt.Println("m3:", m3.Nama, m3.Alamat.Kota)

	// -------------------------------------------------------------------------
	// 3. Perbandingan struct
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. Perbandingan struct ===")
	// Struct bisa dibandingkan dengan == jika SEMUA field-nya comparable
	a := Mahasiswa{ID: 9, Nama: "Sama"}
	b := Mahasiswa{ID: 9, Nama: "Sama"}
	fmt.Println("a == b:", a == b)
	b.IPK = 3.0
	fmt.Println("setelah field berubah, a == b:", a == b)

	// -------------------------------------------------------------------------
	// 4. Struct bersarang
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. Struct bersarang ===")
	fmt.Printf("%s tinggal di %s, %s (%s)\n",
		m2.Nama, m2.Alamat.Jalan, m2.Alamat.Kota, m2.Alamat.Kode)

	// Memodifikasi field bersarang
	m2.Alamat.Kota = "Bogor"
	fmt.Println("kota baru:", m2.Alamat.Kota)

	// -------------------------------------------------------------------------
	// 5. Anonymous struct
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 5. Anonymous struct ===")
	// Cocok untuk data sementara, misalnya baris tabel
	tabel := []struct {
		Nama  string
		Nilai int
	}{
		{"Rina", 90},
		{"Budi", 78},
		{"Sari", 85},
	}
	for _, baris := range tabel {
		fmt.Printf("  %-6s %3d\n", baris.Nama, baris.Nilai)
	}

	// -------------------------------------------------------------------------
	// 6. Slice of struct & map dengan key struct
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 6. Slice of struct & key struct ===")
	daftar := []Mahasiswa{m2, m3}
	totalIPK := 0.0
	for _, m := range daftar {
		totalIPK += m.IPK
	}
	fmt.Printf("rata-rata IPK: %.2f\n", totalIPK/float64(len(daftar)))

	// Key map berupa struct
	type Titik struct{ X, Y int }
	peta := map[Titik]string{
		{0, 0}: "titik asal",
		{1, 2}: "contoh",
	}
	fmt.Println("peta[{1,2}]:", peta[Titik{1, 2}])

	// Menyalin struct membuat salinan independen
	salinan := m3
	salinan.Nama = "Bukan Budi"
	fmt.Println("m3.Nama tetap:", m3.Nama, "| salinan.Nama:", salinan.Nama)

	// Perubahan lewat pointer mengubah struct asli
	ubahNama(&m3, "Budi Santoso")
	fmt.Println("m3.Nama setelah ubahNama:", m3.Nama)
}

func ubahNama(m *Mahasiswa, namaBaru string) {
	m.Nama = namaBaru
}

// =============================================================================
// LATIHAN:
//   1. Buat struct `Buku` dengan field Judul, Penulis, Tahun, Harga. Buat
//      3 data buku lalu tampilkan dalam bentuk tabel.
//   2. Buat struct `Karyawan` berisi struct `Alamat`. Tampilkan nama dan kota
//      semua karyawan.
//   3. Buat fungsi `cariBuku(daftar []Buku, judul string) (Buku, bool)`.
//   4. Buat slice of struct nilai siswa, lalu cari siswa dengan IPK tertinggi.
//   5. Buat anonymous struct untuk 4 baris data transaksi (nama barang, qty,
//      harga), lalu hitung total belanja tiap baris dan keseluruhan.
// =============================================================================
