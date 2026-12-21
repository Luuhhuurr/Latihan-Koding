// =============================================================================
// MATERI 18 - EMBEDDING & KOMPOSISI
// =============================================================================
//
// PRASYARAT : materi 14 (struct), materi 15 (method)
// ESTIMASI  : 35 menit
// FILE      : 02_struktur_data/18_embedding_composition.go
//
// PETA BAGIAN:
//   1. Komposisi: struct di dalam struct (named field)
//   2. Embedding: field anonim & method promotion
//   3. Overriding method hasil embedding
//   4. Embedding pointer & konstruktor
//   5. Kenapa Go tidak punya inheritance
//   6. Pola interface nanti: embedding interface
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 02_struktur_data/18_embedding_composition.go
//
// CATATAN:
//   Go menganut "composition over inheritance". Embedding bukan pewarisan:
//   tipe luar tidak menjadi subtype dari tipe dalam, tapi method-nya
//   dipromosikan sehingga bisa dipanggil seolah milik tipe luar.
// =============================================================================

package main

import "fmt"

// -----------------------------------------------------------------------------
// 1. Komposisi biasa (named field)
// -----------------------------------------------------------------------------
type Mesin struct {
	Jenis      string
	HorsePower int
}

func (m Mesin) Nyalakan() string {
	return fmt.Sprintf("mesin %s menyala (%d HP)", m.Jenis, m.HorsePower)
}

type Mobil struct {
	Nama  string
	Mesin Mesin // named field (komposisi)
	Roda  int
}

func (m Mobil) Info() string {
	return fmt.Sprintf("%s dengan %d roda, mesin %s", m.Nama, m.Roda, m.Mesin.Jenis)
}

// -----------------------------------------------------------------------------
// 2. Embedding: tipe tanpa nama field
// -----------------------------------------------------------------------------
type Kendaraan struct {
	Nama string
	Roda int
}

func (k Kendaraan) Deskripsi() string {
	return fmt.Sprintf("%s (%d roda)", k.Nama, k.Roda)
}

func (k Kendaraan) Bergerak() string {
	return k.Nama + " sedang bergerak"
}

// MobilListrik EMBED Kendaraan: Nama dan Roda serta method-nya dipromosikan
type MobilListrik struct {
	Kendaraan     // embedded (tanpa nama field)
	Baterai   int // kWh
	Otonom    bool
}

// Method baru milik MobilListrik
func (m MobilListrik) IsiDaya() string {
	return fmt.Sprintf("%s mengisi daya, kapasitas %d kWh", m.Nama, m.Baterai)
}

// -----------------------------------------------------------------------------
// 3. Overriding method (sebenarnya: method dengan nama sama menutupi)
// -----------------------------------------------------------------------------
func (m MobilListrik) Bergerak() string {
	return m.Nama + " melaju tanpa suara"
}

// -----------------------------------------------------------------------------
// 4. Embedding pointer
// -----------------------------------------------------------------------------
type Pengemudi struct {
	Nama string
	SIM  string
}

func (p *Pengemudi) GantiSIM(nomor string) {
	p.SIM = nomor
}

type Taksi struct {
	*Pengemudi
	NomorPolisi string
}

func main() {
	// -------------------------------------------------------------------------
	// 1. Komposisi
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. Komposisi ===")
	m := Mobil{
		Nama:  "Avanza",
		Mesin: Mesin{Jenis: "bensin", HorsePower: 106},
		Roda:  4,
	}
	fmt.Println(m.Info())
	fmt.Println("harus lewat field:", m.Mesin.Nyalakan())

	// -------------------------------------------------------------------------
	// 2. Embedding & method promotion
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. Embedding & method promotion ===")
	ev := MobilListrik{
		Kendaraan: Kendaraan{Nama: "Tesla Model 3", Roda: 4},
		Baterai:   75,
		Otonom:    true,
	}
	// Field dan method Kendaraan bisa diakses langsung
	fmt.Println("Nama:", ev.Nama)
	fmt.Println("Roda:", ev.Roda)
	fmt.Println("Deskripsi():", ev.Deskripsi())
	fmt.Println("IsiDaya():", ev.IsiDaya())

	// Akses eksplisit masih bisa lewat nama tipe yang di-embed
	fmt.Println("Kendaraan.Nama:", ev.Kendaraan.Nama)

	// -------------------------------------------------------------------------
	// 3. Method overriding
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. Method overriding ===")
	fmt.Println("ev.Bergerak()        :", ev.Bergerak())
	fmt.Println("ev.Kendaraan.Bergerak():", ev.Kendaraan.Bergerak())

	// -------------------------------------------------------------------------
	// 4. Embedding pointer
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. Embedding pointer ===")
	t := Taksi{
		Pengemudi:   &Pengemudi{Nama: "Budi", SIM: "A-123"},
		NomorPolisi: "D 1234 ABC",
	}
	fmt.Println("pengemudi:", t.Nama, "| SIM:", t.SIM)
	// Pointer method ikut dipromosikan
	t.GantiSIM("A-999")
	fmt.Println("SIM baru:", t.SIM)

	// -------------------------------------------------------------------------
	// 5. Embedding interface (pengantar)
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 5. Catatan ===")
	fmt.Println("Embedding = has-a yang method-nya dipromosikan, BUKAN is-a.")
	fmt.Println("MobilListrik bukan Kendaraan; ia MEMILIKI Kendaraan.")
	fmt.Println("Gunakan interface (materi 19) untuk polimorfisme.")
}

// =============================================================================
// LATIHAN:
//   1. Buat struct `Alamat` dengan method `Lengkap() string`, lalu embed ke
//      struct `Pelanggan` dan tampilkan hasil method yang dipromosikan.
//   2. Buat struct `Logger` dengan method `Log(pesan string)`, embed ke
//      `Aplikasi`, lalu panggil `app.Log("mulai")`.
//   3. Buat `Hewan` dengan method `Suara()`, embed ke `Kucing` lalu timpa
//      method Suara() milik Kucing.
//   4. Buat struct `Cache` yang embed `map[string]string`? Jelaskan kenapa
//      meng-embed map bisa berbahaya (method map ikut dipromosikan).
//   5. Rancang komposisi `Rumah` yang memiliki `Pintu`, `Atap`, dan `Alamat`
//      memakai named field + embedding, lalu cetak informasinya.
// =============================================================================
