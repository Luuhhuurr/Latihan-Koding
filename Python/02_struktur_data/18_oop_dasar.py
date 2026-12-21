# =============================================================================
# MATERI 18 - OOP DASAR
# =============================================================================
#
# PRASYARAT : materi 17 (modul & paket)
# ESTIMASI  : 40 menit
# FILE      : 02_struktur_data/18_oop_dasar.py
#
# PETA BAGIAN:
#   1. class dan __init__
#   2. Instance attribute vs class attribute
#   3. Method dan self
#   4. Konvensi _private
#   5. __str__ dan __repr__
#   6. Komposisi sederhana dan akses atribut
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 02_struktur_data/18_oop_dasar.py
#
# CATATAN:
#   self adalah instance itu sendiri; method selalu menerimanya sebagai
#   parameter pertama agar bisa membaca dan mengubah atribut objek.
# =============================================================================


class Kucing:
    """Contoh class sederhana dengan atribut dan method."""

    # Atribut class: dibagi oleh semua instance
    spesies = "Felis catus"

    def __init__(self, nama, umur):
        # Atribut instance: unik untuk tiap objek
        self.nama = nama
        self.umur = umur
        self._energi = 100  # konvensi private

    def meong(self):
        print(f"  {self.nama} berkata: meong!")

    def makan(self):
        self._energi += 10
        return self._energi

    def __str__(self):
        return f"Kucing({self.nama}, {self.umur} tahun)"

    def __repr__(self):
        return f"Kucing(nama={self.nama!r}, umur={self.umur!r})"


# -----------------------------------------------------------------------------
# 1. class dan __init__
# -----------------------------------------------------------------------------
print("=== 1. class & __init__ ===")

k1 = Kucing("Milo", 3)
k2 = Kucing("Luna", 2)
print("k1        :", k1.nama, k1.umur)
print("k2        :", k2.nama, k2.umur)
print("tipe k1   :", type(k1).__name__)

# -----------------------------------------------------------------------------
# 2. Instance attribute vs class attribute
# -----------------------------------------------------------------------------
print("\n=== 2. Instance vs class attribute ===")

print("k1.spesies:", k1.spesies)
print("k2.spesies:", k2.spesies)
k1.spesies = "Felis domestica"  # bayangan (shadowing) di instance
print("k1 setelah:", k1.spesies)
print("k2 tetap  :", k2.spesies)
print("Kucing    :", Kucing.spesies)
# CATATAN: mengubah Kucing.spesies akan memengaruhi instance yang tidak
#         punya bayangan spesies sendiri.

# -----------------------------------------------------------------------------
# 3. Method dan self
# -----------------------------------------------------------------------------
print("\n=== 3. Method & self ===")

k1.meong()
k2.meong()
print("energi k1 :", k1.makan())
print("energi k2 :", k2._energi)

# -----------------------------------------------------------------------------
# 4. Konvensi _private
# -----------------------------------------------------------------------------
print("\n=== 4. Konvensi _private ===")

print("_energi k1:", k1._energi)
print("akses      :", k1._energi)
# PERINGATAN: garis bawah hanya konvensi, bukan penguncian sungguhan.

# -----------------------------------------------------------------------------
# 5. __str__ dan __repr__
# -----------------------------------------------------------------------------
print("\n=== 5. __str__ / __repr__ ===")

print("str(k1)   :", str(k1))
print("repr(k1)  :", repr(k1))
print("f-string  :", f"{k1}")
print("dalam list:", [k1])

# -----------------------------------------------------------------------------
# 6. Komposisi sederhana dan akses atribut
# -----------------------------------------------------------------------------
print("\n=== 6. Komposisi & akses atribut ===")


class Pemilik:
    """Contoh komposisi: Pemilik memiliki beberapa Kucing."""

    def __init__(self, nama):
        self.nama = nama
        self.hewan = []

    def adopsi(self, kucing):
        self.hewan.append(kucing)

    def daftar(self):
        return [h.nama for h in self.hewan]


p = Pemilik("Rina")
p.adopsi(k1)
p.adopsi(k2)
print("pemilik   :", p.nama)
print("hewan     :", p.daftar())
print("akses     :", p.hewan[0].nama, "| umur:", p.hewan[0].umur)
p.hewan[0].umur = 4
print("setelah diubah:", p.hewan[0].nama, "kini", p.hewan[0].umur, "tahun")

# TIPS: komposisi lebih sederhana daripada inheritance untuk hubungan
#       "memiliki" seperti Pemilik -> Kucing.

# =============================================================================
# LATIHAN:
#   1. Buat class `Buku` dengan atribut judul, penulis, dan tahun, lalu
#      buat dua objek dan cetak atributnya.
#   2. Tambahkan class attribute `kategori = "Fiksi"` pada Buku, lalu
#      ubah kategori pada satu instance dan jelaskan apa yang terjadi.
#   3. Buat method `ringkas()` pada Buku yang mengembalikan string
#      "judul - penulis", lalu panggil dari kedua objek.
#   4. Implementasikan __str__ dan __repr__ pada Buku dan tunjukkan
#      perbedaan keduanya saat dicetak dan saat ada di dalam list.
#   5. Buat class `Rak` yang menyimpan banyak Buku (komposisi), dengan
#      method `tambah()` dan `daftar_judul()`, lalu cetak isinya.
# =============================================================================
