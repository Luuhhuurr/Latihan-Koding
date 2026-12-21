// =============================================================================
// MATERI 30 - SYNC: MUTEX, RWMUTEX, ATOMIC, ONCE
// =============================================================================
//
// PRASYARAT : materi 27 (goroutine), materi 28 (channel)
// ESTIMASI  : 40 menit
// FILE      : 03_lanjutan/30_sync_mutex.go
//
// PETA BAGIAN:
//   1. Race condition pada counter
//   2. sync.Mutex: mengunci bagian kritis
//   3. sync.RWMutex: banyak pembaca, satu penulis
//   4. sync/atomic: operasi atomik untuk angka
//   5. sync.Once: inisialisasi sekali saja
//   6. Cara mendeteksi race: go run -race
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 03_lanjutan/30_sync_mutex.go
//   go run -race 03_lanjutan/30_sync_mutex.go   (opsional, butuh cgo di Windows)
//
// CATATAN:
//   Semua primitif di package sync aman dipakai banyak goroutine, tetapi
//   TIDAK boleh disalin setelah dipakai (kirim lewat pointer).
// =============================================================================

package main

import (
	"fmt"
	"sync"
	"sync/atomic"
)

// -----------------------------------------------------------------------------
// 2. Counter dengan mutex
// -----------------------------------------------------------------------------
type Counter struct {
	mu    sync.Mutex
	nilai int
}

func (c *Counter) Tambah(n int) {
	c.mu.Lock()
	defer c.mu.Unlock() // defer memastikan unlock walau ada panic/return
	c.nilai += n
}

func (c *Counter) Ambil() int {
	c.mu.Lock()
	defer c.mu.Unlock()
	return c.nilai
}

// -----------------------------------------------------------------------------
// 3. Cache dengan RWMutex
// -----------------------------------------------------------------------------
type Cache struct {
	mu    sync.RWMutex
	items map[string]string
}

func NewCache() *Cache {
	return &Cache{items: make(map[string]string)}
}

func (c *Cache) Set(k, v string) {
	c.mu.Lock() // Lock: untuk menulis
	defer c.mu.Unlock()
	c.items[k] = v
}

func (c *Cache) Get(k string) (string, bool) {
	c.mu.RLock() // RLock: banyak pembaca boleh bersamaan
	defer c.mu.RUnlock()
	v, ok := c.items[k]
	return v, ok
}

// -----------------------------------------------------------------------------
// 5. sync.Once
// -----------------------------------------------------------------------------
var (
	configMu   sync.Mutex
	configData map[string]string
	configOnce sync.Once
)

func muatKonfigurasi() map[string]string {
	configOnce.Do(func() {
		fmt.Println("  [init] konfigurasi dimuat SEKALI")
		configMu.Lock()
		configData = map[string]string{"host": "localhost", "port": "8080"}
		configMu.Unlock()
	})
	configMu.Lock()
	defer configMu.Unlock()
	return configData
}

func main() {
	// -------------------------------------------------------------------------
	// 1. Race condition (tanpa sinkronisasi)
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. Race condition ===")
	var tanpaKunci int
	var wg sync.WaitGroup
	for i := 0; i < 1000; i++ {
		wg.Add(1)
		go func() {
			defer wg.Done()
			tanpaKunci++ // DATA RACE! hasil bisa < 1000
		}()
	}
	wg.Wait()
	fmt.Println("tanpa kunci (bisa salah):", tanpaKunci)
	fmt.Println("angka di atas sering < 1000 karena ++ bukan operasi atomik.")

	// -------------------------------------------------------------------------
	// 2. Mutex
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. sync.Mutex ===")
	c := &Counter{}
	var wg2 sync.WaitGroup
	for i := 0; i < 1000; i++ {
		wg2.Add(1)
		go func() {
			defer wg2.Done()
			c.Tambah(1)
		}()
	}
	wg2.Wait()
	fmt.Println("dengan mutex:", c.Ambil(), "(selalu 1000)")

	// -------------------------------------------------------------------------
	// 3. RWMutex
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. sync.RWMutex ===")
	cache := NewCache()
	cache.Set("user:1", "Rina")
	cache.Set("user:2", "Budi")
	var wg3 sync.WaitGroup
	for i := 0; i < 10; i++ {
		wg3.Add(1)
		go func(id int) {
			defer wg3.Done()
			v, _ := cache.Get("user:1")
			_ = v
			// pembaca lain bisa berjalan bersamaan
		}(i)
	}
	wg3.Wait()
	v, ok := cache.Get("user:2")
	fmt.Println("user:2 =", v, ok)

	// -------------------------------------------------------------------------
	// 4. atomic
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. sync/atomic ===")
	var hitungan atomic.Int64
	var wg4 sync.WaitGroup
	for i := 0; i < 1000; i++ {
		wg4.Add(1)
		go func() {
			defer wg4.Done()
			hitungan.Add(1)
		}()
	}
	wg4.Wait()
	fmt.Println("atomic.Int64:", hitungan.Load(), "(selalu 1000)")
	hitungan.Store(42)
	fmt.Println("Load setelah Store(42):", hitungan.Load())
	fmt.Println("CompareAndSwap(42, 99):", hitungan.CompareAndSwap(42, 99), "| nilai:", hitungan.Load())

	// Perbandingan: mutex lebih fleksibel (bisa melindungi banyak field),
	// atomic cepat untuk satu variabel angka.

	// -------------------------------------------------------------------------
	// 5. sync.Once
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 5. sync.Once ===")
	var wg5 sync.WaitGroup
	for i := 0; i < 4; i++ {
		wg5.Add(1)
		go func() {
			defer wg5.Done()
			cfg := muatKonfigurasi()
			_ = cfg
		}()
	}
	wg5.Wait()
	cfg := muatKonfigurasi()
	fmt.Println("konfigurasi:", cfg["host"]+":"+cfg["port"])
	fmt.Println("pesan [init] hanya muncul SATU kali walau dipanggil 5 goroutine.")

	// -------------------------------------------------------------------------
	// 6. Tips
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 6. Tips ===")
	fmt.Println("- Jalankan `go run -race file.go` untuk mendeteksi data race.")
	fmt.Println("- Kunci hanya bagian kritis sesingkat mungkin.")
	fmt.Println("- Jangan memanggil Lock dua kali di goroutine yang sama (deadlock).")
	fmt.Println("- Biasakan `defer mu.Unlock()` tepat setelah `mu.Lock()`.")
}

// =============================================================================
// LATIHAN:
//   1. Buat struct `Saldo` dengan mutex dan method Setor/Tarik yang aman
//      dipakai 100 goroutine. Pastikan saldo akhir benar.
//   2. Buat cache RWMutex dengan method Delete dan Len yang aman.
//   3. Bandingkan hasil counter tanpa kunci, dengan mutex, dan dengan atomic
//      dalam satu program.
//   4. Buat singleton konfigurasi dengan sync.Once dan buktikan hanya satu
//      goroutine yang menginisialisasi.
//   5. Jelaskan kenapa `mu.Lock()` di dalam fungsi lalu `mu.Unlock()` tanpa
//      `defer` berisiko saat ada panic.
// =============================================================================
