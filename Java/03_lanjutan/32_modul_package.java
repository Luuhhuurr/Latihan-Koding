/*
 * =============================================================================
 * MATERI 32 - PACKAGE, IMPORT, DAN MODUL
 * =============================================================================
 *
 * PRASYARAT : materi 02 (javac, classpath, jar), materi 11 (class & objek)
 * ESTIMASI  : 45 menit
 * FILE      : 03_lanjutan/32_modul_package.java
 *
 * PETA BAGIAN:
 *   1. package & import (kenapa file ini tetap default package)
 *   2. Empat access modifier
 *   3. Nested static class
 *   4. Inner class (non-static)
 *   5. static import sekilas
 *   6. Struktur folder Maven/Gradle dan perintah jar
 *   7. Demo class pembantu dalam satu file
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 03_lanjutan/32_modul_package.java
 *   java -cp out ModulPackage
 *
 * CATATAN:
 *   File ini sengaja TIDAK memakai deklarasi `package` supaya tetap mandiri:
 *   ia berada di "default package". Jika diberi `package com.contoh;`, file
 *   harus disimpan di folder com/contoh/ dan dijalankan dengan nama lengkap
 *   `com.contoh.ModulPackage`. Ingat pula: class nested static dibuat tanpa
 *   objek outer, sedangkan inner class memerlukan objek outer.
 * =============================================================================
 */

import static java.lang.Math.max;

class ModulPackage {
    // Class nested static: tidak menyimpan referensi ke objek ModulPackage,
    // jadi bisa dibuat langsung dengan `new ModulPackage.PenolongStatis(...)`.
    static class PenolongStatis {
        private final String nama;

        PenolongStatis(String nama) {
            this.nama = nama;
        }

        String sapaan() {
            return "Halo, " + nama + " (nested static)";
        }
    }

    // Inner class (non-static): melekat pada objek outer dan bisa mengakses
    // field/method outer. Cara buatnya: `outer.new PenolongDalam(...)`.
    class PenolongDalam {
        private final String nama;

        PenolongDalam(String nama) {
            this.nama = nama;
        }

        String sapaan() {
            return "Halo, " + nama + " (inner class)";
        }
    }

    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. package & import
        // ---------------------------------------------------------------------
        // `package` menamai ruang (namespace) class; `import` memendekkan nama
        // class dari package lain. Contoh: import java.util.List; lalu menulis
        // List, bukan java.util.List. java.lang di-import otomatis.
        // Karena file diawali angka dan ingin mandiri, kita tidak menulis
        // `package ...;` di sini (default package).
        System.out.println("=== 1. package & import ===");
        System.out.println("  package com.contoh; -> class com.contoh.App");
        System.out.println("  import java.util.List; -> cukup tulis List");
        System.out.println("  java.lang.* di-import otomatis (String, Math, System)");
        System.out.println("  file ini: default package, bisa dijalankan langsung");

        // ---------------------------------------------------------------------
        // 2. Empat access modifier
        // ---------------------------------------------------------------------
        // public    : bisa diakses dari package mana pun.
        // protected : package yang sama + subclass (walau di package lain).
        // (tanpa modifier / package-private): hanya package yang sama.
        // private   : hanya di dalam class itu sendiri.
        System.out.println("\n=== 2. Empat access modifier ===");
        PembantuAkses a = new PembantuAkses();
        System.out.println("  public          : " + a.publik);
        System.out.println("  protected       : " + a.proteksi);
        System.out.println("  package-private : " + a.paket);
        System.out.println("  private lewat method: " + a.bacaPrivat());
        System.out.println("  private tidak bisa ditulis a.privat dari luar class");

        // ---------------------------------------------------------------------
        // 3. Nested static class
        // ---------------------------------------------------------------------
        // `static` pada nested class berarti tidak bergantung pada objek outer.
        // Cocok untuk helper murni. Masih bisa memakai private field-nya sendiri.
        System.out.println("\n=== 3. Nested static class ===");
        PenolongStatis ps = new PenolongStatis("Budi");
        System.out.println("  " + ps.sapaan());
        System.out.println("  dibuat tanpa objek ModulPackage");

        // ---------------------------------------------------------------------
        // 4. Inner class (non-static)
        // ---------------------------------------------------------------------
        // Inner class menyimpan referensi ke objek outer. Kita harus membuat
        // objek ModulPackage dulu, lalu `outer.new ...`. Beda dengan static:
        // inner bisa memanggil method/field milik outer secara langsung.
        System.out.println("\n=== 4. Inner class ===");
        ModulPackage outer = new ModulPackage();
        PenolongDalam pd = outer.new PenolongDalam("Sari");
        System.out.println("  " + pd.sapaan());
        System.out.println("  dibuat lewat objek outer: outer.new PenolongDalam(...)");

        // ---------------------------------------------------------------------
        // 5. static import sekilas
        // ---------------------------------------------------------------------
        // `import static java.lang.Math.max;` membuat method static max() bisa
        // dipanggil tanpa awalan Math. Praktis, tapi pakai secukupnya supaya
        // pembaca tetap tahu asal method-nya.
        System.out.println("\n=== 5. static import ===");
        System.out.println("  import static java.lang.Math.max;");
        System.out.println("  max(7, 3) = " + max(7, 3));
        System.out.println("  juga ada: import static java.util.Collections.emptyList;");

        // ---------------------------------------------------------------------
        // 6. Struktur folder & jar
        // ---------------------------------------------------------------------
        // Maven dan Gradle memakai konvensi src/main/java untuk kode utama dan
        // src/test/java untuk test. Nama package HARUS cocok dengan folder.
        // Perintah di bawah mengemas semua .class di out menjadi app.jar.
        System.out.println("\n=== 6. Struktur folder & jar ===");
        System.out.println("  src/main/java/com/contoh/App.java  (package com.contoh;)");
        System.out.println("  src/test/java/...                  (kode test)");
        System.out.println("  javac -encoding UTF-8 -d out src/main/java/com/contoh/App.java");
        System.out.println("  jar --create --file app.jar -C out .");
        System.out.println("  java -cp app.jar com.contoh.App");
        System.out.println("  modul besar bisa punya module-info.java (Java 9+)");

        // ---------------------------------------------------------------------
        // 7. Demo class pembantu dalam satu file
        // ---------------------------------------------------------------------
        // Satu file .java boleh memuat beberapa class non-public. Cukup satu
        // yang memuat main; yang lain dipakai sebagai pembantu. Nama file tidak
        // harus sama dengan class pembantu karena tidak ada modifier public.
        System.out.println("\n=== 7. Class pembantu satu file ===");
        System.out.println("  Utilitas.kaliDua(21) = " + Utilitas.kaliDua(21));
        System.out.println("  PembantuAkses & Utilitas: class non-public di file yang sama");
    }
}

// Class pembantu non-public di file yang sama (boleh lebih dari satu).
class PembantuAkses {
    public String publik = "publik";
    protected String proteksi = "terproteksi";
    String paket = "package-private";
    private String privat = "privat";

    // Satu-satunya jalan mengakses `privat` dari luar class.
    public String bacaPrivat() {
        return privat;
    }
}

class Utilitas {
    static int kaliDua(int nilai) {
        return nilai * 2;
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Tambahkan field public ke class Utilitas lalu baca dari main.
// 2. [Mudah]    Coba akses a.privat langsung dari main, kompilasi, lalu baca
//               pesan error javac. Kembalikan kodenya seperti semula.
// 3. [Sedang]   Buat nested static class bernama Konversi dengan method
//               statis yang mengubah String jadi int memakai Integer.parseInt.
// 4. [Sedang]   Buat inner class yang menyimpan referensi ke field dari objek
//               outer, lalu tunjukkan hasilnya di main.
// 5. [Tantangan] Pindahkan kode ini ke package `latihan.modul` (folder yang
//               sesuai), kompilasi dengan -d out, buat app.jar, lalu jalankan
//               dengan `java -cp app.jar latihan.modul.ModulPackage`.
// =============================================================================
