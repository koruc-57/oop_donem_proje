#ifndef TARIH_H
#define TARIH_H

#include <string>
#include <vector>

class Tarih {
private:
    int gun_;
    int ay_;
    int yil_;

    static long long gunSayisinaCevir(int y, int m, int d);

public:
    // Tatil donemleri (Karar 3: sabit sabitler tek yerde)
    static constexpr int YAZ_BAS_AY = 6;
    static constexpr int YAZ_BAS_GUN = 15;
    static constexpr int YAZ_BIT_AY = 9;
    static constexpr int YAZ_BIT_GUN = 15;

    static constexpr int YARIYIL_BAS_AY = 1;
    static constexpr int YARIYIL_BAS_GUN = 25;
    static constexpr int YARIYIL_BIT_AY = 2;
    static constexpr int YARIYIL_BIT_GUN = 10;

    Tarih();
    Tarih(int gun, int ay, int yil);

    int getGun() const;
    int getAy() const;
    int getYil() const;

    bool gecerliMi() const;
    std::string toString() const;

    // 0 = Pazar, 1 = Pazartesi, ..., 6 = Cumartesi (-1 gecersiz tarih)
    int haftaninGunu() const;
    long long epochGunu() const;

    bool operator==(const Tarih& diger) const;
    bool operator!=(const Tarih& diger) const;
    bool operator<(const Tarih& diger) const;
    bool operator<=(const Tarih& diger) const;
    bool operator>(const Tarih& diger) const;
    bool operator>=(const Tarih& diger) const;

    static bool artikYilMi(int yil);
    static int ayinGunSayisi(int ay, int yil);
    static bool ayristir(const std::string& metin, Tarih& cikti);
    static long long gunFarki(const Tarih& baslangic, const Tarih& bitis);

    // D4: baslangic ve bitis dahil; Pazar sayilmaz; Cumartesi yalnizca cumartesiCalisir=true ise; tatiller sayilmaz
    static int isGunuSay(const Tarih& baslangic,
                         const Tarih& bitis,
                         bool cumartesiCalisir,
                         const std::vector<Tarih>& tatiller);

    static bool gunTatilDonemindeMi(const Tarih& tarih);
    static bool tatilDonemindeMi(const Tarih& baslangic, const Tarih& bitis);
};

#endif
