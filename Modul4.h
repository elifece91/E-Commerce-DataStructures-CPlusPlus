#ifndef MODUL4_H
#define MODUL4_H

#include <string>
using namespace std;

// Talep yapısı
struct Talep {
    int    talepID;
    string kategori;
    double boyut;
    int    oncelikSeviye; // 1=yuksek, 2=orta, 3=dusuk (küçük = yüksek öncelik)
    string oncelikAdi;    // "yuksek" / "orta" / "dusuk"
    string talepZamani;   // "YYYY-MM-DD HH:MM"
    string baslik;
};

// Queue düğümü
struct QNode {
    Talep  veri;
    QNode* next;
    QNode(Talep t) : veri(t), next(nullptr) {}
};

class Modul4 {
private:
    QNode* front;      // Kuyruğun önü (dequeue buradan yapılır)
    QNode* rear;       // Kuyruğun sonu (enqueue buraya eklenir)
    int    boyut;
    int    sonrakiTalepID;
    double toplamBeklemeSuresi; // Modül 8 için

    // Öncelik string -> int dönüşümü
    int oncelikDonustur(string oncelik);

public:
    Modul4();
    ~Modul4();

    // 1. Normal talep ekle (önceliğe göre sıralı yerleştirir)
    void talepEkle(string baslik, string kategori,
                   double boyut, string oncelik, string zaman);

    // 2. Öncelikli talep oluştur (yüksek öncelikli - hep öne geçer)
    void oncelikliTalepOlustur(string baslik, string kategori,
                                double boyut, string zaman);

    // 3. Kuyruğu listele (öncelik sırasıyla)
    void kuyrukListele() const;

    // 4. İlk talebi işle ve Modül 1'e eklenecek Record'u hazırla
    Talep dequeue();

    // 5. Ortalama bekleme süresi (Modül 8)
    double ortBeklemeSuresi() const;

    bool bosmu() const { return front == nullptr; }
    int getBoyut() const { return boyut; }
};

#endif
