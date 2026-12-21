// =============================================================================
// MATERI 25 - JSON (encoding/json)
// =============================================================================
//
// PRASYARAT : materi 14 (struct), materi 17 (error handling)
// ESTIMASI  : 35 menit
// FILE      : 03_lanjutan/25_json.go
//
// PETA BAGIAN:
//   1. Struct tag & Marshal (Go -> JSON)
//   2. Unmarshal (JSON -> Go)
//   3. MarshalIndent & omitempty
//   4. JSON bertingkat: slice, map, nested struct
//   5. Decoder/Encoder untuk stream (io.Reader/Writer)
//   6. JSON ke interface{} -> angka menjadi float64
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 03_lanjutan/25_json.go
//
// CATATAN:
//   Hanya field yang DIEKSPOR (huruf awal kapital) yang diproses JSON.
//   Nama field JSON diatur lewat struct tag: `json:"nama_field"`.
// =============================================================================

package main

import (
	"bytes"
	"encoding/json"
	"fmt"
	"strings"
)

// -----------------------------------------------------------------------------
// 1. Struct dengan tag JSON
// -----------------------------------------------------------------------------
type Produk struct {
	ID       int      `json:"id"`
	Nama     string   `json:"nama"`
	Harga    int      `json:"harga"`
	Stok     int      `json:"stok,omitempty"` // hilang jika bernilai zero
	Kategori string   `json:"kategori"`
	Tag      []string `json:"tag,omitempty"`
	internal string   // tidak diekspor -> tidak masuk JSON
}

type Pesanan struct {
	NomorPelanggan string   `json:"nomor_pelanggan"`
	Item           []Produk `json:"item"`
	Total          int      `json:"total"`
}

func main() {
	// -------------------------------------------------------------------------
	// 1. Marshal: Go -> JSON
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. json.Marshal ===")
	p := Produk{
		ID:       1,
		Nama:     "Kopi Arabika",
		Harga:    45000,
		Stok:     12,
		Kategori: "minuman",
		Tag:      []string{"kopi", "arabika"},
		internal: "rahasia",
	}
	jsonBytes, err := json.Marshal(p)
	if err != nil {
		fmt.Println("marshal gagal:", err)
		return
	}
	fmt.Println("JSON ringkas:", string(jsonBytes))
	fmt.Println("internal tidak ikut?", !strings.Contains(string(jsonBytes), "rahasia"))

	// -------------------------------------------------------------------------
	// 2. Unmarshal: JSON -> Go
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. json.Unmarshal ===")
	teksJSON := `{"id":2,"nama":"Roti Tawar","harga":15000,"stok":0,"kategori":"makanan"}`
	var p2 Produk
	if err := json.Unmarshal([]byte(teksJSON), &p2); err != nil {
		fmt.Println("unmarshal gagal:", err)
		return
	}
	fmt.Printf("hasil: %+v\n", p2)
	fmt.Println("field yang tidak ada di JSON menjadi zero value:", p2.Tag == nil)

	// JSON tidak valid -> error
	var rusak Produk
	err = json.Unmarshal([]byte(`{"id": "bukan angka"}`), &rusak)
	fmt.Println("JSON tipe salah error:", err != nil)

	// -------------------------------------------------------------------------
	// 3. MarshalIndent & omitempty
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. MarshalIndent & omitempty ===")
	pKosong := Produk{ID: 3, Nama: "Gula", Harga: 14000, Kategori: "bahan"}
	indah, _ := json.MarshalIndent(pKosong, "", "  ")
	fmt.Println(string(indah))
	fmt.Println("Stok=0 dan Tag=nil tidak muncul karena omitempty.")

	// -------------------------------------------------------------------------
	// 4. JSON bertingkat
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. JSON bertingkat ===")
	pesanan := Pesanan{
		NomorPelanggan: "P-001",
		Item:           []Produk{p, pKosong},
		Total:          p.Harga + pKosong.Harga,
	}
	cantik, _ := json.MarshalIndent(pesanan, "", "  ")
	fmt.Println(string(cantik))

	// Map juga bisa di-marshal; key map harus string
	ringkasan := map[string]any{
		"jumlah_item": len(pesanan.Item),
		"lunas":       true,
		"diskon":      0.1,
	}
	hasilMap, _ := json.Marshal(ringkasan)
	fmt.Println("map -> JSON:", string(hasilMap))

	// -------------------------------------------------------------------------
	// 5. Encoder & Decoder
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 5. json.NewDecoder / NewEncoder ===")
	// Decoder membaca satu nilai JSON dari io.Reader (cocok untuk HTTP body)
	decoder := json.NewDecoder(strings.NewReader(teksJSON))
	var p3 Produk
	if err := decoder.Decode(&p3); err != nil {
		fmt.Println("decode gagal:", err)
	} else {
		fmt.Println("decoded:", p3.Nama, p3.Harga)
	}

	// Encoder menulis JSON ke io.Writer (cocok untuk http.ResponseWriter)
	var buf bytes.Buffer
	encoder := json.NewEncoder(&buf)
	encoder.SetIndent("", "  ")
	if err := encoder.Encode(p3); err != nil {
		fmt.Println("encode gagal:", err)
	} else {
		fmt.Print("encoded:\n", buf.String())
	}

	// -------------------------------------------------------------------------
	// 6. Unmarshal ke map / any
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 6. JSON ke map[string]any ===")
	var umum map[string]any
	_ = json.Unmarshal([]byte(`{"nama":"Go","versi":1.26,"fitur":["generics","modules"]}`), &umum)
	fmt.Printf("nama: %v (%T)\n", umum["nama"], umum["nama"])
	fmt.Printf("versi: %v (%T) -> angka selalu float64\n", umum["versi"], umum["versi"])
	fmt.Printf("fitur: %v\n", umum["fitur"])

	// Field JSON tidak dikenal diabaikan secara default.
	// Gunakan decoder.DisallowUnknownFields() jika ingin error.
	type Ketat struct {
		Nama string `json:"nama"`
	}
	var k Ketat
	dec := json.NewDecoder(strings.NewReader(`{"nama":"Ok","asing":123}`))
	dec.DisallowUnknownFields()
	err = dec.Decode(&k)
	fmt.Println("DisallowUnknownFields error:", err)
}

// =============================================================================
// LATIHAN:
//   1. Buat struct `Buku` (Judul, Penulis, Tahun, Tersedia) dengan tag JSON,
//      lalu marshal ke JSON dan cetak dengan MarshalIndent.
//   2. Unmarshal JSON daftar 3 buku menjadi []Buku dan tampilkan tabelnya.
//   3. Tambahkan `omitempty` pada field yang sesuai dan buktikan field kosong
//      hilang dari JSON.
//   4. Buat struct `Pemain` dengan field skor bertingkat (map string->int) dan
//      marshal/unmarshal untuk memastikan strukturnya utuh.
//   5. Tulis fungsi `jsonKeStruct(data []byte) (Produk, error)` yang
//      mengembalikan error jelas jika JSON rusak.
// =============================================================================
