#include "DosyaYoneticisi.h"
#include "KomisyonUyesi.h"
#include "Kullanici.h"
#include "Ogrenci.h"

#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace {
bool satirOkuAna(std::string& cikti) {
    if (!std::getline(std::cin, cikti)) {
        cikti.clear();
        return false;
    }
    if (!cikti.empty() && cikti.back() == '\r') {
        cikti.pop_back();
    }
    cikti = DosyaYoneticisi::trim(cikti);
    return true;
}

bool ogrenciGiris(DosyaYoneticisi& dosya, std::unique_ptr<Kullanici>& kullanici) {
    std::vector<OgrenciKaydi> ogrenciler;
    std::string hata;
    if (!dosya.ogrencileriOku(ogrenciler, hata)) {
        std::cout << hata << '\n';
        return false;
    }

    std::cout << "Ogrenci No: ";
    std::string ogrNo;
    if (!satirOkuAna(ogrNo) || ogrNo.empty()) {
        std::cout << "HATA: Ogrenci numarasi bos olamaz.\n";
        return false;
    }

    for (const OgrenciKaydi& o : ogrenciler) {
        if (o.ogrNo == ogrNo) {
            kullanici = std::make_unique<Ogrenci>(o, dosya);
            std::cout << "Hos geldiniz, " << kullanici->getAdSoyad() << ".\n";
            return true;
        }
    }

    std::cout << "HATA: Ogrenci numarasi bulunamadi (" << ogrNo << ").\n";
    return false;
}

bool komisyonGiris(DosyaYoneticisi& dosya, std::unique_ptr<Kullanici>& kullanici) {
    std::vector<KomisyonKaydi> uyeler;
    std::string hata;
    if (!dosya.komisyonOku(uyeler, hata)) {
        std::cout << hata << '\n';
        return false;
    }

    std::cout << "Kullanici Adi: ";
    std::string kAdi;
    if (!satirOkuAna(kAdi) || kAdi.empty()) {
        std::cout << "HATA: Kullanici adi bos olamaz.\n";
        return false;
    }

    std::cout << "Sifre: ";
    std::string sifre;
    if (!satirOkuAna(sifre)) {
        std::cout << "HATA: Sifre okunamadi.\n";
        return false;
    }

    for (const KomisyonKaydi& u : uyeler) {
        if (u.kullaniciAdi == kAdi && u.sifre == sifre) {
            kullanici = std::make_unique<KomisyonUyesi>(u, dosya);
            std::cout << "Hos geldiniz, " << kullanici->getAdSoyad() << ".\n";
            return true;
        }
    }

    std::cout << "HATA: Hatali kullanici adi veya sifre.\n";
    return false;
}
} // namespace

int main(int argc, char* argv[]) {
    std::string veriDizini = "data";
    if (argc >= 2 && argv[1] != nullptr && argv[1][0] != '\0') {
        veriDizini = argv[1];
    }

    DosyaYoneticisi dosya(veriDizini);

    while (true) {
        std::cout << "\n========================================\n"
                  << "STAJ YONETIM SISTEMI\n"
                  << "========================================\n"
                  << "1. Ogrenci Girisi\n"
                  << "2. Staj Komisyonu Girisi\n"
                  << "0. Cikis\n"
                  << "Seciminiz: ";

        std::string secimStr;
        if (!satirOkuAna(secimStr)) {
            break;
        }

        int secim = -1;
        if (!DosyaYoneticisi::tamSayiCevir(secimStr, secim)) {
            std::cout << "HATA: Lutfen gecerli bir secim giriniz (0, 1 veya 2).\n";
            continue;
        }

        if (secim == 0) {
            std::cout << "Programdan cikiliyor.\n";
            break;
        }

        std::unique_ptr<Kullanici> oturum;
        bool girisBasarili = false;
        if (secim == 1) {
            girisBasarili = ogrenciGiris(dosya, oturum);
        } else if (secim == 2) {
            girisBasarili = komisyonGiris(dosya, oturum);
        } else {
            std::cout << "HATA: Gecersiz secim. Lutfen 0, 1 veya 2 giriniz.\n";
            continue;
        }

        if (girisBasarili && oturum) {
            // Calisan polimorfizm cagrisi (D8): temel sinif pointer uzerinden sanal menuGoster()
            Kullanici* k = oturum.get();
            k->menuGoster();
        }
    }

    return 0;
}
