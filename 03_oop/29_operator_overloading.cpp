// =============================================================================
// MATERI 29 - OPERATOR OVERLOADING (PEMBELIANAN OPERATOR)
// =============================================================================
//
// OPERATOR OVERLOADING = memberikan makna baru pada operator C++ untuk
//                         tipe data buatan sendiri (user-defined type).
//
// CONTOH: class Vector2D, lalu `v1 + v2` berarti penjumlahan vektor.
//
// ATURAN PENTING:
//
//   1. Minimal salah satu operand harus bertipe user-defined
//   2. Tidak boleh membebani operator yang sudah ada untuk tipe bawaan
//      (mis. operator+ untuk int TIDAK BOLEH)
//   3. Operator yang boleh di-overload:
//        + - * / % ^ & | ~ ! = < > <= >= ++ -- << >> && ||
//        += -= *= /= %= ^= &= |= <<= >>= ->* , [] ()
//      DAN TIDAK BOLEH:
//        :: . .* sizeof new delete typeid
//   4. Overload member function atau non-member function (friend)
//   5. Untuk operator yang mengubah objek (seperti +=), gunakan member function
//   6. Untuk operator yang perlu operand kiri tipe lain (mis. 2 * v),
//      gunakan non-member function
//
// TIPS DESAIN:
//   - Overload operator= harus mengembalikan referensi ke *this
//   - Tandai sebagai const bila tidak mengubah objek
//   - Operator << biasanya ditulis sebagai non-member (friend)
//
// =============================================================================

#include <iostream>
#include <iomanip>
#include <string>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// =============================================================================
// CLASS VECTOR2D DENGAN OPERATOR OVERLOADING LENGKAP
// =============================================================================
class Vector2D {
private:
    double x, y;

public:
    // --- Constructor ---
    Vector2D(double x = 0.0, double y = 0.0) : x(x), y(y) {}

    // --- Getter (const member function) ---
    double getX() const { return x; }
    double getY() const { return y; }

    // ================================================================
    // A. OPERATOR ARITMETIKA (member function)
    // ================================================================

    // Penambahan: a + b
    Vector2D operator+(const Vector2D& lain) const {
        return Vector2D(x + lain.x, y + lain.y);
    }

    // Pengurangan: a - b
    Vector2D operator-(const Vector2D& lain) const {
        return Vector2D(x - lain.x, y - lain.y);
    }

    // Perkalian skalar: a * 2.5
    Vector2D operator*(double skalar) const {
        return Vector2D(x * skalar, y * skalar);
    }

    // Perkalian vektor: a * b (dot product)
    double operator*(const Vector2D& lain) const {
        return x * lain.x + y * lain.y;
    }

    // Pembagian skalar: a / 2
    Vector2D operator/(double pembagi) const {
        if (pembagi == 0.0) return Vector2D(0, 0);
        return Vector2D(x / pembagi, y / pembagi);
    }

    // Negatif: -a
    Vector2D operator-() const {
        return Vector2D(-x, -y);
    }

    // ================================================================
    // B. OPERATOR PENUGASAN GABUNGAN (member function)
    // ================================================================
    Vector2D& operator+=(const Vector2D& lain) {
        x += lain.x;
        y += lain.y;
        return *this;                 // WAJIB return *this
    }

    Vector2D& operator-=(const Vector2D& lain) {
        x -= lain.x;
        y -= lain.y;
        return *this;
    }

    Vector2D& operator*=(double skalar) {
        x *= skalar;
        y *= skalar;
        return *this;
    }

    // ================================================================
    // C. OPERATOR INCREMENT/DECREMENT
    // ================================================================
    // Prefix: ++a  (ubah dulu, lalu kembalikan)
    Vector2D& operator++() {
        ++x;
        ++y;
        return *this;
    }

    // Postfix: a++  (kembalikan nilai LAMA)
    Vector2D operator++(int) {
        Vector2D lama = *this;
        ++x;
        ++y;
        return lama;
    }

    Vector2D& operator--() {
        --x;
        --y;
        return *this;
    }

    Vector2D operator--(int) {
        Vector2D lama = *this;
        --x;
        --y;
        return lama;
    }

    // ================================================================
    // D. OPERATOR PERBANDINGAN
    // ================================================================
    bool operator==(const Vector2D& lain) const {
        return x == lain.x && y == lain.y;
    }

    bool operator!=(const Vector2D& lain) const {
        return !(*this == lain);
    }

    bool operator<(const Vector2D& lain) const {
        return (x * x + y * y) < (lain.x * lain.x + lain.y * lain.y);
    }

    bool operator>(const Vector2D& lain) const {
        return lain < *this;
    }

    // ================================================================
    // E. OPERATOR PENGAKSESAN ARRAY (indexing)
    // ================================================================
    double operator[](int indeks) const {
        return (indeks == 0) ? x : y;
    }

    // ================================================================
    // F. OPERATOR FUNGSI (function call) - membuat objek callable
    // ================================================================
    double operator()(double fx, double fy) const {
        return x * fx + y * fy;       // dot product dengan parameter
    }

    // ================================================================
    // G. CONVERSION OPERATOR (ke tipe lain)
    // ================================================================
    explicit operator double() const {
        return x;                     // ambil komponen x
    }

    void tampilkan() const {
        cout << "(" << fixed << setprecision(2)
                  << x << ", " << y << ")";
    }
};

// =============================================================================
// NON-MEMBER OPERATORS (friend) - supaya operand kiri bisa tipe lain
// 2 * v  dan  v * 2  harus sama-sama bekerja
// =============================================================================

// Supaya "2 * v" bekerja, butuh operator* dengan parameter kiri tipe lain
Vector2D operator*(double skalar, const Vector2D& v) {
    return v * skalar;
}

// Operator stream output << (biasanya non-member)
ostream& operator<<(ostream& out, const Vector2D& v) {
    out << "(" << fixed << setprecision(2)
        << v.getX() << ", " << v.getY() << ")";
    return out;      // return out agar bisa dirantai
}

// =============================================================================
// CLASS KOMPLEKS - contoh sederhana overload untuk tipe numerik
// =============================================================================
class Money {
private:
    long rupiah;

public:
    explicit Money(long r) : rupiah(r) {}

    Money operator+(const Money& lain) const {
        return Money(rupiah + lain.rupiah);
    }

    Money& operator+=(const Money& lain) {
        rupiah += lain.rupiah;
        return *this;
    }

    bool operator<(const Money& lain) const {
        return rupiah < lain.rupiah;
    }

    long get() const { return rupiah; }

    friend ostream& operator<<(ostream& out, const Money& m) {
        out << "Rp " << m.rupiah;
        return out;
    }
};

// =============================================================================
// CLASS KOMPLEKS UNTUK DEMONSTRASI OPERATOR << DAN >>
// =============================================================================
class Titik {
private:
    double x, y;

public:
    Titik() : x(0), y(0) {}
    Titik(double x, double y) : x(x), y(y) {}

    double getX() const { return x; }
    double getY() const { return y; }
    void set(double nx, double ny) { x = nx; y = ny; }

    bool operator==(const Titik& t) const {
        return x == t.x && y == t.y;
    }

    friend ostream& operator<<(ostream& out, const Titik& t) {
        out << "(" << t.x << ", " << t.y << ")";
        return out;
    }

    friend istream& operator>>(istream& in, Titik& t) {
        return in >> t.x >> t.y;
    }
};

int main() {
    // -------------------------------------------------------------------------
    // 1. OPERATOR ARITMETIKA
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Operator aritmetika ===\n";
    Vector2D a(3.0, 4.0);
    Vector2D b(1.0, 2.0);

    cout << "  a     = "; a.tampilkan(); cout << "\n";
    cout << "  b     = "; b.tampilkan(); cout << "\n";
    cout << "  a + b = "; (a + b).tampilkan(); cout << "\n";
    cout << "  a - b = "; (a - b).tampilkan(); cout << "\n";
    cout << "  a * 2 = "; (a * 2.0).tampilkan(); cout << "\n";
    cout << "  2 * a = "; (2.0 * a).tampilkan(); cout << "\n";
    cout << "  a / 2 = "; (a / 2.0).tampilkan(); cout << "\n";
    cout << "  -a    = "; (-a).tampilkan(); cout << "\n";
    cout << "  a * b (dot product) = " << (a * b) << "\n";

    // -------------------------------------------------------------------------
    // 2. OPERATOR PENUGASAN GABUNGAN
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Operator penugasan gabungan ===\n";
    Vector2D c = a;
    c += b;
    cout << "  c = a; c += b -> "; c.tampilkan(); cout << "\n";
    c -= b;
    cout << "  c -= b         -> "; c.tampilkan(); cout << "\n";
    c *= 3;
    cout << "  c *= 3         -> "; c.tampilkan(); cout << "\n";

    // Chaining: a += b += c
    Vector2D d(10.0, 20.0);
    Vector2D e(1.0, 1.0);
    d += e += Vector2D(2.0, 2.0);      // chaining karena return *this
    cout << "  d += e += (2,2) -> "; d.tampilkan(); cout << "\n";

    // -------------------------------------------------------------------------
    // 3. OPERATOR INCREMENT / DECREMENT
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Increment & decrement ===\n";
    Vector2D e2(5.0, 5.0);
    Vector2D lama = e2++;
    cout << "  e2++ -> e2 = "; e2.tampilkan();
    cout << ", nilai lama = "; lama.tampilkan(); cout << "\n";

    Vector2D baru = ++e2;
    cout << "  ++e2 -> e2 = "; e2.tampilkan();
    cout << ", nilai baru = "; baru.tampilkan(); cout << "\n";

    // -------------------------------------------------------------------------
    // 4. OPERATOR PERBANDINGAN
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Operator perbandingan ===\n";
    Vector2D p(3.0, 4.0);
    Vector2D q(3.0, 4.0);
    Vector2D r(5.0, 1.0);
    cout << "  p == q : " << (p == q) << "\n";
    cout << "  p != q : " << (p != q) << "\n";
    cout << "  p < r  : " << (p < r) << "\n";
    cout << "  r > p  : " << (r > p) << "\n";

    // -------------------------------------------------------------------------
    // 5. OPERATOR PENGAKSESAN ARRAY & OPERATOR ()
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Operator [] dan () ===\n";
    cout << "  p[0] (x) = " << p[0] << "\n";
    cout << "  p[1] (y) = " << p[1] << "\n";
    cout << "  p(1, 1)  = " << p(1.0, 1.0) << " (dot product)\n";

    // -------------------------------------------------------------------------
    // 6. OPERATOR STREAM <<
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Operator << dan >> ===\n";
    cout << "  a << b = " << a << " dan " << b << "\n";
    cout << "  chained: " << a << " | " << b << " | " << c << "\n";

    Titik t1(1.5, 2.5);
    Titik t2;
    cout << "  Baca dari input >>: ";
    cin >> t2;
    cout << "  t1 = " << t1 << ", t2 = " << t2 << "\n";

    // -------------------------------------------------------------------------
    // 7. OPERATOR KONVERSI
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Conversion operator ===\n";
    double xComponent = static_cast<double>(a);
    cout << "  static_cast<double>(a) = " << xComponent << "\n";

    // -------------------------------------------------------------------------
    // 8. CONTOH MINIMAL: MONEY
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 8: Contoh Money ===\n";
    Money harga1(50000);
    Money harga2(75000);
    Money total = harga1 + harga2;
    cout << "  " << harga1 << " + " << harga2 << " = " << total << "\n";
    cout << "  harga1 < harga2 : " << (harga1 < harga2) << "\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Tambahkan operator % (modulo) pada Vector2D.
//   2. Buat class Complex (bilangan kompleks) dengan operator +, -, *, ==, <<.
//   3. Buat class Date (tanggal) dengan operator <, ==, dan << untuk print.
//   4. Buat class Matrix dengan operator +, -, *, [] (bisa pakai vector).
//   5. Implementasikan operator>> pada Vector2D dengan benar (gunakan
//      friend function agar bisa akses member private).
//   6. Tulis fungsi eksplisit yang memakai operator overloading secara
//      berantai (a + b + c + d).
//   7. Bandingkan operator overloading dengan cara lain: buat class Temperature
//      dengan enum Celsius/Fahrenheit (tanpa overloading) - mana yang lebih baik?
// =============================================================================
