#ifndef MODUL6_H
#define MODUL6_H

#include "Record.h"
#include <vector>
#include <string>
using namespace std;

// Hash tablosu için zincir düğümü
struct HashNode {
    int    anahtar;    // Kayıt ID
    Record veri;
    HashNode* next;
    HashNode(int k, Record r) : anahtar(k), veri(r), next(nullptr) {}
};

class Modul6 {
private:
    static const int TABLE_SIZE = 17; // Asal sayı kullan (daha az collision)
    HashNode* tablo[TABLE_SIZE];
    int doluHucre;
    int collisionSayisi;

    // Hash fonksiyonu: ID % TABLE_SIZE
    int hashFonksiyon(int id) const { return id % TABLE_SIZE; }

public:
    Modul6();
    ~Modul6();

    // Tüm kayıtları hash tablosuna yükle
    void tabloYukle(vector<Record>& kayitlar);

    // 1. ID → Ortalama puan
    void iddenPuanBul(int id) const;

    // 2. Kategori → kayıt sayısı
    void kategoriBazliSayim(vector<Record>& kayitlar, string kategori) const;

    // 3. Öncelik → yoğunluk analizi
    void oncelikYogunlukAnalizi(vector<Record>& kayitlar) const;

    // 4. Collision sayısı
    void collisionRaporu() const;

    // 5. Load factor
    void loadFaktorHesapla() const;
};

#endif
