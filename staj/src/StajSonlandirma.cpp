#include "StajSonlandirma.h"

#include "StajDegerlendirme.h"

StajSonlandirma::StajSonlandirma()
    : basvuruNo_(0),
      stajDefteriTeslim_(0),
      muhendisBelgesiTeslim_(0),
      imzalarTam_(0),
      sigortaUygun_(0),
      fiiliStajGunu_(0),
      isYeriPuani_(-1),
      alanlarTam_(false) {}

int StajSonlandirma::getBasvuruNo() const { return basvuruNo_; }
void StajSonlandirma::setBasvuruNo(int v) { basvuruNo_ = v; }

const std::string& StajSonlandirma::getOgrenciNo() const { return ogrenciNo_; }
void StajSonlandirma::setOgrenciNo(const std::string& v) { ogrenciNo_ = v; }

int StajSonlandirma::getStajDefteriTeslim() const { return stajDefteriTeslim_; }
void StajSonlandirma::setStajDefteriTeslim(int v) { stajDefteriTeslim_ = v; }

int StajSonlandirma::getMuhendisBelgesiTeslim() const { return muhendisBelgesiTeslim_; }
void StajSonlandirma::setMuhendisBelgesiTeslim(int v) { muhendisBelgesiTeslim_ = v; }

int StajSonlandirma::getImzalarTam() const { return imzalarTam_; }
void StajSonlandirma::setImzalarTam(int v) { imzalarTam_ = v; }

int StajSonlandirma::getSigortaUygun() const { return sigortaUygun_; }
void StajSonlandirma::setSigortaUygun(int v) { sigortaUygun_ = v; }

int StajSonlandirma::getFiiliStajGunu() const { return fiiliStajGunu_; }
void StajSonlandirma::setFiiliStajGunu(int v) { fiiliStajGunu_ = v; }

const std::string& StajSonlandirma::getProjeAdi() const { return projeAdi_; }
void StajSonlandirma::setProjeAdi(const std::string& v) { projeAdi_ = v; }

const std::string& StajSonlandirma::getProjeAciklamasi() const { return projeAciklamasi_; }
void StajSonlandirma::setProjeAciklamasi(const std::string& v) { projeAciklamasi_ = v; }

const std::string& StajSonlandirma::getRaporAciklamasi() const { return raporAciklamasi_; }
void StajSonlandirma::setRaporAciklamasi(const std::string& v) { raporAciklamasi_ = v; }

int StajSonlandirma::getIsYeriPuani() const { return isYeriPuani_; }
void StajSonlandirma::setIsYeriPuani(int v) { isYeriPuani_ = v; }

bool StajSonlandirma::isAlanlarTam() const { return alanlarTam_; }
void StajSonlandirma::setAlanlarTam(bool v) { alanlarTam_ = v; }

const std::vector<std::string>& StajSonlandirma::getEksikAlanlar() const { return eksikAlanlar_; }
void StajSonlandirma::setEksikAlanlar(const std::vector<std::string>& v) { eksikAlanlar_ = v; }

bool StajSonlandirma::dogrula(const StajBasvurusu& basvuru,
                              const std::string& girisYapanOgrNo,
                              std::vector<std::string>& hatalar) const {
    hatalar.clear();

    // Adim 1: Sahiplik ve durum kontrolu
    if (basvuru.getOgrNo() != girisYapanOgrNo) {
        hatalar.push_back("HATA [ERISIM-01]: Bu basvuru size ait degildir.");
        return false;
    }

    const std::string& d = basvuru.getDurum();
    if (d != StajBasvurusu::DURUM_BASVURU_ONAYLANDI &&
        d != StajBasvurusu::DURUM_SONLANDIRMA_IADE) {
        hatalar.push_back("HATA [SONL-01]: Sonlandirma yalnizca BASVURU_ONAYLANDI veya SONLANDIRMA_IADE "
                          "durumundaki basvurular icin yapilabilir (mevcut durum: " + d + ").");
        return false;
    }

    // Adim 2: Zorunlu dosya alanlarinin varligi ve bicimi
    if (!alanlarTam_) {
        for (const std::string& eksik : eksikAlanlar_) {
            hatalar.push_back("HATA [SONL-02]: Sonlandirma dosyasinda eksik veya gecersiz alan: " + eksik + ".");
        }
        return false;
    }

    // Adim 3: Basvuru no ve ogrenci no eslesme kontrolu
    if (basvuruNo_ != basvuru.getBasvuruNo()) {
        hatalar.push_back("HATA [SONL-03]: Dosyadaki basvuruNo (" + std::to_string(basvuruNo_)
                          + ") secilen basvuru ile eslesmiyor (" + std::to_string(basvuru.getBasvuruNo()) + ").");
    }
    if (ogrenciNo_ != basvuru.getOgrNo()) {
        hatalar.push_back("HATA [SONL-03]: Dosyadaki ogrenciNo (" + ogrenciNo_
                          + ") basvuru sahibi ile eslesmiyor (" + basvuru.getOgrNo() + ").");
    }

    // Adim 4: Belge, imza ve sigorta kontrolleri
    if (stajDefteriTeslim_ != 1) {
        hatalar.push_back("HATA [SONL-04]: Staj defteri teslim edilmemis (stajDefteriTeslim=0).");
    }
    if (muhendisBelgesiTeslim_ != 1) {
        hatalar.push_back("HATA [SONL-04]: Muhendis belgesi teslim edilmemis (muhendisBelgesiTeslim=0).");
    }
    if (imzalarTam_ != 1) {
        hatalar.push_back("HATA [SONL-04]: Imzalar eksik (imzalarTam=0).");
    }
    if (sigortaUygun_ != 1) {
        hatalar.push_back("HATA [SONL-04]: Sigorta durumu uygun degil (sigortaUygun=0).");
    }

    // Adim 5: Fiili gun ve is yeri puani tutarlilik kontrolu
    if (fiiliStajGunu_ <= 0) {
        hatalar.push_back("HATA [SONL-05]: Fiili staj gunu pozitif bir tam sayi olmalidir.");
    } else if (fiiliStajGunu_ > basvuru.getHesaplananGun()) {
        hatalar.push_back("HATA [SONL-05]: Fiili staj gunu (" + std::to_string(fiiliStajGunu_)
                          + "), basvurudaki onaylanan is gununden (" + std::to_string(basvuru.getHesaplananGun())
                          + ") buyuk olamaz.");
    }

    if (!StajDegerlendirme::puanGecerliMi(isYeriPuani_)) {
        hatalar.push_back("HATA [SONL-06]: Is yeri puani 0-100 araliginda olmalidir (deger: "
                          + std::to_string(isYeriPuani_) + ").");
    }

    return hatalar.empty();
}

void StajSonlandirma::detayYazdir(std::ostream& out) const {
    out << "--- Sonlandirma Dosyasi Bilgileri ---\n"
        << "Basvuru No             : " << basvuruNo_ << '\n'
        << "Ogrenci No             : " << ogrenciNo_ << '\n'
        << "Staj Defteri Teslim    : " << (stajDefteriTeslim_ == 1 ? "Evet (1)" : "Hayir (0)") << '\n'
        << "Muhendis Belgesi       : " << (muhendisBelgesiTeslim_ == 1 ? "Evet (1)" : "Hayir (0)") << '\n'
        << "Imzalar Tam            : " << (imzalarTam_ == 1 ? "Evet (1)" : "Hayir (0)") << '\n'
        << "Sigorta Uygun          : " << (sigortaUygun_ == 1 ? "Evet (1)" : "Hayir (0)") << '\n'
        << "Fiili Staj Gunu        : " << fiiliStajGunu_ << '\n'
        << "Proje Adi              : " << projeAdi_ << '\n'
        << "Proje Aciklamasi       : " << projeAciklamasi_ << '\n'
        << "Rapor Aciklamasi       : " << raporAciklamasi_ << '\n'
        << "Is Yeri Puani          : " << isYeriPuani_ << '\n'
        << "-------------------------------------\n";
}
