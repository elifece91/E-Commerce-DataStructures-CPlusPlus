#include "Modul4.h"
#include <iostream>
using namespace std;

Modul4::Modul4() : front(nullptr), rear(nullptr),
                    boyut(0), sonrakiTalepID(1),
                    toplamBeklemeSuresi(0.0) {}

Modul4::~Modul4() {
    while (front) {
        QNode* temp = front;
        front = front->next;
        delete temp;
    }
}

// Öncelik string -> int: yuksek=1, orta=2, dusuk=3
int Modul4::oncelikDonustur(string oncelik) {
    if (oncelik == "yuksek") return 1;
    if (oncelik == "orta")   return 2;
    return 3; // dusuk
}

// 1. Önceliğe göre doğru konuma yerleştirerek ekler
void Modul4::talepEkle(string baslik, string kategori,
                        double boyut_, string oncelik, string zaman) {
    Talep t;
    t.talepID       = sonrakiTalepID++;
    t.baslik        = baslik;
    t.kategori      = kategori;
    t.boyut         = boyut_;
    t.oncelikSeviye = oncelikDonustur(oncelik);
    t.oncelikAdi    = oncelik;
    t.talepZamani   = zaman;

    QNode* yeni = new QNode(t);

    // Kuyruk boşsa veya yeni düğüm en önce gidecekse
    if (!front || t.oncelikSeviye < front->veri.oncelikSeviye) {
        yeni->next = front;
        front = yeni;
        if (!rear) rear = yeni;
    } else {
        // Doğru konumu bul (öncelik düzenine göre)
        QNode* iter = front;
        while (iter->next &&
               iter->next->veri.oncelikSeviye <= t.oncelikSeviye)
            iter = iter->next;
        yeni->next = iter->next;
        iter->next = yeni;
        if (!yeni->next) rear = yeni;
    }
    boyut++;
    cout << "[Modul4] Talep eklendi -> TalepID=" << t.talepID
         << " | " << baslik << " | Oncelik: " << oncelik << endl;
}

// 2. Her zaman en öne eklenen yüksek öncelikli talep
void Modul4::oncelikliTalepOlustur(string baslik, string kategori,
                                    double boyut_, string zaman) {
    Talep t;
    t.talepID       = sonrakiTalepID++;
    t.baslik        = baslik;
    t.kategori      = kategori;
    t.boyut         = boyut_;
    t.oncelikSeviye = 0; // En yüksek öncelik (normal yüksekten bile üstün)
    t.oncelikAdi    = "yuksek";
    t.talepZamani   = zaman;

    QNode* yeni = new QNode(t);
    yeni->next = front;
    front = yeni;
    if (!rear) rear = yeni;
    boyut++;
    cout << "[Modul4] ONCELIKLI talep olusturuldu -> " << baslik << endl;
}

// 3. Tüm kuyruğu öncelik sırasıyla gösterir
void Modul4::kuyrukListele() const {
    if (!front) { cout << "Kuyruk bos." << endl; return; }
    cout << "\n===== TALEP KUYRUGU (Oncelik Sirasi) =====" << endl;
    cout << "Sira | TalepID | Baslik              | Kategori   | Boyut  | Oncelik | Zaman" << endl;
    cout << string(85, '-') << endl;
    QNode* iter = front;
    int sira = 1;
    while (iter) {
        Talep& t = iter->veri;
        printf("%-5d| %-8d| %-20s| %-11s| %-7.1f| %-8s| %s\n",
               sira++, t.talepID, t.baslik.c_str(), t.kategori.c_str(),
               t.boyut, t.oncelikAdi.c_str(), t.talepZamani.c_str());
        iter = iter->next;
    }
    cout << string(85, '=') << endl;
}

// 4. Kuyruğun başındaki talebi çıkarır ve döner (Modül 1'e aktarılacak)
Talep Modul4::dequeue() {
    if (!front) {
        cout << "[Modul4] Kuyruk bos! Islenecek talep yok." << endl;
        return Talep();
    }
    QNode* temp = front;
    Talep t = temp->veri;
    front = front->next;
    if (!front) rear = nullptr;
    delete temp;
    boyut--;
    toplamBeklemeSuresi += 5.0; // Simülasyon: her talep ortalama 5 birim bekler
    cout << "[Modul4] Dequeue -> TalepID=" << t.talepID
         << " | " << t.baslik << " isleme alindi." << endl;
    return t;
}

// 5. Ortalama bekleme süresi
double Modul4::ortBeklemeSuresi() const {
    if (sonrakiTalepID == 1) return 0.0;
    int islenenSayi = sonrakiTalepID - 1 - boyut;
    if (islenenSayi <= 0) return 0.0;
    return toplamBeklemeSuresi / islenenSayi;
}
