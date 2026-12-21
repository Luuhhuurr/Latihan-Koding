// Package kalkulator berisi fungsi-fungsi sederhana untuk contoh pengujian.
package kalkulator

import (
	"errors"
	"strings"
)

// Tambah mengembalikan a + b.
func Tambah(a, b int) int {
	return a + b
}

// Kurang mengembalikan a - b.
func Kurang(a, b int) int {
	return a - b
}

// Bagi mengembalikan a / b atau error jika b nol.
func Bagi(a, b int) (int, error) {
	if b == 0 {
		return 0, errors.New("pembagian dengan nol")
	}
	return a / b, nil
}

// BalikKata membalik urutan karakter (rune) dalam s.
func BalikKata(s string) string {
	r := []rune(s)
	for i, j := 0, len(r)-1; i < j; i, j = i+1, j-1 {
		r[i], r[j] = r[j], r[i]
	}
	return string(r)
}

// Palindrom mengembalikan true jika s dibaca sama dari depan dan belakang.
func Palindrom(s string) bool {
	s = strings.ToLower(strings.ReplaceAll(s, " ", ""))
	r := []rune(s)
	for i, j := 0, len(r)-1; i < j; i, j = i+1, j-1 {
		if r[i] != r[j] {
			return false
		}
	}
	return true
}
