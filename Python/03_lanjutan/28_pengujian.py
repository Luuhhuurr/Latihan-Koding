# =============================================================================
# MATERI 28 - PENGUJIAN (UNIT TEST DENGAN unittest)
# =============================================================================
#
# PRASYARAT : materi 09 (fungsi), materi 16 (error handling)
# ESTIMASI  : 40 menit
# FILE      : 03_lanjutan/28_pengujian.py
#
# PETA BAGIAN:
#   1. Fungsi kecil yang akan diuji
#   2. class TestCase dan setUp
#   3. assertEqual dan assertTrue
#   4. assertRaises untuk error
#   5. subTest: table-driven test
#   6. Menjalankan unittest.main()
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python -m unittest 03_lanjutan/28_pengujian.py
#
# CATATAN:
#   unittest bawaan Python cukup; tidak perlu pytest atau dependency lain.
#   Nama method harus diawali "test_" agar dikenali sebagai pengujian.
# =============================================================================

import contextlib
import io
import unittest


# -----------------------------------------------------------------------------
# 1. Fungsi kecil yang akan diuji
# -----------------------------------------------------------------------------
def normalisasi_nama(nama):
    """Hapus spasi tepi, rapikan spasi, dan kapitalkan tiap kata."""
    return " ".join(kata.capitalize() for kata in nama.strip().split())


def validasi_umur(umur):
    """Kembalikan True untuk umur 0..120, lainnya memicu error."""
    if not isinstance(umur, int):
        raise TypeError("umur harus bertipe int")
    if umur < 0 or umur > 120:
        raise ValueError("umur harus antara 0 dan 120")
    return True


# -----------------------------------------------------------------------------
# 2. class TestCase dan setUp
# -----------------------------------------------------------------------------
class TestUtilitas(unittest.TestCase):
    """Kumpulan test untuk dua fungsi di atas."""

    def setUp(self):
        # setUp dipanggil sebelum SETIAP test -> data selalu segar.
        self.nama_mentah = "  andi   saputra  "
        self.nama_rapi = "Andi Saputra"
        self.umur_valid = 17

    # -------------------------------------------------------------------------
    # 3. assertEqual dan assertTrue
    # -------------------------------------------------------------------------
    def test_normalisasi_nama(self):
        hasil = normalisasi_nama(self.nama_mentah)
        self.assertEqual(hasil, self.nama_rapi)
        self.assertEqual(normalisasi_nama(""), "")
        self.assertTrue(normalisasi_nama("budi").istitle())

    def test_validasi_umur_valid(self):
        self.assertTrue(validasi_umur(self.umur_valid))
        self.assertTrue(validasi_umur(0))
        self.assertTrue(validasi_umur(120))

    # -------------------------------------------------------------------------
    # 4. assertRaises untuk error
    # -------------------------------------------------------------------------
    def test_validasi_umur_tidak_valid(self):
        with self.assertRaises(ValueError):
            validasi_umur(-1)
        with self.assertRaises(ValueError):
            validasi_umur(121)
        with self.assertRaises(TypeError):
            validasi_umur("17")

    # -------------------------------------------------------------------------
    # 5. subTest: table-driven test
    # -------------------------------------------------------------------------
    def test_normalisasi_tabel(self):
        kasus = [
            ("andi saputra", "Andi Saputra"),
            ("  BUDI   hartono ", "Budi Hartono"),
            ("siti", "Siti"),
            ("", ""),
        ]
        for masukan, diharapkan in kasus:
            with self.subTest(masukan=masukan):
                self.assertEqual(normalisasi_nama(masukan), diharapkan)


# -----------------------------------------------------------------------------
# 6. Menjalankan unittest.main()
# -----------------------------------------------------------------------------
def main():
    # Alternatif: `python -m unittest 03_lanjutan/28_pengujian.py`.
    print("=== 1. Fungsi yang diuji ===")
    print("normalisasi_nama:", normalisasi_nama("  andi   saputra  "))
    print("validasi_umur(17):", validasi_umur(17))

    print("\n=== 6. Menjalankan unittest.main() ===")
    # CATATAN: stderr dibungkam supaya durasi ("Ran ... in 0.001s") tidak
    #          membuat output berubah-ubah. Hasilnya kita cetak sendiri.
    penampan = io.StringIO()
    with contextlib.redirect_stderr(penampan):
        program = unittest.main(module=__name__, exit=False, verbosity=0)
    hasil = program.result
    print("test dijalankan :", hasil.testsRun)
    print("berhasil        :", hasil.wasSuccessful())
    print("gagal           :", len(hasil.failures))
    print("error           :", len(hasil.errors))
    # TIPS: jalankan juga `python -m unittest 03_lanjutan/28_pengujian.py`
    #       untuk memastikan file bekerja sebagai modul, bukan hanya script.


if __name__ == "__main__":
    main()


# =============================================================================
# LATIHAN:
#   1. Tambahkan fungsi `pangkat(a, b)` dan buat test untuk pangkat nol,
#      pangkat negatif (pakai float), dan bilangan besar.
#   2. Tambahkan test `assertFalse` untuk mengecek normalisasi_nama("   ")
#      menghasilkan string kosong.
#   3. Buat tabel kasus baru untuk validasi_umur dengan subTest, termasuk
#      batas 0, 120, -1, dan 121.
#   4. Ubah validasi_umur agar menerima string angka ("17"), lalu sesuaikan
#      testnya. Pastikan semua test lulus sebelum dan sesudah perubahan.
#   5. Buat test yang sengaja gagal, lihat pesan AssertionError, lalu
#      perbaiki kembali sampai semua test hijau.
#   6. Coba `python -m unittest -v 03_lanjutan/28_pengujian.py` dan bandingkan
#      outputnya dengan menjalankan file secara langsung.
# =============================================================================
