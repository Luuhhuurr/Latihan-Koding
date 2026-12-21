// =============================================================================
// PROYEK 36 - WORKER POOL (GOROUTINE, CHANNEL, WAITGROUP)
// =============================================================================
//
// PRASYARAT : materi 27 (goroutine), 28 (channel), 29 (context), 30 (sync)
// ESTIMASI  : 90 menit
// FILE      : 04_proyek/36_proyek_worker_pool.go
//
// PETA BAGIAN:
//   1. Model pekerjaan & hasil
//   2. Worker pool: N worker membaca channel jobs
//   3. Mengumpulkan hasil dengan aman (mutex atau channel)
//   4. Laporan terurut & ringkasan
//   5. Membatalkan pekerjaan dengan context
//   6. Menjalankan & mengubah jumlah worker
//   +  Latihan pengembangan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 04_proyek/36_proyek_worker_pool.go
//   go run 04_proyek/36_proyek_worker_pool.go -workers 2
//   go run 04_proyek/36_proyek_worker_pool.go -workers 4 -jobs 12
//
// CATATAN:
//   Pekerjaan di sini disimulasikan (time.Sleep + hitungan), tidak memanggil
//   jaringan, jadi 100% offline dan hasilnya deterministik.
// =============================================================================

package main

import (
	"context"
	"flag"
	"fmt"
	"sort"
	"sync"
	"time"
)

type Pekerjaan struct {
	ID   int
	Data int
}

type Hasil struct {
	ID     int
	Hasil  int
	Worker int
	Gagal  bool
	Alasan string
}

// proses mensimulasikan pekerjaan berat yang bisa gagal
func proses(ctx context.Context, p Pekerjaan, workerID int) Hasil {
	if p.Data%5 == 0 {
		return Hasil{ID: p.ID, Worker: workerID, Gagal: true, Alasan: "data habis dibagi 5"}
	}
	// simulasi waktu kerja
	select {
	case <-time.After(5 * time.Millisecond):
	case <-ctx.Done():
		return Hasil{ID: p.ID, Worker: workerID, Gagal: true, Alasan: ctx.Err().Error()}
	}
	return Hasil{ID: p.ID, Worker: workerID, Hasil: p.Data * p.Data}
}

func workerPool(ctx context.Context, jobs []Pekerjaan, jumlahWorker int) []Hasil {
	jobCh := make(chan Pekerjaan)
	hasilCh := make(chan Hasil, len(jobs))

	var wg sync.WaitGroup
	for w := 1; w <= jumlahWorker; w++ {
		wg.Add(1)
		go func(workerID int) {
			defer wg.Done()
			for job := range jobCh {
				hasilCh <- proses(ctx, job, workerID)
			}
		}(w)
	}

	// Goroutine pengirim: memasukkan semua pekerjaan lalu menutup channel
	go func() {
		defer close(jobCh)
		for _, j := range jobs {
			select {
			case jobCh <- j:
			case <-ctx.Done():
				return
			}
		}
	}()

	// Tutup hasilCh setelah semua worker selesai
	go func() {
		wg.Wait()
		close(hasilCh)
	}()

	var hasil []Hasil
	for h := range hasilCh {
		hasil = append(hasil, h)
	}
	// Urutkan berdasarkan ID agar output deterministik
	sort.Slice(hasil, func(i, j int) bool { return hasil[i].ID < hasil[j].ID })
	return hasil
}

func main() {
	jumlahWorker := flag.Int("workers", 3, "jumlah worker")
	jumlahJob := flag.Int("jobs", 10, "jumlah pekerjaan")
	flag.Parse()

	if *jumlahWorker < 1 {
		*jumlahWorker = 1
	}
	if *jumlahJob < 1 {
		*jumlahJob = 1
	}

	fmt.Printf("=== Worker pool: %d worker, %d pekerjaan ===\n", *jumlahWorker, *jumlahJob)

	jobs := make([]Pekerjaan, 0, *jumlahJob)
	for i := 1; i <= *jumlahJob; i++ {
		jobs = append(jobs, Pekerjaan{ID: i, Data: i})
	}

	ctx, cancel := context.WithTimeout(context.Background(), 2*time.Second)
	defer cancel()

	mulai := time.Now()
	hasil := workerPool(ctx, jobs, *jumlahWorker)
	durasi := time.Since(mulai)

	fmt.Println("\nHasil (berurutan berdasarkan ID):")
	fmt.Printf("%-4s %-6s %-8s %-8s %s\n", "ID", "DATA", "HASIL", "WORKER", "STATUS")
	fmt.Println("--------------------------------------------------")
	sukses, gagal := 0, 0
	for _, h := range hasil {
		data := h.ID // Data = ID pada demo ini
		if h.Gagal {
			gagal++
			fmt.Printf("%-4d %-6d %-8s %-8d GAGAL: %s\n", h.ID, data, "-", h.Worker, h.Alasan)
			continue
		}
		sukses++
		fmt.Printf("%-4d %-6d %-8d %-8d OK\n", h.ID, data, h.Hasil, h.Worker)
	}
	fmt.Println("--------------------------------------------------")
	fmt.Printf("Ringkasan: %d sukses, %d gagal, total %d, waktu %v\n",
		sukses, gagal, len(hasil), durasi.Round(time.Millisecond))
	fmt.Println("Catatan: ID yang muncul untuk tiap worker bisa berbeda setiap run.")
	fmt.Println("Yang deterministik: urutan laporan dan nilai hasil.")
}

// =============================================================================
// LATIHAN PENGEMBANGAN:
//   1. Tambahkan flag `-timeout` untuk mengatur batas waktu context.
//   2. Buat setiap worker mencatat jumlah pekerjaan yang ia selesaikan, lalu
//      tampilkan distribusi beban tiap worker.
//   3. Tambahkan retry: pekerjaan gagal dicoba ulang maksimal 2 kali.
//   4. Tambahkan mode `-failfast`: batalkan semua pekerjaan lain begitu ada
//      satu yang gagal (pakai context.WithCancel).
//   5. Buat versi yang memproses daftar URL sungguhan memakai net/http dengan
//      worker pool + timeout, lalu bandingkan hasilnya dengan versi berurutan.
// =============================================================================
