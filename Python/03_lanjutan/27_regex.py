# =============================================================================
# MATERI 27 - REGEX (EKSPRESI REGULAR)
# =============================================================================
#
# PRASYARAT : materi 05 (string dan formatting)
# ESTIMASI  : 35 menit
# FILE      : 03_lanjutan/27_regex.py
#
# PETA BAGIAN:
#   1. re.compile: match vs search vs fullmatch
#   2. findall dan finditer
#   3. group dan named group
#   4. Character class dan quantifier
#   5. Anchor ^ $ dan alternasi
#   6. re.sub, re.split, dan flag IGNORECASE
#   +  Latihan
#
# CARA MENJALANKAN:
#   cd Python
#   python 03_lanjutan/27_regex.py
#
# CATATAN:
#   Selalu pakai raw string r"..." untuk pola regex.
#   match hanya dari awal, search di mana saja, fullmatch harus utuh.
# =============================================================================

import re

TEKS_TETAP = "Kontak: 0812-3456, 0813-7890, 0857-1122"


# -----------------------------------------------------------------------------
# 1. re.compile: match vs search vs fullmatch
# -----------------------------------------------------------------------------
print("=== 1. re.compile: match vs search vs fullmatch ===")
pola = re.compile(r"Halo")
print("match('Halo dunia')    :", pola.match("Halo dunia") is not None)
print("search('Kata Halo')    :", pola.search("Kata Halo dunia") is not None)
print("search('Halo dunia')   :", pola.search("Halo dunia") is not None)
print("fullmatch('Halo')      :", pola.fullmatch("Halo") is not None)
print("fullmatch('Halo dunia'):", pola.fullmatch("Halo dunia") is not None)
# CATATAN: compile() menghemat waktu bila pola dipakai berulang kali.


# -----------------------------------------------------------------------------
# 2. findall dan finditer
# -----------------------------------------------------------------------------
print("\n=== 2. findall dan finditer ===")
pola_telepon = re.compile(r"\d{4}-\d{4}")
print("findall  :", pola_telepon.findall(TEKS_TETAP))
print("finditer :", [(m.group(), m.start()) for m in
                     pola_telepon.finditer(TEKS_TETAP)])
# TIPS: finditer lebih cocok bila butuh posisi (start/end) setiap kecocokan.


# -----------------------------------------------------------------------------
# 3. group dan named group
# -----------------------------------------------------------------------------
print("\n=== 3. group dan named group ===")
pola_tanggal = re.compile(r"(\d{4})-(\d{2})-(\d{2})")
cocok = pola_tanggal.search("Tanggal penting: 2024-03-15")
print("group(0):", cocok.group(0))
print("groups() :", cocok.groups())
print("tahun    :", cocok.group(1))
pola_nama = re.compile(r"(?P<tahun>\d{4})-(?P<bulan>\d{2})-(?P<hari>\d{2})")
cocok2 = pola_nama.fullmatch("2025-12-01")
print("named    :", cocok2.group("tahun"), cocok2.group("bulan"),
      cocok2.group("hari"))
print("groupdict:", cocok2.groupdict())
# CATATAN: group(0) selalu seluruh kecocokan; group(1) adalah tanda kurung pertama.


# -----------------------------------------------------------------------------
# 4. Character class dan quantifier
# -----------------------------------------------------------------------------
print("\n=== 4. Character class dan quantifier ===")
print("kelas [aeiou] :", re.findall(r"[aeiou]", "python"))
print("rentang [a-c] :", re.findall(r"[a-c]+", "abcdabc"))
print("negasi [^0-9] :", re.findall(r"[^0-9]+", "ab12cd34"))
print("quantifier ?  :", re.findall(r"ab?", "a ab abb"))
print("quantifier {} :", re.findall(r"a{2,3}", "aa aaaa aaa"))
# PERINGATAN: "." cocok dengan apa pun kecuali newline; pakai r"\." untuk titik.


# -----------------------------------------------------------------------------
# 5. Anchor ^ $ dan alternasi
# -----------------------------------------------------------------------------
print("\n=== 5. Anchor ^ $ dan alternasi ===")
print("^Dia di awal     :", bool(re.search(r"^Dia", "Dia baik")))
print("^Dia bukan awal  :", bool(re.search(r"^Dia", "Oh Dia baik")))
print("selesai$ di akhir:", bool(re.search(r"selesai$", "Pekerjaan selesai")))
print("alternasi        :", re.findall(r"kucing|anjing", "kucing dan anjing"))
# TIPS: ^ dan $ adalah posisi, bukan karakter; gunakan \A dan \z untuk ketat.


# -----------------------------------------------------------------------------
# 6. re.sub, re.split, dan flag IGNORECASE
# -----------------------------------------------------------------------------
print("\n=== 6. re.sub, re.split, dan flag IGNORECASE ===")
teks = "Halo HALO halo"
print("sub + IGNORECASE :", re.sub(r"halo", "hai", teks, flags=re.IGNORECASE))
print("split koma       :", re.split(r"\s*,\s*", "a, b ,c"))
print("findall flag     :", re.findall(r"halo", teks, flags=re.IGNORECASE))
print("raw string       :", r"\d+ berarti satu atau lebih digit")
# CATATAN: tanpa r"...", backslash harus ditulis ganda: "\\d+".


# =============================================================================
# LATIHAN:
#   1. Buat pola r"\b[A-Z][a-z]+\b" lalu ambil semua kata berawal kapital
#      dari kalimat tetap "Andi pergi ke Bandung pagi ini".
#   2. Cocokkan alamat email sederhana dengan named group: pengguna, domain,
#      dan tld. Uji dengan dua alamat tetap (satu valid, satu invalid).
#   3. Ganti semua spasi beruntun dalam "a   b    c" menjadi satu spasi
#      memakai re.sub, lalu cetak hasilnya.
#   4. Pecah "2024/03/15|2025/12/01" menjadi daftar tanggal memakai re.split.
#   5. Buat fungsi `cocok_kata(kata)` yang memakai fullmatch untuk menerima
#      hanya huruf dan angka, minimal 3 karakter (abaikan huruf besar/kecil).
#   6. Tunjukkan beda match, search, dan fullmatch untuk pola r"ab" pada
#      tiga string berbeda, lalu jelaskan dalam komentar singkat.
# =============================================================================
