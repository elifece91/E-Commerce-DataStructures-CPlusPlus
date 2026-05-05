#include "Modul1.h"
#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

Modul1::Modul1() : head(nullptr), kayitSayisi(0), sonrakiID(1) {}

Modul1::~Modul1() {
    // listelyi temizle
    Node* iter = head;
    while (iter) {
        Node* temp = iter->next;
        delete iter;
        iter = temp;
    }
}

// 1. Yeni kayıt oluşturup listenin sonuna ekler
void Modul1::kayitEkle(string baslik, string kategori, double boyut,
                        string tarih, string oncelik, string durum,
                        double puan, string not_) {
    Record r;
    r.id = sonrakiID++;
    r.baslik = baslik;
    r.kategori = kategori;
    r.boyut = boyut;
    r.tarih = tarih;
    r.oncelik = oncelik;
    r.durum = durum;
    r.ortalamaPuan = puan;
    r.kritikNot = not_;
    kayitEkleRecord(r);
}

// dis modulden kayit ekle
void Modul1::kayitEkleRecord(Record r) {
    Node* yeni = new Node(r);
    if (!head) {
        head = yeni;
    } else {
        // sona ekle
        Node* iter = head;
        while (iter->next) iter = iter->next;
        iter->next = yeni;
    }
    kayitSayisi++;
    cout << "[Modul1] Kayit eklendi -> ID: " << r.id
         << " | Baslik: " << r.baslik << endl;
}

// 2. Verilen ID'ye sahip kaydı listeden çıkarır
bool Modul1::kayitSil(int id) {
    if (!head) return false;

    // basta mi
    if (head->data.id == id) {
        Node* temp = head;
        head = head->next;
        delete temp;
        kayitSayisi--;
        cout << "[Modul1] ID=" << id << " silindi." << endl;
        return true;
    }

    // ortada veya sonda
    Node* iter = head;
    while (iter->next && iter->next->data.id != id)
        iter = iter->next;

    if (!iter->next) {
        cout << "[Modul1] ID=" << id << " bulunamadi." << endl;
        return false;
    }

    Node* temp = iter->next;
    iter->next = temp->next;
    delete temp;
    kayitSayisi--;
    cout << "[Modul1] ID=" << id << " silindi." << endl;
    return true;
}

// 3. Başlığa göre kayıt bilgilerini günceller
bool Modul1::kayitGuncelle(string eskiBaslik, string yeniBaslik,
                            string yeniKategori, string yeniOncelik,
                            string yeniDurum, double yeniPuan) {
    Node* iter = head;
    while (iter) {
        if (iter->data.baslik == eskiBaslik) {
            iter->data.baslik = yeniBaslik;
            iter->data.kategori = yeniKategori;
            iter->data.oncelik = yeniOncelik;
            iter->data.durum = yeniDurum;
            iter->data.ortalamaPuan = yeniPuan;
            cout << "[Modul1] '" << eskiBaslik << "' guncellendi." << endl;
            return true;
        }
        iter = iter->next;
    }
    cout << "[Modul1] '" << eskiBaslik << "' bulunamadi." << endl;
    return false;
}

// 4. Tüm kayıtları zaman damgası ile listeler
void Modul1::listele() const {
    if (!head) {
        cout << "Liste bos." << endl;
        return;
    }
    cout << "\n========== KAYIT LISTESI ==========" << endl;
    cout << "ID  | Baslik              | Kategori     | Boyut   | Tarih      | Oncelik | Durum     | Puan" << endl;
    cout << string(100, '-') << endl;

    Node* iter = head;
    while (iter) {
        Record& r = iter->data;
        printf("%-4d| %-20s| %-13s| %-8.1f| %-11s| %-8s| %-10s| %.1f\n",
               r.id, r.baslik.c_str(), r.kategori.c_str(), r.boyut,
               r.tarih.c_str(), r.oncelik.c_str(), r.durum.c_str(), r.ortalamaPuan);
        iter = iter->next;
    }
    cout << string(100, '=') << endl;
}

// 5. ID'ye göre arama yapar, bulursa pointer döner
Record* Modul1::idIleAra(int id) {
    Node* iter = head;
    while (iter) {
        if (iter->data.id == id) return &iter->data;
        iter = iter->next;
    }
    return nullptr;
}

// 6. Kaç kayıt olduğunu döner
int Modul1::toplamKayit() const {
    // listeyi gezerek say
    int sayac = 0;
    Node* iter = head;
    while (iter) {
        sayac++;
        iter = iter->next;
    }
    return sayac;
}

// 7. Bubble sort ile boyuta göre küçükten büyüğe sıralar
void Modul1::boyutaGoreSirala() {
    if (!head || !head->next) return;
    bool degisti = true;
    while (degisti) {
        degisti = false;
        Node* iter = head;
        while (iter->next) {
            if (iter->data.boyut > iter->next->data.boyut) {
                // veriyi degistir
                swap(iter->data, iter->next->data);
                degisti = true;
            }
            iter = iter->next;
        }
    }
    cout << "[Modul1] Kayitlar boyuta gore siralanadi (kucukten buyuge)." << endl;
    listele();
}

// 8. Tarihe göre en eski 10 kaydı gösterir
void Modul1::enEski10() const {
    // vektore al
    vector<Record> kayitlar;
    Node* iter = head;
    while (iter) {
        kayitlar.push_back(iter->data);
        iter = iter->next;
    }

    // tarihe gore sirala
    sort(kayitlar.begin(), kayitlar.end(), [](const Record& a, const Record& b){
        return a.tarih < b.tarih;
    });

    cout << "\n=== EN ESKI 10 KAYIT ===" << endl;
    int limit = min((int)kayitlar.size(), 10);
    for (int i = 0; i < limit; i++) {
        cout << i+1 << ". [" << kayitlar[i].tarih << "] "
             << kayitlar[i].baslik << " (ID=" << kayitlar[i].id << ")" << endl;
    }
}

// 9. Belirtilen kayda kritik not ekler
bool Modul1::kritikNotEkle(int id, string not_) {
    Record* r = idIleAra(id);
    if (r) {
        r->kritikNot = not_;
        cout << "[Modul1] ID=" << id << " icin kritik not eklendi." << endl;
        return true;
    }
    cout << "[Modul1] ID=" << id << " bulunamadi." << endl;
    return false;
}

// 10. Kritik notu olan (boş olmayan) kayıtları listeler
void Modul1::kritikKayitlariListele() const {
    cout << "\n=== KRITIK NOTLU KAYITLAR ===" << endl;
    bool bulundu = false;
    Node* iter = head;
    while (iter) {
        if (!iter->data.kritikNot.empty()) {
            cout << "ID=" << iter->data.id
                 << " | " << iter->data.baslik
                 << " | Not: " << iter->data.kritikNot << endl;
            bulundu = true;
        }
        iter = iter->next;
    }
    if (!bulundu) cout << "Kritik notlu kayit yok." << endl;
}
