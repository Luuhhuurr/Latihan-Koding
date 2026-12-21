// =============================================================================
// MATERI 29 - SELECT & CONTEXT
// =============================================================================
//
// PRASYARAT : materi 27 (goroutine), materi 28 (channel)
// ESTIMASI  : 40 menit
// FILE      : 03_lanjutan/29_select_context.go
//
// PETA BAGIAN:
//   1. select: menunggu banyak channel sekaligus
//   2. Timeout dengan time.After
//   3. select + default: non-blocking
//   4. context.WithCancel: membatalkan pekerjaan
//   5. context.WithTimeout & propagasi ke goroutine
//   6. Nilai dalam context (secukupnya)
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 03_lanjutan/29_select_context.go
//
// CATATAN:
//   context.Context adalah cara standar membawa batas waktu, sinyal batal,
//   dan nilai request lintas fungsi/goroutine. Selalu teruskan ctx sebagai
//   parameter pertama: func kerja(ctx context.Context, ...).
// =============================================================================

package main

import (
	"context"
	"errors"
	"fmt"
	"time"
)

func pekerjaanCepat(selesai chan<- string) {
	time.Sleep(20 * time.Millisecond)
	selesai <- "data siap"
}

func pekerjaanLambat(selesai chan<- string) {
	time.Sleep(200 * time.Millisecond)
	selesai <- "terlalu lama"
}

// Tipe khusus untuk key context agar tidak bentrok dengan package lain
type kunci string

const kunciRequest kunci = "request-id"

func main() {
	// -------------------------------------------------------------------------
	// 1. select menunggu channel mana yang siap lebih dulu
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. select ===")
	ch1 := make(chan string, 1)
	ch2 := make(chan string, 1)
	go func() {
		time.Sleep(10 * time.Millisecond)
		ch1 <- "dari ch1"
	}()
	ch2 <- "dari ch2"
	for i := 0; i < 2; i++ {
		select {
		case pesan := <-ch1:
			fmt.Println("  ch1:", pesan)
		case pesan := <-ch2:
			fmt.Println("  ch2:", pesan)
		}
	}

	// -------------------------------------------------------------------------
	// 2. Timeout dengan time.After
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. Timeout ===")
	hasil := make(chan string, 1)
	go pekerjaanCepat(hasil)
	select {
	case h := <-hasil:
		fmt.Println("  berhasil:", h)
	case <-time.After(100 * time.Millisecond):
		fmt.Println("  timeout (tidak terjadi di contoh ini)")
	}

	hasilLambat := make(chan string, 1)
	go pekerjaanLambat(hasilLambat)
	select {
	case h := <-hasilLambat:
		fmt.Println("  berhasil:", h)
	case <-time.After(50 * time.Millisecond):
		fmt.Println("  timeout! pekerjaan lambat tidak ditunggu")
	}

	// -------------------------------------------------------------------------
	// 3. Non-blocking dengan default
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. select + default ===")
	antrean := make(chan int, 1)
	select {
	case v := <-antrean:
		fmt.Println("  dapat nilai:", v)
	default:
		fmt.Println("  channel kosong, tidak menunggu")
	}
	antrean <- 7
	select {
	case v := <-antrean:
		fmt.Println("  dapat nilai:", v)
	default:
		fmt.Println("  channel kosong, tidak menunggu")
	}

	// -------------------------------------------------------------------------
	// 4. context.WithCancel
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. context.WithCancel ===")
	ctx, cancel := context.WithCancel(context.Background())
	defer cancel() // selalu panggil cancel untuk mencegah kebocoran

	selesai := make(chan int)
	go func() {
		n := 0
		for {
			select {
			case <-ctx.Done():
				selesai <- n
				return
			default:
				n++
				time.Sleep(5 * time.Millisecond)
			}
		}
	}()
	time.Sleep(25 * time.Millisecond)
	cancel() // kirim sinyal batal ke goroutine
	fmt.Println("  jumlah iterasi sebelum dibatalkan:", <-selesai)
	fmt.Println("  ctx.Err():", ctx.Err(), "| errors.Is Canceled:", errors.Is(ctx.Err(), context.Canceled))

	// -------------------------------------------------------------------------
	// 5. context.WithTimeout
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 5. context.WithTimeout ===")
	ctxTimeout, cancelTimeout := context.WithTimeout(context.Background(), 50*time.Millisecond)
	defer cancelTimeout()

	select {
	case <-pekerjaanDenganContext(ctxTimeout):
		fmt.Println("  pekerjaan selesai tepat waktu")
	case <-ctxTimeout.Done():
		fmt.Println("  pekerjaan dihentikan:", ctxTimeout.Err())
	}

	// -------------------------------------------------------------------------
	// 6. Nilai dalam context (pakai hemat, untuk metadata request)
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 6. context.WithValue ===")
	ctxNilai := context.WithValue(context.Background(), kunciRequest, "req-123")
	tampilkanRequestID(ctxNilai)

	fmt.Println("\n=== Ringkasan ===")
	fmt.Println("select : menunggu banyak operasi channel sekaligus.")
	fmt.Println("timeout: time.After / context.WithTimeout.")
	fmt.Println("cancel : context.WithCancel + defer cancel().")
}

func pekerjaanDenganContext(ctx context.Context) <-chan struct{} {
	selesai := make(chan struct{})
	go func() {
		defer close(selesai)
		select {
		case <-time.After(20 * time.Millisecond):
			fmt.Println("  pekerjaan selesai dalam 20ms")
		case <-ctx.Done():
			fmt.Println("  pekerjaan dibatalkan context")
		}
	}()
	return selesai
}

func tampilkanRequestID(ctx context.Context) {
	if id, ok := ctx.Value(kunciRequest).(string); ok {
		fmt.Println("  request id:", id)
	}
}

// =============================================================================
// LATIHAN:
//   1. Buat dua goroutine yang mengirim pesan ke dua channel berbeda dengan
//      jeda berbeda, lalu cetak siapa yang selesai lebih dulu memakai select.
//   2. Buat fungsi `kirimDenganTimeout(ch chan<- int, v int, dur time.Duration)`
//      yang mengembalikan error jika channel penuh melewati durasi.
//   3. Jalankan loop goroutine yang berhenti saat context dibatalkan setelah
//      100ms, lalu kembalikan jumlah putaran yang selesai.
//   4. Buat fungsi yang mengambil data dari channel berulang kali dengan
//      batas waktu total 100ms memakai context.WithTimeout.
//   5. Jelaskan kenapa `defer cancel()` tetap wajib dipanggil walaupun
//      context-nya sudah selesai lebih cepat.
// =============================================================================
