// =============================================================================
// MATERI 27 - GOROUTINE (KONKURENSI DASAR)
// =============================================================================
//
// PRASYARAT : materi 09 (fungsi), materi 10 (defer)
// ESTIMASI  : 40 menit
// FILE      : 03_lanjutan/27_goroutine.go
//
// PETA BAGIAN:
//   1. Menjalankan goroutine dengan kata kunci go
//   2. Menunggu goroutine selesai dengan sync.WaitGroup
//   3. Mengumpulkan hasil tanpa race (channel)
//   4. Urutan eksekusi tidak dijamin
//   5. Mengapa goroutine di main() bisa tidak sempat jalan
//   6. GOMAXPROCS & jumlah CPU
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 03_lanjutan/27_goroutine.go
//
// CATATAN:
//   Goroutine adalah thread ringan yang dikelola runtime Go. Jangan pernah
//   berasumsi urutan selesainya; gunakan WaitGroup/channel untuk sinkronisasi.
// =============================================================================

package main

import (
	"fmt"
	"runtime"
	"sync"
	"time"
)

func kerja(id int, hasil chan<- string, wg *sync.WaitGroup) {
	defer wg.Done()
	// Simulasi pekerjaan (jangan pakai time.Sleep di kode produksi;
	// di sini hanya agar durasi terlihat)
	time.Sleep(time.Duration(id) * 10 * time.Millisecond)
	hasil <- fmt.Sprintf("pekerjaan %d selesai", id)
}

func main() {
	// -------------------------------------------------------------------------
	// 1 & 2. Goroutine + WaitGroup
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. Goroutine & WaitGroup ===")
	var wg sync.WaitGroup

	for i := 1; i <= 3; i++ {
		wg.Add(1) // tambah SEBELUM goroutine dijalankan
		go func(id int) {
			defer wg.Done()
			fmt.Printf("  goroutine %d berjalan\n", id)
		}(i)
	}
	wg.Wait() // tunggu semua selesai
	fmt.Println("semua goroutine selesai")

	// -------------------------------------------------------------------------
	// 3. Mengumpulkan hasil lewat channel agar rapi
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. Mengumpulkan hasil via channel ===")
	hasil := make(chan string, 4)
	var wg2 sync.WaitGroup
	mulai := time.Now()
	for i := 1; i <= 4; i++ {
		wg2.Add(1)
		go kerja(i, hasil, &wg2)
	}
	wg2.Wait()
	close(hasil) // tutup setelah semua pengirim selesai
	for pesan := range hasil {
		fmt.Println(" ", pesan)
	}
	fmt.Printf("total waktu (paralel): sekitar %v\n", time.Since(mulai).Round(time.Millisecond))

	// -------------------------------------------------------------------------
	// 4. Urutan tidak dijamin
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. Urutan tidak dijamin ===")
	var wg3 sync.WaitGroup
	for i := 0; i < 5; i++ {
		wg3.Add(1)
		go func(n int) {
			defer wg3.Done()
			fmt.Print(n, " ")
		}(i)
	}
	wg3.Wait()
	fmt.Println("<- bisa berbeda setiap kali dijalankan")

	// -------------------------------------------------------------------------
	// 5. Main yang selesai duluan mematikan goroutine lain
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. Tanpa WaitGroup ===")
	go fmt.Println("  pesan ini MUNGKIN tidak sempat tercetak")
	// Tidak ada wg.Wait() di sini, jadi main bisa langsung selesai.
	// Karena itu kita biasanya menunggu; tapi demo di atas sengaja
	// tidak menunggu untuk menunjukkan risikonya.

	// -------------------------------------------------------------------------
	// 6. GOMAXPROCS
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 5. GOMAXPROCS ===")
	fmt.Println("Jumlah CPU logis:", runtime.NumCPU())
	fmt.Println("GOMAXPROCS      :", runtime.GOMAXPROCS(0))
	fmt.Println("Jumlah goroutine saat ini:", runtime.NumGoroutine())
}

// =============================================================================
// LATIHAN:
//   1. Jalankan 5 goroutine yang masing-masing mencetak "tugas N selesai",
//      tunggu semuanya dengan WaitGroup.
//   2. Buat fungsi yang menerima slice angka, memproses tiap angka di
//      goroutine berbeda, dan mengembalikan total memakai channel.
//   3. Jalankan demo berkali-kali. Apakah urutan output selalu sama? Jelaskan.
//   4. Bikin versi tanpa wg.Wait() dan amati kadang output hilang. Jelaskan
//      kenapa.
//   5. Cetak runtime.NumGoroutine() sebelum dan sesudah menjalankan 10
//      goroutine yang menunggu channel ditutup.
// =============================================================================
