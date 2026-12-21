# =============================================================================
# MATERI 13 - DICTIONARY LANJUTAN
# =============================================================================
#
# PRASYARAT : materi 12 (list lanjutan)
# ESTIMASI  : 35 menit
# FILE      : 02_struktur_data/13_dictionary_lanjutan.py
#
# PETA BAGIAN:
#   1. get, setdefault, dan update
#   2. pop, popitem, keys/values/items
#   3. Urutan penyisipan pada dict
#   4. Penggabungan dengan operator | (3.9+)
#   5. Dict comprehension (review)
#   6. collections.defaultdict dan Counter
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 02_struktur_data/13_dictionary_lanjutan.py
#
# CATATAN:
#   get() tidak menaikkan KeyError; akses langsung data[key] menaikkan.
#   Sejak Python 3.7 dict menjaga urutan penyisipan secara dijamin.
# =============================================================================

from collections import Counter, defaultdict

# -----------------------------------------------------------------------------
# 1. get, setdefault, dan update
# -----------------------------------------------------------------------------
print("=== 1. get, setdefault, update ===")

data = {"apel": 10, "jeruk": 6}
print("get apel     :", data.get("apel"))
print("get mangga   :", data.get("mangga"))         # None
print("get default  :", data.get("mangga", 0))
print("setdefault   :", data.setdefault("pisang", 4))
print("data sekarang:", data)
data.update({"apel": 12, "mangga": 3})
print("setelah update:", data)

# -----------------------------------------------------------------------------
# 2. pop, popitem, keys/values/items
# -----------------------------------------------------------------------------
print("\n=== 2. pop, popitem, keys/values/items ===")

print("pop('jeruk') :", data.pop("jeruk"))
print("pop default  :", data.pop("tidak_ada", "kosong"))
print("popitem()    :", data.popitem())  # pasangan terakhir
print("keys         :", list(data.keys()))
print("values       :", list(data.values()))
print("items        :", list(data.items()))
print("'apel' in    :", "apel" in data)

# -----------------------------------------------------------------------------
# 3. Urutan penyisipan pada dict
# -----------------------------------------------------------------------------
print("\n=== 3. Urutan penyisipan ===")

urutan = {}
for kunci in ["b", "a", "c", "a"]:
    urutan[kunci] = urutan.get(kunci, 0) + 1
print("dict         :", urutan)
print("iterasi keys :", list(urutan))
print("reversed keys:", list(reversed(urutan)))
# CATATAN: mengubah nilai tidak mengubah posisi kunci.

# -----------------------------------------------------------------------------
# 4. Penggabungan dengan operator | (3.9+)
# -----------------------------------------------------------------------------
print("\n=== 4. Penggabungan | ===")

a = {"x": 1, "y": 2}
b = {"y": 9, "z": 3}
print("a | b        :", a | b)  # nilai dari b menang
print("a tetap      :", a)
print("b tetap      :", b)
a |= b
print("a setelah |= :", a)

# -----------------------------------------------------------------------------
# 5. Dict comprehension (review)
# -----------------------------------------------------------------------------
print("\n=== 5. Dict comprehension ===")

kata = ["apel", "jeruk", "apel", "mangga", "jeruk", "apel"]
frek_loop = {}
for k in kata:
    frek_loop[k] = frek_loop.get(k, 0) + 1
print("versi loop   :", frek_loop)
frek_comp = {k: kata.count(k) for k in sorted(set(kata))}
print("versi comp   :", frek_comp)
print("sama?        :", frek_loop == frek_comp)

# -----------------------------------------------------------------------------
# 6. collections.defaultdict dan Counter
# -----------------------------------------------------------------------------
print("\n=== 6. defaultdict dan Counter ===")

nilai_siswa = [("Rina", 85), ("Budi", 78), ("Rina", 90), ("Sari", 92)]
dd = defaultdict(list)
for nama, nilai in nilai_siswa:
    dd[nama].append(nilai)
print("defaultdict  :", dict(dd))
print("kunci baru   :", dd["Andi"])  # list kosong dibuat otomatis

cc = Counter(kata)
print("Counter      :", dict(cc))
print("most_common  :", cc.most_common(2))
print("apel         :", cc["apel"])
print("durian       :", cc["durian"])  # 0, bukan KeyError

# TIPS: Counter untuk menghitung, defaultdict untuk nilai awal otomatis.

# =============================================================================
# LATIHAN:
#   1. Buat dict harga buah, lalu ambil harga "durian" dengan get() sehingga
#      tidak error, dengan nilai default 0.
#   2. Simulasikan keranjang belanja: tambah item dengan setdefault(list),
#      lalu hapus satu item dengan pop() dan yang terakhir dengan popitem().
#   3. Gabungkan dua dict konfigurasi dengan | dan |=, lalu tunjukkan kunci
#      mana yang nilainya ditimpa.
#   4. Hitung frekuensi huruf pada "python itu menyenangkan" dengan Counter,
#      tampilkan 3 huruf paling sering.
#   5. Gunakan defaultdict(int) untuk menjumlahkan poin per pemain dari
#      daftar pasangan (nama, poin), lalu tampilkan terurut berdasarkan nama.
# =============================================================================
