/*
 * =============================================================================
 * MATERI 11 - KELAS DAN OBJEK
 * =============================================================================
 *
 * PRASYARAT : materi 01-10 (variabel, method, String)
 * ESTIMASI  : 45 menit
 * FILE      : 02_oop/11_kelas_objek.java
 *
 * PETA BAGIAN:
 *   1. Class vs objek
 *   2. Field dan enkapsulasi
 *   3. Constructor dan overload
 *   4. Keyword this
 *   5. Getter, setter, dan validasi
 *   6. Method toString
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 02_oop/11_kelas_objek.java
 *   java -cp out KelasObjek
 *
 * CATATAN:
 *   `class` adalah cetak biru (template), sedangkan `objek` adalah hasil
 *   cetakan nyata di memori. Dua objek dari class yang sama punya data sendiri.
 *   Field sebaiknya `private` lalu diakses lewat getter/setter, supaya class
 *   bisa menjaga data tetap valid (enkapsulasi). Karena nama file diawali angka,
 *   class utama TIDAK boleh `public`; cukup `class KelasObjek` dengan `main`
 *   yang tetap `public static`.
 * =============================================================================
 */

class KelasObjek {
    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. Class vs objek
        // ---------------------------------------------------------------------
        // Class = cetak biru; objek = instance hasil `new`.
        // Tiap `new` membuat objek baru dengan field-nya sendiri.
        System.out.println("=== 1. Class vs objek ===");
        Produk p1 = new Produk("Apel");
        Produk p2 = new Produk("Apel");
        System.out.println("p1 : " + p1);
        System.out.println("p2 : " + p2);
        System.out.println("p1 == p2 (objek sama?)      : " + (p1 == p2));
        System.out.println("nama p1 == nama p2 (data?) : "
                + p1.getNama().equals(p2.getNama()));

        // ---------------------------------------------------------------------
        // 2. Field dan enkapsulasi
        // ---------------------------------------------------------------------
        // Field `nama`, `harga`, `stok` diberi `private`: tidak bisa diakses
        // langsung dari luar class. Satu-satunya jalan adalah getter/setter.
        System.out.println("\n=== 2. Field & enkapsulasi ===");
        System.out.println("Field private tidak bisa ditulis: p1.harga = -1;");
        System.out.println("Akses aman lewat getter -> nama=" + p1.getNama()
                + ", harga=" + p1.getHarga() + ", stok=" + p1.getStok());

        // ---------------------------------------------------------------------
        // 3. Constructor dan overload
        // ---------------------------------------------------------------------
        // Constructor dipanggil otomatis saat `new`. Namanya sama dengan class,
        // tanpa return type. Bisa di-overload (beberapa versi dengan parameter
        // berbeda), dipilih berdasarkan argumen yang diberikan.
        System.out.println("\n=== 3. Constructor & overload ===");
        System.out.println("  new Produk()                       -> " + new Produk());
        System.out.println("  new Produk(\"Roti\")                 -> " + new Produk("Roti"));
        System.out.println("  new Produk(\"Susu\", 12000, 5)       -> "
                + new Produk("Susu", 12000, 5));

        // ---------------------------------------------------------------------
        // 4. Keyword this
        // ---------------------------------------------------------------------
        // `this` = referensi ke objek saat ini. Dipakai untuk membedakan field
        // dari parameter yang namanya sama (this.nama = nama), dan untuk
        // memanggil constructor lain di class yang sama (this(...)).
        System.out.println("\n=== 4. Keyword this ===");
        Produk c = new Produk("Teh", 5000, 10);
        Produk hasil = c.ubahHarga(4500);
        System.out.println("  c.ubahHarga(4500) -> " + c);
        System.out.println("  hasil == c ? " + (hasil == c)
                + " (method mengembalikan objek yang sama)");

        // ---------------------------------------------------------------------
        // 5. Getter, setter, dan validasi
        // ---------------------------------------------------------------------
        // Setter bukan sekadar "menimpa" field. Di sinilah data dijaga agar
        // tetap masuk akal: harga tidak boleh negatif, stok tidak boleh minus.
        System.out.println("\n=== 5. Getter/setter & validasi ===");
        p1.setHarga(3000);
        System.out.println("  harga setelah setHarga(3000) : " + p1.getHarga());
        p1.setHarga(-99);
        System.out.println("  harga setelah setHarga(-99)  : " + p1.getHarga());
        p1.setStok(-7);
        System.out.println("  stok  setelah setStok(-7)    : " + p1.getStok());
        p1.setNama("   ");
        System.out.println("  nama  setelah setNama(blank): " + p1.getNama());

        // ---------------------------------------------------------------------
        // 6. Method toString
        // ---------------------------------------------------------------------
        // `toString()` dari Object bawaan kurang informatif. Kita override
        // supaya objek bisa dicetak dengan rapi. System.out.println(objek)
        // otomatis memanggil objek.toString().
        System.out.println("\n=== 6. Method toString ===");
        System.out.println("  println(p1)      -> " + p1);
        System.out.println("  p1.toString()    -> " + p1.toString());
        System.out.println("  default Object   -> "
                + new Object().toString().replaceAll("@[0-9a-f]+", "@<hash>"));
    }
}

// Class pembantu (helper): bukan public, boleh satu file dengan class utama.
class Produk {
    private String nama;
    private double harga;
    private int stok;

    // Constructor utama memanggil setter agar validasi tetap berlaku.
    Produk() {
        this("Tanpa Nama", 0.0, 0);
    }

    Produk(String nama) {
        this(nama, 0.0, 0);
    }

    Produk(String nama, double harga, int stok) {
        setNama(nama);
        setHarga(harga);
        setStok(stok);
    }

    void setNama(String nama) {
        if (nama == null || nama.isBlank()) {
            this.nama = "Tanpa Nama";
        } else {
            this.nama = nama;
        }
    }

    void setHarga(double harga) {
        if (harga < 0) {
            System.out.println("    [validasi] harga negatif ditolak, diset 0");
            this.harga = 0;
        } else {
            this.harga = harga;
        }
    }

    void setStok(int stok) {
        this.stok = Math.max(0, stok);
    }

    String getNama() {
        return nama;
    }

    double getHarga() {
        return harga;
    }

    int getStok() {
        return stok;
    }

    // `this` dipakai dua kali: mengubah field objek ini, lalu mengembalikannya.
    Produk ubahHarga(double hargaBaru) {
        setHarga(hargaBaru);
        return this;
    }

    @Override
    public String toString() {
        return "Produk{nama='" + nama + "', harga=" + harga + ", stok=" + stok + "}";
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat class `Buku` dengan field private `judul` dan `penulis`,
//               constructor dua parameter, getter, lalu cetak satu objek.
// 2. [Mudah]    Tambahkan constructor tanpa parameter pada `Buku` yang memanggil
//               constructor lain memakai `this(...)`.
// 3. [Sedang]   Tambahkan setter `setTahun(int)` pada `Buku` yang menolak tahun
//               sebelum 1450 (cetak pesan validasi), lalu uji di `main`.
// 4. [Sedang]   Override `toString()` di `Buku` supaya menampilkan semua field,
//               lalu bandingkan dengan `new Object().toString()`.
// 5. [Tantangan] Buat class `Keranjang` yang menyimpan `List<Produk>` dan method
//               `tambah(Produk)` yang mengembalikan `this` (method chaining),
//               kemudian rantai 3 kali `tambah` dalam satu baris di `main`.
// =============================================================================
