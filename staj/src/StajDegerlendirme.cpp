#include "StajDegerlendirme.h"

#include <algorithm>
#include <iomanip>

StajDegerlendirme::StajDegerlendirme()
    : basvuruNo_(0),
      pProje_(0),
      pDuzen_(0),
      pSunum_(0),
      pIcerik_(0),
      pMulakat_(0),
      pIsYeri_(0),
      pX100_(0) {}

StajDegerlendirme::StajDegerlendirme(int basvuruNo, int pProje, int pDuzen, int pSunum,
                                     int pIcerik, int pMulakat, int pIsYeri)
    : basvuruNo_(basvuruNo),
      pProje_(pProje),
      pDuzen_(pDuzen),
      pSunum_(pSunum),
      pIcerik_(pIcerik),
      pMulakat_(pMulakat),
      pIsYeri_(pIsYeri),
      pX100_(pX100Hesapla(pProje, pDuzen, pSunum, pIcerik, pMulakat, pIsYeri)) {}

int StajDegerlendirme::getBasvuruNo() const { return basvuruNo_; }
void StajDegerlendirme::setBasvuruNo(int v) { basvuruNo_ = v; }

int StajDegerlendirme::getPProje() const { return pProje_; }
void StajDegerlendirme::setPProje(int v) { pProje_ = v; }

int StajDegerlendirme::getPDuzen() const { return pDuzen_; }
void StajDegerlendirme::setPDuzen(int v) { pDuzen_ = v; }

int StajDegerlendirme::getPSunum() const { return pSunum_; }
void StajDegerlendirme::setPSunum(int v) { pSunum_ = v; }

int StajDegerlendirme::getPIcerik() const { return pIcerik_; }
void StajDegerlendirme::setPIcerik(int v) { pIcerik_ = v; }

int StajDegerlendirme::getPMulakat() const { return pMulakat_; }
void StajDegerlendirme::setPMulakat(int v) { pMulakat_ = v; }

int StajDegerlendirme::getPIsYeri() const { return pIsYeri_; }
void StajDegerlendirme::setPIsYeri(int v) { pIsYeri_ = v; }

int StajDegerlendirme::getPX100() const { return pX100_; }
void StajDegerlendirme::setPX100(int v) { pX100_ = v; }

bool StajDegerlendirme::puanGecerliMi(int puan) {
    return puan >= 0 && puan <= 100;
}

// D3: Tam sayi aritmetigi, double/float kullanilmaz
// P_x100 = 15*Proje + 5*Duzen + 5*Sunum + 15*Icerik + 40*Mulakat + 20*IsYeri
int StajDegerlendirme::pX100Hesapla(int pProje, int pDuzen, int pSunum,
                                     int pIcerik, int pMulakat, int pIsYeri) {
    return 15 * pProje + 5 * pDuzen + 5 * pSunum + 15 * pIcerik + 40 * pMulakat + 20 * pIsYeri;
}

int StajDegerlendirme::degerlendirilenGunHesapla(int onaylananGun,
                                                 int hesaplananGun,
                                                 int fiiliGun) {
    return std::min(onaylananGun, std::min(hesaplananGun, fiiliGun));
}

// D3: G_k = floor((P_x100 * G_d) / 10000)
int StajDegerlendirme::kabulEdilenGunHesapla(int pX100, int degerlendirilenGun) {
    if (pX100 < 0 || degerlendirilenGun < 0) {
        return 0;
    }
    long long carpim = static_cast<long long>(pX100) * static_cast<long long>(degerlendirilenGun);
    return static_cast<int>(carpim / 10000LL);
}

bool StajDegerlendirme::hesapla(int onaylananGun, int hesaplananGun, int fiiliGun,
                                int& outDegerlendirilenGun, int& outKabulEdilenGun,
                                std::string& hata) const {
    if (!puanGecerliMi(pProje_) || !puanGecerliMi(pDuzen_) ||
        !puanGecerliMi(pSunum_) || !puanGecerliMi(pIcerik_) ||
        !puanGecerliMi(pMulakat_) || !puanGecerliMi(pIsYeri_)) {
        hata = "HATA [DEGER-01]: Tum degerlendirme puanlari 0-100 araliginda tam sayi olmalidir.";
        return false;
    }
    if (onaylananGun < 0 || hesaplananGun < 0 || fiiliGun < 0) {
        hata = "HATA [DEGER-02]: Gun sayilari negatif olamaz.";
        return false;
    }

    int px = pX100Hesapla(pProje_, pDuzen_, pSunum_, pIcerik_, pMulakat_, pIsYeri_);
    outDegerlendirilenGun = degerlendirilenGunHesapla(onaylananGun, hesaplananGun, fiiliGun);
    outKabulEdilenGun = kabulEdilenGunHesapla(px, outDegerlendirilenGun);
    return true;
}

// D1 ve Odev 7.2: Ogrenci ekraninda puan GOSTERILMEZ
void StajDegerlendirme::sonucGosterOgrenci(std::ostream& out, const StajSonucKaydi& sonuc) {
    out << "========================================\n"
        << "       STAJ DEGERLENDIRME SONUCU\n"
        << "========================================\n"
        << "Ogrenci No         : " << sonuc.ogrNo << '\n'
        << "Ad Soyad           : " << sonuc.ad << ' ' << sonuc.soyad << '\n'
        << "Kurum              : " << sonuc.kurum << '\n'
        << "Basvurulan Gun     : " << sonuc.basvurulanGun << '\n'
        << "Hesaplanan Is Gunu : " << sonuc.hesaplananGun << '\n'
        << "Fiili Staj Gunu    : " << sonuc.fiiliGun << '\n'
        << "Kabul Edilen Gun   : " << sonuc.kabulEdilenGun << '\n'
        << "Durum              : STAJ_DEGERLENDIRILDI\n"
        << "========================================\n";
}

void StajDegerlendirme::detayYazdirKomisyon(std::ostream& out, int kabulEdilenGun) const {
    int tamKisim = pX100_ / 100;
    int kesirKisim = pX100_ % 100;
    out << "Basvuru No        : " << basvuruNo_ << '\n'
        << "Proje (%15)       : " << pProje_ << '\n'
        << "Duzen (%5)        : " << pDuzen_ << '\n'
        << "Sunum (%5)        : " << pSunum_ << '\n'
        << "Icerik (%15)      : " << pIcerik_ << '\n'
        << "Mulakat (%40)     : " << pMulakat_ << '\n'
        << "Is Yeri (%20)     : " << pIsYeri_ << '\n'
        << "Ara Puan (P)      : " << tamKisim << '.'
        << std::setfill('0') << std::setw(2) << kesirKisim << std::setfill(' ')
        << " (P_x100=" << pX100_ << ")\n"
        << "Kabul Edilen Gun  : " << kabulEdilenGun << '\n';
}
