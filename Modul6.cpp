#include "Modul6.h"
#include <iostream>
#include <map>
using namespace std;

Modul6::Modul6() : doluHucre(0), collisionSayisi(0) {
    // Tüm hücreleri nullptr ile başlat
    for (int i = 0; i < TABLE_SIZE; i++)
        tablo[i] = nullptr;
}

Modul6::~Modul6() {
    // Her zinciri temizle
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* iter = tablo[i];
        while (iter) {
            HashNode* temp = iter->next;
            delete iter;
            iter = temp;
        }
    }
}

// Tüm kayıtları hash tablosuna ekler; collision varsa zincire bağlar
void Modul6::tabloYukle(vector<Record>& kayitlar) {
    // Önce temizle
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* iter = tablo[i];
        while (iter) {
            HashNode* temp = iter->next;
            delete iter;
            iter = temp;
        }
        tablo[i] = nullptr;
    }
    doluHucre = 0; collisionSayisi = 0;

    for (auto& r : kayitlar) {
        int index = hashFonksiyon(r.id);
        HashNode* yeni = new HashNode(r.id, r);

        if (!tablo[index]) {
            tablo[index] = yeni;
            doluHucre++;
        } else {
            // Collision: zincire ekle
            collisionSayisi++;
            HashNode* iter = tablo[index];
            while (iter->next) iter = iter->next;
            iter->next = yeni;
        }
    }
    cout << "[Modul6] Hash tablosu yuklendi. "
         << kayitlar.size() << " kayit, "
         << collisionSayisi << " collision." << endl;
}

// 1. Verilen ID'nin hash ile bulunup ortalama puanını döner
void Modul6::iddenPuanBul(int id) const {
    int index = hashFonksiyon(id);
    HashNode* iter = tablo[index];
    while (iter) {
        if (iter->anahtar == id) {
            cout << "[Modul6] ID=" << id
                 << " | Baslik=" << iter->veri.baslik
                 << " | Ortalama Puan=" << iter->veri.ortalamaPuan << endl;
            return;
        }
        iter = iter->next;
    }
    cout << "[Modul6] ID=" << id << " hash tablosunda bulunamadi." << endl;
}

// 2. Belirtilen kategorideki kayıt sayısını tüm tabloyu tarayarak bulur
void Modul6::kategoriBazliSayim(vector<Record>& kayitlar, string kategori) const {
    int sayac = 0;
    for (auto& r : kayitlar)
        if (r.kategori == kategori) sayac++;
    cout << "[Modul6] Kategori='" << kategori << "' -> " << sayac << " kayit." << endl;
}

// 3. Her öncelik seviyesi için kayıt sayısını analiz eder
void Modul6::oncelikYogunlukAnalizi(vector<Record>& kayitlar) const {
    map<string, int> sayac;
    for (auto& r : kayitlar) sayac[r.oncelik]++;
    cout << "\n=== ONCELIK YOGUNLUK ANALIZI ===" << endl;
    for (auto& p : sayac)
        cout << "  " << p.first << ": " << p.second << " kayit" << endl;
}

// 4. Hash tablısındaki collision sayısını raporlar
void Modul6::collisionRaporu() const {
    cout << "[Modul6] Toplam collision sayisi: " << collisionSayisi << endl;
    cout << "[Modul6] Tablo boyutu: " << TABLE_SIZE
         << " | Dolu hucre: " << doluHucre << endl;

    // Hangi hücrede kaç eleman var
    cout << "Hucre doluluk raporu:" << endl;
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (!tablo[i]) continue;
        int zincirUzunluk = 0;
        HashNode* iter = tablo[i];
        while (iter) { zincirUzunluk++; iter = iter->next; }
        cout << "  Hucre[" << i << "]: " << zincirUzunluk << " eleman";
        if (zincirUzunluk > 1) cout << " (collision!)";
        cout << endl;
    }
}

// 5. Load factor = dolu hücre / toplam hücre
void Modul6::loadFaktorHesapla() const {
    double lf = (double)doluHucre / TABLE_SIZE;
    cout << "[Modul6] Load Factor = " << doluHucre << "/" << TABLE_SIZE
         << " = " << lf;
    if (lf < 0.5)
        cout << " -> Dusuk yogunluk (iyi performans)" << endl;
    else if (lf < 0.75)
        cout << " -> Orta yogunluk" << endl;
    else
        cout << " -> Yuksek yogunluk (yeniden yapilanma onerili)" << endl;
}
