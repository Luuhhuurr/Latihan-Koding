/*
 * =============================================================================
 * MATERI 14 - POLIMORFISME
 * =============================================================================
 *
 * PRASYARAT : materi 12-13 (pewarisan, override, interface)
 * ESTIMASI  : 50 menit
 * FILE      : 02_oop/14_polimorfisme.java
 *
 * PETA BAGIAN:
 *   1. Upcasting
 *   2. Dynamic dispatch (virtual method call)
 *   3. Override vs overload
 *   4. instanceof + pattern matching
 *   5. Array bertipe supertype
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 02_oop/14_polimorfisme.java
 *   java -cp out Polimorfisme
 *
 * CATATAN:
 *   Upcasting menyimpan objek subclass ke dalam referensi supertype. Method
 *   yang dioverride tetap dipilih berdasarkan OBJEK saat runtime (dynamic
 *   dispatch), bukan berdasarkan tipe referensinya. Sebaliknya, overload
 *   dipilih saat COMPILE dari tipe referensi. Sejak Java 16, `instanceof T t`
 *   bisa sekaligus mengecek tipe dan membuat variabel bertipe T.
 * =============================================================================
 */

class Polimorfisme {
    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. Upcasting
        // ---------------------------------------------------------------------
        // Objek subclass disimpan di referensi supertype. Aman & otomatis,
        // tapi yang bisa dipanggil hanya method yang ada di supertype.
        System.out.println("=== 1. Upcasting ===");
        PoliBentuk b = new PoliLingkaran(3);
        System.out.println("  PoliBentuk b = new PoliLingkaran(3)");
        System.out.println("  b.nama() -> " + b.nama());
        System.out.println("  b.getJari() -> error compile: method itu hanya ada di subclass");

        // ---------------------------------------------------------------------
        // 2. Dynamic dispatch (virtual method call)
        // ---------------------------------------------------------------------
        // Walau dipanggil lewat referensi PoliBentuk, `gambar()` yang jalan
        // adalah versi milik objek aslinya. Inilah inti polimorfisme.
        System.out.println("\n=== 2. Dynamic dispatch ===");
        PoliBentuk[] bentuk = {
            new PoliBentuk(),
            new PoliLingkaran(2),
            new PoliKotak(3)
        };
        for (PoliBentuk item : bentuk) {
            System.out.print("  referensi PoliBentuk -> ");
            item.gambar();
        }

        // ---------------------------------------------------------------------
        // 3. Override vs overload
        // ---------------------------------------------------------------------
        // Override: sama tanda tangan, dipilih saat runtime (berdasarkan objek).
        // Overload: beda parameter, dipilih saat compile (berdasarkan referensi).
        System.out.println("\n=== 3. Override vs overload ===");
        PoliBentuk pembantu = new PoliBentuk();
        PoliLingkaran l = new PoliLingkaran(5);
        PoliBentuk refKeLingkaran = l;
        System.out.print("  ");
        pembantu.cetak(l);
        System.out.print("  ");
        pembantu.cetak(refKeLingkaran);
        System.out.println("  -> argumen bertipe PoliLingkaran memilih cetak(PoliLingkaran)");
        System.out.println("     argumen bertipe PoliBentuk memilih cetak(PoliBentuk)");
        System.out.print("  ");
        refKeLingkaran.gambar();
        System.out.println("     -> tapi gambar() tetap versi Lingkaran (override menang).");

        // ---------------------------------------------------------------------
        // 4. instanceof + pattern matching
        // ---------------------------------------------------------------------
        // `if (x instanceof T t)` langsung membuat variabel `t` bertipe T yang
        // hanya bisa dipakai di dalam blok if. Tidak perlu cast manual.
        System.out.println("\n=== 4. instanceof & pattern matching ===");
        periksa(new PoliLingkaran(7));
        periksa(new PoliKotak(4));
        periksa(new PoliBentuk());

        // ---------------------------------------------------------------------
        // 5. Array bertipe supertype
        // ---------------------------------------------------------------------
        // Satu array bisa menampung campuran subclass, selama semuanya
        // "adalah" PoliBentuk. Ini polimorfisme dalam bentuk paling nyata.
        System.out.println("\n=== 5. Array bertipe supertype ===");
        System.out.println("  isi array: " + daftarNama(bentuk));
        System.out.println("  semua elemen instanceof PoliBentuk: "
                + semuaBentuk(bentuk));
    }

    static void periksa(PoliBentuk x) {
        if (x instanceof PoliLingkaran lingkaran) {
            System.out.println("  " + x.nama() + " -> jari-jari = " + lingkaran.getJari());
        } else if (x instanceof PoliKotak kotak) {
            System.out.println("  " + x.nama() + " -> sisi = " + kotak.getSisi());
        } else {
            System.out.println("  " + x.nama() + " -> bentuk generik");
        }
    }

    static String daftarNama(PoliBentuk[] items) {
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < items.length; i++) {
            if (i > 0) {
                sb.append(", ");
            }
            sb.append(items[i].nama());
        }
        return sb.toString();
    }

    static boolean semuaBentuk(PoliBentuk[] items) {
        for (PoliBentuk item : items) {
            if (!(item instanceof PoliBentuk)) {
                return false;
            }
        }
        return true;
    }
}

class PoliBentuk {
    String nama() {
        return "Bentuk";
    }

    void gambar() {
        System.out.println("menggambar bentuk generik");
    }

    // Overload: dipilih berdasarkan tipe referensi saat kompilasi.
    void cetak(PoliBentuk b) {
        System.out.println("cetak(PoliBentuk) -> " + b.nama());
    }

    void cetak(PoliLingkaran l) {
        System.out.println("cetak(PoliLingkaran) -> " + l.nama());
    }
}

class PoliLingkaran extends PoliBentuk {
    private final double jari;

    PoliLingkaran(double jari) {
        this.jari = jari;
    }

    @Override
    String nama() {
        return "Lingkaran";
    }

    @Override
    void gambar() {
        System.out.println("menggambar lingkaran r=" + jari);
    }

    double getJari() {
        return jari;
    }
}

class PoliKotak extends PoliBentuk {
    private final double sisi;

    PoliKotak(double sisi) {
        this.sisi = sisi;
    }

    @Override
    String nama() {
        return "Kotak";
    }

    @Override
    void gambar() {
        System.out.println("menggambar kotak s=" + sisi);
    }

    double getSisi() {
        return sisi;
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat subclass `PoliSegitiga` dengan override `nama()` dan
//               `gambar()`, lalu simpan dalam referensi `PoliBentuk`.
// 2. [Mudah]    Tunjukkan beda `cetak(PoliBentuk)` dan `cetak(PoliLingkaran)`
//               dengan dua variabel bertipe referensi berbeda.
// 3. [Sedang]   Tambahkan `instanceof` + pattern matching untuk `PoliSegitiga`
//               di method `periksa`, lalu panggil dengan objek baru.
// 4. [Sedang]   Buat method `gambarSemua(PoliBentuk[] items)` dan buktikan
//               setiap objek menggambar versinya sendiri tanpa if/else tipe.
// 5. [Tantangan] Buat interface `BisaDicetak` dengan method `cetak()`, lalu
//               array `Object[]` berisi campuran PoliBentuk dan implementasi
//               interface tersebut. Cetak semuanya dengan pattern matching.
// =============================================================================
