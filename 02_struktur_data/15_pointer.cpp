// =============================================================================
// MATERI 15 - POINTER (PTR)
// =============================================================================
//
// POINTER = variabel yang menyimpan ALAMAT MEMORI dari variabel lain.
//
//   int nilai = 10;      // nilai   -> 10
//   int* ptr = &nilai;   // ptr     -> alamat memori dari nilai
//
// OPERATOR PENTING:
//   &  (address-of)  : mengambil alamat dari sebuah variabel
//   *  (dereference) : mengambil nilai yang disimpan di alamat tersebut
//   nullptr          : pointer kosong / null (bukan NULL / 0)
//
// KAPAN DIGUNAKAN POINTER?
//   - Mengubah nilai variabel asli dari dalam fungsi (pass by reference)
//   - Alokasi memori dinamis (new / delete)
//   - Mendefinisikan array dinamis
//   - Mengimplementasikan linked list, tree, graph
//   - Pointer ke objek (dipakai di virtual function & polymorphism)
//
// PERINGATAN:
//   - Pointer yang menunjuk memori yang sudah dihapus = dangling pointer
//   - Pointer NULL: dereference -> crash (segfault)
//   - Selalu periksa pointer sebelum dereference
//
// =============================================================================

#include <iostream>

// Supaya kode lebih ringkas & mudah dibaca saat belajar, kita pakai
// namespace std. Di proyek besar, hindari ini di file header (.h/.hpp).
using namespace std;

// Fungsi yang mengubah nilai lewat pointer (pass by reference)
void ubahNilai(int* ptr) {
    *ptr = *ptr * 2;      // ubah nilai yang ditunjuk
}

// Fungsi yang mengembalikan pointer ke array statis
int* cariTerbesar(int arr[], int n) {
    int* ptrTerbesar = &arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > *ptrTerbesar) {
            ptrTerbesar = &arr[i];
        }
    }
    return ptrTerbesar;
}

int main() {
    // -------------------------------------------------------------------------
    // 1. DASAR POINTER
    // -------------------------------------------------------------------------
    cout << "=== LATIHAN 1: Dasar pointer ===\n";
    int nilai = 42;
    int* ptr = &nilai;          // ptr menyimpan alamat dari nilai

    cout << "nilai            : " << nilai << "\n";
    cout << "&nilai           : " << &nilai << " (alamat memori)\n";
    cout << "ptr              : " << ptr << "\n";
    cout << "*ptr (deref)    : " << *ptr << "\n";

    // Mengubah nilai asli lewat pointer
    *ptr = 100;
    cout << "Setelah *ptr=100 -> nilai = " << nilai << "\n";

    // -------------------------------------------------------------------------
    // 2. POINTER NULL
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 2: Pointer NULL ===\n";
    int* ptrNull = nullptr;
    cout << "ptrNull == nullptr : " << (ptrNull == nullptr) << "\n";

    if (ptrNull == nullptr) {
        cout << "Pointer kosong, tidak boleh di-dereference. Aman!\n";
    }
    // std::cout << *ptrNull;   // CRASH! Jangan lakukan ini

    // -------------------------------------------------------------------------
    // 3. POINTER SEBAGAI PARAMETER FUNGSI (pass by reference)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 3: Pass by reference lewat pointer ===\n";
    int angka = 21;
    cout << "Sebelum fungsi : " << angka << "\n";
    ubahNilai(&angka);
    cout << "Sesudah fungsi : " << angka << "\n";

    // Bandingkan dengan pass by value (tanpa pointer)
    int angka2 = 21;
    cout << "\nPass by value  : " << angka2 << " (tidak berubah)\n";

    // -------------------------------------------------------------------------
    // 4. POINTER KE ARRAY
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 4: Pointer ke array ===\n";
    int data[5] = {12, 45, 78, 33, 90};

    int* ptrData = data;       // otomatis menunjuk ke elemen pertama
    cout << "ptrData[0] : " << ptrData[0] << "\n";
    cout << "*ptrData   : " << *ptrData << "\n";
    cout << "ptrData[3] : " << ptrData[3] << "\n";

    // Pointer arithmetic (hitung alamat)
    cout << "\nPointer arithmetic:\n";
    cout << "data[0] = " << *(data + 0) << "\n";
    cout << "data[1] = " << *(data + 1) << "\n";
    cout << "*(data+2) = " << *(data + 2) << "\n";
    cout << "*(ptrData+3) = " << *(ptrData + 3) << "\n";
    cout << "nilai pada ptrData[4] = " << ptrData[4] << "\n";

    // -------------------------------------------------------------------------
    // 5. POINTER YANG MENGEMBALIKAN ALAMAT (pointer ke variabel lokal)
    //    HATI-HATI: jangan kembalikan pointer ke variabel lokal!
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 5: Fungsi yang mengembalikan pointer ===\n";
    int* ptrMax = cariTerbesar(data, 5);
    cout << "Nilai terbesar : " << *ptrMax << "\n";
    cout << "Alamatnya     : " << ptrMax << "\n";

    // -------------------------------------------------------------------------
    // 6. POINTER TO POINTER (pointer ke pointer)
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 6: Pointer ke pointer ===\n";
    int     nilaiAsli = 99;
    int*    ptrKeNilai = &nilaiAsli;
    int**   ptrKePtr   = &ptrKeNilai;

    cout << "nilaiAsli      : " << nilaiAsli << "\n";
    cout << "*ptrKeNilai    : " << *ptrKeNilai << "\n";
    cout << "**ptrKePtr     : " << **ptrKePtr << "\n";

    **ptrKePtr = 123;             // ubah nilai asli lewat 2 lapis pointer
    cout << "Setelah **ptrKePtr=123 -> nilaiAsli = " << nilaiAsli << "\n";

    // -------------------------------------------------------------------------
    // 7. POINTER SEBAGAI PARAMETER FUNGSI YANG MENGEMBALIKAN NILAI
    // -------------------------------------------------------------------------
    cout << "\n=== LATIHAN 7: Fungsi dengan parameter pointer ===\n";
    int counter = 0;
    void* ptrApaSaja = &counter;      // pointer generik (tipe apa pun)
    cout << "Ukuran pointer void* : " << sizeof(ptrApaSaja) << " byte\n";

    return 0;
}

// =============================================================================
// CATATAN UNTUK LATIHAN:
//   1. Program yang menukar 2 variabel memakai pointer.
//   2. Fungsi void tukar(int& a, int& b) dengan reference (bandingkan dengan pointer).
//   3. Alokasi array dinamis: int* arr = new int[n]; lalu delete[] arr.
//   4. Demonstrasikan dangling pointer (hapus new, lalu akses -> crash).
//   5. Pointer ke struct: buat struct Murid, lalu ubah fieldnya lewat pointer.
//   6. Tulis fungsi tukarNilai(int& a, int& b) dan panggil dengan &variabel.
// =============================================================================
