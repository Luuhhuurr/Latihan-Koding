/*
 * =============================================================================
 * MATERI 25 - KALENDER & WAKTU
 * =============================================================================
 *
 * PRASYARAT : materi 03 (tipe data), materi 10 (String & format)
 * ESTIMASI  : 40 menit
 * FILE      : 03_lanjutan/25_kalender_waktu.java
 *
 * PETA BAGIAN:
 *   1. LocalDate: tanggal tanpa waktu
 *   2. LocalTime & LocalDateTime
 *   3. Period & Duration: selisih waktu
 *   4. DateTimeFormatter: format & parse
 *   5. Penambahan hari/bulan & perbandingan
 *   6. ZoneId sekilas
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 03_lanjutan/25_kalender_waktu.java
 *   java -cp out KalenderWaktu
 *
 * CATATAN:
 *   Pakai `java.time` (Java 8+), bukan `Date`/`Calendar` yang lama. Semua objek
 *   di `java.time` immutable: `plusDays` menghasilkan objek BARU, bukan mengubah
 *   yang lama. Demo ini memakai tanggal dan jam tetap supaya outputnya selalu
 *   sama; jangan memakai `now()` bila hasil harus deterministik.
 * =============================================================================
 */

import java.time.Duration;
import java.time.LocalDate;
import java.time.LocalDateTime;
import java.time.LocalTime;
import java.time.Period;
import java.time.ZoneId;
import java.time.ZonedDateTime;
import java.time.format.DateTimeFormatter;
import java.time.format.FormatStyle;
import java.util.Locale;

class KalenderWaktu {
    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. LocalDate
        // ---------------------------------------------------------------------
        // LocalDate menyimpan tanggal (tahun-bulan-hari) tanpa jam dan tanpa
        // zona waktu. Cocok untuk tanggal lahir, tanggal jatuh tempo, libur.
        System.out.println("=== 1. LocalDate ===");
        LocalDate hariIni = LocalDate.of(2026, 12, 20);
        LocalDate lahir = LocalDate.of(1998, 7, 4);
        System.out.println("  tanggal tetap   : " + hariIni);
        System.out.println("  hari dalam pekan: " + hariIni.getDayOfWeek());
        System.out.println("  tanggal lahir   : " + lahir);
        System.out.println("  bentuk ISO      : " + DateTimeFormatter.ISO_LOCAL_DATE.format(hariIni));

        // ---------------------------------------------------------------------
        // 2. LocalTime & LocalDateTime
        // ---------------------------------------------------------------------
        // LocalTime hanya jam-menit-detik. LocalDateTime menggabungkan tanggal
        // dan waktu. Keduanya tetap tanpa zona waktu.
        System.out.println("\n=== 2. LocalTime & LocalDateTime ===");
        LocalTime jam = LocalTime.of(9, 30, 15);
        LocalDateTime saat = LocalDateTime.of(2026, 12, 20, 9, 30);
        System.out.println("  LocalTime       : " + jam);
        System.out.println("  LocalDateTime   : " + saat);
        System.out.println("  jam + 2 jam     : " + jam.plusHours(2));
        System.out.println("  tanggal dari saat: " + saat.toLocalDate());

        // ---------------------------------------------------------------------
        // 3. Period & Duration
        // ---------------------------------------------------------------------
        // Period memakai satuan kalender (tahun, bulan, hari) untuk LocalDate.
        // Duration memakai satuan waktu (jam, menit, detik) untuk waktu/instant.
        System.out.println("\n=== 3. Period & Duration ===");
        LocalDate mulai = LocalDate.of(2026, 1, 10);
        LocalDate selesai = LocalDate.of(2026, 12, 20);
        Period selisihTanggal = Period.between(mulai, selesai);
        System.out.println("  Period between  : " + selisihTanggal);
        System.out.println("  bulan saja      : " + selisihTanggal.getMonths());

        LocalDateTime awal = LocalDateTime.of(2026, 12, 20, 8, 0);
        LocalDateTime akhir = LocalDateTime.of(2026, 12, 20, 9, 30);
        Duration durasi = Duration.between(awal, akhir);
        System.out.println("  Duration between: " + durasi);
        System.out.println("  dalam menit     : " + durasi.toMinutes());

        // ---------------------------------------------------------------------
        // 4. DateTimeFormatter
        // ---------------------------------------------------------------------
        // Formatter immutable dan thread-safe, jadi boleh dibuat sekali lalu
        // dipakai berulang. `ofPattern` memakai huruf pola: dd, MM, yyyy, HH, mm.
        System.out.println("\n=== 4. DateTimeFormatter ===");
        DateTimeFormatter polaAngka = DateTimeFormatter.ofPattern("dd/MM/yyyy HH:mm");
        DateTimeFormatter polaIndonesia = DateTimeFormatter.ofPattern(
                "dd MMMM yyyy", Locale.forLanguageTag("id-ID"));
        System.out.println("  pola angka      : " + saat.format(polaAngka));
        System.out.println("  pola Indonesia  : " + hariIni.format(polaIndonesia));
        System.out.println("  gaya lokal US   : " + DateTimeFormatter
                .ofLocalizedDate(FormatStyle.MEDIUM)
                .withLocale(Locale.US).format(hariIni));
        LocalDate hasilParse = LocalDate.parse("20/12/2026",
                DateTimeFormatter.ofPattern("dd/MM/yyyy"));
        System.out.println("  parse terbalik  : " + hasilParse);

        // ---------------------------------------------------------------------
        // 5. Penambahan & perbandingan
        // ---------------------------------------------------------------------
        // Method plus/minus/with mengembalikan objek baru (immutable). Untuk
        // membandingkan, gunakan isBefore/isAfter/isEqual, bukan `==`.
        System.out.println("\n=== 5. Penambahan & perbandingan ===");
        System.out.println("  hariIni         : " + hariIni);
        System.out.println("  plusDays(10)    : " + hariIni.plusDays(10));
        System.out.println("  plusMonths(2)   : " + hariIni.plusMonths(2));
        System.out.println("  minusYears(1)   : " + hariIni.minusYears(1));
        System.out.println("  akhir bulan     : "
                + hariIni.withDayOfMonth(hariIni.lengthOfMonth()));
        System.out.println("  lahir isBefore  : " + lahir.isBefore(hariIni));
        System.out.println("  hariIni isAfter : " + hariIni.isAfter(lahir));
        System.out.println("  isEqual         : "
                + hariIni.isEqual(LocalDate.of(2026, 12, 20)));

        // ---------------------------------------------------------------------
        // 6. ZoneId sekilas
        // ---------------------------------------------------------------------
        // LocalDateTime tidak punya zona. ZonedDateTime menambahkan ZoneId.
        // atZone() menempelkan zona; withZoneSameInstant() mengubah zona tanpa
        // mengubah titik waktu (instant).
        System.out.println("\n=== 6. ZoneId sekilas ===");
        ZoneId jakarta = ZoneId.of("Asia/Jakarta");
        ZonedDateTime diJakarta = LocalDateTime.of(2026, 12, 20, 9, 30).atZone(jakarta);
        System.out.println("  ZoneId          : " + jakarta);
        System.out.println("  di Jakarta      : " + diJakarta);
        System.out.println("  offset          : " + diJakarta.getOffset());
        System.out.println("  sama instant UTC: "
                + diJakarta.withZoneSameInstant(ZoneId.of("UTC")));
        System.out.println("  zona tersedia   : " + ZoneId.getAvailableZoneIds().size()
                + " (contoh: " + jakarta + ")");
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat `LocalDate.of(2027, 1, 1)` dan cetak `getDayOfWeek()`-nya.
// 2. [Mudah]    Format `LocalDateTime.of(2026, 12, 20, 15, 5)` dengan pola
//               "HH:mm dd-MM-yyyy".
// 3. [Sedang]   Hitung `Period.between(LocalDate.of(2020, 2, 29),
//               LocalDate.of(2026, 2, 28))`, lalu jelaskan angka tahun/bulannya.
// 4. [Sedang]   Buat `Duration.ofMinutes(135)` dan cetak dalam jam + menit
//               tanpa memakai `toString()` (pakai `toHours()` dan `toMinutesPart()`).
// 5. [Tantangan] Buat dua `ZonedDateTime` untuk "Asia/Jakarta" dan "UTC" dari
//               satu `LocalDateTime`, lalu buktikan `toInstant()` keduanya sama.
// =============================================================================
