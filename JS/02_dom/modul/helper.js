/**
 * helper.js - kumpulan fungsi utilitas untuk materi 19 (ES module).
 *
 * Semua fungsi di berkas ini di-ekspor dengan named export, lalu dipakai
 * oleh app.js. Tidak ada kode yang langsung menyentuh DOM di sini supaya
 * berkas ini mudah diuji ulang.
 */

/**
 * Mengubah tanggal menjadi teks yang enak dibaca orang.
 *
 * @param {Date|string|number} tanggal - tanggal yang akan diformat.
 * @param {Object} [opsi] - pengaturan tambahan.
 * @param {boolean} [opsi.singkat=false] - bila true, bulan diringkas.
 * @returns {string} teks tanggal, misalnya "12 Januari 2026".
 */
export function formatTanggal(tanggal, opsi = {}) {
  const nilai = tanggal instanceof Date ? tanggal : new Date(tanggal);

  if (Number.isNaN(nilai.getTime())) {
    return "Tanggal tidak valid";
  }

  const bulan = [
    "Januari", "Februari", "Maret", "April", "Mei", "Juni",
    "Juli", "Agustus", "September", "Oktober", "November", "Desember"
  ];

  const tanggalAngka = String(nilai.getDate()).padStart(2, "0");
  const namaBulan = opsi.singkat
    ? bulan[nilai.getMonth()].slice(0, 3)
    : bulan[nilai.getMonth()];

  return `${tanggalAngka} ${namaBulan} ${nilai.getFullYear()}`;
}

/**
 * Memformat angka dengan pemisah ribuan dan jumlah desimal tertentu.
 *
 * @param {number} angka - angka yang akan diformat.
 * @param {number} [desimal=0] - jumlah angka di belakang koma.
 * @returns {string} teks angka, misalnya "1.250.000".
 */
export function formatAngka(angka, desimal = 0) {
  const aman = Number.isFinite(angka) ? angka : 0;

  return aman.toLocaleString("id-ID", {
    minimumFractionDigits: desimal,
    maximumFractionDigits: desimal
  });
}

/**
 * Memotong teks pada batas kata dan menambahkan elipsis bila terpotong.
 *
 * @param {string} teks - teks asal.
 * @param {number} [maks=80] - panjang maksimum hasil.
 * @returns {string} teks yang sudah dipotong.
 */
export function potongTeks(teks, maks = 80) {
  const isi = String(teks ?? "").trim();

  if (isi.length <= maks) {
    return isi;
  }

  const potong = isi.slice(0, maks);
  const batasKata = potong.lastIndexOf(" ");

  return `${(batasKata > 0 ? potong.slice(0, batasKata) : potong).trimEnd()}...`;
}

/**
 * Menghitung lama membaca sebuah teks.
 *
 * @param {string} teks - isi artikel.
 * @param {number} [kecepatan=200] - jumlah kata per menit.
 * @returns {number} perkiraan lama baca dalam menit.
 */
export function lamaBaca(teks, kecepatan = 200) {
  const jumlahKata = String(teks ?? "").trim().split(/\s+/).filter(Boolean).length;

  return Math.max(1, Math.ceil(jumlahKata / kecepatan));
}

/**
 * Membuat inisial untuk nama orang, maksimal dua huruf.
 *
 * @param {string} nama - nama lengkap.
 * @returns {string} inisial, misalnya "RA".
 */
export function inisial(nama) {
  return String(nama ?? "")
    .trim()
    .split(/\s+/)
    .filter(Boolean)
    .slice(0, 2)
    .map(function (bagian) {
      return bagian.charAt(0).toUpperCase();
    })
    .join("");
}
