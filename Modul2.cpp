#include "Modul2.h"
#include <iostream>
#include <map>
using namespace std;

Modul2::Modul2() : head(nullptr), toplamLog(0), sonrakiIslemID(1) {}

Modul2::~Modul2() {
    if (!head) return;
    // Dairesel listeyi kır ve temizle
    LogNode* iter = head;
    LogNode* baslangic = head;
    do {
        LogNode* temp = iter->next;
        delete iter;
        iter = temp;
    } while (iter != baslangic);
}

// 1. Dairesel çift yönlü listeye yeni log ekler (sona ekler)
void Modul2::logEkle(string islemTuru, int kayitID,
                      string tarihSaat, string eskiDeger, string yeniDeger) {
    LogNode* yeni = new LogNode(sonrakiIslemID++, islemTuru, kayitID,
                                 tarihSaat, eskiDeger, yeniDeger);
    if (!head) {
        // ilk dugum
        yeni->next = yeni;
        yeni->prev = yeni;
        head = yeni;
    } else {
        // sonuncu dugum
        LogNode* son = head->prev;
        son->next   = yeni;
        yeni->prev  = son;
        yeni->next  = head;
        head->prev  = yeni;
    }
    toplamLog++;
    cout << "[Modul2] Log eklendi -> " << islemTuru
         << " | KayitID=" << kayitID << " | " << tarihSaat << endl;
}

// 2. Belirtilen kayıt ID'ye ait tüm işlemleri listeler
void Modul2::kayitIDIleListele(int kayitID) const {
    if (!head) { cout << "Log bos." << endl; return; }
    cout << "\n=== KayitID=" << kayitID << " icin islemler ===" << endl;
    bool bulundu = false;
    LogNode* iter = head;
    do {
        if (iter->kayitID == kayitID) {
            cout << "IslemID=" << iter->islemID
                 << " | Tur=" << iter->islemTuru
                 << " | Zaman=" << iter->tarihSaat;
            if (!iter->oncekiDeger.empty())
                cout << " | Onceki=" << iter->oncekiDeger;
            if (!iter->yeniDeger.empty())
                cout << " | Yeni=" << iter->yeniDeger;
            cout << endl;
            bulundu = true;
        }
        iter = iter->next;
    } while (iter != head);
    if (!bulundu) cout << "Bu kayit icin islem bulunamadi." << endl;
}

// 3. Tarih aralığındaki işlemleri listeler (string karşılaştırması ile)
void Modul2::tarihAraligiListele(string baslangic, string bitis) const {
    if (!head) { cout << "Log bos." << endl; return; }
    cout << "\n=== " << baslangic << " ile " << bitis << " arasindaki islemler ===" << endl;
    bool bulundu = false;
    LogNode* iter = head;
    do {
        // ilk 10 karakter tarih
        string tarih = iter->tarihSaat.substr(0, 10);
        if (tarih >= baslangic && tarih <= bitis) {
            cout << "IslemID=" << iter->islemID
                 << " | " << iter->islemTuru
                 << " | KayitID=" << iter->kayitID
                 << " | " << iter->tarihSaat << endl;
            bulundu = true;
        }
        iter = iter->next;
    } while (iter != head);
    if (!bulundu) cout << "Bu aralikta islem bulunamadi." << endl;
}

// 4. İşlem türü sıklıklarını ve kritik kayıt analizini raporlar
void Modul2::gunlukRapor() const {
    if (!head) { cout << "Log bos." << endl; return; }
    map<string, int> sayac;
    LogNode* iter = head;
    do {
        sayac[iter->islemTuru]++;
        iter = iter->next;
    } while (iter != head);

    cout << "\n======= GUNLUK RAPOR =======" << endl;
    cout << "Toplam islem sayisi: " << toplamLog << endl;
    cout << "Islem turu dagilimi:" << endl;
    for (auto& p : sayac)
        cout << "  " << p.first << ": " << p.second << " kez" << endl;

    // Kritik analiz: en çok işlem gören kayıt
    map<int, int> kayitSayac;
    iter = head;
    do {
        kayitSayac[iter->kayitID]++;
        iter = iter->next;
    } while (iter != head);

    int maxSayi = 0; int maxID = -1;
    for (auto& p : kayitSayac)
        if (p.second > maxSayi) { maxSayi = p.second; maxID = p.first; }

    cout << "En cok isleme tabi tutulan kayit: ID=" << maxID
         << " (" << maxSayi << " islem)" << endl;
    cout << "=============================" << endl;
}

// 5. Yalnızca belirtilen işlem türündeki logları listeler
void Modul2::islemTuruneGoreListele(string tur) const {
    if (!head) { cout << "Log bos." << endl; return; }
    cout << "\n=== '" << tur << "' turundeki islemler ===" << endl;
    bool bulundu = false;
    LogNode* iter = head;
    do {
        if (iter->islemTuru == tur) {
            cout << "IslemID=" << iter->islemID
                 << " | KayitID=" << iter->kayitID
                 << " | " << iter->tarihSaat << endl;
            bulundu = true;
        }
        iter = iter->next;
    } while (iter != head);
    if (!bulundu) cout << "Bu turde islem bulunamadi." << endl;
}
