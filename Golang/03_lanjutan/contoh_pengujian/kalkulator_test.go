package kalkulator

import "testing"

// Table-driven test untuk Tambah.
func TestTambah(t *testing.T) {
	kasus := []struct {
		nama  string
		a, b  int
		ingin int
	}{
		{"positif", 2, 3, 5},
		{"negatif", -1, -4, -5},
		{"nol", 0, 0, 0},
		{"campuran", 10, -3, 7},
	}

	for _, k := range kasus {
		t.Run(k.nama, func(t *testing.T) {
			if hasil := Tambah(k.a, k.b); hasil != k.ingin {
				t.Errorf("Tambah(%d, %d) = %d, ingin %d", k.a, k.b, hasil, k.ingin)
			}
		})
	}
}

func TestBagi(t *testing.T) {
	kasus := []struct {
		nama     string
		a, b     int
		ingin    int
		inginErr bool
	}{
		{"bisa dibagi", 10, 2, 5, false},
		{"pembulatan", 7, 2, 3, false},
		{"bagi nol", 10, 0, 0, true},
	}

	for _, k := range kasus {
		t.Run(k.nama, func(t *testing.T) {
			hasil, err := Bagi(k.a, k.b)
			if (err != nil) != k.inginErr {
				t.Fatalf("Bagi(%d,%d) error=%v, inginErr=%v", k.a, k.b, err, k.inginErr)
			}
			if hasil != k.ingin {
				t.Errorf("Bagi(%d,%d) = %d, ingin %d", k.a, k.b, hasil, k.ingin)
			}
		})
	}
}

func TestBalikKata(t *testing.T) {
	kasus := map[string]string{
		"":      "",
		"Go":    "oG",
		"katak": "katak",
		"café":  "éfac",
	}
	for masukan, ingin := range kasus {
		if hasil := BalikKata(masukan); hasil != ingin {
			t.Errorf("BalikKata(%q) = %q, ingin %q", masukan, hasil, ingin)
		}
	}
}

func TestPalindrom(t *testing.T) {
	if !Palindrom("katak") {
		t.Error("katak seharusnya palindrom")
	}
	if !Palindrom("Kasur Rusak") {
		t.Error("Kasur Rusak seharusnya palindrom")
	}
	if Palindrom("golang") {
		t.Error("golang bukan palindrom")
	}
}

func BenchmarkTambah(b *testing.B) {
	for i := 0; i < b.N; i++ {
		Tambah(2, 3)
	}
}
