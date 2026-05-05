#ifndef MODUL8_H
#define MODUL8_H

#include "Record.h"
#include <string>
#include <vector>
#include <map>
using namespace std;

// Erişim kaydı
struct ErisimKaydi {
    int    kayitID;
    string baslik;
    string zaman;
};

class Modul8 {
private:
    vector<ErisimKaydi> erisimGecmisi; // Son erişilen kayıtlar
    map<string, vector<double>> modulSureler; // modül adı -> ms süreleri

public:
    Modul8();

    // Erişim kaydı ekle (her modülden çağrılır)
    void erisimKaydet(int id, string baslik, string zaman);

    // Modül süresini kaydet
    void sureyiKaydet(string modulAdi, double ms);

    // 1. Son 10 erişilen kayıt
    void son10Erisim() const;

    // 2. Binary Search vs Linear Search karşılaştırması
    void aramaKarsilastir(vector<Record>& kayitlar, int arananID) const;

    // 3. Tüm modüllerin çalışma süresi
    void modulSurelerRaporu() const;

    // 4. Ortalama süre hesaplama
    void ortSureHesapla() const;

    // 5. En hızlı veri yapısını belirleme ve öneri
    void enHizliYapiBelirle() const;
};

#endif
