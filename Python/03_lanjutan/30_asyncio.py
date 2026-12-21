# =============================================================================
# MATERI 30 - ASYNCIO (KONKURENSI DENGAN async/await)
# =============================================================================
#
# PRASYARAT : materi 29 (threading)
# ESTIMASI  : 40 menit
# FILE      : 03_lanjutan/30_asyncio.py
#
# PETA BAGIAN:
#   1. async def dan asyncio.run
#   2. await dan asyncio.sleep
#   3. asyncio.gather menjaga urutan hasil
#   4. asyncio.create_task
#   5. Kapan asyncio dipakai vs thread
#   6. Demo gabungan yang deterministik
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 03_lanjutan/30_asyncio.py
#
# CATATAN:
#   asyncio hanya konkuren saat ada await; tanpa await fungsi tetap berurutan.
#   gather mengembalikan hasil sesuai urutan argumen, bukan urutan selesai.
# =============================================================================

import asyncio


async def sapa(nama):
    """Coroutine sederhana: 'tidur' sejenak lalu mengembalikan sapaan."""
    await asyncio.sleep(0.01)
    return "Halo " + nama


# -----------------------------------------------------------------------------
# 1. async def dan asyncio.run
# -----------------------------------------------------------------------------
print("=== 1. async def dan asyncio.run ===")
print(asyncio.run(sapa("Andi")))
# CATATAN: asyncio.run membuat event loop, menjalankan coroutine, lalu menutupnya.


# -----------------------------------------------------------------------------
# 2. await dan asyncio.sleep
# -----------------------------------------------------------------------------
print("\n=== 2. await dan asyncio.sleep ===")


async def dua_langkah():
    await asyncio.sleep(0.01)
    pertama = "langkah-1"
    await asyncio.sleep(0.01)
    return pertama, "langkah-2"


print(asyncio.run(dua_langkah()))
# TIPS: sleep(0.01) di sini hanya simulasi I/O; jangan pakai sleep lama.


# -----------------------------------------------------------------------------
# 3. asyncio.gather menjaga urutan hasil
# -----------------------------------------------------------------------------
print("\n=== 3. asyncio.gather ===")


async def kumpulkan_gather():
    hasil = await asyncio.gather(
        sapa("Budi"),
        sapa("Siti"),
        sapa("Dewi"),
    )
    return hasil


print(asyncio.run(kumpulkan_gather()))
# CATATAN: walau selesai bersamaan, urutan hasil tetap Budi, Siti, Dewi.


# -----------------------------------------------------------------------------
# 4. asyncio.create_task
# -----------------------------------------------------------------------------
print("\n=== 4. asyncio.create_task ===")


async def pakai_task():
    tugas = [asyncio.create_task(sapa(nama)) for nama in ("A", "B", "C")]
    # Task mulai berjalan di latar belakang begitu dibuat dan kita menunggu.
    return await asyncio.gather(*tugas)


print(asyncio.run(pakai_task()))
# PERINGATAN: simpan referensi task; task yang tidak disimpan bisa dibatalkan.


# -----------------------------------------------------------------------------
# 5. Kapan asyncio dipakai vs thread
# -----------------------------------------------------------------------------
print("\n=== 5. asyncio vs thread ===")
for baris in (
    "I/O banyak + ringan  -> asyncio (HTTP client, database async)",
    "Library blocking     -> thread / ThreadPoolExecutor",
    "CPU berat            -> multiprocessing (GIL)",
    "Satu event loop      -> jangan blocking di dalam await",
):
    print(" ", baris)
# CATATAN: perbandingan ini hanya teks, tidak bergantung mesin.


# -----------------------------------------------------------------------------
# 6. Demo gabungan yang deterministik
# -----------------------------------------------------------------------------
print("\n=== 6. Demo gabungan ===")


async def pipeline():
    awal = await asyncio.gather(sapa("Andi"), sapa("Budi"))
    tugas = asyncio.create_task(sapa("Siti"))
    akhir = await tugas
    return list(awal) + [akhir]


print(asyncio.run(pipeline()))
print("urut:", asyncio.run(pipeline()) == ["Halo Andi", "Halo Budi",
                                          "Halo Siti"])
# TIPS: kumpulkan hasil, lalu bandingkan dengan nilai tetap sebelum dicetak.


# =============================================================================
# LATIHAN:
#   1. Buat coroutine `hitung(n)` yang menunggu sleep(0.01) lalu mengembalikan
#      n*n. Jalankan 5 nilai dengan gather dan cetak hasilnya.
#   2. Bandingkan durasi (pakai time.perf_counter, cetak selisihnya saja)
#      antara 4x await berurutan dengan 4x gather.
#   3. Buat fungsi `sapa_bertahap(nama)` yang melakukan dua await lalu
#      mengembalikan tuple (nama, "siap"). Jalankan dengan create_task.
#   4. Gunakan asyncio.wait_for untuk membatasi sebuah coroutine, lalu
#      tangani TimeoutError dengan pesan jelas.
#   5. Campur gather dan create_task untuk 3 tugas, lalu pastikan urutan
#      hasil tetap sesuai urutan input.
#   6. Jelaskan dalam komentar kapan asyncio lebih cocok daripada thread
#      untuk klien HTTP dengan 100 koneksi bersamaan.
# =============================================================================
