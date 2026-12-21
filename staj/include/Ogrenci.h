#ifndef OGRENCI_H
#define OGRENCI_H

#include "Kullanici.h"

#include <iostream>
#include <string>
#include <vector>

class Ogrenci : public Kullanici {
private:
    std::string bolum_;
    int tamamlananYariyil_;
    int oncekiKabulEdilenGun_;
    bool dersleriTamamladi_;

    bool basvuruBilgileriAl(StajBasvurusu& basvuru,
                            const std::vector<Tarih>& tatiller,
                            const std::vector<StajBasvurusu>& tumBasvurular,
                            const std::vector<StajSonucKaydi>& sonuclar,
                            int haricBasvuruNo,
                            std::istream& in,
                            std::ostream& out) const;

public:
    Ogrenci(const OgrenciKaydi& kayit, DosyaYoneticisi& dosya);

    const std::string& getOgrNo() const;
    const std::string& getBolum() const;
    int getTamamlananYariyil() const;
    int getOncekiKabulEdilenGun() const;
    bool isDersleriTamamladi() const;
    void setOncekiKabulEdilenGun(int gun);

    void menuGoster() override;

    void yeniStajBasvurusu(std::istream& in = std::cin, std::ostream& out = std::cout);
    void basvurularimiGoruntule(std::ostream& out = std::cout) const;
    void iadeEdilenBasvuruyuDuzenle(std::istream& in = std::cin, std::ostream& out = std::cout);
    void stajSonlandirmaIslemi(std::istream& in = std::cin, std::ostream& out = std::cout);
    void stajSonucumuGoruntule(std::ostream& out = std::cout) const;
};

#endif
