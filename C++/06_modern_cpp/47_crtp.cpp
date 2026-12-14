// =============================================================================
// MATERI 47 - CRTP (Curiously Recurring Template Pattern)  *** MATERI INTI ***
// =============================================================================
//
// CRTP = "Curiously Recurring Template Pattern" (Pola Template yang Berulang
//        secara Menarik / Aneh).
//
//        Satu class JADI template, dan parameter template-nya adalah
//        TURUNAN DARI CLASS ITU SENDIRI:
//
//            template <typename Derived>
//            class Base { ... };
//
//            class Turunan : public Base<Turunan> { ... };
//
//        Karena itu namanya "curiously recurring" - template-nya berulang
//        (recursive) menunjuk ke turunannya sendiri.
//
// APA YANG DIDAPAT DARI CRTP?
//   -> POLYMORPHISM COMPILE-TIME (static dispatch / static polymorphism)
//      Base "berbicara" ke turunannya, tapi percakapan terjadi SAAT COMPILE,
//      bukan saat program berjalan.
//
// PERBEDAAN DENGAN "VIRTUAL":
//
//   virtual function : dispatch saat RUN-TIME    (butuh vtable + vptr)
//   CRTP             : dispatch saat COMPILE-TIME (panggilan langsung, inline)
//
// ILUSTRASI - bedanya cuma satu baris:
//
//   VIRTUAL :  void info() { std::cout << namaVirtual(); }  // namaVirtual()
//                                                       virtual
//   CRTP    :  void info() { std::cout << this->namaCrtp(); } // non-virtual,
//                                                      tapi compiler TAHU
//                                                      tipenya
//
// KAPAN CRTP PAS DIPAKAI?
//   - Behaviour yang dipanggil MILLIONS of times (hot path, game loop, server)
//   - Ingin objek tetap KECIL (tanpa vptr = hemat 8 byte per objek)
//   - Ingin return type ikut berubah mengikuti turunan (fluent API / covariance)
//   - Ingin menambah kemampuan pada class tanpa memirtualkan base-nya
//
// KAPAN JANGAN PAKAI CRTP?
//   - Butuh runtime polymorphism (menyimpan banyak tipe berbeda di 1 container)
//   - Base class harus bisa diinstansiate sendiri sebagai objek konkret
//   - Butuh "polymorphic delete" (delete lewat pointer ke base)
//
// =============================================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <type_traits>
#include <utility>
#include <unordered_map>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// BAGIAN 1 - MASALAH: BIAYA VIRTUAL FUNCTION
// =============================================================================
//
// APA YANG TERJADI SAAT ANDA MENYIMPAN "virtual" PADA SEBUAH METHOD?
//
//   1. Compiler membuat VTABLE (tabel pointer) untuk tiap kelas yang punya
//      virtual function.
//   2. Setiap OBJEK hasil instantiate dapat satu VPOINTER (vptr) - pointer
//      ke vtable miliknya sendiri.
//   3. Tiap objek jadi lebih besar (desktop 64-bit: +8 byte).
//   4. Saat method virtual dipanggil, compiler HANYA bisa meng-generate kode
//      "call through vptr", kira-kira begini:
//          mov  rax, [rbx]      ; ambil vptr dari objek
//          call [rax + 8]      ; panggil entri ke-N di vtable
//      Compiler TIDAK BOLEH meng-inline method virtual, karena dia tidak tahu
//      pasti fungsi mana yang akan dipanggil - padahal ini justru kode yang
//      paling performan / paling kritis (hot path).
//   5. Pointer chase: vptr -> vtable -> fungsi -> (pointer adjustment ke base)
//      -> data objek. Beberapa kali dereference di memory.
//   6. Virtual inheritance / multiple inheritance bikin layout makin rumit:
//      ada THUNK (fungsi pengalih) dan pointer adjustment tambahan.
//
// UKURAN OBJEK (asumsi pointer 8 byte):
//
//   class DogVirtual : virtual speak()  ->  sizeof = 8   (hanya vptr!)
//   class DogCrtp    : CRTP speak()      ->  sizeof = 1   (tidak ada vptr)
//
// CATATAN PENTING:
//   Overhead virtual TIDAK selalu terasa di program kecil. Tapi di:
//     - game loop yang dipanggil 60x per detik
//     - server yang handle ribuan request per detik
//     - container dengan ratusan ribu objek
//   overhead itu jadi nyata: cache miss, branch prediction meleset, alokasi
//   memori jadi lebih berat karena objek lebih besar.
//
// TUJUAN CRTP: menulis "polymorphism" TANPA vtable, TANPA vptr, TANPA pointer
// chase - dan tetap mendapatkan perilaku yang berbeda per turunan.
//
// =============================================================================

// --- Kelas dengan virtual (runtime dispatch) -------------------------------
class EfekVirtual {
public:
    virtual ~EfekVirtual() = default;
    virtual void terapkan() const { cout << "  [virtual] efek dasar\n"; }
    virtual string nama() const { return "dasar"; }
};

class KabutEfek : public EfekVirtual {
public:
    void terapkan() const override { cout << "  [virtual] efek kabut\n"; }
    string nama() const override { return "kabut"; }
};

// --- Kelas dengan CRTP (compile-time dispatch) -----------------------------
template <typename Derived>
class EfekCrtp {
public:
    void terapkan() const {
        cout << "  [crtp] efek dasar\n";
        // dipanggil langsung, TANPA vtable, bisa di-inline
        static_cast<const Derived*>(this)->efekTipe();
    }
    string nama() const {
        return static_cast<const Derived*>(this)->tipe();
    }
};

class KabutCrtp : public EfekCrtp<KabutCrtp> {
public:
    void efekTipe() const { cout << "  [crtp] efek kabut\n"; }
    string tipe() const { return "kabut"; }
};

// =============================================================================
// BAGIAN 2 - CRTP DASAR: "BASE CLASS YANG TAHU APA TIPE TURUNANNYA"
// =============================================================================
//
// POLA DASAR:
//
//     template <typename Derived>
//     class Base {
//     public:
//         void jalan() {
//             static_cast<Derived*>(this)->implementasi();
//         }
//     };
//
//     class Turunan : public Base<Turunan> { ... };
//
// KENAPA HARUS PAKAI static_cast?
//   - Di dalam Base, "this" bertipe Base*. Compiler TIDAK tahu objek aslinya
//     bertipe apa.
//   - static_cast<Derived*>(this) memberi compiler keyakinan: "di titik ini,
//     objek ini PASTI Turunan" -> panggilan jadi call LANGSUNG (bisa inline).
//   - static_cast (bukan reinterpret_cast) aman karena kita DIJAMIN objek ini
//     adalah turunan: base class itu sendiri yang memanggil lewat this.
//
// CONTOH NYATA: interface "Dokumen" -> PdfDokumen / TxtDokumen
//   Semua dokumen bisa "dicetak", tapi format keluaran tiap jenis berbeda.
//   Dengan virtual hasilnya sama, tapi butuh vtable. Dengan CRTP: sama tanpa
//   overhead runtime.
// =============================================================================

template <typename Derived>
class Dokumen {
public:
    explicit Dokumen(string judul) : judul_(move(judul)) {}

    // "method virtual"-nya versi CRTP - memanggil versi turunan
    void cetak() const {
        cout << "  judul  : " << judul_ << "\n";
        cout << "  tipe   : " << tipeDokumen() << "\n";
        cout << "  isi    : " << ringkasIsi() << "\n";
        cout << "  stat   : " << hitungKarakter() << " karakter\n";
    }

    string tipeDokumen() const {
        return static_cast<const Derived*>(this)->namaTipe();
    }
    string ringkasIsi() const {
        return static_cast<const Derived*>(this)->isiRingkas();
    }
    int hitungKarakter() const {
        return static_cast<const Derived*>(this)->jumlahKarakter();
    }

protected:
    string judul_;
};

class PdfDokumen : public Dokumen<PdfDokumen> {
public:
    using Dokumen<PdfDokumen>::Dokumen;
    string namaTipe() const { return "PDF"; }
    string isiRingkas() const { return "[binary-pdf] " + judul_ + ".pdf"; }
    int jumlahKarakter() const { return static_cast<int>(judul_.size()) * 3; }
};

class TxtDokumen : public Dokumen<TxtDokumen> {
public:
    using Dokumen<TxtDokumen>::Dokumen;
    string namaTipe() const { return "TXT"; }
    string isiRingkas() const { return isi_; }
    int jumlahKarakter() const { return static_cast<int>(isi_.size()); }
    void setIsi(string isi) { isi_ = move(isi); }

private:
    string isi_ = "teks polos";
};

// ---------------------------------------------------------------------------
// Fungsi template generic: bekerja untuk SEMUA turunan CRTP tanpa virtual.
// Fold expression (C++17+) memanggil cetak() untuk setiap argumen.
// ---------------------------------------------------------------------------
template <typename... Dok>
void cetakSemua(const Dok&... dok) {
    (dok.cetak(), ...);
}

// ---------------------------------------------------------------------------
// CONTOH 2: POLA BUILDER DENGAN CRTP (klasik! return type ikut berubah)
// ---------------------------------------------------------------------------
template <typename Derived>
class QueryBuilder {
public:
    Derived& where(const string& kondisi) {
        kondisi_ = kondisi;
        return static_cast<Derived&>(*this);
    }
    Derived& orderBy(const string& kolom) {
        urutan_ = kolom;
        return static_cast<Derived&>(*this);
    }
    string sql() const {
        return "SELECT * FROM " + static_cast<const Derived&>(*this).tabel()
             + " WHERE " + kondisi_ + " ORDER BY " + urutan_;
    }

protected:
    string kondisi_ = "1=1";
    string urutan_ = "id";
};

class SelectQuery : public QueryBuilder<SelectQuery> {
public:
    SelectQuery& from(const string& tabel) {
        tabel_ = tabel;
        return *this;
    }
    string tabel() const { return tabel_; }

private:
    string tabel_ = "tidak_ada_tabel";
};

// =============================================================================
// BAGIAN 3 - CRTP UNTUK RETURN-TYPE COVARIANCE (FLUENT API)
// =============================================================================
//
// MASALAH KLASIK DARI INHERITANCE BIASA:
//
//     class FormBase {
//     public:
//         FormBase& setJudul(const std::string& j) { ...; return *this; }
//     };
//     class FormLogin : public FormBase {
//     public:
//         FormLogin& setUser(const std::string& u) { ...; return *this; }
//     };
//
//     FormLogin f;
//     f.setJudul("Login").setUser("andi");   // ERROR!
//          ^^^^^^^^^^^^^^ mengembalikan FormBase&, dan FormBase tidak punya
//                              setUser(). Compiler berhenti.
//
// SOLUSI DENGAN CRTP:
//
//     template <typename Derived>
//     class FormCrtp {
//     public:
//         Derived& setJudul(const std::string& j) { ...; return thisDerived(); }
//     };
//
//     class FormLoginCrtp : public FormCrtp<FormLoginCrtp> { ... };
//
//     f.setJudul("Login").setUser("andi");   // AMAN! return = FormLoginCrtp&
//
// CATATAN PENTING:
//   - C++ TIDAK mendukung covariant return type untuk virtual function.
//     Yang bisa berubah hanya POINTER/REFERENCE ke class - dan itu tetap
//     butuh pointer adjustment. CRTP menyelesaikan masalahnya tanpa pointer.
//   - Dua cara menulis return type turunan di CRTP:
//         Derived& setJudul(...) { return static_cast<Derived&>(*this); }
//         auto   setJudul(...) { return static_cast<Derived&>(*this); }
//     Yang kedua (auto, C++14) otomatis ikut hasil dedeksi tipe.
//
// CONTOH: FormLoginCrtp (CRTP) vs FormLoginVirtual (virtual) - bandingkan.
// =============================================================================

// --- Versi VIRTUAL: return type terkunci ke base ----------------------------
class FormBase {
public:
    virtual ~FormBase() = default;
    FormBase& setJudul(const string& j) { judul_ = j; return *this; }
    const string& getJudul() const { return judul_; }

private:
    string judul_;
};

class FormLoginVirtual : public FormBase {
public:
    FormLoginVirtual& setUser(const string& u) { user_ = u; return *this; }
    const string& getUser() const { return user_; }

private:
    string user_;
};

// --- Versi CRTP: return type ikut turunan ----------------------------------
template <typename Derived>
class FormCrtp {
public:
    Derived& setJudul(const string& j) {
        judul_ = j;
        return static_cast<Derived&>(*this);
    }
    Derived& setWarna(const string& w) {
        warna_ = w;
        return static_cast<Derived&>(*this);
    }
    const string& getJudul() const { return judul_; }

protected:
    string judul_;
    string warna_;
};

class FormLoginCrtp : public FormCrtp<FormLoginCrtp> {
public:
    FormLoginCrtp& setUser(const string& u) {
        user_ = u;
        return *this;
    }
    const string& getUser() const { return user_; }
    const string& getWarna() const { return warna_; }

private:
    string user_;
};

// Bukti bahwa return type benar-benar ikut turunan:
using TipeSetJudul = decltype(declval<FormLoginCrtp&>().setJudul("x"));
static_assert(is_same_v<TipeSetJudul, FormLoginCrtp&>,
              "Harus mengembalikan FormLoginCrtp&, bukan FormCrtp&!");

// =============================================================================
// BAGIAN 4 - CRTP MIXIN: MENAMBAH KEMAMPUAN TANPA MENGUBAH BASE UTAMA
// =============================================================================
//
// MIXIN = class kecil yang satu-satunya tugasnya MENAMBAH satu kemampuan
//         pada class lain, lalu menghilang. Persis seperti campur adonan.
//
// SYARAT MIXIN BERBASIS CRTP:
//   1. Template dengan satu parameter (tipe yang akan di-"hosting").
//   2. Base class harus tau cara memanggil kemampuan turunan -> pakai CRTP
//      agar bisa static_cast ke tipe sebenarnya.
//
// CONTOH: LoggingMixin (mencatat log) + CountingMixin (menghitung operasi).
//
// KENAPA HOOK DI MIXIN DIBUAT VIRTUAL?
//   Hook (mis. setelahLog) dipanggil dari base lewat
//   static_cast<Derived*>(this)->setelahLog(...). Kalau hook itu virtual,
//   turunan boleh menimpanya dengan "override" seperti biasa - mekanismenya
//   familiar dan compiler bisa memeriksa kecocokan nama & signature.
//   Trade-offnya: sebuah class yang punya virtual function memiliki vptr,
//   jadi objek jadi +8 byte - sebagianxer Kehzanan CRTP (hemat memori)
//   hilang. Kalau ukuran objek REALLY penting, hook boleh NON-virtual:
//   pemanggilan tetap jalan karena static_cast menunjuk ke Derived secara
//   langsung, tapi turunan tidak boleh memakai kata kunci "override".
//
// PERINGATAN:
//   - Parameter template HARUS diisi dengan tipe AKHIR (mis. Mesin), bukan
//     dengan mixin lain. Kalau salah, hook tidak akan terpanggil.
//   - Hook sebaiknya dibuat PUBLIC, supaya base class bebas memanggilnya
//     lewat static_cast.
// =============================================================================

template <typename Derived>
class LoggingMixin {
public:
    void log(const string& pesan) {
        ++jumlah_;
        cout << "    [LOG] " << pesan << "\n";
        static_cast<Derived*>(this)->setelahLog(pesan);   // hook ke turunan
    }
    virtual void setelahLog(const string&) { /* default: diam */ }
    int jumlahLog() const { return jumlah_; }

private:
    int jumlah_ = 0;
};

template <typename Derived>
class CountingMixin {
public:
    void hitung() {
        ++jumlah_;
        cout << "    [HITUNG] operasi ke-" << jumlah_ << "\n";
        static_cast<Derived*>(this)->setelahHitung(jumlah_);  // hook
    }
    virtual void setelahHitung(int) { /* default: diam */ }
    int jumlahHitung() const { return jumlah_; }

private:
    int jumlah_ = 0;
};

// Dua mixin yang digabung - saling independen, urutannya tidak berpengaruh.
class Mesin : public LoggingMixin<Mesin>, public CountingMixin<Mesin> {
public:
    void jalankan() {
        log("mesin dinyalakan");
        hitung();
        log("mesin dimatikan");
    }
    void setelahLog(const string& pesan) override {
        cout << "    [MESIN] hook log   : " << pesan << "\n";
    }
    void setelahHitung(int ke) override {
        cout << "    [MESIN] hook hitung: ke-" << ke << "\n";
    }
};

// Hanya LoggingMixin - mixin ini tetap jalan sendiri tanpa CountingMixin.
class Jam : public LoggingMixin<Jam> {
public:
    void nyalakan() { log("jam nyalakan"); }
};

// ---------------------------------------------------------------------------
// RANTAI MIXIN REKURSIF
// Di sini mixin tidak berdiri sendiri, tapi MEMBUNGKUS mixin berikutnya.
// Setiap lapisan meneruskan panggilan ke lapisan di bawahnya.
//
//   class GudangData : public AuthMixin<CacheMixin<GudangData>>
//
//   GudangData
//      |
//   AuthMixin<CacheMixin<GudangData>>   <- lapisan luar (cek akses)
//      |
//   CacheMixin<GudangData>              <- lapisan dalam (cache hasil)
//      |
//   GudangData  (CRTP: balik lagi ke atas untuk data aslinya)
//
// CATATAN: AuthMixin MEWARISI CacheMixin lewat parameter template-nya.
// Inilah yang membuatnya "rekursif": parameter Next = lapisan berikutnya.
// ===========================================================================
template <typename Next>
class AuthMixin : public Next {
public:
    string ambil(const string& kunci) {
        cout << "    [AUTH ] cek izin akses '" << kunci << "'\n";
        return static_cast<Next*>(this)->ambilInternal(kunci);
    }
};

template <typename Base>
class CacheMixin {
public:
    string ambilInternal(const string& kunci) {
        auto it = cache_.find(kunci);
        if (it != cache_.end()) {
            cout << "    [CACHE] HIT  -> " << it->second << "\n";
            return it->second;
        }
        cout << "    [CACHE] MISS -> diambil dari sumber\n";
        string nilai = static_cast<Base*>(this)->ambilDariSumber(kunci);
        cache_.emplace(kunci, nilai);
        return nilai;
    }

private:
    unordered_map<string, string> cache_;
};

class GudangData : public AuthMixin<CacheMixin<GudangData>> {
public:
    string ambilDariSumber(const string& kunci) {
        cout << "    [DB   ] query: " << kunci << "\n";
        return "nilai-" + kunci;
    }
};

// =============================================================================
// BAGIAN 5 - CRTP vs VIRTUAL FUNCTION: TABEL PERBANDINGAN
// =============================================================================
//
//   Aspek                | Virtual Function      | CRTP
//   ---------------------+-----------------------+----------------------------
//   Waktu dispatch       | Run-time              | Compile-time
//   Mekanisme            | vtable + vptr         | static_cast + inline
//   Bisa di-inline?      | TIDAK                 | BISA
//   Ukuran objek         | +8 byte (vptr)        | +0 byte
//   Pointer chase        | YA (vptr->vtable)     | TIDAK
//   Polymorphic delete   | BISA (virtual dtor)   | TIDAK
//   Base bisa diinstans? | BISA (kecuali pure)  | TIDAK (harus ada Derived)
//   Simpan beda tipe di  | BISA (vector<Base*>)  | TIDAK (tipe-nya beda)
//   satu container       |                       |   -> pakai tuple/variant
//   Debug di IDE        | Mudah                 | Agak lebih susah
//   Error saat compile   | Samar (ditemukan saat | LANGSUNG (nama method
//                        | program jalan)        |   tidak ketemu = error)
//   Ukuran binary       | KECIL (1 implementasi| BESAR (tiap Derived = 1
//                       | per tipe)             |   salinan kode)
//
// KONSEKUENSI PENTING:
//
// 1. CRTP TIDAK BISA runtime-polymorphic.
//    Karena "tipe turunan" sudah dibekukan saat compile, tidak ada cara
//    menyimpan objek PdfDokumen dan TxtDokumen bersama di satu
//    std::vector<Dokumen*> seperti pada virtual.
//
// 2. BASE CLASS TIDAK BISA DIINSTANSIASI.
//    Base<Dokumen> butuh tipe turunan yang konkret. Tidak bisa menulis
//    "Dokumen d;" karena Dokumen itu template.
//
// 3. KODE MEMBESAR.
//    Setiap turunan yang beda -> compiler membuat salinan kode terpisah.
//    Kalau Derived-nya banyak, binary bisa membengkak. Virtual justru
//    memakai SATU salinan kode untuk semua turunan.
//
// 4. WAKTU KOMPILE LEBIH LAMBAT & ERROR LEBIH TAJAM.
//    Template harus di-instantiate untuk tiap tipe turunan. Tapi kalau ada
//    salah nama, compiler langsung memberi tahu (bagus!).
//
// 5. TIDAK ADA "DELETE POLYMORPHIC".
//    Dengan virtual, "delete basePtr" aman. Dengan CRTP, base tidak punya
//    destructor virtual, jadi destructor harus diurus manual atau pakai
//    pola shared_ptr.
//
// KAPAN PAKAI YANG MANA?
//   -> VIRTUAL : saat KARAKTER APLIKASI berubah saat program berjalan
//                (plugin, config-driven, heterogeneous collection)
//   -> CRTP    : saat tipe sudah DIPASTIKAN dari awal dan dipanggil banyak
//                sekali (hot path), atau butuh fluent API / mixin
// =============================================================================

// =============================================================================
// BAGIAN 6 - KASUS NYATA: SINGLETON, COUNTER, DAN STATIC vs DYNAMIC DISPATCH
// =============================================================================
//
// SINGLETON DENGAN CRTP
//   Sengaja dibuat "template" supaya SIAPAPANpun yang menurunkannya mendapat
//   instance() sendiri. Kalau tidak pakai CRTP, satu base singleton untuk
//   semua turunan akan bentrok (hanya boleh ada 1 instance per tipe).
//
//   static Derived objek;   -> objek dibuat SEKALI, pada panggilan pertama
//                              (di C++11+ inisialisasi ini juga thread-safe)
//
// COUNTER DENGAN CRTP
//   Hook onTambah() dipanggil tiap kali counter naik, supaya turunan bisa
//   bereaksi tanpa perlu tahu-menahu base-nya.
//
// STATIC DISPATCH vs DYNAMIC DISPATCH
//   static dispatch  : compiler tahu tipenya SEBELUM program jalan.
//                      -> inline, cepat, tidak ada vptr.
//   dynamic dispatch : compiler TIDAK tahu, baru ditentukan saat program jalan
//                      -> vtable, lebih lambat, tapi lebih fleksibel.
// =============================================================================

template <typename Derived>
class Singleton {
public:
    static Derived& instance() {
        static Derived objek;    // dibuat hanya sekali
        return objek;
    }

protected:
    Singleton() = default;
    Singleton(const Singleton&) = delete;             // tak boleh di-copy
    Singleton& operator=(const Singleton&) = delete;
};

class Konfigurasi : public Singleton<Konfigurasi> {
public:
    void setNamaServer(const string& n) { namaServer_ = n; }
    const string& namaServer() const { return namaServer_; }

private:
    string namaServer_ = "localhost";
};

template <typename Derived>
class Counter {
public:
    void tambah(int n = 1) {
        total_ += n;
        static_cast<Derived*>(this)->onTambah(total_);
    }
    int total() const { return total_; }
    void reset() { total_ = 0; }
    virtual void onTambah(int) { /* default: diam */ }

protected:
    int total_ = 0;
};

class Penghitung : public Counter<Penghitung> {
public:
    void onTambah(int baru) override {
        cout << "    [COUNTER] total sekarang = " << baru << "\n";
    }
};

// =============================================================================
// MAIN
// =============================================================================
int main() {
    // -------------------------------------------------------------------------
    // 1. BIAYA VIRTUAL FUNCTION - UKURAN OBJEK & KETAHUIAN JENIS
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Biaya virtual function (vtable + vptr) ===\n";
    KabutEfek objekVirtual;
    KabutCrtp objekCrtp;

    cout << "\nUkuran objek di memory:\n";
    cout << "  sizeof(KabutEfek)  (virtual) = " << sizeof(objekVirtual)
              << " byte  <- ada vptr!\n";
    cout << "  sizeof(KabutCrtp)  (CRTP)    = " << sizeof(objekCrtp)
              << " byte  <- tidak ada vptr\n";

    cout << "\nApakah tipenya polymorphic? (bisa virtual dispatch?)\n";
    cout << "  is_polymorphic_v<KabutEfek> = "
              << (is_polymorphic_v<KabutEfek> ? "true" : "false") << "\n";
    cout << "  is_polymorphic_v<KabutCrtp> = "
              << (is_polymorphic_v<KabutCrtp> ? "true" : "false")
              << "  <- CRTP bukan runtime polymorphic\n";

    cout << "\nPemanggilan (hasilnya sama, mekanismenya beda):\n";
    objekVirtual.terapkan();
    objekCrtp.terapkan();

    // -------------------------------------------------------------------------
    // 2. CRTP DASAR - INTERFACE DOKUMEN
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: CRTP dasar - interface Dokumen ===\n";
    PdfDokumen pdf("Laporan Keuangan");
    TxtDokumen txt("Catatan Rapat");
    txt.setIsi("Rapat membahas roadmap produk.");

    cout << "\nMasing-masing dokumen (tiap tipe punya kode sendiri):\n";
    pdf.cetak();
    txt.cetak();

    cout << "\nFungsi template generic (tanpa virtual):\n";
    cetakSemua(pdf, txt);

    // -------------------------------------------------------------------------
    // 3. RETURN-TYPE COVARIANCE / FLUENT API
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Return-type covariance (fluent API) ===\n";
    FormLoginCrtp formCrtp;
    formCrtp.setJudul("Halaman Login")
            .setWarna("biru")
            .setUser("andi");
    cout << "\nChaining dengan CRTP (berhasil):\n";
    cout << "  judul : " << formCrtp.getJudul() << "\n";
    cout << "  warna : " << formCrtp.getWarna() << "\n";
    cout << "  user  : " << formCrtp.getUser() << "\n";

    // Bandingkan: versi virtual mengembalikan FormBase& sehingga chaining
    // dengan setUser() TIDAK bisa dilakukan (setUser tidak ada di FormBase).
    FormLoginVirtual formVirtual;
    formVirtual.setJudul("Halaman Login");
    cout << "\nVersi virtual (return type = FormBase&):\n";
    cout << "  judul : " << formVirtual.getJudul() << "\n";
    cout << "  setUser() chainable? TIDAK - return type-nya FormBase&\n";
    cout << "  (kalau ditulis formVirtual.setJudul(\"x\").setUser(\"y\")\n";
    cout << "   maka compiler error: 'FormBase has no member setUser')\n";

    // Builder pattern dengan CRTP
    cout << "\nBuilder pattern dengan CRTP:\n";
    SelectQuery q;
    q.from("produk").where("stok > 0").orderBy("harga");
    cout << "  " << q.sql() << "\n";

    // -------------------------------------------------------------------------
    // 4. MIXIN YANG SALING INDEPENDEN
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Mixin independen (Logging + Counting) ===\n";
    Mesin mesin;
    mesin.jalankan();
    cout << "  Total log   : " << mesin.jumlahLog() << "\n";
    cout << "  Total hitung: " << mesin.jumlahHitung() << "\n";

    cout << "\nMixin Logging dipakai SENDIRI (tanpa Counting):\n";
    Jam jam;
    jam.nyalakan();

    // -------------------------------------------------------------------------
    // 5. RANTAI MIXIN REKURSIF
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Rantai mixin rekursif (Auth -> Cache -> DB) ===\n";
    GudangData gudang;
    cout << "\nAmbil key 'produk-1' (pertama kali = cache miss):\n";
    cout << "  hasil: " << gudang.ambil("produk-1") << "\n";
    cout << "\nAmbil key 'produk-1' lagi (cache hit):\n";
    cout << "  hasil: " << gudang.ambil("produk-1") << "\n";

    // -------------------------------------------------------------------------
    // 6. SINGLETON & COUNTER DENGAN CRTP
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Singleton & Counter dengan CRTP ===\n";
    Konfigurasi& cfg = Konfigurasi::instance();
    cfg.setNamaServer("server-1");
    cout << "\nInstance singleton (selalu objek yang sama):\n";
    cout << "  nama server      : " << cfg.namaServer() << "\n";
    cout << "  alamat &instance : " << &Konfigurasi::instance() << "\n";
    cout << "  alamat cfg       : " << &cfg << "  (sama? "
              << (&cfg == &Konfigurasi::instance() ? "YA" : "TIDAK") << ")\n";

    cout << "\nCounter dengan hook ke turunan:\n";
    Penghitung penghitung;
    penghitung.tambah();
    penghitung.tambah(5);
    cout << "  total : " << penghitung.total() << "\n";

    // -------------------------------------------------------------------------
    // 7. STATIC DISPATCH vs DYNAMIC DISPATCH + TABEL PERBANDINGAN
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Static vs dynamic dispatch ===\n";
    vector<EfekVirtual*> daftarVirtual;
    KabutEfek kabut;
    daftarVirtual.push_back(&kabut);
    cout << "\nRuntime dispatch (dynamic - lewat pointer base):\n";
    for (const auto* e : daftarVirtual) {
        cout << "  nama efek: " << e->nama() << "\n";
        e->terapkan();
    }

    cout << "\nCompile-time dispatch (static - tipe diketahui compiler):\n";
    KabutCrtp kabutCrtp;
    cout << "  nama efek: " << kabutCrtp.nama() << "\n";
    kabutCrtp.terapkan();

    cout << "\nRingkasan perbandingan:\n";
    cout << "  " << left << setw(22) << "Aspek"
              << setw(18) << "Virtual" << "CRTP" << "\n";
    cout << "  " << string(22, '-') << string(18, '-')
              << string(18, '-') << "\n";
    cout << "  " << left << setw(22) << "Waktu dispatch"
              << setw(18) << "Run-time" << "Compile-time" << "\n";
    cout << "  " << left << setw(22) << "Ukuran objek"
              << setw(18) << (to_string(sizeof(objekVirtual)) + " byte")
              << (to_string(sizeof(objekCrtp)) + " byte") << "\n";
    cout << "  " << left << setw(22) << "Bisa inline?"
              << setw(18) << "Tidak" << "Bisa" << "\n";
    cout << "  " << left << setw(22) << "Poly delete?"
              << setw(18) << "Bisa" << "Tidak" << "\n";
    cout << "  " << left << setw(22) << "Satuan container"
              << setw(18) << "vector<Base*>" << "tuple/variant" << "\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Tambahkan turunan ketiga `HtmlDokumen` pada BAGIAN 2 yang punya
//      `namaTipe()`, `isiRingkas()`, dan `jumlahKarakter()` sendiri, lalu
//      panggil lewat fungsi `cetakSemua()` yang sama.
//   2. Ubah `QueryBuilder` CRTP menjadi pola "Template Method": buat base
//      `Workflow<Derived>` yang mendefinisikan `jalankan()` (langkah 1, 2, 3)
//      sementara tiap langkah di-override oleh turunan.
//   3. Buat turunan `UpdateQuery` dan `DeleteQuery` dari `QueryBuilder` yang
//      memakai where()/orderBy() yang sama tetapi menghasilkan SQL berbeda.
//   4. Gabungkan `LoggingMixin` dengan mixin baru `TimerMixin` (mengukur
//      durasi memakai <chrono>) pada class yang sama, lalu buktikan urutan
//      penulisan mixin tidak mengubah hasil akhir.
//   5. Tulis ulang sistem notifikasi (Email, SMS, Push) dua kali: versi
//      virtual dan versi CRTP, lalu bandingkan sizeof objek dan apakah bisa
//      disimpan dalam satu std::vector.
//   6. Turunkan `Registry` dari `Singleton` yang sama dengan `Konfigurasi`,
//      lalu buktikan `Konfigurasi::instance()` dan `Registry::instance()`
//      menghasilkan dua objek berbeda (satu instance per tipe).
//   7. Coba panggil `static_cast<Derived*>(this)->metodeTurunan()` di dalam
//      CONSTRUCTOR base class dan amati apa yang terjadi - jelaskan kenapa
//      bagian turunan belum selesai dibangun saat itu.
// =============================================================================
