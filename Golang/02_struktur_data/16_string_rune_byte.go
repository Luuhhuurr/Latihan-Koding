// =============================================================================
// MATERI 16 - STRING, RUNE & BYTE
// =============================================================================
//
// PRASYARAT : materi 08 (range), materi 12 (slice)
// ESTIMASI  : 35 menit
// FILE      : 02_struktur_data/16_string_rune_byte.go
//
// PETA BAGIAN:
//   1. String immutable & operasi dasar
//   2. Byte vs rune (UTF-8)
//   3. Mengubah string menjadi []rune / []byte
//   4. Package strings (Contains, Split, Join, Replace, ...)
//   5. strings.Builder untuk menggabung efisien
//   6. Reverse string dengan benar & palindrome
//   +  Latihan
//
// CARA MENJALANKAN:
//   cd Golang
//   go run 02_struktur_data/16_string_rune_byte.go
//
// CATATAN:
//   `s[i]` mengembalikan BYTE (uint8), bukan karakter. Huruf beraksen,
//   emoji, dan huruf CJK memakai lebih dari 1 byte dalam UTF-8.
// =============================================================================

package main

import (
	"fmt"
	"strings"
	"unicode/utf8"
)

func balikString(s string) string {
	r := []rune(s) // ubah ke rune dulu supaya karakter multi-byte utuh
	for i, j := 0, len(r)-1; i < j; i, j = i+1, j-1 {
		r[i], r[j] = r[j], r[i]
	}
	return string(r)
}

func palindrome(s string) bool {
	s = strings.ToLower(s)
	r := []rune(s)
	for i, j := 0, len(r)-1; i < j; i, j = i+1, j-1 {
		if r[i] != r[j] {
			return false
		}
	}
	return true
}

func main() {
	// -------------------------------------------------------------------------
	// 1. Operasi dasar string
	// -------------------------------------------------------------------------
	fmt.Println("=== 1. Operasi dasar ===")
	teks := "Halo, Go!"
	fmt.Println("teks:", teks)
	fmt.Println("panjang byte (len):", len(teks))
	fmt.Println("gabung dengan +  :", teks+" Mantap")
	fmt.Println("slice byte [0:4] :", teks[0:4], "(aman untuk ASCII)")
	fmt.Println("karakter pertama :", string(teks[0]))

	// -------------------------------------------------------------------------
	// 2. Byte vs rune
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 2. Byte vs rune ===")
	kata := "café"
	fmt.Println("kata:", kata)
	fmt.Println("len (byte):", len(kata))
	fmt.Println("jumlah rune (utf8.RuneCountInString):", utf8.RuneCountInString(kata))
	for i := 0; i < len(kata); i++ {
		fmt.Printf("  byte[%d] = %d\n", i, kata[i])
	}
	for i, r := range kata {
		fmt.Printf("  rune di byte %d = %c\n", i, r)
	}

	// Ambil huruf terakhir dengan rune, BUKAN len-1
	r := []rune(kata)
	fmt.Println("huruf terakhir:", string(r[len(r)-1]))

	// -------------------------------------------------------------------------
	// 3. String <-> []rune / []byte
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 3. Konversi ===")
	runes := []rune("Go中")
	fmt.Println("runes:", runes)
	for _, ru := range runes {
		fmt.Printf("  %c (U+%04X)\n", ru, ru)
	}
	bytes := []byte("ABC")
	fmt.Println("bytes:", bytes)
	fmt.Println("string(bytes):", string(bytes))

	// String immutable: bytes[0] = 'Z' boleh, tapi teks[0] = 'Z' error
	bytes[0] = 'Z'
	fmt.Println("setelah ubah []byte:", string(bytes))

	// -------------------------------------------------------------------------
	// 4. Package strings
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 4. package strings ===")
	kalimat := "  Belajar Go itu menyenangkan  "
	bersih := strings.TrimSpace(kalimat)
	fmt.Printf("TrimSpace: %q\n", bersih)
	fmt.Println("ToUpper :", strings.ToUpper(bersih))
	fmt.Println("ToLower :", strings.ToLower(bersih))
	fmt.Println("Contains 'Go':", strings.Contains(bersih, "Go"))
	fmt.Println("HasPrefix 'Belajar':", strings.HasPrefix(bersih, "Belajar"))
	fmt.Println("HasSuffix 'kan':", strings.HasSuffix(bersih, "kan"))
	fmt.Println("Index 'Go':", strings.Index(bersih, "Go"))
	fmt.Println("Replace 'Go'->'Golang':", strings.ReplaceAll(bersih, "Go", "Golang"))
	fmt.Println("Split spasi:", strings.Split(bersih, " "))
	fmt.Println("Join:", strings.Join([]string{"a", "b", "c"}, "-"))
	fmt.Println("Repeat 'ab' 3x:", strings.Repeat("ab", 3))
	fmt.Println("Fields:", strings.Fields("  satu   dua\ttiga  "))

	// -------------------------------------------------------------------------
	// 5. strings.Builder
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 5. strings.Builder ===")
	var sb strings.Builder
	for i := 1; i <= 5; i++ {
		fmt.Fprintf(&sb, "%d", i)
		if i < 5 {
			sb.WriteString(", ")
		}
	}
	fmt.Println("hasil builder:", sb.String())
	fmt.Println("panjang:", sb.Len())

	// -------------------------------------------------------------------------
	// 6. Reverse & palindrome
	// -------------------------------------------------------------------------
	fmt.Println("\n=== 6. Reverse & palindrome ===")
	fmt.Println("balik 'Halo':", balikString("Halo"))
	fmt.Println("balik 'café':", balikString("café"))
	fmt.Println("'katak' palindrome?", palindrome("katak"))
	fmt.Println("'Go' palindrome?   ", palindrome("Go"))
	fmt.Println("'Kasur rusak' palindrome?", palindrome(strings.ReplaceAll("Kasur rusak", " ", "")))
}

// =============================================================================
// LATIHAN:
//   1. Hitung jumlah vokal dalam sebuah kalimat memakai range dan strings.ToLower.
//   2. Buat fungsi `hitungKata(s string) int` yang menghitung kata dengan
//      strings.Fields.
//   3. Buat fungsi `kapitalAwal(s string) string` yang membuat huruf pertama
//      setiap kata kapital.
//   4. Buat fungsi `gantiVokal(s string, vokal rune) string` yang mengganti
//      semua vokal dengan rune tertentu.
//   5. Buat fungsi yang mengecek apakah dua string adalah anagram (abaikan
//      spasi dan huruf besar/kecil).
// =============================================================================
