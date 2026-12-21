#ifndef STAJ_DEGERLENDIRME_H
#define STAJ_DEGERLENDIRME_H

#include <ostream>
#include <string>

struct StajSonucKaydi {
    std::string ogrNo;
    std::string ad;
    std::string soyad;
    int basvuruNo = 0;
    std::string kurum;
    int basvurulanGun = 0;
    int hesaplananGun = 0;
    int fiiliGun = 0;
    int kabulEdilenGun = 0;
};

class StajDegerlendirme {
private:
    int basvuruNo_;
    int pProje_;
    int pDuzen_;
    int pSunum_;
    int pIcerik_;
    int pMulakat_;
    int pIsYeri_;
    int pX100_;

public:
    StajDegerlendirme();
    StajDegerlendirme(int basvuruNo, int pProje, int pDuzen, int pSunum,
                      int pIcerik, int pMulakat, int pIsYeri);

    int getBasvuruNo() const;
    void setBasvuruNo(int v);

    int getPProje() const;
    void setPProje(int v);

    int getPDuzen() const;
    void setPDuzen(int v);

    int getPSunum() const;
    void setPSunum(int v);

    int getPIcerik() const;
    void setPIcerik(int v);

    int getPMulakat() const;
    void setPMulakat(int v);

    int getPIsYeri() const;
    void setPIsYeri(int v);

    int getPX100() const;
    void setPX100(int v);

    static bool puanGecerliMi(int puan);
    static int pX100Hesapla(int pProje, int pDuzen, int pSunum,
                            int pIcerik, int pMulakat, int pIsYeri);
    static int degerlendirilenGunHesapla(int onaylananGun,
                                         int hesaplananGun,
                                         int fiiliGun);
    static int kabulEdilenGunHesapla(int pX100, int degerlendirilenGun);

    bool hesapla(int onaylananGun, int hesaplananGun, int fiiliGun,
                 int& outDegerlendirilenGun, int& outKabulEdilenGun,
                 std::string& hata) const;

    // Ogrenci ekraninda puan GOSTERILMEZ (D1)
    static void sonucGosterOgrenci(std::ostream& out, const StajSonucKaydi& sonuc);
    void detayYazdirKomisyon(std::ostream& out, int kabulEdilenGun) const;
};

#endif
