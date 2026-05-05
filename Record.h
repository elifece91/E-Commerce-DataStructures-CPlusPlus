#ifndef RECORD_H
#define RECORD_H

#include <string>
using namespace std;

// E-ticaret sisteminde bir ürün/siparişi temsil eden ana kayıt yapısı
struct Record {
    int id;
    string baslik;       // Ürün/sipariş başlığı
    string kategori;     // Elektronik, Giyim, Gıda vb.
    double boyut;        // KB cinsinden veri boyutu
    string tarih;        // "YYYY-MM-DD" formatında
    string oncelik;      // "dusuk" / "orta" / "yuksek"
    string durum;        // "Aktif" / "Islemde" / "Arsiv"
    double ortalamaPuan; // 0.0 - 5.0
    string kritikNot;    // Özel not (opsiyonel)
};

#endif
