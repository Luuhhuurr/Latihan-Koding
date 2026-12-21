# =============================================================================
# MATERI 26 - DATETIME (TANGGAL & WAKTU)
# =============================================================================
#
# PRASYARAT : materi 25 (JSON)
# ESTIMASI  : 35 menit
# FILE      : 03_lanjutan/26_datetime.py
#
# PETA BAGIAN:
#   1. date, time, datetime
#   2. timedelta dan operasi tanggal
#   3. strftime dan strptime
#   4. timezone.UTC dan timestamp
#   5. datetime.now() dan waktu komputer
#   6. Perbandingan dan selisih waktu
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 03_lanjutan/26_datetime.py
#
# CATATAN:
#   date = tanggal saja, time = jam saja, datetime = keduanya.
#   Objek "naive" tidak punya zona waktu; objek "aware" punya tzinfo.
# =============================================================================

from datetime import date, datetime, time, timedelta, timezone

TANGGAL_TETAP = date(2024, 2, 29)
JAM_TETAP = time(9, 30, 15)
WAKTU_TETAP = datetime(2024, 3, 15, 9, 30, 0)


# -----------------------------------------------------------------------------
# 1. date, time, datetime
# -----------------------------------------------------------------------------
print("=== 1. date, time, datetime ===")
print("date     :", TANGGAL_TETAP, "| tahun:", TANGGAL_TETAP.year,
      "| bulan:", TANGGAL_TETAP.month, "| hari:", TANGGAL_TETAP.day)
print("time     :", JAM_TETAP, "| jam:", JAM_TETAP.hour,
      "| menit:", JAM_TETAP.minute, "| detik:", JAM_TETAP.second)
print("datetime :", WAKTU_TETAP, "| tanggal:", WAKTU_TETAP.date(),
      "| jam:", WAKTU_TETAP.time())
# CATATAN: semua nilai di atas sengaja tetap supaya output selalu sama.


# -----------------------------------------------------------------------------
# 2. timedelta dan operasi tanggal
# -----------------------------------------------------------------------------
print("\n=== 2. timedelta dan operasi tanggal ===")
print("29 Feb 2024 + 3 hari :", TANGGAL_TETAP + timedelta(days=3))
print("15 Mar - 29 Feb      :", (date(2024, 3, 15) - TANGGAL_TETAP).days, "hari")
print("mundur 1 minggu      :", WAKTU_TETAP - timedelta(weeks=1))
print("maju 2 jam 45 menit  :", WAKTU_TETAP + timedelta(hours=2, minutes=45))
print("timedelta negatif    :", timedelta(days=-1))
# TIPS: timedelta hanya menyimpan durasi, bukan "1 bulan" (panjangnya varies).


# -----------------------------------------------------------------------------
# 3. strftime dan strptime
# -----------------------------------------------------------------------------
print("\n=== 3. strftime dan strptime ===")
format_tanpa_lokal = "%d/%m/%Y %H:%M:%S"
teks = WAKTU_TETAP.strftime(format_tanpa_lokal)
print("strftime :", teks)
kembali = datetime.strptime(teks, format_tanpa_lokal)
print("strptime :", kembali, "| sama dengan awal:", kembali == WAKTU_TETAP)
print("isoformat:", WAKTU_TETAP.date().isoformat())
# PERINGATAN: %B dan %A mengikuti locale komputer; hindari dalam demo deterministik.


# -----------------------------------------------------------------------------
# 4. timezone.UTC dan timestamp
# -----------------------------------------------------------------------------
print("\n=== 4. timezone.UTC dan timestamp ===")
utc = timezone.utc
awal_utc = datetime(2024, 1, 1, 0, 0, 0, tzinfo=utc)
detik = awal_utc.timestamp()
print("timestamp UTC        :", detik)
print("timestamp -> datetime:", datetime.fromtimestamp(detik, tz=utc))
print("isoformat UTC        :", awal_utc.isoformat())
print("UTC+7                :", awal_utc.astimezone(timezone(timedelta(hours=7))))
# CATATAN: timestamp dari datetime naive bergantung zona waktu komputer.


# -----------------------------------------------------------------------------
# 5. datetime.now() dan waktu komputer
# -----------------------------------------------------------------------------
print("\n=== 5. datetime.now() (NILAI MENGIKUTI WAKTU KOMPUTER) ===")
sekarang = datetime.now()
print("tipe objek           :", type(sekarang).__name__)
print("memiliki tzinfo      :", sekarang.tzinfo is not None)
print(" CATATAN: angka jam tidak dicetak supaya output tetap deterministik.")
# TIPS: butuh waktu 'sekarang' yang bisa dibandingkan? Simpan dalam variabel
#       sekali saja, jangan memanggil now() berulang kali.


# -----------------------------------------------------------------------------
# 6. Perbandingan dan selisih waktu
# -----------------------------------------------------------------------------
print("\n=== 6. Perbandingan dan selisih waktu ===")
awal = datetime(2024, 5, 1, 8, 0, 0)
akhir = datetime(2024, 5, 3, 10, 30, 0)
selisih = akhir - awal
print("awal < akhir   :", awal < akhir)
print("selisih        :", selisih)
print("total detik    :", selisih.total_seconds())
print("hari + detik   :", selisih.days, "+", selisih.seconds)
# PERINGATAN: membandingkan datetime aware dengan naive memicu TypeError.


# =============================================================================
# LATIHAN:
#   1. Buat variabel `ulang_tahun = date(2000, 7, 10)` lalu hitung usia dalam
#      hari terhadap `date(2024, 7, 10)` dengan timedelta.
#   2. Format `datetime(2024, 12, 31, 23, 59)` menjadi "31-12-2024 23:59",
#      lalu parsing kembali dengan strptime dan cek kesamaannya.
#   3. Buat fungsi `hari_kerja(tanggal)` yang mengembalikan True untuk Senin
#      sampai Jumat. Uji dengan 3 tanggal tetap (tidak boleh pakai now()).
#   4. Tampilkan `datetime(2024, 6, 1, 12, 0, tzinfo=timezone.utc)` dalam
#      UTC, UTC+7, dan UTC-5. Gunakan `isoformat()` agar rapi.
#   5. Buat fungsi `selisih_menit(a, b)` yang mengembalikan selisih absolut
#      dalam menit sebagai float, lalu uji dengan dua pasangan waktu tetap.
#   6. Tulis fungsi `parse_amt(text)` untuk format "%Y%m%d%H%M" yang
#      mengembalikan datetime; tangani ValueError dengan pesan jelas.
# =============================================================================
