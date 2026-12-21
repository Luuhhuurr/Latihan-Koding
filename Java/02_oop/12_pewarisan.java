/*
 * =============================================================================
 * MATERI 12 - PEWARISAN
 * =============================================================================
 *
 * PRASYARAT : materi 11 (class, field, constructor, enkapsulasi)
 * ESTIMASI  : 45 menit
 * FILE      : 02_oop/12_pewarisan.java
 *
 * PETA BAGIAN:
 *   1. Konsep extends
 *   2. super dan rantai constructor
 *   3. @Override
 *   4. protected vs private
 *   5. Object.toString dan instanceof sekilas
 *   6. Single inheritance
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 02_oop/12_pewarisan.java
 *   java -cp out Pewarisan
 *
 * CATATAN:
 *   `extends` membuat subclass mewarisi field dan method non-private dari
 *   superclass. Constructor subclass WAJIB memanggil `super(...)` sebagai
 *   pernyataan pertama, karena objek induk harus dibuat lebih dulu.
 *   Java hanya mengenal SATU superclass langsung (single inheritance), tapi
 *   boleh mengimplementasikan banyak interface (materi 13).
 * =============================================================================
 */

class Pewarisan {
    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. Konsep extends
        // ---------------------------------------------------------------------
        // `Kucing extends Hewan` artinya Kucing "adalah" Hewan dengan tambahan.
        // Method yang tidak dioverride dipakai apa adanya dari induk.
        System.out.println("=== 1. Konsep extends ===");
        Hewan hewan = new Hewan("Makhluk", 1);
        Kucing kucing = new Kucing("Mimi", 2, "putih");
        System.out.println("  hewan   : " + hewan);
        System.out.println("  kucing  : " + kucing);
        System.out.println("  kucing instanceof Hewan = "
                + (kucing instanceof Hewan) + " (Kucing adalah Hewan)");

        // ---------------------------------------------------------------------
        // 2. super dan rantai constructor
        // ---------------------------------------------------------------------
        // `new Kucing(...)` lebih dulu menjalankan Hewan(<init>), lalu
        // Kucing(<init>). Urutannya terlihat dari pesan di constructor.
        System.out.println("\n=== 2. super & rantai constructor ===");
        System.out.println("  Membuat Anjing(\"Bimo\", 3):");
        Anjing anjing = new Anjing("Bimo", 3);
        System.out.println("  -> " + anjing);
        System.out.println("  super(...) harus menjadi baris pertama di constructor.");

        // ---------------------------------------------------------------------
        // 3. @Override
        // ---------------------------------------------------------------------
        // Anotasi @Override meminta compiler memeriksa bahwa method benar-benar
        // mengganti method induk. Salah tanda tangan = error, bukan bug diam.
        System.out.println("\n=== 3. @Override ===");
        System.out.println("  Dipanggil lewat referensi Hewan:");
        Hewan[] daftar = { hewan, kucing, anjing };
        for (Hewan h : daftar) {
            System.out.print("    ");
            h.suara();
        }

        // ---------------------------------------------------------------------
        // 4. protected vs private
        // ---------------------------------------------------------------------
        // `private` hanya bisa diakses di class itu sendiri (subclass harus
        // lewat getter). `protected` masih bisa diakses langsung di subclass.
        System.out.println("\n=== 4. protected vs private ===");
        kucing.infoAkses();

        // ---------------------------------------------------------------------
        // 5. Object.toString dan instanceof sekilas
        // ---------------------------------------------------------------------
        // Semua class mewarisi Object, termasuk toString(). Kita override supaya
        // output rapi. `instanceof` menguji apakah objek bertipe tertentu.
        System.out.println("\n=== 5. Object.toString & instanceof ===");
        System.out.println("  toString Kucing : " + kucing.toString());
        System.out.println("  toString Object : "
                + new Object().toString().replaceAll("@[0-9a-f]+", "@<hash>"));
        System.out.println("  kucing instanceof Hewan  : " + (kucing instanceof Hewan));
        System.out.println("  kucing instanceof Kucing : " + (kucing instanceof Kucing));
        Hewan referensi = kucing;
        System.out.println("  kucing instanceof Anjing : "
                + (referensi instanceof Anjing));

        // ---------------------------------------------------------------------
        // 6. Single inheritance
        // ---------------------------------------------------------------------
        // Satu class hanya boleh `extends` satu class. Rantai induknya bisa
        // ditelusuri lewat getClass().getSuperclass().
        System.out.println("\n=== 6. Single inheritance ===");
        System.out.println("  superclass Kucing = "
                + kucing.getClass().getSuperclass().getSimpleName());
        System.out.println("  superclass Hewan  = "
                + hewan.getClass().getSuperclass().getSimpleName());
        System.out.println("  Tidak boleh: class X extends Hewan, Kucing { }");
        System.out.println("  (Java tidak mendukung multiple inheritance class).");
    }
}

// Superclass: field private + field protected + method yang bisa dioverride.
class Hewan {
    private final String nama;
    protected int umur;

    Hewan(String nama, int umur) {
        this.nama = nama;
        this.umur = umur;
        System.out.println("    Hewan.<init> untuk " + nama);
    }

    void suara() {
        System.out.println(nama + " mengeluarkan suara generik.");
    }

    String getNama() {
        return nama;
    }

    @Override
    public String toString() {
        return "Hewan{nama='" + nama + "', umur=" + umur + "}";
    }
}

class Kucing extends Hewan {
    private final String warna;

    Kucing(String nama, int umur, String warna) {
        super(nama, umur); // wajib: pernyataan pertama di constructor
        this.warna = warna;
        System.out.println("    Kucing.<init> untuk " + getNama());
    }

    @Override
    void suara() {
        System.out.println(getNama() + " (kucing " + warna + ") meong.");
    }

    void infoAkses() {
        System.out.println("  umur (protected) -> diakses langsung : " + umur);
        System.out.println("  nama (private)   -> lewat getNama()  : " + getNama());
        System.out.println("  akses langsung ke 'nama' di sini akan error.");
    }

    @Override
    public String toString() {
        return "Kucing{nama='" + getNama() + "', umur=" + umur
                + ", warna='" + warna + "'}";
    }
}

class Anjing extends Hewan {
    Anjing(String nama, int umur) {
        super(nama, umur);
        System.out.println("    Anjing.<init> untuk " + getNama());
    }

    @Override
    void suara() {
        System.out.println(getNama() + " (anjing) guk-guk.");
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat class `Burung extends Hewan` dengan constructor yang
//               memanggil `super(...)` dan override method `suara()`.
// 2. [Mudah]    Coba hapus anotasi @Override pada `suara()` di Burung, lalu
//               ubah ejaan method-nya. Amati beda pesan compiler.
// 3. [Sedang]   Tambahkan field `private String habitat` pada Hewan dan sediakan
//               getter. Akseslah dari subclass tanpa `protected`.
// 4. [Sedang]   Buat rantai tiga level: Hewan -> Kucing -> KucingPersia, lalu
//               cetak rantai superclass-nya dengan `getSuperclass()`.
// 5. [Tantangan] Buat method `suaraSemua(Hewan[] daftar)` yang memanggil
//               `suara()` untuk tiap elemen, lalu buktikan hasilnya berbeda
//               untuk Kucing dan Anjing tanpa mengecek tipe secara manual.
// =============================================================================
