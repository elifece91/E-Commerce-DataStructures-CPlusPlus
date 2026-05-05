#include <iostream>
#include <string>
#include <vector>
#include "Modul1.h"
#include "Modul2.h"
#include "Modul3.h"
#include "Modul4.h"
#include "Modul5.h"
#include "Modul6.h"
#include "Modul7.h"
#include "Modul8.h"

using namespace std;

Modul1 m1;
Modul2 m2;
Modul3 m3;
Modul4 m4;
Modul5 m5;
Modul6 m6;
Modul7 m7;
Modul8 m8;

void menuModul1() {
    int secim;
    do {
        cout << "\n--- MODUL 1 - ANA KAYIT YONETIMI ---" << endl;
        cout << "1. Kayit ekle" << endl;
        cout << "2. ID ye gore sil" << endl;
        cout << "3. Basliga gore guncelle" << endl;
        cout << "4. Listele" << endl;
        cout << "5. ID ye gore ara" << endl;
        cout << "6. Toplam kayit sayisi" << endl;
        cout << "7. Boyuta gore sirala" << endl;
        cout << "8. En eski 10 kayit" << endl;
        cout << "9. Kritik not ekle" << endl;
        cout << "10. Kritik kayitlari listele" << endl;
        cout << "0. Geri" << endl;
        cout << "Seciminiz: ";
        cin >> secim;
        cin.ignore();

        if (secim == 1) {
            string baslik, kategori, tarih, oncelik, durum, not1;
            double boyut, puan;

            cout << "Baslik: ";
            getline(cin, baslik);
            cout << "Kategori: ";
            getline(cin, kategori);
            cout << "Boyut (KB): ";
            cin >> boyut;
            cin.ignore();
            cout << "Puan (0-5): ";
            cin >> puan;
            cin.ignore();
            cout << "Tarih (YYYY-MM-DD): ";
            getline(cin, tarih);
            cout << "Oncelik (dusuk/orta/yuksek): ";
            getline(cin, oncelik);
            cout << "Durum (Aktif/Islemde/Arsiv): ";
            getline(cin, durum);
            cout << "Kritik not (bos birakilabilir): ";
            getline(cin, not1);

            m1.kayitEkle(baslik, kategori, boyut, tarih, oncelik, durum, puan, not1);

            // en son eklenen kaydi bul
            Node* iter = m1.getHead();
            Record yeni;
            while (iter->next) iter = iter->next;
            yeni = iter->data;

            m2.logEkle("Ekle", yeni.id, tarih + " 10:00");
            m3.push("Ekle", yeni, "kayit eklendi");
            m8.erisimKaydet(yeni.id, yeni.baslik, tarih);
        }
        else if (secim == 2) {
            int id;
            cout << "Silinecek ID: ";
            cin >> id;
            cin.ignore();
            Record* r = m1.idIleAra(id);
            if (r != nullptr) {
                Record kopya = *r;
                m1.kayitSil(id);
                m2.logEkle("Sil", id, "2025-05-01 11:00");
                m3.push("Sil", kopya, "kayit silindi");
            } else {
                cout << "ID bulunamadi." << endl;
            }
        }
        else if (secim == 3) {
            string eski, yeni, kategori, oncelik, durum;
            double puan;
            cout << "Mevcut baslik: ";
            getline(cin, eski);
            cout << "Yeni baslik: ";
            getline(cin, yeni);
            cout << "Yeni kategori: ";
            getline(cin, kategori);
            cout << "Yeni oncelik: ";
            getline(cin, oncelik);
            cout << "Yeni durum: ";
            getline(cin, durum);
            cout << "Yeni puan: ";
            cin >> puan;
            cin.ignore();
            m1.kayitGuncelle(eski, yeni, kategori, oncelik, durum, puan);
            m2.logEkle("Guncelle", 0, "2025-05-01 12:00", eski, yeni);
        }
        else if (secim == 4) {
            m1.listele();
        }
        else if (secim == 5) {
            int id;
            cout << "Aranacak ID: ";
            cin >> id;
            cin.ignore();
            Record* r = m1.idIleAra(id);
            if (r != nullptr) {
                cout << "Bulundu! ID=" << r->id << " Baslik=" << r->baslik << " Puan=" << r->ortalamaPuan << endl;
                m8.erisimKaydet(r->id, r->baslik, "2025-05-01");
            } else {
                cout << "Bulunamadi." << endl;
            }
        }
        else if (secim == 6) {
            cout << "Toplam kayit: " << m1.toplamKayit() << endl;
        }
        else if (secim == 7) {
            m1.boyutaGoreSirala();
        }
        else if (secim == 8) {
            m1.enEski10();
        }
        else if (secim == 9) {
            int id;
            string not1;
            cout << "ID: ";
            cin >> id;
            cin.ignore();
            cout << "Kritik not: ";
            getline(cin, not1);
            m1.kritikNotEkle(id, not1);
        }
        else if (secim == 10) {
            m1.kritikKayitlariListele();
        }

    } while (secim != 0);
}

void menuModul2() {
    int secim;
    do {
        cout << "\n--- MODUL 2 - OPERASYON GUNLUGU ---" << endl;
        cout << "1. Gunluk kaydi ekle" << endl;
        cout << "2. Kayit ID ye gore listele" << endl;
        cout << "3. Tarih araligindaki islemler" << endl;
        cout << "4. Gunluk rapor" << endl;
        cout << "5. Islem turune gore listele" << endl;
        cout << "0. Geri" << endl;
        cout << "Seciminiz: ";
        cin >> secim;
        cin.ignore();

        if (secim == 1) {
            string tur, tarih, eski, yeni;
            int kid;
            cout << "Islem turu (Ekle/Sil/Guncelle/Dequeue): ";
            getline(cin, tur);
            cout << "Kayit ID: ";
            cin >> kid;
            cin.ignore();
            cout << "Tarih (YYYY-MM-DD HH:MM): ";
            getline(cin, tarih);
            cout << "Onceki deger: ";
            getline(cin, eski);
            cout << "Yeni deger: ";
            getline(cin, yeni);
            m2.logEkle(tur, kid, tarih, eski, yeni);
        }
        else if (secim == 2) {
            int kid;
            cout << "Kayit ID: ";
            cin >> kid;
            cin.ignore();
            m2.kayitIDIleListele(kid);
        }
        else if (secim == 3) {
            string bas, bit;
            cout << "Baslangic tarihi (YYYY-MM-DD): ";
            getline(cin, bas);
            cout << "Bitis tarihi (YYYY-MM-DD): ";
            getline(cin, bit);
            m2.tarihAraligiListele(bas, bit);
        }
        else if (secim == 4) {
            m2.gunlukRapor();
        }
        else if (secim == 5) {
            string tur;
            cout << "Islem turu (Ekle/Sil/Guncelle/Dequeue): ";
            getline(cin, tur);
            m2.islemTuruneGoreListele(tur);
        }

    } while (secim != 0);
}

void menuModul3() {
    int secim;
    do {
        cout << "\n--- MODUL 3 - STACK ---" << endl;
        cout << "1. Gecmisi goster" << endl;
        cout << "2. Undo (son islemi geri al)" << endl;
        cout << "3. Stack derinligi" << endl;
        cout << "4. Son 10 islemi goster" << endl;
        cout << "5. Islem turu analizi" << endl;
        cout << "0. Geri" << endl;
        cout << "Seciminiz: ";
        cin >> secim;
        cin.ignore();

        if (secim == 1 || secim == 4) {
            m3.son10Goster();
        }
        else if (secim == 2) {
            if (!m3.bosmu()) {
                IslemKaydi ik = m3.pop();
                cout << "Geri alindi: " << ik.islemTuru << " ID=" << ik.kayitVerisi.id << endl;
                if (ik.islemTuru == "Sil") {
                    m1.kayitEkleRecord(ik.kayitVerisi);
                    m2.logEkle("Ekle", ik.kayitVerisi.id, "2025-05-01 13:00", "", "undo ile geri eklendi");
                }
            } else {
                cout << "Stack bos, geri alinacak islem yok." << endl;
            }
        }
        else if (secim == 3) {
            m3.getDerinlik();
        }
        else if (secim == 5) {
            m3.islemAnalizi();
        }

    } while (secim != 0);
}

void menuModul4() {
    int secim;
    do {
        cout << "\n--- MODUL 4 - TALEP YONETIMI ---" << endl;
        cout << "1. Yeni talep ekle" << endl;
        cout << "2. Oncelikli talep olustur" << endl;
        cout << "3. Kuyrugu listele" << endl;
        cout << "4. Ilk talebi isle (dequeue)" << endl;
        cout << "5. Ortalama bekleme suresi" << endl;
        cout << "0. Geri" << endl;
        cout << "Seciminiz: ";
        cin >> secim;
        cin.ignore();

        if (secim == 1) {
            string baslik, kategori, oncelik, zaman;
            double boyut;
            cout << "Urun adi: ";
            getline(cin, baslik);
            cout << "Kategori: ";
            getline(cin, kategori);
            cout << "Boyut (KB): ";
            cin >> boyut;
            cin.ignore();
            cout << "Oncelik (dusuk/orta/yuksek): ";
            getline(cin, oncelik);
            cout << "Zaman (YYYY-MM-DD HH:MM): ";
            getline(cin, zaman);
            m4.talepEkle(baslik, kategori, boyut, oncelik, zaman);
        }
        else if (secim == 2) {
            string baslik, kategori, zaman;
            double boyut;
            cout << "Urun adi: ";
            getline(cin, baslik);
            cout << "Kategori: ";
            getline(cin, kategori);
            cout << "Boyut (KB): ";
            cin >> boyut;
            cin.ignore();
            cout << "Zaman: ";
            getline(cin, zaman);
            m4.oncelikliTalepOlustur(baslik, kategori, boyut, zaman);
        }
        else if (secim == 3) {
            m4.kuyrukListele();
        }
        else if (secim == 4) {
            if (!m4.bosmu()) {
                Talep t = m4.dequeue();
                m1.kayitEkle(t.baslik, t.kategori, t.boyut, t.talepZamani.substr(0,10), t.oncelikAdi, "Aktif", 0.0);
                m2.logEkle("Dequeue", t.talepID, t.talepZamani);
                Record r;
                r.id = t.talepID;
                r.baslik = t.baslik;
                m3.push("Dequeue", r, "kuyruktan islendi");
            } else {
                cout << "Kuyruk bos." << endl;
            }
        }
        else if (secim == 5) {
            cout << "Ortalama bekleme suresi: " << m4.ortBeklemeSuresi() << " birim" << endl;
        }

    } while (secim != 0);
}

void menuModul5() {
    int secim;
    do {
        cout << "\n--- MODUL 5 - TREE ---" << endl;
        cout << "1. Tarihe gore agac kur" << endl;
        cout << "2. Onceliğe gore agac kur" << endl;
        cout << "3. Puan araligi filtrele" << endl;
        cout << "4. Agac yuksekligi" << endl;
        cout << "5. Tarih trend analizi" << endl;
        cout << "0. Geri" << endl;
        cout << "Seciminiz: ";
        cin >> secim;
        cin.ignore();

        // modul1 den kayitlari al
        vector<Record> kayitlar;
        Node* iter = m1.getHead();
        while (iter != nullptr) {
            kayitlar.push_back(iter->data);
            iter = iter->next;
        }

        if (kayitlar.empty() && secim != 0) {
            cout << "Kayit yok, once modul 1 den kayit ekleyin." << endl;
            continue;
        }

        if (secim == 1) {
            m5.tarihAğacıKur(kayitlar);
        }
        else if (secim == 2) {
            m5.oncelikAgaciKur(kayitlar);
        }
        else if (secim == 3) {
            double mn, mx;
            cout << "Min puan: ";
            cin >> mn;
            cin.ignore();
            cout << "Max puan: ";
            cin >> mx;
            cin.ignore();
            m5.puanAraligiFiltrele(kayitlar, mn, mx);
        }
        else if (secim == 4) {
            cout << "Agac yuksekligi: " << m5.agacYuksekligi() << endl;
        }
        else if (secim == 5) {
            int pivot;
            cout << "Pivot yil (ornek: 2020): ";
            cin >> pivot;
            cin.ignore();
            m5.tarihTrendAnalizi(kayitlar, pivot);
        }

    } while (secim != 0);
}

void menuModul6() {
    int secim;
    do {
        cout << "\n--- MODUL 6 - HASH TABLOSU ---" << endl;
        cout << "1. ID den puan bul" << endl;
        cout << "2. Kategori kayit sayisi" << endl;
        cout << "3. Oncelik analizi" << endl;
        cout << "4. Collision sayisi" << endl;
        cout << "5. Load factor" << endl;
        cout << "0. Geri" << endl;
        cout << "Seciminiz: ";
        cin >> secim;
        cin.ignore();

        vector<Record> kayitlar;
        Node* iter = m1.getHead();
        while (iter != nullptr) {
            kayitlar.push_back(iter->data);
            iter = iter->next;
        }

        if (!kayitlar.empty()) {
            m6.tabloYukle(kayitlar);
        }

        if (secim == 1) {
            int id;
            cout << "ID: ";
            cin >> id;
            cin.ignore();
            m6.iddenPuanBul(id);
        }
        else if (secim == 2) {
            string kat;
            cout << "Kategori: ";
            getline(cin, kat);
            m6.kategoriBazliSayim(kayitlar, kat);
        }
        else if (secim == 3) {
            m6.oncelikYogunlukAnalizi(kayitlar);
        }
        else if (secim == 4) {
            m6.collisionRaporu();
        }
        else if (secim == 5) {
            m6.loadFaktorHesapla();
        }

    } while (secim != 0);
}

void menuModul7() {
    int secim;
    do {
        cout << "\n--- MODUL 7 - VERI SIKISTIRMA ---" << endl;
        cout << "1. Frekans analizi" << endl;
        cout << "2. Huffman" << endl;
        cout << "3. LZW" << endl;
        cout << "4. Shannon-Fano" << endl;
        cout << "5. Hepsini karsilastir" << endl;
        cout << "0. Geri" << endl;
        cout << "Seciminiz: ";
        cin >> secim;
        cin.ignore();

        if (secim >= 1 && secim <= 5) {
            string veri;
            cout << "Metin girin: ";
            getline(cin, veri);
            if (veri.empty()) {
                cout << "Bos metin girdiniz." << endl;
            } else {
                if (secim == 1) m7.frekansRaporla(veri);
                else if (secim == 2) m7.huffmanSikistir(veri);
                else if (secim == 3) m7.lzwSikistir(veri);
                else if (secim == 4) m7.shannonFanoSikistir(veri);
                else if (secim == 5) m7.sikistirmaKarsilastir(veri);
            }
        }

    } while (secim != 0);
}

void menuModul8() {
    int secim;
    do {
        cout << "\n--- MODUL 8 - PERFORMANS ANALIZI ---" << endl;
        cout << "1. Son 10 erisilen kayit" << endl;
        cout << "2. Binary search vs linear search" << endl;
        cout << "3. Modul sureleri" << endl;
        cout << "4. Ortalama sure" << endl;
        cout << "5. En hizli veri yapisi" << endl;
        cout << "0. Geri" << endl;
        cout << "Seciminiz: ";
        cin >> secim;
        cin.ignore();

        if (secim == 1) {
            m8.son10Erisim();
        }
        else if (secim == 2) {
            vector<Record> kayitlar;
            Node* iter = m1.getHead();
            while (iter != nullptr) {
                kayitlar.push_back(iter->data);
                iter = iter->next;
            }
            if (kayitlar.empty()) {
                cout << "Kayit yok." << endl;
            } else {
                int id;
                cout << "Aranacak ID: ";
                cin >> id;
                cin.ignore();
                m8.aramaKarsilastir(kayitlar, id);
            }
        }
        else if (secim == 3) {
            m8.modulSurelerRaporu();
        }
        else if (secim == 4) {
            m8.ortSureHesapla();
        }
        else if (secim == 5) {
            m8.enHizliYapiBelirle();
        }

    } while (secim != 0);
}

int main() {
    cout << "E-Ticaret Sistemi baslatiliyor..." << endl;

    // basta ornek veriler ekleniyor
    m1.kayitEkle("iPhone 15 Pro", "Elektronik", 245.5, "2024-03-15", "yuksek", "Aktif", 4.8);
    m1.kayitEkle("Kot Pantolon", "Giyim", 12.3, "2023-11-20", "orta", "Aktif", 3.9);
    m1.kayitEkle("Python Kitabi", "Kitap", 8.1, "2022-06-10", "dusuk", "Arsiv", 4.5);
    m1.kayitEkle("Bluetooth Kulaklik", "Elektronik", 78.4, "2024-01-05", "yuksek", "Aktif", 4.2);
    m1.kayitEkle("Organik Kahve", "Gida", 3.2, "2023-09-01", "orta", "Aktif", 4.7);
    m1.kayitEkle("Akilli Saat", "Elektronik", 156.0, "2024-02-28", "yuksek", "Islemde", 4.4);
    m1.kayitEkle("Spor Ayakkabi", "Giyim", 18.9, "2023-07-14", "orta", "Aktif", 3.7);
    m1.kayitEkle("Tablet Bilgisayar", "Elektronik", 320.0, "2019-12-01", "yuksek", "Arsiv", 4.1);
    m1.kayitEkle("Cay Seti", "Gida", 5.5, "2021-04-22", "dusuk", "Aktif", 4.6);
    m1.kayitEkle("Kosu Bandi", "Spor", 980.0, "2023-08-30", "yuksek", "Aktif", 4.3, "Buyuk urun kargo ucreti var");

    m2.logEkle("Ekle", 1, "2024-03-15 09:00");
    m2.logEkle("Ekle", 2, "2023-11-20 14:30");
    m2.logEkle("Guncelle", 3, "2025-01-10 11:00", "4.3", "4.5");

    m4.talepEkle("Gaming Mouse", "Elektronik", 45.0, "yuksek", "2025-05-01 08:00");
    m4.talepEkle("Yagmur Montu", "Giyim", 22.0, "orta", "2025-05-01 08:30");
    m4.talepEkle("Vitamin C", "Gida", 4.0, "dusuk", "2025-05-01 09:00");

    Record r;
    r.id = 1;
    r.baslik = "iPhone 15 Pro";
    r.kategori = "Elektronik";
    m3.push("Ekle", r, "ilk urun");

    cout << "Veriler yuklendi." << endl;

    int secim;
    do {
        cout << "\n=== ANA MENU ===" << endl;
        cout << "1. Modul 1 - Ana Kayit Yonetimi" << endl;
        cout << "2. Modul 2 - Operasyon Gunlugu" << endl;
        cout << "3. Modul 3 - Stack" << endl;
        cout << "4. Modul 4 - Talep Yonetimi" << endl;
        cout << "5. Modul 5 - Tree" << endl;
        cout << "6. Modul 6 - Hash Tablosu" << endl;
        cout << "7. Modul 7 - Veri Sikistirma" << endl;
        cout << "8. Modul 8 - Performans Analizi" << endl;
        cout << "0. Cikis" << endl;
        cout << "Seciminiz: ";
        cin >> secim;
        cin.ignore();

        if (secim == 1) menuModul1();
        else if (secim == 2) menuModul2();
        else if (secim == 3) menuModul3();
        else if (secim == 4) menuModul4();
        else if (secim == 5) menuModul5();
        else if (secim == 6) menuModul6();
        else if (secim == 7) menuModul7();
        else if (secim == 8) menuModul8();
        else if (secim == 0) cout << "Cikis yapiliyor." << endl;
        else cout << "Yanlis secim." << endl;

    } while (secim != 0);

    return 0;
}
