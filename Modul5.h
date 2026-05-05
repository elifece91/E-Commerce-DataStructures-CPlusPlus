#ifndef MODUL5_H
#define MODUL5_H

#include "Record.h"
#include <vector>
using namespace std;

// BST düğümü
struct TreeNode {
    Record   veri;
    TreeNode* sol;
    TreeNode* sag;
    TreeNode(Record r) : veri(r), sol(nullptr), sag(nullptr) {}
};

class Modul5 {
private:
    TreeNode* root;

    // Yardımcı iç fonksiyonlar
    TreeNode* ekleYardimci(TreeNode* node, Record r, bool tarihBazli);
    void      inorder(TreeNode* node, vector<Record>& sonuc) const;
    int       yukseklikHesapla(TreeNode* node) const;
    void      temizle(TreeNode* node);

public:
    Modul5();
    ~Modul5();

    // Ağacı sıfırla
    void agaciTemizle();

    // 1. Tarihe göre ağaç kur (Modül 1'den veri al)
    void tarihAğacıKur(vector<Record>& kayitlar);

    // 2. Önceliğe göre ağaç kur
    void oncelikAgaciKur(vector<Record>& kayitlar);

    // 3. Puan aralığı filtreleme
    void puanAraligiFiltrele(vector<Record>& kayitlar,
                              double minPuan, double maxPuan) const;

    // 4. Tree yüksekliği
    int agacYuksekligi() const;

    // 5. 2020 tarihi öncesi/sonrası analiz (pivot yıl)
    void tarihTrendAnalizi(vector<Record>& kayitlar, int pivotYil = 2020) const;

    // Inorder traversal - sıralı listeler
    vector<Record> inorderListele() const;
};

#endif
