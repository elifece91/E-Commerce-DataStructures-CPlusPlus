#include "Modul7.h"
#include <iostream>
#include <algorithm>
#include <queue>
#include <cmath>
using namespace std;

Modul7::Modul7() {}

// ---- Frekans Analizi ----

// Karakterlerin kaç kez geçtiğini sayar
map<char, int> Modul7::frekansAnalizi(const string& veri) const {
    map<char, int> frekans;
    for (char c : veri) frekans[c]++;
    return frekans;
}

// 1. Frekans tablosunu ekrana yazar
void Modul7::frekansRaporla(const string& veri) const {
    auto frekans = frekansAnalizi(veri);
    cout << "\n=== FREKANS ANALIZI ===" << endl;
    cout << "Toplam karakter: " << veri.size() << endl;
    for (auto& p : frekans)
        cout << "  '" << p.first << "' : " << p.second
             << " kez (%" << (100.0 * p.second / veri.size()) << ")" << endl;
}

// ---- Huffman ----

// Özyinelemeli olarak her düğüme kod atar
void Modul7::huffmanKodlari(HuffNode* node, string kod, map<char, string>& kodlar) const {
    if (!node) return;
    if (!node->sol && !node->sag) {
        // Yaprak düğüm = gerçek karakter
        kodlar[node->karakter] = kod;
        return;
    }
    huffmanKodlari(node->sol, kod + "0", kodlar);
    huffmanKodlari(node->sag, kod + "1", kodlar);
}

void Modul7::huffmanTemizle(HuffNode* node) const {
    if (!node) return;
    huffmanTemizle(node->sol);
    huffmanTemizle(node->sag);
    delete node;
}

// 2. Huffman kodlama: orijinal ve sıkıştırılmış bit sayısını hesaplar
double Modul7::huffmanSikistir(const string& veri) const {
    if (veri.empty()) { cout << "Veri bos." << endl; return 0; }

    auto frekans = frekansAnalizi(veri);

    // Min-heap oluştur
    priority_queue<HuffNode*, vector<HuffNode*>, HuffKarsilastir> pq;
    for (auto& p : frekans)
        pq.push(new HuffNode(p.first, p.second));

    // Huffman ağacı inşa et
    while (pq.size() > 1) {
        HuffNode* sol = pq.top(); pq.pop();
        HuffNode* sag = pq.top(); pq.pop();
        HuffNode* ebeveyn = new HuffNode('\0', sol->frekans + sag->frekans);
        ebeveyn->sol = sol;
        ebeveyn->sag = sag;
        pq.push(ebeveyn);
    }

    HuffNode* kok = pq.top();
    map<char, string> kodlar;
    huffmanKodlari(kok, "", kodlar);

    // Sıkıştırılmış boyutu hesapla
    double orijinalBit    = veri.size() * 8.0;
    double sikistirmaBit  = 0;
    for (char c : veri) sikistirmaBit += kodlar[c].size();

    double oran = (1.0 - sikistirmaBit / orijinalBit) * 100.0;

    cout << "\n=== HUFFMAN SIKISTIRMA ===" << endl;
    cout << "Karakter kodlari:" << endl;
    for (auto& p : kodlar)
        cout << "  '" << p.first << "' -> " << p.second
             << " (" << p.second.size() << " bit)" << endl;
    cout << "Orijinal boyut:      " << orijinalBit    << " bit ("
         << veri.size() << " karakter)" << endl;
    cout << "Sikistirilmis boyut: " << sikistirmaBit  << " bit" << endl;
    cout << "Tasarruf orani:      %" << oran << endl;

    huffmanTemizle(kok);
    return oran;
}

// ---- LZW (Simülasyon) ----

// 3. LZW sıkıştırmayı simüle eder: gerçek LZW yerine entropy'ye dayalı tahmini oran
double Modul7::lzwSikistir(const string& veri) const {
    if (veri.empty()) { cout << "Veri bos." << endl; return 0; }

    // LZW sözlük oluşturma simülasyonu
    map<string, int> sozluk;
    for (int i = 0; i < 256; i++)
        sozluk[string(1, (char)i)] = i;

    int kodSayaci = 256;
    string w = "";
    int ciktiSayisi = 0;

    for (char c : veri) {
        string wc = w + c;
        if (sozluk.count(wc)) {
            w = wc;
        } else {
            ciktiSayisi++;
            sozluk[wc] = kodSayaci++;
            w = string(1, c);
        }
    }
    if (!w.empty()) ciktiSayisi++;

    // 12 bit per code (LZW standardı)
    double orijinalBit   = veri.size() * 8.0;
    double sikistirmaBit = ciktiSayisi * 12.0;
    double oran = (1.0 - sikistirmaBit / orijinalBit) * 100.0;

    cout << "\n=== LZW SIKISTIRMA ===" << endl;
    cout << "Sozluk boyutu:       " << sozluk.size() << " giris" << endl;
    cout << "Orijinal boyut:      " << orijinalBit   << " bit" << endl;
    cout << "Sikistirilmis boyut: " << sikistirmaBit << " bit (12 bit/kod)" << endl;
    cout << "Tasarruf orani:      %" << oran << endl;
    return oran;
}

// ---- Shannon-Fano ----

void Modul7::shannonFano(vector<pair<char,int>>& semboller,
                          int baslangic, int bitis,
                          map<char, string>& kodlar, string prefix) const {
    if (baslangic >= bitis) {
        if (baslangic < (int)semboller.size())
            kodlar[semboller[baslangic].first] = prefix;
        return;
    }

    int toplam = 0;
    for (int i = baslangic; i <= bitis; i++) toplam += semboller[i].second;

    int yariyol = 0, bolme = baslangic;
    for (int i = baslangic; i <= bitis; i++) {
        yariyol += semboller[i].second;
        if (yariyol * 2 >= toplam) { bolme = i; break; }
    }

    shannonFano(semboller, baslangic, bolme,   kodlar, prefix + "0");
    shannonFano(semboller, bolme + 1, bitis,   kodlar, prefix + "1");
}

// 4. Shannon-Fano sıkıştırma
double Modul7::shannonFanoSikistir(const string& veri) const {
    if (veri.empty()) { cout << "Veri bos." << endl; return 0; }

    auto frekansMap = frekansAnalizi(veri);
    vector<pair<char,int>> semboller(frekansMap.begin(), frekansMap.end());

    // Frekansa göre azalan sırala
    sort(semboller.begin(), semboller.end(),
         [](const pair<char,int>& a, const pair<char,int>& b){
             return a.second > b.second;
         });

    map<char, string> kodlar;
    // const_cast: shannonFano vektörü değiştirmediği için güvenli
    vector<pair<char,int>> sembollerKopi = semboller;
    shannonFano(sembollerKopi, 0, sembollerKopi.size() - 1, kodlar, "");

    double orijinalBit   = veri.size() * 8.0;
    double sikistirmaBit = 0;
    for (char c : veri) sikistirmaBit += kodlar[c].size();
    double oran = (1.0 - sikistirmaBit / orijinalBit) * 100.0;

    cout << "\n=== SHANNON-FANO SIKISTIRMA ===" << endl;
    cout << "Karakter kodlari:" << endl;
    for (auto& p : kodlar)
        cout << "  '" << p.first << "' -> " << p.second
             << " (" << p.second.size() << " bit)" << endl;
    cout << "Orijinal boyut:      " << orijinalBit   << " bit" << endl;
    cout << "Sikistirilmis boyut: " << sikistirmaBit << " bit" << endl;
    cout << "Tasarruf orani:      %" << oran << endl;
    return oran;
}

// 5. Üç algoritmayı karşılaştırır
void Modul7::sikistirmaKarsilastir(const string& veri) const {
    cout << "\n====== SIKISTIRMA KARSILASTIRMA ======" << endl;
    double h = huffmanSikistir(veri);
    double l = lzwSikistir(veri);
    double s = shannonFanoSikistir(veri);
    cout << "\n--- OZET ---" << endl;
    cout << "Huffman     : %" << h << " tasarruf" << endl;
    cout << "LZW         : %" << l << " tasarruf" << endl;
    cout << "Shannon-Fano: %" << s << " tasarruf" << endl;
    double maks = max({h, l, s});
    if (maks == h) cout << "En iyi yontem: HUFFMAN" << endl;
    else if (maks == l) cout << "En iyi yontem: LZW" << endl;
    else cout << "En iyi yontem: SHANNON-FANO" << endl;
}
