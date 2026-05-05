#include "Modul3.h"
#include <iostream>
using namespace std;

Modul3::Modul3() : top(nullptr), derinlik(0) {}

Modul3::~Modul3() {
    // Tüm stack elemanlarını temizle
    while (top) {
        StackNode* temp = top;
        top = top->next;
        delete temp;
    }
}

// 1. Yapılan işlemi stack'e ekler (LIFO - son giren ilk çıkar)
void Modul3::push(string islemTuru, Record kayit, string aciklama) {
    IslemKaydi ik;
    ik.islemTuru   = islemTuru;
    ik.kayitVerisi = kayit;
    ik.aciklama    = aciklama;

    StackNode* yeni = new StackNode(ik);
    yeni->next = top;   // tepeye ekle
    top = yeni;
    derinlik++;
    islemSayac[islemTuru]++;

    cout << "[Modul3] Push: " << islemTuru
         << " | ID=" << kayit.id
         << " | Derinlik=" << derinlik << endl;
}

// 2. En üstteki işlemi çıkarır (undo için kullanılır)
IslemKaydi Modul3::pop() {
    if (!top) {
        cout << "[Modul3] Stack bos! Geri alinacak islem yok." << endl;
        return IslemKaydi(); // Boş kayıt döner
    }
    IslemKaydi ik = top->veri;
    StackNode* temp = top;
    top = top->next;
    delete temp;
    derinlik--;
    cout << "[Modul3] Pop (Undo): " << ik.islemTuru
         << " | ID=" << ik.kayitVerisi.id << endl;
    return ik;
}

// 3. Şu anda kaç işlem geri alınabilir
int Modul3::getDerinlik() const {
    cout << "[Modul3] Stack derinligi: " << derinlik << endl;
    return derinlik;
}

// son 10 islem
void Modul3::son10Goster() const {
    cout << "\n=== SON 10 ISLEM (UNDO GECMISI) ===" << endl;
    StackNode* iter = top;
    int sayac = 0;
    while (iter && sayac < 10) {
        cout << sayac + 1 << ". [" << iter->veri.islemTuru << "] "
             << "ID=" << iter->veri.kayitVerisi.id
             << " | " << iter->veri.kayitVerisi.baslik;
        if (!iter->veri.aciklama.empty())
            cout << " | Not: " << iter->veri.aciklama;
        cout << endl;
        iter = iter->next;
        sayac++;
    }
    if (sayac == 0) cout << "Gecmis bos." << endl;
}

// 5. Hangi işlem türü kaç kez yapıldı analiz eder
void Modul3::islemAnalizi() const {
    cout << "\n=== ISLEM TURU ANALIZI ===" << endl;
    if (islemSayac.empty()) {
        cout << "Henuz islem yapilmadi." << endl;
        return;
    }
    string enSik; int maks = 0;
    for (auto& p : islemSayac) {
        cout << p.first << ": " << p.second << " kez" << endl;
        if (p.second > maks) { maks = p.second; enSik = p.first; }
    }
    cout << "En sik islem turu: " << enSik << " (" << maks << " kez)" << endl;
}

// Tepeyi silmeden gösterir
IslemKaydi Modul3::peek() const {
    if (top) return top->veri;
    return IslemKaydi();
}
