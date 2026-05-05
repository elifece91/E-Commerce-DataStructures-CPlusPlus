#ifndef MODUL7_H
#define MODUL7_H

#include <string>
#include <map>
#include <vector>
using namespace std;

// Huffman ağaç düğümü
struct HuffNode {
    char   karakter;
    int    frekans;
    HuffNode* sol;
    HuffNode* sag;
    HuffNode(char k, int f) : karakter(k), frekans(f), sol(nullptr), sag(nullptr) {}
};

// Min-heap için karşılaştırma
struct HuffKarsilastir {
    bool operator()(HuffNode* a, HuffNode* b) {
        return a->frekans > b->frekans;
    }
};

class Modul7 {
private:
    // Huffman yardımcıları
    void huffmanKodlari(HuffNode* node, string kod, map<char, string>& kodlar) const;
    void huffmanTemizle(HuffNode* node) const;

    // Shannon-Fano yardımcısı
    void shannonFano(vector<pair<char,int>>& semboller,
                     int baslangic, int bitis,
                     map<char, string>& kodlar, string prefix) const;

public:
    Modul7();

    // 1. Frekans analizi
    map<char, int> frekansAnalizi(const string& veri) const;
    void           frekansRaporla(const string& veri) const;

    // 2. Huffman sıkıştırma
    double huffmanSikistir(const string& veri) const;

    // 3. LZW sıkıştırma (simülasyon)
    double lzwSikistir(const string& veri) const;

    // 4. Shannon-Fano sıkıştırma
    double shannonFanoSikistir(const string& veri) const;

    // 5. Seçilen yöntemi karşılaştır
    void sikistirmaKarsilastir(const string& veri) const;
};

#endif
