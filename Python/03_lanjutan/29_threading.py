# =============================================================================
# MATERI 29 - THREADING (PARALEL DENGAN THREAD)
# =============================================================================
#
# PRASYARAT : materi 09 (fungsi)
# ESTIMASI  : 40 menit
# FILE      : 03_lanjutan/29_threading.py
#
# PETA BAGIAN:
#   1. threading.Thread dan join
#   2. GIL dan race condition
#   3. threading.Lock
#   4. concurrent.futures.ThreadPoolExecutor
#   5. queue.Queue
#   6. Output deterministik: kumpulkan lalu sorted()
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 03_lanjutan/29_threading.py
#
# CATATAN:
#   Thread cocok untuk tugas I/O; GIL mencegah dua thread menjalankan
#   bytecode Python secara bersamaan, bukan mencegah race condition.
# =============================================================================

import queue
import threading
import time
from concurrent.futures import ThreadPoolExecutor


def kuadrat(angka):
    """Fungsi murni: aman dipanggil dari banyak thread."""
    return angka * angka


# -----------------------------------------------------------------------------
# 1. threading.Thread dan join
# -----------------------------------------------------------------------------
print("=== 1. threading.Thread dan join ===")
hasil_thread = []


def kerja(angka):
    hasil_thread.append(kuadrat(angka))


utas = [threading.Thread(target=kerja, args=(angka,)) for angka in (3, 1, 2)]
for item in utas:
    item.start()
for item in utas:
    item.join()  # tunggu semua thread selesai sebelum membaca hasil
print("hasil (diurutkan):", sorted(hasil_thread))
# CATATAN: urutan append bergantung penjadwalan, jadi tidak boleh dicetak mentah.


# -----------------------------------------------------------------------------
# 2. GIL dan race condition
# -----------------------------------------------------------------------------
print("\n=== 2. GIL dan race condition ===")


class Penghitung:
    def __init__(self):
        self.nilai = 0


rentan = Penghitung()
barrier = threading.Barrier(2)


def tambah_rentan():
    nilai_lama = rentan.nilai
    barrier.wait()  # paksa dua thread membaca nilai yang sama (= 0)
    time.sleep(0)   # serahkan giliran thread lain
    rentan.nilai = nilai_lama + 1


dua_utas = [threading.Thread(target=tambah_rentan) for _ in range(2)]
for item in dua_utas:
    item.start()
for item in dua_utas:
    item.join()
print("dua thread menambah 1x -> harapan 2, dapat:", rentan.nilai)
print("pembaruan hilang  :", rentan.nilai != 2)
# PERINGATAN: GIL tidak membuat `x += 1` menjadi atomik.


# -----------------------------------------------------------------------------
# 3. threading.Lock
# -----------------------------------------------------------------------------
print("\n=== 3. threading.Lock ===")


class PenghitungAman:
    def __init__(self):
        self.nilai = 0
        self.kunci = threading.Lock()

    def tambah_banyak(self, jumlah):
        for _ in range(jumlah):
            with self.kunci:  # hanya satu thread di dalam blok ini
                self.nilai += 1


aman = PenghitungAman()
pekerja = [threading.Thread(target=aman.tambah_banyak, args=(1000,))
           for _ in range(4)]
for item in pekerja:
    item.start()
for item in pekerja:
    item.join()
print("4 x 1000 increment:", aman.nilai)
print("benar        :", aman.nilai == 4000)
# TIPS: `with lock` otomatis melepas kunci meski ada exception.


# -----------------------------------------------------------------------------
# 4. concurrent.futures.ThreadPoolExecutor
# -----------------------------------------------------------------------------
print("\n=== 4. ThreadPoolExecutor ===")
with ThreadPoolExecutor(max_workers=3) as executor:
    hasil_pool = list(executor.map(kuadrat, (5, 1, 3, 2)))
print("executor.map:", hasil_pool)
# CATATAN: executor.map mengembalikan hasil sesuai urutan input, bukan urutan selesai.


# -----------------------------------------------------------------------------
# 5. queue.Queue
# -----------------------------------------------------------------------------
print("\n=== 5. queue.Queue ===")
antrian = queue.Queue()
for angka in (4, 1, 3, 2):
    antrian.put(angka)
for _ in range(2):
    antrian.put(None)  # penanda selesai untuk dua konsumen

hasil_antrian = []


def konsumen():
    while True:
        angka = antrian.get()
        try:
            if angka is None:
                return
            hasil_antrian.append(angka * 10)
        finally:
            antrian.task_done()


konsumen_thread = [threading.Thread(target=konsumen) for _ in range(2)]
for item in konsumen_thread:
    item.start()
antrian.join()
for item in konsumen_thread:
    item.join()
print("dari antrian:", sorted(hasil_antrian))
# TIPS: Queue aman untuk multi-producer/consumer tanpa kunci manual.


# -----------------------------------------------------------------------------
# 6. Output deterministik: kumpulkan lalu sorted()
# -----------------------------------------------------------------------------
print("\n=== 6. Kumpulkan lalu sorted() sebelum dicetak ===")


def pasangan(angka):
    return angka, kuadrat(angka)


with ThreadPoolExecutor(max_workers=4) as executor:
    kumpulan = list(executor.map(pasangan, (5, 1, 4, 2, 3)))
terurut = sorted(kumpulan, key=lambda item: item[0])
print("hasil terurut:", terurut)
print("nilai saja   :", [nilai for _, nilai in terurut])
# CATATAN: jangan print di dalam thread; kumpulkan, urutkan, lalu cetak sekali.


# =============================================================================
# LATIHAN:
#   1. Buat 3 thread yang masing-masing menghitung jumlah 1..1000, kumpulkan
#      hasilnya, lalu cetak dalam urutan terurut.
#   2. Tanpa Lock, jalankan 2 thread yang sama-sama menambah counter 500x.
#      Amati hasilnya, lalu tambahkan Lock dan bandingkan.
#   3. Pakai ThreadPoolExecutor.submit() (bukan map) untuk 6 tugas, lalu
#      kumpulkan future.result() dan urutkan sebelum dicetak.
#   4. Buat pipeline sederhana: producer mengisi queue.Queue dengan 10 angka,
#      dua consumer mengalikannya dengan 3. Cetak hasil setelah diurutkan.
#   5. Ukur dampak I/O: bandingkan durasi 4 unduhan tiruan (time.sleep(0.01))
#      secara berurutan versus dengan ThreadPoolExecutor.
#   6. Jelaskan dalam komentar mengapa GIL tidak menguntungkan tugas yang
#      banyak menghitung (CPU-bound).
# =============================================================================
