#include "Ogrenci.h"

#include "StajDegerlendirme.h"
#include "StajSonlandirma.h"

Ogrenci::Ogrenci(const OgrenciKaydi& kayit, DosyaYoneticisi& dosya)
    : Kullanici(kayit.ogrNo, "", kayit.ad, kayit.soyad, dosya),
      bolum_(kayit.bolum),
      tamamlananYariyil_(kayit.tamamlananYariyil),
      oncekiKabulEdilenGun_(kayit.oncekiKabulEdilenGun),
      dersleriTamamladi_(kayit.dersleriTamamladi) {}

const std::string& Ogrenci::getOgrNo() const { return kullaniciAdi_; }
const std::string& Ogrenci::getBolum() const { return bolum_; }
int Ogrenci::getTamamlananYariyil() const { return tamamlananYariyil_; }
int Ogrenci::getOncekiKabulEdilenGun() const { return oncekiKabulEdilenGun_; }
bool Ogrenci::isDersleriTamamladi() const { return dersleriTamamladi_; }
void Ogrenci::setOncekiKabulEdilenGun(int gun) { oncekiKabulEdilenGun_ = gun; }

void Ogrenci::menuGoster() {
    while (true) {
        std::cout << "\n========== OGRENCI PANELI ==========\n"
                  << "1. Yeni Staj Basvurusu\n"
                  << "2. Basvurularimi Goruntule\n"
                  << "3. Iade Edilen Basvuruyu Duzenle\n"
                  << "4. Staj Sonlandirma Islemi\n"
                  << "5. Staj Sonucumu Goruntule\n"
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
                yeniStajBasvurusu(std::cin, std::cout);
                break;
            case 2:
                basvurularimiGoruntule(std::cout);
                break;
            case 3:
                iadeEdilenBasvuruyuDuzenle(std::cin, std::cout);
                break;
            case 4:
                stajSonlandirmaIslemi(std::cin, std::cout);
                break;
            case 5:
                stajSonucumuGoruntule(std::cout);
                break;
            case 0:
                std::cout << "Ogrenci panelinden cikis yapildi.\n";
                return;
            default:
                std::cout << "HATA: Gecersiz secim. Lutfen 0-5 arasi bir deger giriniz.\n";
                break;
        }
    }
}

bool Ogrenci::basvuruBilgileriAl(StajBasvurusu& basvuru,
                                  const std::vector<Tarih>& tatiller,
                                  const std::vector<StajBasvurusu>& tumBasvurular,
                                  const std::vector<StajSonucKaydi>& sonuclar,
                                  int haricBasvuruNo,
                                  std::istream& in,
                                  std::ostream& out) const {
    bool duzenleme = (haricBasvuruNo > 0);
    if (duzenleme) {
        out << "(Mevcut degeri korumak icin bos birakip Enter'a basabilirsiniz.)\n";
    }

    auto metinSor = [&](const std::string& etiket,
                        const std::string& mevcut,
                        bool bosIzinli) -> std::pair<bool, std::string> {
        out << etiket;
        if (duzenleme && !mevcut.empty()) {
            out << " [" << mevcut << "]";
        }
        out << ": ";
        std::string giris;
        if (!satirOku(in, giris)) {
            return {false, ""};
        }
        if (giris.empty() && duzenleme) {
            return {true, mevcut};
        }
        if (giris.empty() && !bosIzinli) {
            return {true, ""};
        }
        return {true, giris};
    };

    auto evetHayirSor = [&](const std::string& etiket, bool mevcut, bool& hedef) -> bool {
        out << etiket;
        if (duzenleme) {
            out << " [" << (mevcut ? 1 : 0) << "]";
        }
        out << " (1=Evet, 0=Hayir): ";
        std::string giris;
        if (!satirOku(in, giris)) {
            return false;
        }
        if (giris.empty() && duzenleme) {
            hedef = mevcut;
            return true;
        }
        std::string k = DosyaYoneticisi::kucukHarfAscii(giris);
        if (k == "1" || k == "evet" || k == "e") {
            hedef = true;
            return true;
        }
        if (k == "0" || k == "hayir" || k == "h") {
            hedef = false;
            return true;
        }
        out << "HATA: Gecersiz secim. Yalnizca 1 (Evet) veya 0 (Hayir) giriniz.\n";
        return false;
    };

   auto tarihSor = [&](const std::string& etiket, const Tarih& mevcut, Tarih& hedef) -> bool {
    while (true) {
        out << etiket;
        if (duzenleme && mevcut.gecerliMi()) {
            out << " [" << mevcut.toString() << "]";
        }
        out << " (GG.AA.YYYY): ";
        std::string giris;
        if (!satirOku(in, giris)) {
            return false;
        }
        if (giris.empty() && duzenleme) {
            hedef = mevcut;
            return true;
        }
        if (Tarih::ayristir(giris, hedef)) {
            return true;
        }else{
        out << "HATA: Gecersiz tarih formati veya takvim tarihi: " << giris << "\n";}
    }
};

    auto r = metinSor("Kurum/kurulus adi", basvuru.getKurumAdi(), false);
    if (!r.first) return false;
    basvuru.setKurumAdi(r.second);

    r = metinSor("Kurum adresi", basvuru.getKurumAdres(), false);
    if (!r.first) return false;
    basvuru.setKurumAdres(r.second);

    r = metinSor("Uretim/hizmet alani", basvuru.getUretimAlani(), false);
    if (!r.first) return false;
    basvuru.setUretimAlani(r.second);

    r = metinSor("Telefon numarasi", basvuru.getTelefon(), false);
    if (!r.first) return false;
    basvuru.setTelefon(r.second);

    r = metinSor("Kurum e-posta", basvuru.getEposta(), false);
    if (!r.first) return false;
    basvuru.setEposta(r.second);

    r = metinSor("Web adresi (opsiyonel)", basvuru.getWeb(), true);
    if (!r.first) return false;
    basvuru.setWeb(r.second);

    r = metinSor("Yetkili kisi ad soyad", basvuru.getYetkiliAdSoyad(), false);
    if (!r.first) return false;
    basvuru.setYetkiliAdSoyad(r.second);

    r = metinSor("Yetkili kisi gorev/unvan", basvuru.getYetkiliGorev(), false);
    if (!r.first) return false;
    basvuru.setYetkiliGorev(r.second);

    r = metinSor("Yetkili kisi e-posta", basvuru.getYetkiliEposta(), false);
    if (!r.first) return false;
    basvuru.setYetkiliEposta(r.second);

    r = metinSor("Yetkili muhendis unvani", basvuru.getMuhendisUnvan(), false);
    if (!r.first) return false;
    basvuru.setMuhendisUnvan(r.second);

    bool arge = basvuru.isArgeVar();
    if (!evetHayirSor("AR-GE faaliyet durumu", basvuru.isArgeVar(), arge)) {
        return false;
    }
    basvuru.setArgeVar(arge);

    bool cmt = basvuru.isCumartesiCalisir();
    if (!evetHayirSor("Cumartesi calisma durumu", basvuru.isCumartesiCalisir(), cmt)) {
        return false;
    }
    basvuru.setCumartesiCalisir(cmt);

    Tarih bTarihi = basvuru.getBasvuruTarihi();
    if (!tarihSor("Basvuru tarihi", basvuru.getBasvuruTarihi(), bTarihi)) {
        return false;
    }
    basvuru.setBasvuruTarihi(bTarihi);

    Tarih bas = basvuru.getBaslangic();
    if (!tarihSor("Staj baslangic tarihi", basvuru.getBaslangic(), bas)) {
        return false;
    }
    basvuru.setBaslangic(bas);

    Tarih bit = basvuru.getBitis();
    if (!tarihSor("Staj bitis tarihi", basvuru.getBitis(), bit)) {
        return false;
    }
    basvuru.setBitis(bit);

    out << "Talep edilen staj gunu";
    if (duzenleme) {
        out << " [" << basvuru.getTalepEdilenGun() << "]";
    }
    out << ": ";
    std::string gunStr;
    if (!satirOku(in, gunStr)) {
        return false;
    }
    int talepGun = basvuru.getTalepEdilenGun();
    if (!(gunStr.empty() && duzenleme)) {
        if (!DosyaYoneticisi::tamSayiCevir(gunStr, talepGun)) {
            out << "HATA: Talep edilen gun bir tam sayi olmalidir.\n";
            return false;
        }
    }
    basvuru.setTalepEdilenGun(talepGun);

    int hesap = Tarih::isGunuSay(basvuru.getBaslangic(), basvuru.getBitis(),
                                 basvuru.isCumartesiCalisir(), tatiller);
    basvuru.setHesaplananGun(hesap >= 0 ? hesap : 0);

    std::vector<std::string> hatalar;
    std::vector<std::string> uyarilar;
    bool gecerli = basvuru.dogrula(tamamlananYariyil_,
                                   oncekiKabulEdilenGun_,
                                   dersleriTamamladi_,
                                   tatiller,
                                   tumBasvurular,
                                   sonuclar,
                                   hatalar,
                                   uyarilar,
                                   haricBasvuruNo);

    for (const std::string& u : uyarilar) {
        out << u << '\n';
    }
    if (!gecerli) {
        out << "\nBasvuru kurallara uymadigi icin kaydedilmedi:\n";
        for (const std::string& h : hatalar) {
            out << " - " << h << '\n';
        }
        return false;
    }
    return true;
}

void Ogrenci::yeniStajBasvurusu(std::istream& in, std::ostream& out) {
    out << "\n--- Yeni Staj Basvurusu ---\n"
        << "Ogrenci: " << getOgrNo() << " - " << getAdSoyad()
        << " (" << bolum_ << ", " << tamamlananYariyil_ << " yariyil)\n"
        << "Kabul Edilen Toplam Staj: " << oncekiKabulEdilenGun_
        << " / " << StajBasvurusu::TOPLAM_ZORUNLU_GUN << " is gunu\n";

    if (tamamlananYariyil_ < StajBasvurusu::MIN_YARIYIL) {
        out << "HATA [KURAL-01]: Ogrenci en az 4 yariyil tamamlamis olmalidir (mevcut: "
            << tamamlananYariyil_ << "). Yeni basvuru olusturulamaz.\n";
        return;
    }

    std::vector<Tarih> tatiller;
    std::string hata;
    if (!dosya_.resmiTatilleriOku(tatiller, hata)) {
        out << "UYARI: " << hata << " (tatiller olmadan devam ediliyor)\n";
    }

    std::vector<StajBasvurusu> tumBasvurular;
    if (!dosya_.basvurulariOku(tumBasvurular, hata)) {
        tumBasvurular.clear();
    }

    std::vector<StajSonucKaydi> sonuclar;
    if (!dosya_.sonuclariOku(sonuclar, hata)) {
        sonuclar.clear();
    }

    StajBasvurusu yeni;
    yeni.setOgrNo(getOgrNo());
    yeni.setDurum(StajBasvurusu::DURUM_BASVURU_BEKLIYOR);

    if (!basvuruBilgileriAl(yeni, tatiller, tumBasvurular, sonuclar, -1, in, out)) {
        return;
    }

    if (!dosya_.basvuruEkle(yeni, hata)) {
        out << hata << '\n';
        return;
    }

    out << "\nBasvuru basariyla olusturuldu.\n"
        << "Basvuru No         : " << yeni.getBasvuruNo() << '\n'
        << "Hesaplanan Is Gunu : " << yeni.getHesaplananGun() << '\n'
        << "Durum              : " << yeni.getDurum() << '\n';
}

void Ogrenci::basvurularimiGoruntule(std::ostream& out) const {
    std::vector<StajBasvurusu> tumBasvurular;
    std::string hata;
    if (!dosya_.basvurulariOku(tumBasvurular, hata)) {
        out << "UYARI: " << hata << '\n';
        return;
    }

    out << "\n--- Basvurularim (" << getOgrNo() << ") ---\n";
    bool bulundu = false;
    for (const StajBasvurusu& b : tumBasvurular) {
        if (b.getOgrNo() != getOgrNo()) {
            continue;
        }
        bulundu = true;
        b.detayYazdir(out);
    }
    if (!bulundu) {
        out << "Kayitli basvurunuz bulunmamaktadir.\n";
    }
}

void Ogrenci::iadeEdilenBasvuruyuDuzenle(std::istream& in, std::ostream& out) {
    std::vector<StajBasvurusu> tumBasvurular;
    std::string hata;
    if (!dosya_.basvurulariOku(tumBasvurular, hata)) {
        out << hata << '\n';
        return;
    }

    out << "\n--- Iade Edilen Basvurularim ---\n";
    bool var = false;
    for (const StajBasvurusu& b : tumBasvurular) {
        if (b.getOgrNo() == getOgrNo() && b.getDurum() == StajBasvurusu::DURUM_BASVURU_IADE) {
            var = true;
            b.ozetYazdir(out);
            out << "  Iade Gerekcesi: " << b.getBasvuruIadeGerekce() << '\n';
        }
    }
    if (!var) {
        out << "Duzenlenebilir (BASVURU_IADE) basvurunuz bulunmamaktadir.\n";
    }

    out << "Duzenlemek istediginiz Basvuru No (iptal icin 0): ";
    int secilenNo = 0;
    if (!tamSayiOku(in, secilenNo)) {
        out << "HATA: Gecersiz basvuru numarasi.\n";
        return;
    }
    if (secilenNo == 0) {
        return;
    }

    StajBasvurusu* hedef = nullptr;
    for (StajBasvurusu& b : tumBasvurular) {
        if (b.getBasvuruNo() == secilenNo) {
            hedef = &b;
            break;
        }
    }
    if (!hedef) {
        out << "HATA: Basvuru bulunamadi: " << secilenNo << '\n';
        return;
    }
    if (hedef->getOgrNo() != getOgrNo()) {
        out << "HATA [ERISIM-01]: Bu basvuru size ait degildir. Erisim engellendi.\n";
        return;
    }
    if (hedef->getDurum() != StajBasvurusu::DURUM_BASVURU_IADE) {
        out << "HATA: Yalnizca BASVURU_IADE durumundaki basvurular duzenlenebilir (mevcut: "
            << hedef->getDurum() << ").\n";
        return;
    }

    std::vector<Tarih> tatiller;
    if (!dosya_.resmiTatilleriOku(tatiller, hata)) {
        out << "UYARI: " << hata << " (tatiller olmadan devam ediliyor)\n";
    }
    std::vector<StajSonucKaydi> sonuclar;
    if (!dosya_.sonuclariOku(sonuclar, hata)) {
        sonuclar.clear();
    }

    StajBasvurusu duzenlenen = *hedef;
    if (!basvuruBilgileriAl(duzenlenen, tatiller, tumBasvurular, sonuclar, secilenNo, in, out)) {
        return;
    }

    duzenlenen.setDurum(StajBasvurusu::DURUM_BASVURU_BEKLIYOR);
    duzenlenen.setBasvuruIadeGerekce("");

    if (!dosya_.basvuruGuncelle(duzenlenen, hata)) {
        out << hata << '\n';
        return;
    }

    out << "Basvuru guncellendi ve yeniden komisyon incelemesine gonderildi (BASVURU_BEKLIYOR).\n";
}

void Ogrenci::stajSonlandirmaIslemi(std::istream& in, std::ostream& out) {
    std::vector<StajBasvurusu> tumBasvurular;
    std::string hata;
    if (!dosya_.basvurulariOku(tumBasvurular, hata)) {
        out << hata << '\n';
        return;
    }

    out << "\n--- Staj Sonlandirma Islemi ---\n";
    bool kendiVar = false;
    for (const StajBasvurusu& b : tumBasvurular) {
        if (b.getOgrNo() == getOgrNo()) {
            kendiVar = true;
            b.ozetYazdir(out);
            if (b.getDurum() == StajBasvurusu::DURUM_SONLANDIRMA_IADE &&
                !b.getSonlandirmaIadeGerekce().empty()) {
                out << "  Sonlandirma Iade Gerekcesi: " << b.getSonlandirmaIadeGerekce() << '\n';
            }
        }
    }
    if (!kendiVar) {
        out << "Kayitli basvurunuz bulunmamaktadir.\n";
        return;
    }

    out << "Sonlandirmak istediginiz Basvuru No (iptal icin 0): ";
    int secilenNo = 0;
    if (!tamSayiOku(in, secilenNo)) {
        out << "HATA: Gecersiz basvuru numarasi.\n";
        return;
    }
    if (secilenNo == 0) {
        return;
    }

    // Adim 1: Basvuruyu bul ve sahiplik / durum kontrolu yap
    StajBasvurusu* hedef = nullptr;
    for (StajBasvurusu& b : tumBasvurular) {
        if (b.getBasvuruNo() == secilenNo) {
            hedef = &b;
            break;
        }
    }
    if (!hedef) {
        out << "HATA: Basvuru bulunamadi: " << secilenNo << '\n';
        return;
    }
    if (hedef->getOgrNo() != getOgrNo()) {
        out << "HATA [ERISIM-01]: Bu basvuru size ait degildir. Erisim engellendi.\n";
        return;
    }
    if (hedef->getDurum() != StajBasvurusu::DURUM_BASVURU_ONAYLANDI &&
        hedef->getDurum() != StajBasvurusu::DURUM_SONLANDIRMA_IADE) {
        out << "HATA [SONL-01]: Sonlandirma yalnizca BASVURU_ONAYLANDI veya SONLANDIRMA_IADE "
               "durumundaki basvurular icin yapilabilir (mevcut durum: "
            << hedef->getDurum() << ").\n";
        return;
    }

    // Adim 2: sonlandirma_<basvuruNo>.txt dosyasini oku
    StajSonlandirma sonl;
    if (!dosya_.sonlandirmaOku(secilenNo, sonl, hata)) {
        out << hata << '\n';
        return;
    }

    // Adim 3-5: Eslesme, belgeler/imza/sigorta, fiili gun ve is yeri puani kontrolu
    std::vector<std::string> hatalar;
    if (!sonl.dogrula(*hedef, getOgrNo(), hatalar)) {
        out << "Sonlandirma islemi tamamlanamadi:\n";
        for (const std::string& h : hatalar) {
            out << " - " << h << '\n';
        }
        return;
    }

    // Adim 6: SONLANDIRMA_BEKLIYOR durumuna gecir ve kaydet
    hedef->setDurum(StajBasvurusu::DURUM_SONLANDIRMA_BEKLIYOR);
    hedef->setSonlandirmaIadeGerekce("");
    if (!dosya_.basvuruGuncelle(*hedef, hata)) {
        out << hata << '\n';
        return;
    }

    out << "Sonlandirma talebi basariyla olusturuldu ve komisyona gonderildi (SONLANDIRMA_BEKLIYOR).\n";
}

void Ogrenci::stajSonucumuGoruntule(std::ostream& out) const {
    std::vector<StajSonucKaydi> sonuclar;
    std::string hata;
    if (!dosya_.sonuclariOku(sonuclar, hata)) {
        out << "UYARI: " << hata << '\n';
        return;
    }

    out << '\n';
    bool bulundu = false;
    int toplamKabul = 0;
    for (const StajSonucKaydi& s : sonuclar) {
        if (s.ogrNo != getOgrNo()) {
            continue;
        }
        bulundu = true;
        toplamKabul += s.kabulEdilenGun;
        // D1: Ogrenci ekraninda puan gosterilmez
        StajDegerlendirme::sonucGosterOgrenci(out, s);
    }

    if (!bulundu) {
        out << "Henuz degerlendirilmis bir staj sonucunuz bulunmamaktadir.\n";
    } else {
        int kalan = StajBasvurusu::TOPLAM_ZORUNLU_GUN - toplamKabul;
        if (kalan < 0) kalan = 0;
        out << "Toplam Kabul Edilen Staj Gunu: " << toplamKabul
            << " / " << StajBasvurusu::TOPLAM_ZORUNLU_GUN
            << " (Kalan: " << kalan << " is gunu)\n";
    }
}
