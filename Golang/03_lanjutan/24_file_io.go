// =============================================================================
// MATERI 24 - FILE I/O (os, bufio, path/filepath)
// =============================================================================
//
// PRASYARAT : materi 16 (string), materi 17 (error handling)
// ESTIMASI  : 40 menit
// FILE      : 03_lanjutan/24_file_io.go
//
// PETA BAGIAN:
//   1. Menulis file dengan os.WriteFile
//   2. Membaca file dengan os.ReadFile
//   3. Membaca baris per baris dengan bufio.Scanner
//   4. Menambah isi file (append) dengan os.OpenFile
//   5. Info file: os.Stat & path/filepath
//   6. Membersihkan file & folder sementara
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 03_lanjutan/24_file_io.go
//
// CATATAN:
//   File demo dibuat di folder sementara sistem lalu dihapus lagi, jadi
//   repo tidak kotor. Di program nyata, tentukan path dengan jelas dan
//   periksa error setiap operasi file.
// =============================================================================

package main

import (
	"bufio"
	"fmt"
	"os"
	"path/filepath"
	"strings"
)

func main() {
	// Folder sementara khusus demo
	dir, err := os.MkdirTemp("", "belajar-go-*")
	if err != nil {
		fmt.Println("gagal membuat folder sementara:", err)
		return
	}
	defer os.RemoveAll(dir) // bersihkan saat program selesai
	fmt.Println("Folder kerja sementara:", dir)

	// -------------------------------------------------------------------------
	// 1. Menulis file
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 1. os.WriteFile ===")
	fileTeks := filepath.Join(dir, "catatan.txt")
	isi := "baris pertama\nbaris kedua\nbaris ketiga\n"
	// 0644 = izin baca/tulis pemilik, baca untuk lainnya (gaya Unix)
	if err := os.WriteFile(fileTeks, []byte(isi), 0644); err != nil {
		fmt.Println("gagal menulis:", err)
		return
	}
	fmt.Println("berhasil menulis", filepath.Base(fileTeks))

	// -------------------------------------------------------------------------
	// 2. Membaca file
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. os.ReadFile ===")
	data, err := os.ReadFile(fileTeks)
	if err != nil {
		fmt.Println("gagal membaca:", err)
		return
	}
	fmt.Printf("isi mentah (%d byte):\n%s", len(data), data)
	fmt.Println("jumlah baris:", strings.Count(string(data), "\n"))

	// -------------------------------------------------------------------------
	// 3. Membaca baris per baris
	// -------------------------------------------------------------------------
	fmt.Println("=== 3. bufio.Scanner ===")
	f, err := os.Open(fileTeks)
	if err != nil {
		fmt.Println("gagal membuka:", err)
		return
	}
	defer f.Close()

	scanner := bufio.NewScanner(f)
	nomor := 0
	for scanner.Scan() {
		nomor++
		fmt.Printf("  %d: %s\n", nomor, scanner.Text())
	}
	if err := scanner.Err(); err != nil {
		fmt.Println("error scanner:", err)
	}

	// -------------------------------------------------------------------------
	// 4. Menambah isi file
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. Append dengan os.OpenFile ===")
	// Flag: O_APPEND menambah di akhir, O_WRONLY hanya tulis, O_CREATE buat jika belum ada
	fAppend, err := os.OpenFile(fileTeks, os.O_APPEND|os.O_WRONLY|os.O_CREATE, 0644)
	if err != nil {
		fmt.Println("gagal membuka untuk append:", err)
		return
	}
	_, err = fmt.Fprintln(fAppend, "baris keempat (ditambahkan)")
	if err != nil {
		fmt.Println("gagal menulis:", err)
	}
	fAppend.Close()

	baru, _ := os.ReadFile(fileTeks)
	fmt.Println("isi setelah append:")
	fmt.Print(string(baru))

	// -------------------------------------------------------------------------
	// 5. Info file & filepath
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 5. os.Stat & filepath ===")
	info, err := os.Stat(fileTeks)
	if err != nil {
		fmt.Println("stat gagal:", err)
	} else {
		fmt.Println("nama    :", info.Name())
		fmt.Println("ukuran  :", info.Size(), "byte")
		fmt.Println("folder? :", info.IsDir())
		fmt.Println("modif   :", info.ModTime().Format("2006-01-02 15:04:05"))
	}

	fmt.Println("Dir      :", filepath.Dir(fileTeks))
	fmt.Println("Base     :", filepath.Base(fileTeks))
	fmt.Println("Ext      :", filepath.Ext(fileTeks))
	fmt.Println("Gabung   :", filepath.Join("data", "2025", "laporan.txt"))
	fmt.Println("file .txt?", strings.HasSuffix(fileTeks, ".txt"))

	// -------------------------------------------------------------------------
	// 6. File tidak ada: tangani error
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 6. Error file tidak ada ===")
	_, err = os.ReadFile(filepath.Join(dir, "tidak-ada.txt"))
	if err != nil {
		fmt.Println("error:", err)
		fmt.Println("os.IsNotExist:", os.IsNotExist(err))
	}
}

// =============================================================================
// LATIHAN:
//   1. Buat program yang menulis 5 nama (satu per baris) ke file `nama.txt`,
//      lalu membacanya dan menampilkan dengan nomor urut.
//   2. Buat program yang menghitung jumlah kata dalam sebuah file teks memakai
//      bufio.Scanner + strings.Fields.
//   3. Buat program yang menyalin isi satu file ke file lain (copy file)
//      dengan os.ReadFile + os.WriteFile.
//   4. Buat program yang membaca file CSV sederhana "nama,nilai" dan
//      menampilkan rata-rata nilai. Tangani file yang tidak ada dengan rapi.
//   5. Buat catatan harian sederhana: tambahkan satu baris berisi tanggal dan
//      teks ke `harian.txt` memakai O_APPEND.
// =============================================================================
