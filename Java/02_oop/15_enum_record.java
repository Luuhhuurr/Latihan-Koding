/*
 * =============================================================================
 * MATERI 15 - ENUM DAN RECORD
 * =============================================================================
 *
 * PRASYARAT : materi 11 (class, field, constructor), 06 (switch)
 * ESTIMASI  : 45 menit
 * FILE      : 02_oop/15_enum_record.java
 *
 * PETA BAGIAN:
 *   1. Enum berdata (field, constructor, method)
 *   2. Switch expression pada enum (arrow)
 *   3. values() dan valueOf()
 *   4. Record dan accessor
 *   5. Record vs class biasa
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 02_oop/15_enum_record.java
 *   java -cp out EnumRecord
 *
 * CATATAN:
 *   Enum adalah tipe dengan jumlah nilai tetap (konstanta). Enum boleh punya
 *   field, constructor private, dan method. `record` (Java 16+) adalah cara
 *   ringkas membuat class pembawa data: accessor, equals, hashCode, dan
 *   toString dibuat otomatis dari komponennya.
 * =============================================================================
 */

class EnumRecord {
    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. Enum berdata (field, constructor, method)
        // ---------------------------------------------------------------------
        // Tiap konstanta memanggil constructor Level(kode, label). Constructor
        // enum selalu private, tidak boleh dipanggil dari luar.
        System.out.println("=== 1. Enum berdata ===");
        for (Level level : Level.values()) {
            System.out.println("  " + level + " -> kode=" + level.kode()
                    + ", label=" + level.label());
        }

        // ---------------------------------------------------------------------
        // 2. Switch expression pada enum (arrow)
        // ---------------------------------------------------------------------
        // Bentuk `->` tidak perlu break dan bisa langsung menghasilkan nilai.
        // Compiler mengecek semua konstanta sudah ditangani.
        System.out.println("\n=== 2. Switch expression (arrow) ===");
        System.out.println("  " + pesanPrioritas(Level.RENDAH));
        System.out.println("  " + pesanPrioritas(Level.SEDANG));
        System.out.println("  " + pesanPrioritas(Level.TINGGI));
        System.out.print("  switch statement: ");
        switch (Level.TINGGI) {
            case RENDAH -> System.out.println("jalan di prioritas rendah");
            case SEDANG, TINGGI -> System.out.println("butuh perhatian lebih");
        }

        // ---------------------------------------------------------------------
        // 3. values() dan valueOf()
        // ---------------------------------------------------------------------
        // values() mengembalikan array semua konstanta (urutan deklarasi).
        // valueOf(String) mencari konstanta by nama; salah nama -> exception.
        System.out.println("\n=== 3. values() & valueOf() ===");
        Level dariString = Level.valueOf("SEDANG");
        System.out.println("  Level.valueOf(\"SEDANG\") = " + dariString);
        System.out.println("  jumlah konstanta = " + Level.values().length);
        System.out.println("  first = " + Level.values()[0]);

        // ---------------------------------------------------------------------
        // 4. Record dan accessor
        // ---------------------------------------------------------------------
        // `record Titik(int x, int y)` otomatis membuat constructor, accessor
        // `x()`/`y()`, equals, hashCode, dan toString.
        System.out.println("\n=== 4. Record & accessor ===");
        Titik t = new Titik(3, 4);
        System.out.println("  titik           : " + t);
        System.out.println("  t.x() / t.y()   : " + t.x() + " / " + t.y());
        System.out.println("  jarak origin    : " + t.jarakDariOrigin());
        System.out.println("  digeser (1, 2)  : " + t.geser(1, 2));
        System.out.println("  new Titik(3,4).equals(t) : " + new Titik(3, 4).equals(t));

        // ---------------------------------------------------------------------
        // 5. Record vs class biasa
        // ---------------------------------------------------------------------
        // Class biasa harus menulis sendiri getter, equals, hashCode, toString.
        // Record cocok untuk data murni yang tidak berubah (immutable).
        System.out.println("\n=== 5. Record vs class biasa ===");
        System.out.println("  TitikBiasa(3,4) : " + new TitikBiasa(3, 4));
        System.out.println("  dua objek sama (class biasa): "
                + new TitikBiasa(3, 4).equals(new TitikBiasa(3, 4)));
        System.out.println("  -> hasilnya sama, tapi class biasa menulis equals sendiri.");
        System.out.println("  record: lebih ringkas, field final, cocok untuk DTO.");
        System.out.println("  class : fleksibel bila ada logika/state yang berubah.");
    }

    static String pesanPrioritas(Level level) {
        return switch (level) {
            case RENDAH -> "Prioritas rendah: bisa ditunda";
            case SEDANG -> "Prioritas sedang: jadwalkan hari ini";
            case TINGGI -> "Prioritas tinggi: kerjakan sekarang";
        };
    }
}

enum Level {
    RENDAH(1, "Ringan"),
    SEDANG(2, "Sedang"),
    TINGGI(3, "Berat");

    private final int kode;
    private final String label;

    Level(int kode, String label) {
        this.kode = kode;
        this.label = label;
    }

    int kode() {
        return kode;
    }

    String label() {
        return label;
    }
}

record Titik(int x, int y) {
    // Method tambahan boleh ditulis di dalam record.
    double jarakDariOrigin() {
        return Math.hypot(x, y);
    }

    Titik geser(int dx, int dy) {
        return new Titik(x + dx, y + dy);
    }
}

class TitikBiasa {
    private final int x;
    private final int y;

    TitikBiasa(int x, int y) {
        this.x = x;
        this.y = y;
    }

    int x() {
        return x;
    }

    int y() {
        return y;
    }

    @Override
    public boolean equals(Object o) {
        if (!(o instanceof TitikBiasa other)) {
            return false;
        }
        return x == other.x && y == other.y;
    }

    @Override
    public int hashCode() {
        return 31 * x + y;
    }

    @Override
    public String toString() {
        return "TitikBiasa[x=" + x + ", y=" + y + "]";
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat enum `Warna` dengan tiga konstanta, lalu cetak semua nilai
//               memakai `Warna.values()`.
// 2. [Mudah]    Tambahkan field `String hex` dan constructor pada enum `Warna`,
//               lalu cetak pasangan nama dan hex.
// 3. [Sedang]   Tulis switch expression (arrow) pada `Warna` yang menghasilkan
//               nama staff HTML, lalu uji untuk ketiga konstanta.
// 4. [Sedang]   Buat `record PersegiPanjang(double p, double l)` dengan method
//               tambahan `luas()` dan `keliling()`, lalu cetak hasilnya.
// 5. [Tantangan] Bandingkan `record Titik` dengan class biasa Buatlah versi
//               class manual dengan accessor, equals, hashCode, dan toString,
//               lalu buktikan hasilnya identik dengan record.
// =============================================================================
