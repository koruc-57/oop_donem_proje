#ifndef KOMISYON_UYESI_H
#define KOMISYON_UYESI_H

#include "Kullanici.h"

#include <iostream>
#include <string>

class KomisyonUyesi : public Kullanici {
public:
    KomisyonUyesi(const KomisyonKaydi& kayit, DosyaYoneticisi& dosya);

    void menuGoster() override;

    void bekleyenBasvurulariListele(std::ostream& out = std::cout) const;
    void basvuruDetaylariniGoruntule(std::istream& in = std::cin, std::ostream& out = std::cout) const;
    void basvuruyuOnayla(std::istream& in = std::cin, std::ostream& out = std::cout);
    void basvuruyuIadeEt(std::istream& in = std::cin, std::ostream& out = std::cout);
    void sonlandirmaTalepleriniListele(std::ostream& out = std::cout) const;
    void sonlandirmaTalebiniIncele(std::istream& in = std::cin, std::ostream& out = std::cout);
    void stajDegerlendirmesiYap(std::istream& in = std::cin, std::ostream& out = std::cout);
    void stajSonuclariniListele(std::ostream& out = std::cout) const;
};

#endif
