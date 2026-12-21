#include "Kullanici.h"

Kullanici::Kullanici(const std::string& kullaniciAdi,
                     const std::string& sifre,
                     const std::string& ad,
                     const std::string& soyad,
                     DosyaYoneticisi& dosya)
    : kullaniciAdi_(kullaniciAdi),
      sifre_(sifre),
      ad_(ad),
      soyad_(soyad),
      dosya_(dosya) {}

Kullanici::~Kullanici() = default;

const std::string& Kullanici::getKullaniciAdi() const { return kullaniciAdi_; }
const std::string& Kullanici::getAd() const { return ad_; }
const std::string& Kullanici::getSoyad() const { return soyad_; }

std::string Kullanici::getAdSoyad() const {
    return ad_ + " " + soyad_;
}

bool Kullanici::sifreDogrula(const std::string& girilenSifre) const {
    return sifre_ == girilenSifre;
}

bool Kullanici::satirOku(std::istream& in, std::string& cikti) {
    if (!std::getline(in, cikti)) {
        cikti.clear();
        return false;
    }
    if (!cikti.empty() && cikti.back() == '\r') {
        cikti.pop_back();
    }
    cikti = DosyaYoneticisi::trim(cikti);
    return true;
}

bool Kullanici::tamSayiOku(std::istream& in, int& cikti) {
    std::string s;
    if (!satirOku(in, s)) {
        return false;
    }
    return DosyaYoneticisi::tamSayiCevir(s, cikti);
}

bool Kullanici::evetHayirOku(std::istream& in, bool& cikti) {
    std::string s;
    if (!satirOku(in, s)) {
        return false;
    }
    std::string k = DosyaYoneticisi::kucukHarfAscii(s);
    if (k == "1" || k == "evet" || k == "e") {
        cikti = true;
        return true;
    }
    if (k == "0" || k == "hayir" || k == "h") {
        cikti = false;
        return true;
    }
    return false;
}
