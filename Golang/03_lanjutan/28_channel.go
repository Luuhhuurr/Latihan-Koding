// =============================================================================
// MATERI 28 - CHANNEL (KOMUNIKASI ANTAR GOROUTINE)
// =============================================================================
//
// PRASYARAT : materi 27 (goroutine)
// ESTIMASI  : 45 menit
// FILE      : 03_lanjutan/28_channel.go
//
// PETA BAGIAN:
//   1. Channel unbuffered: kirim menunggu terima
//   2. Channel buffered
//   3. close & range pada channel
//   4. Channel berarah (send-only / receive-only)
//   5. Pola pipeline sederhana
//   6. Deadlock & cara menghindarinya
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 03_lanjutan/28_channel.go
//
// CATATAN:
//   "Don't communicate by sharing memory; share memory by communicating."
//   Channel adalah jalur aman untuk mengirim data antar goroutine.
// =============================================================================

package main

import "fmt"

// -----------------------------------------------------------------------------
// 4. Channel berarah di parameter fungsi
// -----------------------------------------------------------------------------
func kirim(angka []int, keluar chan<- int) {
	for _, n := range angka {
		keluar <- n * 2
	}
	close(keluar) // pengirim yang menutup channel
}

func terima(masuk <-chan int, selesai chan<- bool) {
	total := 0
	for n := range masuk {
		total += n
	}
	fmt.Println("  total dari channel:", total)
	selesai <- true
}

// -----------------------------------------------------------------------------
// 5. Pipeline: generator -> kuadrat -> tampilkan
// -----------------------------------------------------------------------------
func generator(angka ...int) <-chan int {
	out := make(chan int)
	go func() {
		defer close(out)
		for _, n := range angka {
			out <- n
		}
	}()
	return out
}

func kuadrat(in <-chan int) <-chan int {
	out := make(chan int)
	go func() {
		defer close(out)
		for n := range in {
			out <- n * n
		}
	}()
	return out
}

func main() {
	// -------------------------------------------------------------------------
	// 1. Unbuffered channel
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. Unbuffered channel ===")
	ch := make(chan string)

	// Kirim harus di goroutine lain, karena pengiriman menunggu penerima
	go func() {
		ch <- "halo dari goroutine"
	}()

	pesan := <-ch // menerima (menunggu sampai ada yang mengirim)
	fmt.Println("diterima:", pesan)

	// -------------------------------------------------------------------------
	// 2. Buffered channel
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. Buffered channel ===")
	buffer := make(chan int, 3)
	buffer <- 10 // tidak menunggu karena masih ada slot
	buffer <- 20
	buffer <- 30
	// buffer <- 40 // akan BLOCK (deadlock) jika tidak ada yang menerima
	fmt.Println("len:", len(buffer), "cap:", cap(buffer))
	fmt.Println("terima:", <-buffer, <-buffer, <-buffer)
	fmt.Println("len setelah dikosongkan:", len(buffer))

	// -------------------------------------------------------------------------
	// 3. close & range
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. close & range ===")
	angkaCh := make(chan int, 5)
	for i := 1; i <= 5; i++ {
		angkaCh <- i
	}
	close(angkaCh)

	for n := range angkaCh {
		fmt.Print(n, " ")
	}
	fmt.Println()

	// Menerima dari channel yang sudah ditutup mengembalikan zero value + ok=false
	v, ok := <-angkaCh
	fmt.Printf("setelah ditutup -> v=%d ok=%v\n", v, ok)

	// -------------------------------------------------------------------------
	// 4. Channel berarah
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. Channel berarah ===")
	hasil := make(chan int, 10)
	selesai := make(chan bool)
	go kirim([]int{1, 2, 3, 4}, hasil)
	go terima(hasil, selesai)
	<-selesai
	fmt.Println("channel berarah selesai (kirim hanya chan<-, terima <-chan)")

	// -------------------------------------------------------------------------
	// 5. Pipeline
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 5. Pipeline ===")
	for n := range kuadrat(generator(1, 2, 3, 4, 5)) {
		fmt.Print(n, " ")
	}
	fmt.Println()

	// -------------------------------------------------------------------------
	// 6. Deadlock
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 6. Deadlock ===")
	fmt.Println("Kode berikut akan DEADLOCK jika dijalankan, jangan di-uncomment:")
	fmt.Println("  ch := make(chan int)")
	fmt.Println("  ch <- 1  // tidak ada penerima, goroutine utama block selamanya")
	fmt.Println("Solusi: kirim di goroutine terpisah, pakai buffer, atau select+timeout.")

	// Menutup channel dua kali atau mengirim ke channel tertutup -> panic.
	fmt.Println("Aturan: hanya SATU pengirim yang boleh close; penerima jangan close.")
}

// =============================================================================
// LATIHAN:
//   1. Buat goroutine yang mengirim 5 bilangan ganjil ke channel, lalu
//      jumlahkan semua nilai yang diterima di main.
//   2. Buat worker yang menerima channel berisi string dan mengirim panjang
//      tiap string ke channel lain. Uji dengan 4 kata.
//   3. Buat buffered channel kapasitas 2, isi 2 nilai, lalu coba kirim nilai
//      ke-3 di goroutine terpisah dengan select default (lihat materi 29).
//   4. Buat pipeline dua tahap: generator angka 1..6 -> filter genap -> kali 10.
//   5. Jelaskan kenapa mengirim ke channel yang sudah ditutup menyebabkan
//      panic, sedangkan menerima darinya tidak.
// =============================================================================
