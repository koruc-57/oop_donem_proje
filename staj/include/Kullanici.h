#ifndef KULLANICI_H
#define KULLANICI_H

#include "DosyaYoneticisi.h"

#include <iostream>
#include <string>

class Kullanici {
protected:
    std::string kullaniciAdi_;
    std::string sifre_;
    std::string ad_;
    std::string soyad_;
    DosyaYoneticisi& dosya_;

    static bool satirOku(std::istream& in, std::string& cikti);
    static bool tamSayiOku(std::istream& in, int& cikti);
    static bool evetHayirOku(std::istream& in, bool& cikti);

public:
    Kullanici(const std::string& kullaniciAdi,
              const std::string& sifre,
              const std::string& ad,
              const std::string& soyad,
              DosyaYoneticisi& dosya);
    virtual ~Kullanici();

    const std::string& getKullaniciAdi() const;
    const std::string& getAd() const;
    const std::string& getSoyad() const;
    std::string getAdSoyad() const;
    bool sifreDogrula(const std::string& girilenSifre) const;

    // Saf sanal fonksiyon: turetilmis siniflarda override edilir (D8)
    virtual void menuGoster() = 0;
};

#endif
