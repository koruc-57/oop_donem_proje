#include "KomisyonUyesi.h"

#include "StajDegerlendirme.h"
#include "StajSonlandirma.h"

#include <unordered_map>

KomisyonUyesi::KomisyonUyesi(const KomisyonKaydi& kayit, DosyaYoneticisi& dosya)
    : Kullanici(kayit.kullaniciAdi, kayit.sifre, kayit.ad, kayit.soyad, dosya) {}

void KomisyonUyesi::menuGoster() {
    while (true) {
        std::cout << "\n======== STAJ KOMISYONU PANELI ========\n"
                  << "1. Bekleyen Basvurulari Listele\n"
                  << "2. Basvuru Detaylarini Goruntule\n"
                  << "3. Basvuruyu Onayla\n"
                  << "4. Basvuruyu Iade Et\n"
                  << "5. Sonlandirma Taleplerini Listele\n"
                  << "6. Sonlandirma Talebini Incele\n"
                  << "7. Staj Degerlendirmesi Yap\n"
                  << "8. Staj Sonuclarini Listele\n"
                  << "0. Cikis\n"
                  << "Seciminiz: ";

        int secim = -1;
        if (std::cin.eof()) {
            break;
        }
        if (!tamSayiOku(std::cin, secim)) {
            if (std::cin.eof()) {
                break;
            }
            std::cout << "HATA: Lutfen gecerli bir menu numarasi giriniz.\n";
            continue;
        }

        switch (secim) {
            case 1:
                bekleyenBasvurulariListele(std::cout);
                break;
            case 2:
                basvuruDetaylariniGoruntule(std::cin, std::cout);
                break;
            case 3:
                basvuruyuOnayla(std::cin, std::cout);
                break;
            case 4:
                basvuruyuIadeEt(std::cin, std::cout);
                break;
            case 5:
                sonlandirmaTalepleriniListele(std::cout);
                break;
            case 6:
                sonlandirmaTalebiniIncele(std::cin, std::cout);
                break;
            case 7:
                stajDegerlendirmesiYap(std::cin, std::cout);
                break;
            case 8:
                stajSonuclariniListele(std::cout);
                break;
            case 0:
                std::cout << "Komisyon panelinden cikis yapildi.\n";
                return;
            default:
                std::cout << "HATA: Gecersiz secim. Lutfen 0-8 arasi bir deger giriniz.\n";
                break;
        }
    }
}

static std::string ogrenciAdSoyadBul(const DosyaYoneticisi& dosya, const std::string& ogrNo) {
    std::vector<OgrenciKaydi> ogrenciler;
    std::string hata;
    if (dosya.ogrencileriOku(ogrenciler, hata)) {
        for (const OgrenciKaydi& o : ogrenciler) {
            if (o.ogrNo == ogrNo) {
                return o.ad + " " + o.soyad;
            }
        }
    }
    return ogrNo;
}

void KomisyonUyesi::bekleyenBasvurulariListele(std::ostream& out) const {
    std::vector<StajBasvurusu> basvurular;
    std::string hata;
    if (!dosya_.basvurulariOku(basvurular, hata)) {
        out << "UYARI: " << hata << '\n';
        return;
    }

    out << "\n--- Bekleyen Basvurular (BASVURU_BEKLIYOR) ---\n";
    bool var = false;
    for (const StajBasvurusu& b : basvurular) {
        if (b.getDurum() == StajBasvurusu::DURUM_BASVURU_BEKLIYOR) {
            var = true;
            b.ozetYazdir(out);
        }
    }
    if (!var) {
        out << "Bekleyen basvuru bulunmamaktadir.\n";
    }
}

void KomisyonUyesi::basvuruDetaylariniGoruntule(std::istream& in, std::ostream& out) const {
    std::vector<StajBasvurusu> basvurular;
    std::string hata;
    if (!dosya_.basvurulariOku(basvurular, hata)) {
        out << hata << '\n';
        return;
    }

    out << "Basvuru No: ";
    int bNo = 0;
    if (!tamSayiOku(in, bNo)) {
        out << "HATA: Gecersiz basvuru numarasi.\n";
        return;
    }

    for (const StajBasvurusu& b : basvurular) {
        if (b.getBasvuruNo() == bNo) {
            out << "Ogrenci Ad Soyad     : " << ogrenciAdSoyadBul(dosya_, b.getOgrNo()) << '\n';
            b.detayYazdir(out);
            return;
        }
    }
    out << "HATA: Basvuru bulunamadi: " << bNo << '\n';
}

void KomisyonUyesi::basvuruyuOnayla(std::istream& in, std::ostream& out) {
    bekleyenBasvurulariListele(out);

    std::vector<StajBasvurusu> basvurular;
    std::string hata;
    if (!dosya_.basvurulariOku(basvurular, hata)) {
        return;
    }

    out << "Incelemek istediginiz Basvuru No (iptal icin 0): ";
    int bNo = 0;
    if (!tamSayiOku(in, bNo)) {
        out << "HATA: Gecersiz basvuru numarasi.\n";
        return;
    }
    if (bNo == 0) {
        return;
    }

    StajBasvurusu* hedef = nullptr;
    for (StajBasvurusu& b : basvurular) {
        if (b.getBasvuruNo() == bNo) {
            hedef = &b;
            break;
        }
    }
    if (!hedef) {
        out << "HATA: Basvuru bulunamadi: " << bNo << '\n';
        return;
    }
    if (hedef->getDurum() != StajBasvurusu::DURUM_BASVURU_BEKLIYOR) {
        out << "HATA: Yalnizca BASVURU_BEKLIYOR durumundaki basvurular onaylanabilir (mevcut: "
            << hedef->getDurum() << ").\n";
        return;
    }

    // Odev Bolum 6.1 ornek ekrani
    out << '\n';
    hedef->komisyonOnayBaslikYazdir(out, ogrenciAdSoyadBul(dosya_, hedef->getOgrNo()));
    out << "1. Onayla\n"
        << "2. Iade Et\n"
        << "Seciminiz: ";

    int karar = 0;
    if (!tamSayiOku(in, karar)) {
        out << "HATA: Gecersiz secim.\n";
        return;
    }

    if (karar == 1) {
        hedef->setDurum(StajBasvurusu::DURUM_BASVURU_ONAYLANDI);
        hedef->setBasvuruIadeGerekce("");
        if (!dosya_.basvuruGuncelle(*hedef, hata)) {
            out << hata << '\n';
            return;
        }
        if (!dosya_.sonlandirmaSablonuOlustur(*hedef, hata)) {
            out << "UYARI: Basvuru onaylandi ancak sonlandirma dosyasi olusturulamadi: " << hata << '\n';
            return;
        }
        out << "Basvuru onaylandi (BASVURU_ONAYLANDI).\n"
            << "Sonlandirma dosyasi olusturuldu: "
            << dosya_.getVeriDizini() << "/sonlandirma_" << hedef->getBasvuruNo() << ".txt\n";
    } else if (karar == 2) {
        out << "Iade Gerekcesi:\n";
        std::string gerekce;
        if (!satirOku(in, gerekce) || gerekce.empty()) {
            out << "HATA: Iade gerekcesi bos olamaz. Islem iptal edildi.\n";
            return;
        }
        hedef->setDurum(StajBasvurusu::DURUM_BASVURU_IADE);
        hedef->setBasvuruIadeGerekce(gerekce);
        if (!dosya_.basvuruGuncelle(*hedef, hata)) {
            out << hata << '\n';
            return;
        }
        out << "Basvuru ogrenciye iade edildi.\n";
    } else {
        out << "HATA: Gecersiz secim. Islem iptal edildi.\n";
    }
}

void KomisyonUyesi::basvuruyuIadeEt(std::istream& in, std::ostream& out) {
    bekleyenBasvurulariListele(out);

    std::vector<StajBasvurusu> basvurular;
    std::string hata;
    if (!dosya_.basvurulariOku(basvurular, hata)) {
        return;
    }

    out << "Iade etmek istediginiz Basvuru No (iptal icin 0): ";
    int bNo = 0;
    if (!tamSayiOku(in, bNo)) {
        out << "HATA: Gecersiz basvuru numarasi.\n";
        return;
    }
    if (bNo == 0) {
        return;
    }

    StajBasvurusu* hedef = nullptr;
    for (StajBasvurusu& b : basvurular) {
        if (b.getBasvuruNo() == bNo) {
            hedef = &b;
            break;
        }
    }
    if (!hedef) {
        out << "HATA: Basvuru bulunamadi: " << bNo << '\n';
        return;
    }
    if (hedef->getDurum() != StajBasvurusu::DURUM_BASVURU_BEKLIYOR) {
        out << "HATA: Yalnizca BASVURU_BEKLIYOR durumundaki basvurular iade edilebilir (mevcut: "
            << hedef->getDurum() << ").\n";
        return;
    }

    out << "Iade Gerekcesi:\n";
    std::string gerekce;
    if (!satirOku(in, gerekce) || gerekce.empty()) {
        out << "HATA: Iade gerekcesi bos olamaz. Islem iptal edildi.\n";
        return;
    }

    hedef->setDurum(StajBasvurusu::DURUM_BASVURU_IADE);
    hedef->setBasvuruIadeGerekce(gerekce);
    if (!dosya_.basvuruGuncelle(*hedef, hata)) {
        out << hata << '\n';
        return;
    }
    out << "Basvuru ogrenciye iade edildi (BASVURU_IADE).\n";
}

void KomisyonUyesi::sonlandirmaTalepleriniListele(std::ostream& out) const {
    std::vector<StajBasvurusu> basvurular;
    std::string hata;
    if (!dosya_.basvurulariOku(basvurular, hata)) {
        out << "UYARI: " << hata << '\n';
        return;
    }

    out << "\n--- Sonlandirma Talepleri (SONLANDIRMA_BEKLIYOR) ---\n";
    bool var = false;
    for (const StajBasvurusu& b : basvurular) {
        if (b.getDurum() == StajBasvurusu::DURUM_SONLANDIRMA_BEKLIYOR) {
            var = true;
            b.ozetYazdir(out);
        }
    }
    if (!var) {
        out << "Bekleyen sonlandirma talebi bulunmamaktadir.\n";
    }
}

void KomisyonUyesi::sonlandirmaTalebiniIncele(std::istream& in, std::ostream& out) {
    sonlandirmaTalepleriniListele(out);

    std::vector<StajBasvurusu> basvurular;
    std::string hata;
    if (!dosya_.basvurulariOku(basvurular, hata)) {
        return;
    }

    out << "Incelemek istediginiz Basvuru No (iptal icin 0): ";
    int bNo = 0;
    if (!tamSayiOku(in, bNo)) {
        out << "HATA: Gecersiz basvuru numarasi.\n";
        return;
    }
    if (bNo == 0) {
        return;
    }

    StajBasvurusu* hedef = nullptr;
    for (StajBasvurusu& b : basvurular) {
        if (b.getBasvuruNo() == bNo) {
            hedef = &b;
            break;
        }
    }
    if (!hedef) {
        out << "HATA: Basvuru bulunamadi: " << bNo << '\n';
        return;
    }
    if (hedef->getDurum() != StajBasvurusu::DURUM_SONLANDIRMA_BEKLIYOR) {
        out << "HATA: Yalnizca SONLANDIRMA_BEKLIYOR durumundaki talepler incelenebilir (mevcut: "
            << hedef->getDurum() << ").\n";
        return;
    }

    out << "\nOgrenci Ad Soyad     : " << ogrenciAdSoyadBul(dosya_, hedef->getOgrNo()) << '\n';
    hedef->detayYazdir(out);

    StajSonlandirma sonl;
    if (dosya_.sonlandirmaOku(bNo, sonl, hata)) {
        sonl.detayYazdir(out);
        if (!sonl.isAlanlarTam()) {
            out << "UYARI: Sonlandirma dosyasinda eksik/gecersiz alanlar var:\n";
            for (const std::string& e : sonl.getEksikAlanlar()) {
                out << " - " << e << '\n';
            }
        }
    } else {
        out << "UYARI: " << hata << '\n';
    }

    out << "1. Uygun (Degerlendirme Asamasina Al)\n"
        << "2. Iade Et\n"
        << "Seciminiz: ";

    int karar = 0;
    if (!tamSayiOku(in, karar)) {
        out << "HATA: Gecersiz secim.\n";
        return;
    }

    if (karar == 1) {
        if (!sonl.isAlanlarTam()) {
            out << "HATA: Sonlandirma dosyasi eksik veya okunamadi; degerlendirme asamasina alinamadi.\n";
            return;
        }
        out << "Sonlandirma talebi uygun bulundu ve degerlendirme asamasina alindi "
               "(Menu 7 ile degerlendirme yapabilirsiniz).\n";
    } else if (karar == 2) {
        out << "Sonlandirma Iade Gerekcesi:\n";
        std::string gerekce;
        if (!satirOku(in, gerekce) || gerekce.empty()) {
            out << "HATA: Iade gerekcesi bos olamaz. Islem iptal edildi.\n";
            return;
        }
        hedef->setDurum(StajBasvurusu::DURUM_SONLANDIRMA_IADE);
        hedef->setSonlandirmaIadeGerekce(gerekce);
        if (!dosya_.basvuruGuncelle(*hedef, hata)) {
            out << hata << '\n';
            return;
        }
        out << "Sonlandirma talebi ogrenciye iade edildi (SONLANDIRMA_IADE).\n";
    } else {
        out << "HATA: Gecersiz secim. Islem iptal edildi.\n";
    }
}

void KomisyonUyesi::stajDegerlendirmesiYap(std::istream& in, std::ostream& out) {
    std::vector<StajBasvurusu> basvurular;
    std::string hata;
    if (!dosya_.basvurulariOku(basvurular, hata)) {
        out << hata << '\n';
        return;
    }

    out << "\n--- Degerlendirmeye Uygun Basvurular ---\n";
    bool var = false;
    for (const StajBasvurusu& b : basvurular) {
        if (b.getDurum() == StajBasvurusu::DURUM_SONLANDIRMA_BEKLIYOR ||
            b.getDurum() == StajBasvurusu::DURUM_STAJ_DEGERLENDIRILDI) {
            var = true;
            b.ozetYazdir(out);
        }
    }
    if (!var) {
        out << "Degerlendirilebilecek basvuru bulunmamaktadir.\n";
        return;
    }

    out << "Degerlendirmek istediginiz Basvuru No (iptal icin 0): ";
    int bNo = 0;
    if (!tamSayiOku(in, bNo)) {
        out << "HATA: Gecersiz basvuru numarasi.\n";
        return;
    }
    if (bNo == 0) {
        return;
    }

    StajBasvurusu* hedef = nullptr;
    for (StajBasvurusu& b : basvurular) {
        if (b.getBasvuruNo() == bNo) {
            hedef = &b;
            break;
        }
    }
    if (!hedef) {
        out << "HATA: Basvuru bulunamadi: " << bNo << '\n';
        return;
    }
    if (hedef->getDurum() != StajBasvurusu::DURUM_SONLANDIRMA_BEKLIYOR &&
        hedef->getDurum() != StajBasvurusu::DURUM_STAJ_DEGERLENDIRILDI) {
        out << "HATA: Yalnizca SONLANDIRMA_BEKLIYOR veya STAJ_DEGERLENDIRILDI durumundaki "
               "basvurular degerlendirilebilir (mevcut: "
            << hedef->getDurum() << ").\n";
        return;
    }

    StajSonlandirma sonl;
    if (!dosya_.sonlandirmaOku(bNo, sonl, hata)) {
        out << hata << '\n';
        return;
    }
    if (!sonl.isAlanlarTam()) {
        out << "HATA [SONL-02]: Sonlandirma dosyasinda eksik/gecersiz alanlar bulundugu icin degerlendirme yapilamaz.\n";
        return;
    }
    if (!StajDegerlendirme::puanGecerliMi(sonl.getIsYeriPuani())) {
        out << "HATA [DEGER-01]: Sonlandirma dosyasindaki isYeriPuani 0-100 araliginda olmalidir.\n";
        return;
    }
    if (sonl.getFiiliStajGunu() <= 0) {
        out << "HATA [SONL-05]: Fiili staj gunu pozitif olmalidir.\n";
        return;
    }

    out << "Is yeri puani (sonlandirma dosyasindan): " << sonl.getIsYeriPuani() << '\n';

    auto puanSor = [&](const std::string& etiket, int& cikti) -> bool {
        for (int deneme = 0; deneme < 3; ++deneme) {
            out << etiket << " (0-100 tam sayi): ";
            if (!tamSayiOku(in, cikti)) {
                if (in.eof()) {
                    return false;
                }
                out << "HATA [DEGER-01]: Puan 0-100 arasinda tam sayi olmalidir.\n";
                continue;
            }
            if (!StajDegerlendirme::puanGecerliMi(cikti)) {
                out << "HATA [DEGER-01]: Puan 0-100 araligi disinda olamaz (" << cikti << ").\n";
                continue;
            }
            return true;
        }
        out << "HATA: Gecerli puan girilmedigi icin degerlendirme iptal edildi.\n";
        return false;
    };

    int pProje = 0;
    int pDuzen = 0;
    int pSunum = 0;
    int pIcerik = 0;
    int pMulakat = 0;

    if (!puanSor("Proje puani (%15)", pProje) ||
        !puanSor("Duzen puani (%5)", pDuzen) ||
        !puanSor("Sunum puani (%5)", pSunum) ||
        !puanSor("Icerik puani (%15)", pIcerik) ||
        !puanSor("Mulakat puani (%40)", pMulakat)) {
        return;
    }

    // Takvim uzerinden guncel is gununu hesapla (D3)
    std::vector<Tarih> tatiller;
    if (!dosya_.resmiTatilleriOku(tatiller, hata)) {
        tatiller.clear();
    }
    int takvimHesapGun = Tarih::isGunuSay(hedef->getBaslangic(), hedef->getBitis(),
                                          hedef->isCumartesiCalisir(), tatiller);
    if (takvimHesapGun < 0) {
        takvimHesapGun = hedef->getHesaplananGun();
    }

    StajDegerlendirme deger(bNo, pProje, pDuzen, pSunum, pIcerik, pMulakat, sonl.getIsYeriPuani());
    int gD = 0;
    int gK = 0;
    if (!deger.hesapla(hedef->getHesaplananGun(), takvimHesapGun, sonl.getFiiliStajGunu(), gD, gK, hata)) {
        out << hata << '\n';
        return;
    }

    // D9: Ayni basvuru yeniden degerlendirilirse eski kabul edilen gun cikarilir (fark uygulanir)
    std::vector<StajSonucKaydi> mevcutSonuclar;
    if (!dosya_.sonuclariOku(mevcutSonuclar, hata)) {
        mevcutSonuclar.clear();
    }
    bool yeniden = false;
    int eskiKabul = 0;
    for (const StajSonucKaydi& s : mevcutSonuclar) {
        if (s.basvuruNo == bNo) {
            yeniden = true;
            eskiKabul = s.kabulEdilenGun;
            break;
        }
    }
    int fark = gK - eskiKabul;

    // Ogrenci kaydini bul ve toplam kabul edilen gunu guncelle
    std::vector<OgrenciKaydi> ogrenciler;
    if (!dosya_.ogrencileriOku(ogrenciler, hata)) {
        out << hata << '\n';
        return;
    }
    std::string ogrAd = hedef->getOgrNo();
    std::string ogrSoyad;
    bool ogrBulundu = false;
    for (OgrenciKaydi& o : ogrenciler) {
        if (o.ogrNo == hedef->getOgrNo()) {
            ogrAd = o.ad;
            ogrSoyad = o.soyad;
            o.oncekiKabulEdilenGun += fark;
            if (o.oncekiKabulEdilenGun < 0) {
                o.oncekiKabulEdilenGun = 0;
            }
            ogrBulundu = true;
            break;
        }
    }

    StajSonucKaydi sonuc;
    sonuc.ogrNo = hedef->getOgrNo();
    sonuc.ad = ogrAd;
    sonuc.soyad = ogrSoyad;
    sonuc.basvuruNo = bNo;
    sonuc.kurum = hedef->getKurumAdi();
    sonuc.basvurulanGun = hedef->getTalepEdilenGun();
    sonuc.hesaplananGun = takvimHesapGun;
    sonuc.fiiliGun = sonl.getFiiliStajGunu();
    sonuc.kabulEdilenGun = gK;

    if (!dosya_.degerlendirmeKaydet(deger, hata)) {
        out << hata << '\n';
        return;
    }
    if (!dosya_.sonucKaydet(sonuc, hata)) {
        out << hata << '\n';
        return;
    }
    hedef->setDurum(StajBasvurusu::DURUM_STAJ_DEGERLENDIRILDI);
    if (!dosya_.basvuruGuncelle(*hedef, hata)) {
        out << hata << '\n';
        return;
    }
    if (ogrBulundu && !dosya_.ogrencileriYaz(ogrenciler, hata)) {
        out << hata << '\n';
        return;
    }

    out << "\n--- Degerlendirme Tamamlandi ---\n";
    deger.detayYazdirKomisyon(out, gK);
    out << "Degerlendirilen Gun (G_d): " << gD << '\n';
    if (yeniden) {
        out << "BILGI [D9]: Yeniden degerlendirme yapildi (eski kabul: " << eskiKabul
            << ", yeni kabul: " << gK << ", fark: " << fark << ").\n";
    }
}

void KomisyonUyesi::stajSonuclariniListele(std::ostream& out) const {
    std::vector<StajSonucKaydi> sonuclar;
    std::string hata;
    if (!dosya_.sonuclariOku(sonuclar, hata)) {
        out << "UYARI: " << hata << '\n';
        return;
    }

    std::vector<StajDegerlendirme> degerler;
    std::unordered_map<int, StajDegerlendirme> degerHarita;
    if (dosya_.degerlendirmeleriOku(degerler, hata)) {
        for (const StajDegerlendirme& d : degerler) {
            degerHarita[d.getBasvuruNo()] = d;
        }
    }

    out << "\n--- Staj Sonuclari (Komisyon Gorunumu) ---\n";
    if (sonuclar.empty()) {
        out << "Kayitli staj sonucu bulunmamaktadir.\n";
        return;
    }

    for (const StajSonucKaydi& s : sonuclar) {
        out << "----------------------------------------\n"
            << "Basvuru No         : " << s.basvuruNo << '\n'
            << "Ogrenci            : " << s.ogrNo << " - " << s.ad << ' ' << s.soyad << '\n'
            << "Kurum              : " << s.kurum << '\n'
            << "Basvurulan Gun     : " << s.basvurulanGun << '\n'
            << "Hesaplanan Is Gunu : " << s.hesaplananGun << '\n'
            << "Fiili Staj Gunu    : " << s.fiiliGun << '\n'
            << "Kabul Edilen Gun   : " << s.kabulEdilenGun << '\n';
        auto it = degerHarita.find(s.basvuruNo);
        if (it != degerHarita.end()) {
            const StajDegerlendirme& d = it->second;
            int tam = d.getPX100() / 100;
            int kesir = d.getPX100() % 100;
            out << "Puanlar            : Proje=" << d.getPProje()
                << ", Duzen=" << d.getPDuzen()
                << ", Sunum=" << d.getPSunum()
                << ", Icerik=" << d.getPIcerik()
                << ", Mulakat=" << d.getPMulakat()
                << ", IsYeri=" << d.getPIsYeri()
                << " (P=" << tam << '.' << (kesir < 10 ? "0" : "") << kesir << ")\n";
        }
    }
    out << "----------------------------------------\n";
}
