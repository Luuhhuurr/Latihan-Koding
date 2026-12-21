/*
 * =============================================================================
 * MATERI 17 - MAP
 * =============================================================================
 *
 * PRASYARAT : materi 16 (koleksi List/Set)
 * ESTIMASI  : 45 menit
 * FILE      : 02_oop/17_map.java
 *
 * PETA BAGIAN:
 *   1. Konsep Map dan HashMap
 *   2. put, get, containsKey, remove
 *   3. getOrDefault dan computeIfAbsent
 *   4. entrySet
 *   5. LinkedHashMap & TreeMap (iterasi terurut)
 *   6. Map.of
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 02_oop/17_map.java
 *   java -cp out MapDemo
 *
 * CATATAN:
 *   Map memetakan kunci ke nilai (key -> value); kunci tidak boleh duplikat.
 *   HashMap tidak menjaga urutan, LinkedHashMap menjaga urutan sisipan,
 *   TreeMap menjaga kunci tetap terurut. Iterasi HashMap tidak deterministik,
 *   jadi isinya disalin ke TreeMap sebelum dicetak. `Map.of` menghasilkan map
 *   immutable: `put` padanya melempar UnsupportedOperationException.
 * =============================================================================
 */

import java.util.*;

class MapDemo {
    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. Konsep Map dan HashMap
        // ---------------------------------------------------------------------
        // Map menyimpan pasangan kunci-nilai. HashMap adalah implementasi
        // tercepat untuk akses berdasarkan kunci, tetapi urutannya bebas.
        System.out.println("=== 1. Konsep Map & HashMap ===");
        Map<String, Integer> harga = new HashMap<>();
        harga.put("Apel", 5000);
        harga.put("Beras", 12000);
        System.out.println("  HashMap (diurutkan dulu) : " + urutkan(harga));
        System.out.println("  ukuran = " + harga.size());

        // ---------------------------------------------------------------------
        // 2. put, get, containsKey, remove
        // ---------------------------------------------------------------------
        System.out.println("\n=== 2. put / get / containsKey / remove ===");
        System.out.println("  get(\"Apel\")       = " + harga.get("Apel"));
        System.out.println("  get(\"Durian\")     = " + harga.get("Durian") + " (null)");
        System.out.println("  containsKey(\"Beras\") = " + harga.containsKey("Beras"));
        System.out.println("  containsValue(5000)  = " + harga.containsValue(5000));
        harga.remove("Beras");
        System.out.println("  setelah remove(\"Beras\") : " + urutkan(harga));

        // ---------------------------------------------------------------------
        // 3. getOrDefault dan computeIfAbsent
        // ---------------------------------------------------------------------
        // getOrDefault memberi nilai cadangan bila kunci tidak ada.
        // computeIfAbsent mengisi nilai hanya saat kunci belum ada.
        System.out.println("\n=== 3. getOrDefault & computeIfAbsent ===");
        System.out.println("  getOrDefault(\"Durian\", 0) = "
                + harga.getOrDefault("Durian", 0));
        harga.computeIfAbsent("Durian",
                new java.util.function.Function<String, Integer>() {
                    @Override
                    public Integer apply(String kunci) {
                        System.out.println("    [computeIfAbsent] isi " + kunci + " = 8000");
                        return 8000;
                    }
                });
        System.out.println("  setelah computeIfAbsent : " + urutkan(harga));
        harga.computeIfAbsent("Durian",
                new java.util.function.Function<String, Integer>() {
                    @Override
                    public Integer apply(String kunci) {
                        System.out.println("    [computeIfAbsent] isi " + kunci + " = 9999");
                        return 9999;
                    }
                });
        System.out.println("  dipanggil lagi (sudah ada) : " + urutkan(harga));
        System.out.println("  Catatan: argumen fungsi bisa ditulis lambda di materi 20.");

        // ---------------------------------------------------------------------
        // 4. entrySet
        // ---------------------------------------------------------------------
        // entrySet() memberi pasangan kunci-nilai untuk diiterasi. Kita iterasi
        // salinan TreeMap agar urutannya stabil.
        System.out.println("\n=== 4. entrySet ===");
        for (Map.Entry<String, Integer> e : new TreeMap<>(harga).entrySet()) {
            System.out.println("  " + e.getKey() + " -> " + e.getValue());
        }

        // ---------------------------------------------------------------------
        // 5. LinkedHashMap & TreeMap
        // ---------------------------------------------------------------------
        System.out.println("\n=== 5. LinkedHashMap & TreeMap ===");
        Map<String, Integer> linked = new LinkedHashMap<>();
        linked.put("Zebra", 1);
        linked.put("Apel", 2);
        linked.put("Mangga", 3);
        System.out.println("  LinkedHashMap : " + linked + "  (urutan sisipan)");
        TreeMap<String, Integer> tree = new TreeMap<>(linked);
        System.out.println("  TreeMap       : " + tree + "  (urutan kunci)");
        System.out.println("  firstKey()    : " + tree.firstKey());
        System.out.println("  lastKey()     : " + tree.lastKey());

        // ---------------------------------------------------------------------
        // 6. Map.of
        // ---------------------------------------------------------------------
        // Map.of cocok untuk data tetap. Map ini tidak bisa diubah setelahnya.
        System.out.println("\n=== 6. Map.of ===");
        Map<String, Integer> tetap = Map.of("Apel", 5000, "Beras", 12000);
        System.out.println("  isi (terurut) : " + urutkan(tetap));
        try {
            tetap.put("Teh", 3000);
        } catch (UnsupportedOperationException e) {
            System.out.println("  tetap.put(...) -> " + e.getClass().getSimpleName());
        }
    }

    // Salinan TreeMap membuat cetakan HashMap menjadi deterministik.
    static String urutkan(Map<String, Integer> sumber) {
        return new TreeMap<>(sumber).toString();
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat HashMap<String,Integer> berisi tiga kota dan penduduknya,
//               lalu cetak salah satu nilai dengan `get`.
// 2. [Mudah]    Gunakan `getOrDefault` untuk kota yang tidak ada, dengan nilai
//               cadangan 0.
// 3. [Sedang]   Isi LinkedHashMap dan TreeMap dengan pasangan data sama, lalu
//               jelaskan mengapa urutan cetaknya berbeda.
// 4. [Sedang]   Iterasi `entrySet()` dari TreeMap dan cetak "kunci = nilai"
//               satu per baris.
// 5. [Tantangan] Buat method `hitungKata(String)` yang memakai `computeIfAbsent`
//               untuk menghitung frekuensi tiap kata, lalu kembalikan TreeMap
//               agar hasilnya terurut.
// =============================================================================
