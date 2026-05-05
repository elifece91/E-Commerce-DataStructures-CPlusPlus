#include "Modul5.h"
#include <iostream>
#include <algorithm>
using namespace std;

Modul5::Modul5() : root(nullptr) {}

Modul5::~Modul5() { temizle(root); }

// Belleği temizleyen yardımcı (post-order)
void Modul5::temizle(TreeNode* node) {
    if (!node) return;
    temizle(node->sol);
    temizle(node->sag);
    delete node;
}

void Modul5::agaciTemizle() {
    temizle(root);
    root = nullptr;
}

// BST ekleme: tarihBazli=true ise tarihe göre, false ise önceliğe göre
TreeNode* Modul5::ekleYardimci(TreeNode* node, Record r, bool tarihBazli) {
    if (!node) return new TreeNode(r);
    bool solaMi;
    if (tarihBazli) {
        solaMi = (r.tarih < node->veri.tarih);
    } else {
        // Öncelik: yuksek < orta < dusuk (alfabetik karşılaştırma yerine)
        auto oncelikSirasi = [](string o) {
            if (o == "yuksek") return 0;
            if (o == "orta")   return 1;
            return 2;
        };
        solaMi = (oncelikSirasi(r.oncelik) < oncelikSirasi(node->veri.oncelik));
    }
    if (solaMi)
        node->sol = ekleYardimci(node->sol, r, tarihBazli);
    else
        node->sag = ekleYardimci(node->sag, r, tarihBazli);
    return node;
}

// In-order traversal: sıralı sırayla kayıtları toplar
void Modul5::inorder(TreeNode* node, vector<Record>& sonuc) const {
    if (!node) return;
    inorder(node->sol, sonuc);
    sonuc.push_back(node->veri);
    inorder(node->sag, sonuc);
}

// Ağacın yüksekliğini hesaplar
int Modul5::yukseklikHesapla(TreeNode* node) const {
    if (!node) return 0;
    return 1 + max(yukseklikHesapla(node->sol),
                   yukseklikHesapla(node->sag));
}

// 1. Tüm kayıtları tarihe göre BST'ye ekler
void Modul5::tarihAğacıKur(vector<Record>& kayitlar) {
    agaciTemizle();
    for (auto& r : kayitlar)
        root = ekleYardimci(root, r, true);
    cout << "[Modul5] Tarih BST kuruldu. Yukseklik: " << agacYuksekligi() << endl;

    // In-order ile tarihe göre sıralı listele
    vector<Record> siralı;
    inorder(root, siralı);
    cout << "\n=== TARIHE GORE SIRALI KAYITLAR ===" << endl;
    for (auto& r : siralı)
        cout << r.tarih << " | ID=" << r.id << " | " << r.baslik << endl;
}

// 2. Tüm kayıtları önceliğe göre BST'ye ekler (yüksek öncelik sol tarafa)
void Modul5::oncelikAgaciKur(vector<Record>& kayitlar) {
    agaciTemizle();
    for (auto& r : kayitlar)
        root = ekleYardimci(root, r, false);
    cout << "[Modul5] Oncelik BST kuruldu. Yukseklik: " << agacYuksekligi() << endl;

    vector<Record> siralı;
    inorder(root, siralı);
    cout << "\n=== ONCELIĞE GORE KAYITLAR (yuksek -> dusuk) ===" << endl;
    for (auto& r : siralı)
        cout << r.oncelik << " | ID=" << r.id << " | " << r.baslik << endl;
}

// 3. Belirtilen puan aralığındaki kayıtları filtreler (linear - ağaç gerektirmez)
void Modul5::puanAraligiFiltrele(vector<Record>& kayitlar,
                                  double minPuan, double maxPuan) const {
    cout << "\n=== PUAN ARALIGI: " << minPuan << " - " << maxPuan << " ===" << endl;
    bool bulundu = false;
    for (auto& r : kayitlar) {
        if (r.ortalamaPuan >= minPuan && r.ortalamaPuan <= maxPuan) {
            cout << "ID=" << r.id << " | " << r.baslik
                 << " | Puan=" << r.ortalamaPuan << endl;
            bulundu = true;
        }
    }
    if (!bulundu) cout << "Bu aralikta kayit bulunamadi." << endl;
}

// 4. Ağacın derinliği
int Modul5::agacYuksekligi() const {
    return yukseklikHesapla(root);
}

// 5. Pivot yıldan önce/sonra kaç kayıt var analizi
void Modul5::tarihTrendAnalizi(vector<Record>& kayitlar, int pivotYil) const {
    int oncesi = 0, sonrasi = 0;
    string pivot = to_string(pivotYil);
    for (auto& r : kayitlar) {
        string yil = r.tarih.substr(0, 4);
        if (yil < pivot) oncesi++;
        else sonrasi++;
    }
    cout << "\n=== TARIH TREND ANALIZI (Pivot: " << pivotYil << ") ===" << endl;
    cout << pivotYil << " oncesi: " << oncesi << " kayit" << endl;
    cout << pivotYil << " sonrasi/dahil: " << sonrasi << " kayit" << endl;
    if (oncesi > sonrasi)
        cout << "Trend: Sistem " << pivotYil << " oncesine ait daha fazla veri icerir." << endl;
    else
        cout << "Trend: Sistem " << pivotYil << " sonrasina ait daha fazla veri icerir." << endl;
}

vector<Record> Modul5::inorderListele() const {
    vector<Record> sonuc;
    inorder(root, sonuc);
    return sonuc;
}
