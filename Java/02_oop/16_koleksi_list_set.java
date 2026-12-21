/*
 * =============================================================================
 * MATERI 16 - KOLEKSI: LIST DAN SET
 * =============================================================================
 *
 * PRASYARAT : materi 08 (array), 11 (objek)
 * ESTIMASI  : 50 menit
 * FILE      : 02_oop/16_koleksi_list_set.java
 *
 * PETA BAGIAN:
 *   1. List vs Set
 *   2. ArrayList dan LinkedList
 *   3. HashSet, LinkedHashSet, TreeSet
 *   4. Iterator dan for-each
 *   5. Menghapus saat iterasi
 *   6. Sorting sebelum dicetak
 *   +  Latihan
 *
 * CARA MENJALANKAN (dari folder Java/):
 *   javac -encoding UTF-8 -d out 02_oop/16_koleksi_list_set.java
 *   java -cp out KoleksiListSet
 *
 * CATATAN:
 *   `List` menyimpan urutan dan mengizinkan duplikat. `Set` membuang duplikat.
 *   HashSet tidak menjaga urutan, LinkedHashSet menjaga urutan sisipan,
 *   TreeSet menyimpan urutan terurut. Karena HashSet tidak deterministik,
 *   isinya diurutkan dulu sebelum dicetak. Menghapus elemen dari List di dalam
 *   for-each memicu ConcurrentModificationException; pakai Iterator.remove().
 * =============================================================================
 */

import java.util.*;

class KoleksiListSet {
    public static void main(String[] args) {
        // ---------------------------------------------------------------------
        // 1. List vs Set
        // ---------------------------------------------------------------------
        // List = urutan penting, duplikat boleh. Set = tiap nilai unik.
        System.out.println("=== 1. List vs Set ===");
        List<String> daftar = new ArrayList<>();
        daftar.add("Apel");
        daftar.add("Apel");
        daftar.add("Beras");
        Set<String> unik = new HashSet<>();
        unik.add("Apel");
        unik.add("Apel");
        unik.add("Beras");
        System.out.println("  List : " + daftar + " (3 elemen, duplikat tetap ada)");
        System.out.println("  Set  : " + urutkan(unik) + " (2 elemen, duplikat dibuang)");

        // ---------------------------------------------------------------------
        // 2. ArrayList dan LinkedList
        // ---------------------------------------------------------------------
        // ArrayList = array dinamis, cepat akses indeks acak.
        // LinkedList = rantai node, cepat sisip/hapus di ujung & awal.
        System.out.println("\n=== 2. ArrayList & LinkedList ===");
        List<String> arr = new ArrayList<>(List.of("b", "c"));
        List<String> link = new LinkedList<>(List.of("b", "c"));
        arr.add(1, "x");
        link.addFirst("a");
        link.addLast("d");
        System.out.println("  ArrayList  : " + arr + "  (add di indeks)");
        System.out.println("  LinkedList : " + link + "  (addFirst/addLast)");
        System.out.println("  arr.get(1) = " + arr.get(1)
                + "  <- akses acak cepat di ArrayList");

        // ---------------------------------------------------------------------
        // 3. HashSet, LinkedHashSet, TreeSet
        // ---------------------------------------------------------------------
        System.out.println("\n=== 3. HashSet vs LinkedHashSet vs TreeSet ===");
        Set<String> hs = new HashSet<>(List.of("susu", "apel", "roti"));
        Set<String> lhs = new LinkedHashSet<>(List.of("susu", "apel", "roti"));
        Set<String> ts = new TreeSet<>(List.of("susu", "apel", "roti"));
        System.out.println("  HashSet       : " + urutkan(hs) + "  (diurutkan dulu)");
        System.out.println("  LinkedHashSet : " + lhs + "  (urutan sisipan)");
        System.out.println("  TreeSet       : " + ts + "  (urutan abjad)");

        // ---------------------------------------------------------------------
        // 4. Iterator dan for-each
        // ---------------------------------------------------------------------
        // for-each adalah penulisan ringkas dari Iterator untuk membaca.
        // Iterator memberi kontrol lebih (misalnya remove()).
        System.out.println("\n=== 4. Iterator & for-each ===");
        System.out.print("  Iterator : ");
        Iterator<String> it = lhs.iterator();
        while (it.hasNext()) {
            System.out.print(it.next() + " ");
        }
        System.out.println();
        System.out.print("  for-each : ");
        for (String s : lhs) {
            System.out.print(s + " ");
        }
        System.out.println();

        // ---------------------------------------------------------------------
        // 5. Menghapus saat iterasi
        // ---------------------------------------------------------------------
        // Cara aman: Iterator.remove(). Cara lain: kumpulkan dulu lalu removeAll.
        // `list.remove(...)` di dalam for-each -> ConcurrentModificationException.
        System.out.println("\n=== 5. Remove saat iterasi ===");
        List<String> a = new ArrayList<>(List.of("satu", "dua", "tiga", "empat"));
        Iterator<String> it2 = a.iterator();
        while (it2.hasNext()) {
            if (it2.next().equals("dua")) {
                it2.remove();
            }
        }
        System.out.println("  Iterator.remove()  : " + a);

        List<String> b = new ArrayList<>(List.of("satu", "dua", "tiga", "empat"));
        List<String> hapus = new ArrayList<>();
        for (String s : b) {
            if (s.equals("tiga")) {
                hapus.add(s);
            }
        }
        b.removeAll(hapus);
        System.out.println("  kumpulkan + removeAll: " + b);
        System.out.println("  dilarang: for (String s : b) b.remove(s);");

        // ---------------------------------------------------------------------
        // 6. Sorting sebelum dicetak
        // ---------------------------------------------------------------------
        // Urutkan dulu supaya output deterministik dan mudah dibaca.
        System.out.println("\n=== 6. Sorting sebelum cetak ===");
        List<String> acak = new ArrayList<>(List.of("zebra", "apel", "mangga"));
        System.out.println("  sebelum : " + acak);
        Collections.sort(acak);
        System.out.println("  sesudah : " + acak);
        List<String> terbalik = new ArrayList<>(acak);
        Collections.reverse(terbalik);
        System.out.println("  reverse : " + terbalik);
    }

    // Membuat salinan terurut supaya HashSet bisa dicetak stabil.
    static List<String> urutkan(Collection<String> sumber) {
        List<String> hasil = new ArrayList<>(sumber);
        Collections.sort(hasil);
        return hasil;
    }
}

// =============================================================================
// LATIHAN
// =============================================================================
// 1. [Mudah]    Buat `List<String>` berisi tiga buah, tambahkan duplikat, lalu
//               cetak jumlah elemennya.
// 2. [Mudah]    Buat `Set<String>` dari data yang sama dan bandingkan jumlahnya.
// 3. [Sedang]   Isi `LinkedHashSet` dan `TreeSet` dengan data identik, lalu
//               jelaskan beda urutan cetak keduanya.
// 4. [Sedang]   Hapus semua elemen yang mengandung huruf "a" dari sebuah List
//               memakai `Iterator.remove()`.
// 5. [Tantangan] Buat method `terurut(Set<String>)` yang mengembalikan List
//               terurut, lalu gunakan untuk mencetak isi `HashSet` secara stabil.
// =============================================================================
