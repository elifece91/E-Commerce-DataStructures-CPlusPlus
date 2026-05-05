#ifndef MODUL2_H
#define MODUL2_H

#include <string>
using namespace std;

// İşlem türleri: Ekle, Sil, Güncelle, Dequeue
struct LogNode {
    int     islemID;
    string  islemTuru;    // "Ekle" / "Sil" / "Guncelle" / "Dequeue"
    int     kayitID;
    string  tarihSaat;    // "YYYY-MM-DD HH:MM"
    string  oncekiDeger;
    string  yeniDeger;

    LogNode* prev;
    LogNode* next;

    LogNode(int iID, string iTuru, int kID, string ts,
            string eski, string yeni)
        : islemID(iID), islemTuru(iTuru), kayitID(kID),
          tarihSaat(ts), oncekiDeger(eski), yeniDeger(yeni),
          prev(nullptr), next(nullptr) {}
};

class Modul2 {
private:
    LogNode* head;    // Dairesel listenin referans noktası
    int toplamLog;
    int sonrakiIslemID;

public:
    Modul2();
    ~Modul2();

    // 1. Günlük kaydı ekle
    void logEkle(string islemTuru, int kayitID,
                 string tarihSaat, string eskiDeger = "", string yeniDeger = "");

    // 2. Belirli kayıt ID'ye ait tüm işlemler
    void kayitIDIleListele(int kayitID) const;

    // 3. Belirli tarih aralığındaki işlemler
    void tarihAraligiListele(string baslangic, string bitis) const;

    // 4. Günlük raporu: işlem türü sıklık ve kritik analiz
    void gunlukRapor() const;

    // 5. İşlem türüne göre listeleme
    void islemTuruneGoreListele(string tur) const;

    // Modül 8 için log sayısını ver
    int getToplamLog() const { return toplamLog; }
};

#endif
