#ifndef MODUL3_H
#define MODUL3_H

#include "Record.h"
#include <string>
#include <map>
using namespace std;

// Stack'te saklanan işlem bilgisi
struct IslemKaydi {
    string islemTuru;   // "Ekle" / "Sil" / "Guncelle"
    Record kayitVerisi; // İşlem öncesi kayıt durumu
    string aciklama;
};

// Stack düğümü
struct StackNode {
    IslemKaydi veri;
    StackNode* next;
    StackNode(IslemKaydi v) : veri(v), next(nullptr) {}
};

class Modul3 {
private:
    StackNode* top;     // Stack'in tepesi
    int derinlik;       // Toplam eleman sayısı
    map<string, int> islemSayac; // İşlem türü -> kaç kez yapıldı

public:
    Modul3();
    ~Modul3();

    // 1. İşlem push - Modül1'den gelen her değişikliği kaydeder
    void push(string islemTuru, Record kayit, string aciklama = "");

    // 2. Undo - en son işlemi geri almak için pop eder
    IslemKaydi pop();

    // 3. Stack derinliği
    int getDerinlik() const;

    // 4. Son 10 işlemi göster
    void son10Goster() const;

    // 5. En sık yapılan işlem türü analizi
    void islemAnalizi() const;

    // Boş mu?
    bool bosmu() const { return top == nullptr; }

    // Tepeye bak (pop etme)
    IslemKaydi peek() const;
};

#endif
