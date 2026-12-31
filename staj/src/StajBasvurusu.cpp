#include "StajBasvurusu.h"

#include "DosyaYoneticisi.h"
#include "StajDegerlendirme.h"

#include <cctype>
#include <sstream>

StajBasvurusu::StajBasvurusu()
    : basvuruNo_(0),
      argeVar_(false),
      cumartesiCalisir_(false),
      talepEdilenGun_(0),
      hesaplananGun_(0),
      durum_(DURUM_BASVURU_BEKLIYOR) {}

int StajBasvurusu::getBasvuruNo() const { return basvuruNo_; }
void StajBasvurusu::setBasvuruNo(int v) { basvuruNo_ = v; }

const std::string& StajBasvurusu::getOgrNo() const { return ogrNo_; }
void StajBasvurusu::setOgrNo(const std::string& v) { ogrNo_ = v; }

const std::string& StajBasvurusu::getKurumAdi() const { return kurumAdi_; }
void StajBasvurusu::setKurumAdi(const std::string& v) { kurumAdi_ = v; }

const std::string& StajBasvurusu::getKurumAdres() const { return kurumAdres_; }
void StajBasvurusu::setKurumAdres(const std::string& v) { kurumAdres_ = v; }

const std::string& StajBasvurusu::getUretimAlani() const { return uretimAlani_; }
void StajBasvurusu::setUretimAlani(const std::string& v) { uretimAlani_ = v; }

const std::string& StajBasvurusu::getTelefon() const { return telefon_; }
void StajBasvurusu::setTelefon(const std::string& v) { telefon_ = v; }

const std::string& StajBasvurusu::getEposta() const { return eposta_; }
void StajBasvurusu::setEposta(const std::string& v) { eposta_ = v; }

const std::string& StajBasvurusu::getWeb() const { return web_; }
void StajBasvurusu::setWeb(const std::string& v) { web_ = v; }

const std::string& StajBasvurusu::getYetkiliAdSoyad() const { return yetkiliAdSoyad_; }
void StajBasvurusu::setYetkiliAdSoyad(const std::string& v) { yetkiliAdSoyad_ = v; }

const std::string& StajBasvurusu::getYetkiliGorev() const { return yetkiliGorev_; }
void StajBasvurusu::setYetkiliGorev(const std::string& v) { yetkiliGorev_ = v; }

const std::string& StajBasvurusu::getYetkiliEposta() const { return yetkiliEposta_; }
void StajBasvurusu::setYetkiliEposta(const std::string& v) { yetkiliEposta_ = v; }

const std::string& StajBasvurusu::getMuhendisUnvan() const { return muhendisUnvan_; }
void StajBasvurusu::setMuhendisUnvan(const std::string& v) { muhendisUnvan_ = v; }

bool StajBasvurusu::isArgeVar() const { return argeVar_; }
void StajBasvurusu::setArgeVar(bool v) { argeVar_ = v; }

bool StajBasvurusu::isCumartesiCalisir() const { return cumartesiCalisir_; }
void StajBasvurusu::setCumartesiCalisir(bool v) { cumartesiCalisir_ = v; }

const Tarih& StajBasvurusu::getBasvuruTarihi() const { return basvuruTarihi_; }
void StajBasvurusu::setBasvuruTarihi(const Tarih& v) { basvuruTarihi_ = v; }

const Tarih& StajBasvurusu::getBaslangic() const { return baslangic_; }
void StajBasvurusu::setBaslangic(const Tarih& v) { baslangic_ = v; }

const Tarih& StajBasvurusu::getBitis() const { return bitis_; }
void StajBasvurusu::setBitis(const Tarih& v) { bitis_ = v; }

int StajBasvurusu::getTalepEdilenGun() const { return talepEdilenGun_; }
void StajBasvurusu::setTalepEdilenGun(int v) { talepEdilenGun_ = v; }

int StajBasvurusu::getHesaplananGun() const { return hesaplananGun_; }
void StajBasvurusu::setHesaplananGun(int v) { hesaplananGun_ = v; }

const std::string& StajBasvurusu::getDurum() const { return durum_; }
void StajBasvurusu::setDurum(const std::string& v) { durum_ = v; }

const std::string& StajBasvurusu::getBasvuruIadeGerekce() const { return basvuruIadeGerekce_; }
void StajBasvurusu::setBasvuruIadeGerekce(const std::string& v) { basvuruIadeGerekce_ = v; }

const std::string& StajBasvurusu::getSonlandirmaIadeGerekce() const { return sonlandirmaIadeGerekce_; }
void StajBasvurusu::setSonlandirmaIadeGerekce(const std::string& v) { sonlandirmaIadeGerekce_ = v; }

// Karar 7: buyuk/kucuk harf duyarsiz, bas/son bosluklar kirpilarak karsilastirma
std::string StajBasvurusu::kurumAdiNormalize(const std::string& kurumAdi) {
    return DosyaYoneticisi::kucukHarfAscii(DosyaYoneticisi::trim(kurumAdi));
}

bool StajBasvurusu::gecerliDurumMu(const std::string& durum) {
    return durum == DURUM_BASVURU_BEKLIYOR ||
           durum == DURUM_BASVURU_IADE ||
           durum == DURUM_BASVURU_ONAYLANDI ||
           durum == DURUM_SONLANDIRMA_BEKLIYOR ||
           durum == DURUM_SONLANDIRMA_IADE ||
           durum == DURUM_STAJ_DEGERLENDIRILDI;
}

bool StajBasvurusu::muhendisUnvaniUygunMu(const std::string& unvan) {
    std::string ham = DosyaYoneticisi::kucukHarfAscii(DosyaYoneticisi::trim(unvan));
    if (ham.empty()) {
        return false;
    }

    // Ayiricilari bosluga cevir ve ardisik bosluklari teke indir
    std::string norm;
    bool oncekiBosluk = false;
    for (char c : ham) {
        if (c == '-' || c == '_' || c == '/' || std::isspace(static_cast<unsigned char>(c))) {
            if (!oncekiBosluk) {
                norm.push_back(' ');
                oncekiBosluk = true;
            }
        } else {
            norm.push_back(c);
            oncekiBosluk = false;
        }
    }
    norm = DosyaYoneticisi::trim(norm);

    // D5 Kural 11: Bilgisayar, Yazilim, Elektronik, Elektrik-Elektronik, Elektronik-Haberlesme
    // Yalnizca "Elektrik Muhendisligi" YETERSIZDIR.
    if (norm == "bilgisayar" ||
        norm == "yazilim" ||
        norm == "elektronik" ||
        norm == "elektrik elektronik" ||
        norm == "elektrik ve elektronik" ||
        norm == "elektronik haberlesme" ||
        norm == "elektronik ve haberlesme") {
        return true;
    }

    if (norm.find("muhendis") == std::string::npos) {
        return false;
    }

    if (norm.find("bilgisayar") != std::string::npos) return true;
    if (norm.find("yazilim") != std::string::npos) return true;
    if (norm.find("elektrik elektronik") != std::string::npos) return true;
    if (norm.find("elektrik ve elektronik") != std::string::npos) return true;
    if (norm.find("elektronik haberlesme") != std::string::npos) return true;
    if (norm.find("elektronik ve haberlesme") != std::string::npos) return true;
    if (norm.find("elektronik") != std::string::npos) return true;

    return false;
}

// Karar 5: kabul edilen gunler + onayli + bekleyen basvurularin gunleri toplanir
int StajBasvurusu::kurumToplamGunHesapla(const std::string& ogrNo,
                                         const std::string& kurumAdi,
                                         const std::vector<StajBasvurusu>& tumBasvurular,
                                         const std::vector<StajSonucKaydi>& sonuclar,
                                         int haricBasvuruNo) {
    std::string hedefKurum = kurumAdiNormalize(kurumAdi);
    if (hedefKurum.empty()) {
        return 0;
    }

    int toplam = 0;
    for (const StajBasvurusu& b : tumBasvurular) {
        if (b.getBasvuruNo() == haricBasvuruNo) {
            continue;
        }
        if (b.getOgrNo() != ogrNo) {
            continue;
        }
        if (kurumAdiNormalize(b.getKurumAdi()) != hedefKurum) {
            continue;
        }

        const std::string& d = b.getDurum();
        if (d == DURUM_STAJ_DEGERLENDIRILDI) {
            bool sonucBulundu = false;
            for (const StajSonucKaydi& s : sonuclar) {
                if (s.basvuruNo == b.getBasvuruNo()) {
                    toplam += s.kabulEdilenGun;
                    sonucBulundu = true;
                    break;
                }
            }
            if (!sonucBulundu) {
                toplam += b.getHesaplananGun();
            }
        } else if (d == DURUM_BASVURU_ONAYLANDI ||
                   d == DURUM_SONLANDIRMA_BEKLIYOR ||
                   d == DURUM_SONLANDIRMA_IADE ||
                   d == DURUM_BASVURU_BEKLIYOR) {
            toplam += b.getHesaplananGun();
        }
    }

    return toplam;
}

bool StajBasvurusu::dogrula(int tamamlananYariyil,
                            int ogrenciOncekiKabulGun,
                            bool dersleriTamamladi,
                            const std::vector<Tarih>& tatiller,
                            const std::vector<StajBasvurusu>& tumBasvurular,
                            const std::vector<StajSonucKaydi>& sonuclar,
                            std::vector<std::string>& hatalar,
                            std::vector<std::string>& uyarilar,
                            int haricBasvuruNo) const {
    hatalar.clear();
    uyarilar.clear();

    // Kural 1: En az 4 tamamlanmis yariyil
    if (tamamlananYariyil < MIN_YARIYIL) {
        hatalar.push_back("HATA [KURAL-01]: Ogrenci en az 4 yariyil tamamlamis olmalidir (mevcut: "
                          + std::to_string(tamamlananYariyil) + ").");
    }

    // Zorunlu kurum bilgileri (Hata Kontrolu 6)
    auto zorunluKontrol = [&](const std::string& deger, const std::string& alanAdi) {
        if (DosyaYoneticisi::trim(deger).empty()) {
            hatalar.push_back("HATA [ZORUNLU]: Zorunlu kurum bilgisi eksik: " + alanAdi + ".");
        }
    };
    zorunluKontrol(kurumAdi_, "Kurum adi");
    zorunluKontrol(kurumAdres_, "Kurum adresi");
    zorunluKontrol(uretimAlani_, "Uretim/hizmet alani");
    zorunluKontrol(telefon_, "Telefon numarasi");
    zorunluKontrol(eposta_, "Kurum e-posta");
    zorunluKontrol(yetkiliAdSoyad_, "Yetkili kisi ad soyad");
    zorunluKontrol(yetkiliGorev_, "Yetkili kisi gorev/unvan");
    zorunluKontrol(yetkiliEposta_, "Yetkili kisi e-posta");
    zorunluKontrol(muhendisUnvan_, "Yetkili muhendis unvani");

    // Kural 11: Yetkili muhendis unvani uygunlugu
    if (!DosyaYoneticisi::trim(muhendisUnvan_).empty() && !muhendisUnvaniUygunMu(muhendisUnvan_)) {
        hatalar.push_back("HATA [KURAL-11]: Yetkili muhendis unvani uygun degil ("
                          + muhendisUnvan_
                          + "). Uygun unvanlar: Bilgisayar, Yazilim, Elektronik, "
                            "Elektrik-Elektronik, Elektronik-Haberlesme Muhendisligi. "
                            "Yalnizca Elektrik Muhendisligi yeterli degildir.");
    }

    // Kural 7: Gecerli tarihler ve bitis >= baslangic
    bool tarihlerGecerli = true;
    if (!basvuruTarihi_.gecerliMi()) {
        hatalar.push_back("HATA [KURAL-07]: Basvuru tarihi gecersiz.");
        tarihlerGecerli = false;
    }
    if (!baslangic_.gecerliMi()) {
        hatalar.push_back("HATA [KURAL-07]: Staj baslangic tarihi gecersiz.");
        tarihlerGecerli = false;
    }
    if (!bitis_.gecerliMi()) {
        hatalar.push_back("HATA [KURAL-07]: Staj bitis tarihi gecersiz.");
        tarihlerGecerli = false;
    }
    if (baslangic_.gecerliMi() && bitis_.gecerliMi() && bitis_ < baslangic_) {
        hatalar.push_back("HATA [KURAL-07]: Staj bitis tarihi baslangic tarihinden once olamaz.");
        tarihlerGecerli = false;
    }

    if (tarihlerGecerli) {
        // Kural 6: Baslangictan en az 20 gun once basvuru
        long long oncekiGun = Tarih::gunFarki(basvuruTarihi_, baslangic_);
        if (oncekiGun < MIN_ONCEKI_GUN) {
            hatalar.push_back("HATA [KURAL-06]: Basvuru, staj baslangicindan en az 20 gun once yapilmalidir (fark: "
                              + std::to_string(oncekiGun) + " gun).");
        }

        // Kural 12: Yaz veya yariyil tatili (dersleriTamamladi istisnasi)
        if (!Tarih::tatilDonemindeMi(baslangic_, bitis_)) {
            if (dersleriTamamladi) {
                uyarilar.push_back("BILGI [KURAL-12]: Derslerinizi tamamladiginiz icin donem ici staj istisnasi uygulandi.");
            } else {
                hatalar.push_back("HATA [KURAL-12]: Staj yaz (15.06-15.09) veya yariyil (25.01-10.02) tatilinde yapilmalidir.");
            }
        }

        // Kurallar 8, 9, 10: Is gunu hesabi
        int hesap = Tarih::isGunuSay(baslangic_, bitis_, cumartesiCalisir_, tatiller);

        // Kural 2: Tek basvuru en az 10 is gunu
        if (hesap < MIN_STAJ_GUNU) {
            hatalar.push_back("HATA [KURAL-02]: Tek bir staj basvurusu en az 10 is gunu olmalidir (hesaplanan: "
                              + std::to_string(hesap) + " is gunu).");
        }

        // Talep edilen gun uyusmazlik bildirimi (D5)
        if (talepEdilenGun_ <= 0) {
            hatalar.push_back("HATA [GUN]: Talep edilen is gunu pozitif bir tam sayi olmalidir.");
        } else if (talepEdilenGun_ != hesap) {
            uyarilar.push_back("UYARI: Talep edilen gun (" + std::to_string(talepEdilenGun_)
                               + ") ile takvimden hesaplanan is gunu (" + std::to_string(hesap)
                               + ") uyusmuyor. Hesaplanan is gunu esas alinacaktir.");
        }

        // Kurallar 3 ve 4: Ayni kurum toplam is gunu siniri
        if (!DosyaYoneticisi::trim(kurumAdi_).empty()) {
            int mevcutKurumGun = kurumToplamGunHesapla(ogrNo_, kurumAdi_, tumBasvurular, sonuclar, haricBasvuruNo);
            int toplamKurumGun = mevcutKurumGun + hesap;
            int sinir = argeVar_ ? MAX_AYNI_KURUM_ARGE : MAX_AYNI_KURUM_NORMAL;
            if (toplamKurumGun > sinir) {
                if (argeVar_) {
                    hatalar.push_back("HATA [KURAL-04]: AR-GE yapan ayni kurumda toplam en fazla 60 is gunu staj yapilabilir "
                                      "(mevcut: " + std::to_string(mevcutKurumGun)
                                      + ", yeni: " + std::to_string(hesap)
                                      + ", toplam: " + std::to_string(toplamKurumGun) + ").");
                } else {
                    hatalar.push_back("HATA [KURAL-03]: Ayni kurumda normal kosullarda toplam en fazla 40 is gunu staj yapilabilir "
                                      "(mevcut: " + std::to_string(mevcutKurumGun)
                                      + ", yeni: " + std::to_string(hesap)
                                      + ", toplam: " + std::to_string(toplamKurumGun) + ").");
                }
            }
        }

        // Kural 5: Toplam zorunlu staj 60 is gunu takibi
        int kalan = TOPLAM_ZORUNLU_GUN - ogrenciOncekiKabulGun;
        if (kalan <= 0) {
            uyarilar.push_back("BILGI [KURAL-05]: Zorunlu 60 is gunu staj sureniz tamamlanmistir (kabul edilen: "
                               + std::to_string(ogrenciOncekiKabulGun) + "/60).");
        } else {
            uyarilar.push_back("BILGI [KURAL-05]: Zorunlu staj takibi: kabul edilen "
                               + std::to_string(ogrenciOncekiKabulGun) + "/"
                               + std::to_string(TOPLAM_ZORUNLU_GUN)
                               + " is gunu, kalan " + std::to_string(kalan) + " is gunu.");
        }
    }

    return hatalar.empty();
}

void StajBasvurusu::ozetYazdir(std::ostream& out) const {
    out << "Basvuru No: " << basvuruNo_
        << " | Ogr No: " << ogrNo_
        << " | Kurum: " << kurumAdi_
        << " | Tarih: " << baslangic_.toString() << "-" << bitis_.toString()
        << " | Is Gunu: " << hesaplananGun_
        << " | Durum: " << durum_ << '\n';
}

void StajBasvurusu::detayYazdir(std::ostream& out) const {
    out << "----------------------------------------\n"
        << "Basvuru No           : " << basvuruNo_ << '\n'
        << "Ogrenci No           : " << ogrNo_ << '\n'
        << "Kurum Adi            : " << kurumAdi_ << '\n'
        << "Kurum Adresi         : " << kurumAdres_ << '\n'
        << "Uretim/Hizmet Alani  : " << uretimAlani_ << '\n'
        << "Telefon              : " << telefon_ << '\n'
        << "E-posta              : " << eposta_ << '\n'
        << "Web                  : " << (web_.empty() ? "-" : web_) << '\n'
        << "Yetkili Ad Soyad     : " << yetkiliAdSoyad_ << '\n'
        << "Yetkili Gorev/Unvan  : " << yetkiliGorev_ << '\n'
        << "Yetkili E-posta      : " << yetkiliEposta_ << '\n'
        << "Yetkili Muhendis     : " << muhendisUnvan_ << '\n'
        << "AR-GE Faaliyeti      : " << (argeVar_ ? "Evet" : "Hayir") << '\n'
        << "Cumartesi Calisiyor  : " << (cumartesiCalisir_ ? "Evet" : "Hayir") << '\n'
        << "Basvuru Tarihi       : " << basvuruTarihi_.toString() << '\n'
        << "Baslangic Tarihi     : " << baslangic_.toString() << '\n'
        << "Bitis Tarihi         : " << bitis_.toString() << '\n'
        << "Talep Edilen Gun     : " << talepEdilenGun_ << '\n'
        << "Hesaplanan Is Gunu   : " << hesaplananGun_ << '\n'
        << "Durum                : " << durum_ << '\n';
    if (!basvuruIadeGerekce_.empty()) {
        out << "Basvuru Iade Gerekce : " << basvuruIadeGerekce_ << '\n';
    }
    if (!sonlandirmaIadeGerekce_.empty()) {
        out << "Sonlandirma Iade Ger : " << sonlandirmaIadeGerekce_ << '\n';
    }
    out << "----------------------------------------\n";
}

void StajBasvurusu::komisyonOnayBaslikYazdir(std::ostream& out, const std::string& ogrenciAdSoyad) const {
    out << "Basvuru No : " << basvuruNo_ << '\n'
        << "Ogrenci    : " << ogrenciAdSoyad << '\n'
        << "Kurum      : " << kurumAdi_ << '\n'
        << "Staj Suresi: " << hesaplananGun_ << " is gunu\n";
}
