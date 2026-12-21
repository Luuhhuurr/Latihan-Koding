// =============================================================================
// MATERI 13 - MAP (DICTIONARY / HASH TABLE)
// =============================================================================
//
// PRASYARAT : materi 08 (range), materi 12 (slice)
// ESTIMASI  : 35 menit
// FILE      : 02_struktur_data/13_map.go
//
// PETA BAGIAN:
//   1. Membuat dan mengisi map
//   2. Membaca, menulis, menghapus, dan comma-ok
//   3. Map sebagai "set" & menghitung frekuensi
//   4. Map bersarang dan slice di dalam map
//   5. Iterasi terurut (sort key)
//   6. Map nil & catatan penting
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 02_struktur_data/13_map.go
//
// CATATAN:
//   Key map harus bertipe "comparable" (string, int, bool, struct tanpa slice/
//   map/function). Urutan iterasi map tidak dijamin.
// =============================================================================

package main

import (
	"fmt"
	"sort"
	"strings"
)

func main() {
	// -------------------------------------------------------------------------
	// 1. Membuat map
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. Membuat map ===")
	// literal
	nilai := map[string]int{
		"Rina": 85,
		"Budi": 78,
	}
	fmt.Println("nilai:", nilai)

	// make: kapasitas awal sebagai petunjuk
	stok := make(map[string]int, 4)
	stok["apel"] = 10
	stok["jeruk"] = 6
	fmt.Println("stok:", stok, "panjang:", len(stok))

	// map kosong (bukan nil) aman untuk diisi
	kosong := map[string]int{}
	kosong["a"] = 1
	fmt.Println("kosong:", kosong)

	// -------------------------------------------------------------------------
	// 2. Baca, tulis, hapus, comma-ok
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. Operasi dasar ===")
	nilai["Sari"] = 92
	fmt.Println("nilai Rina:", nilai["Rina"])

	// Key yang tidak ada mengembalikan zero value (0 untuk int)
	fmt.Println("nilai TidakAda:", nilai["TidakAda"])

	// Comma-ok: bedakan "tidak ada" vs "ada tapi nilainya zero"
	n, ada := nilai["TidakAda"]
	fmt.Printf("nilai[TidakAda] = %d, ada? %v\n", n, ada)
	n, ada = nilai["Budi"]
	fmt.Printf("nilai[Budi]     = %d, ada? %v\n", n, ada)

	delete(nilai, "Budi")
	fmt.Println("setelah delete Budi:", nilai)
	_, masihAda := nilai["Budi"]
	fmt.Println("Budi masih ada?", masihAda)

	// -------------------------------------------------------------------------
	// 3. Map sebagai set & frekuensi
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. Set & frekuensi ===")
	// Set: map[T]struct{} memakai memori minimal
	terlihat := map[string]struct{}{}
	urutan := []string{}
	for _, kata := range strings.Fields("apel jeruk apel mangga jeruk apel") {
		if _, dup := terlihat[kata]; !dup {
			terlihat[kata] = struct{}{}
			urutan = append(urutan, kata)
		}
	}
	fmt.Println("kata unik (urutan kemunculan):", urutan, "| jumlah:", len(terlihat))

	frekuensi := map[string]int{}
	for _, kata := range strings.Fields("apel jeruk apel mangga jeruk apel") {
		frekuensi[kata]++
	}
	fmt.Println("frekuensi:", frekuensi)

	// -------------------------------------------------------------------------
	// 4. Map bersarang dan slice di dalam map
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. Map bersarang ===")
	siswa := map[string]map[string]int{
		"Rina": {"matematika": 90, "ipa": 85},
		"Budi": {"matematika": 78, "ipa": 82},
	}
	// Menambah map baru untuk key yang belum ada
	siswa["Sari"] = map[string]int{"matematika": 95}
	// Nilai map di dalam map tidak bisa diubah langsung; assign ulang
	mapRina := siswa["Rina"]
	mapRina["ipa"] = 88
	siswa["Rina"] = mapRina
	fmt.Println("siswa:", siswa)

	// Map berisi slice: slice bisa di-append lalu di-assign balik
	kelas := map[string][]string{
		"X": {"Rina", "Budi"},
	}
	kelas["X"] = append(kelas["X"], "Sari")
	kelas["XI"] = append(kelas["XI"], "Andi", "Dewi")
	fmt.Println("kelas:", kelas)

	// -------------------------------------------------------------------------
	// 5. Iterasi terurut
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 5. Iterasi terurut ===")
	keys := make([]string, 0, len(nilai))
	for k := range nilai {
		keys = append(keys, k)
	}
	sort.Strings(keys)
	for _, k := range keys {
		fmt.Printf("  %-6s = %d\n", k, nilai[k])
	}

	// -------------------------------------------------------------------------
	// 6. Map nil
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 6. Map nil ===")
	var m map[string]int
	fmt.Println("m == nil:", m == nil, "len:", len(m))
	fmt.Println("baca dari map nil aman:", m["apa saja"]) // 0
	// m["x"] = 1 // PANIC: assignment to entry in nil map
	m = make(map[string]int)
	m["x"] = 1
	fmt.Println("setelah make:", m)

	// Map adalah referensi: menyalin map tidak menggandakan isinya
	alias := m
	alias["y"] = 2
	fmt.Println("m ikut berubah karena alias:", m)
}

// =============================================================================
// LATIHAN:
//   1. Buat map nilai siswa (minimal 5 siswa), tampilkan yang nilainya >= 80,
//      lalu hapus satu siswa.
//   2. Hitung frekuensi setiap kata dari kalimat "saya suka go dan go suka
//      saya", lalu tampilkan hasilnya terurut alfabet.
//   3. Buat fungsi `duplikat(s []string) []string` yang mengembalikan daftar
//      elemen yang muncul lebih dari sekali.
//   4. Buat buku telepon `map[string]string` (nama -> nomor). Tambah fungsi
//      cari yang mengembalikan (nomor, bool).
//   5. Buat map `map[string][]int` berisi daftar nilai tiap siswa, lalu hitung
//      rata-rata setiap siswa dan tampilkan terurut berdasarkan nama.
// =============================================================================
