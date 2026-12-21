// =============================================================================
// MATERI 06 - PERCABANGAN (if, else, switch)
// =============================================================================
//
// PRASYARAT : materi 04 (operator)
// ESTIMASI  : 30 menit
// FILE      : 01_dasar/06_percabangan.go
//
// PETA BAGIAN:
//   1. if, else if, else
//   2. if dengan statement inisialisasi
//   3. switch dengan ekspresi
//   4. switch tanpa ekspresi (pengganti if-else panjang)
//   5. switch dengan inisialisasi & fallthrough
//   6. Memilih dengan switch vs if
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 01_dasar/06_percabangan.go
//
// CATATAN:
//   Di Go, kondisi if TIDAK memakai tanda kurung, dan kurung kurawal buka
//   harus di baris yang sama dengan if. switch otomatis berhenti di setiap
//   case (tidak perlu break seperti di C++/PHP).
// =============================================================================

package main

import "fmt"

func nilaiHuruf(nilai int) string {
	// -------------------------------------------------------------------------
	// 1. if / else if / else
	// -------------------------------------------------------------------------
	if nilai >= 85 {
		return "A"
	} else if nilai >= 75 {
		return "B"
	} else if nilai >= 60 {
		return "C"
	} else if nilai >= 50 {
		return "D"
	} else {
		return "E"
	}
}

func kategoriUmur(umur int) string {
	// -------------------------------------------------------------------------
	// 2. if dengan statement inisialisasi
	// -------------------------------------------------------------------------
	// Variabel `kelompok` hanya hidup di dalam blok if/else ini.
	if kelompok := umur / 10; kelompok < 2 {
		return "anak-anak"
	} else if kelompok < 6 {
		return "remaja-dewasa awal"
	} else {
		return "dewasa"
	}
}

func namaHari(angka int) string {
	// -------------------------------------------------------------------------
	// 3. switch dengan ekspresi
	// -------------------------------------------------------------------------
	switch angka {
	case 1:
		return "Senin"
	case 2:
		return "Selasa"
	case 3:
		return "Rabu"
	case 4:
		return "Kamis"
	case 5:
		return "Jumat"
	case 6, 7: // satu case bisa berisi beberapa nilai
		return "Akhir pekan"
	default:
		return "Tidak valid"
	}
}

func klasifikasiNilai(n int) string {
	// -------------------------------------------------------------------------
	// 4. switch tanpa ekspresi (switch true)
	// -------------------------------------------------------------------------
	switch {
	case n >= 90:
		return "Sangat baik"
	case n >= 75:
		return "Baik"
	case n >= 60:
		return "Cukup"
	default:
		return "Perlu belajar lagi"
	}
}

func cekHariKerja(hari string) {
	// -------------------------------------------------------------------------
	// 5. switch dengan inisialisasi & fallthrough
	// -------------------------------------------------------------------------
	switch h := hari; h {
	case "Sabtu", "Minggu":
		fmt.Printf("%-8s -> libur\n", h)
	default:
		fmt.Printf("%-8s -> hari kerja\n", h)
		// fallthrough akan menjalankan case berikutnya TANPA mengecek kondisinya.
		// Hampir tidak pernah dipakai; ditunjukkan hanya agar kamu tahu.
	}
}

func main() {
	// Contoh if
	fmt.Println("=== if / else if / else ===")
	for _, n := range []int{95, 80, 65, 45, 30} {
		fmt.Printf("Nilai %3d -> huruf %s\n", n, nilaiHuruf(n))
	}

	// Contoh if dengan inisialisasi
	fmt.Println("\n=== if dengan inisialisasi ===")
	for _, u := range []int{12, 25, 70} {
		fmt.Printf("Umur %2d -> %s\n", u, kategoriUmur(u))
	}

	// Contoh switch ekspresi
	fmt.Println("\n=== switch ekspresi ===")
	for i := 0; i <= 8; i++ {
		fmt.Printf("Hari ke-%d: %s\n", i, namaHari(i))
	}

	// Contoh switch tanpa ekspresi
	fmt.Println("\n=== switch tanpa ekspresi ===")
	for _, n := range []int{95, 78, 62, 40} {
		fmt.Printf("Nilai %3d -> %s\n", n, klasifikasiNilai(n))
	}

	// Contoh switch dengan inisialisasi
	fmt.Println("\n=== switch dengan inisialisasi ===")
	cekHariKerja("Senin")
	cekHariKerja("Sabtu")

	// fallthrough eksplisit (hanya untuk pengetahuan)
	fmt.Println("\n=== fallthrough (hati-hati) ===")
	switch x := 1; x {
	case 1:
		fmt.Println("case 1 dijalankan")
		fallthrough
	case 2:
		fmt.Println("case 2 ikut dijalankan karena fallthrough")
	case 3:
		fmt.Println("case 3 tidak dijalankan")
	}

	// -------------------------------------------------------------------------
	// 6. Catatan: switch lebih rapi untuk banyak nilai diskrit;
	//    if lebih jelas untuk rentang atau kondisi gabungan.
	// -------------------------------------------------------------------------
	fmt.Println("\n=== Ringkasan ===")
	fmt.Println("switch: cocok untuk nilai diskrit seperti hari, status, perintah.")
	fmt.Println("if    : cocok untuk rentang angka atau kondisi logika gabungan.")
}

// =============================================================================
// LATIHAN:
//   1. Buat fungsi `ganjilGenap(n int) string` memakai if/else.
//   2. Buat fungsi `namaBulan(angka int) string` memakai switch untuk bulan
//      1-12, dengan default "Bulan tidak valid".
//   3. Buat penentu tarif parkir: 1 jam pertama Rp5.000, jam berikutnya
//      Rp3.000/jam, maksimal Rp25.000. Gunakan if/else if.
//   4. Tulis ulang latihan 3 memakai switch tanpa ekspresi. Bandingkan mana
//      yang lebih mudah dibaca.
//   5. Buat program yang memeriksa input string perintah ("start", "stop",
//      "status") memakai switch; perintah tak dikenal masuk default.
// =============================================================================
