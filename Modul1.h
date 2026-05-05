#ifndef MODUL1_H
#define MODUL1_H

#include "Record.h"
#include <string>
using namespace std;

// Tek yönlü bağlı liste düğümü
struct Node {
    Record data;
    Node* next;
    Node(Record r) : data(r), next(nullptr) {}
};

class Modul1 {
private:
    Node* head;       // Listenin başı
    int kayitSayisi;  // Toplam kayıt sayısı
    int sonrakiID;    // Otomatik artan ID

public:
    Modul1();
    ~Modul1();

    // 1. Kayıt ekle
    void kayitEkle(string baslik, string kategori, double boyut,
                   string tarih, string oncelik, string durum,
                   double puan, string not_ = "");

    // Dışarıdan hazır Record eklemek için (Modül 4'ten kullanılır)
    void kayitEkleRecord(Record r);

    // 2. ID'ye göre sil
    bool kayitSil(int id);

    // 3. Başlığa göre güncelle
    bool kayitGuncelle(string eskiBaslik, string yeniBaslik,
                       string yeniKategori, string yeniOncelik,
                       string yeniDurum, double yeniPuan);

    // 4. Zaman damgası ile listele
    void listele() const;

    // 5. ID'ye göre ara
    Record* idIleAra(int id);

    // 6. Toplam kayıt sayısı
    int toplamKayit() const;

    // 7. Boyuta göre küçükten büyüğe sırala (bubble sort)
    void boyutaGoreSirala();

    // 8. En eski 10 kayıt
    void enEski10() const;

    // 9. Kritik not ekle
    bool kritikNotEkle(int id, string not_);

    // 10. Kritik kayıtları listele
    void kritikKayitlariListele() const;

    // Tüm kayıtlara erişim için (diğer modüller kullanır)
    Node* getHead() const { return head; }
};

#endif
