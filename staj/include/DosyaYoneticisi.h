#ifndef DOSYA_YONETICISI_H
#define DOSYA_YONETICISI_H

#include "StajBasvurusu.h"
#include "StajDegerlendirme.h"
#include "StajSonlandirma.h"
#include "Tarih.h"

#include <string>
#include <vector>

struct OgrenciKaydi {
    std::string ogrNo;
    std::string ad;
    std::string soyad;
    std::string bolum;
    int tamamlananYariyil = 0;
    int oncekiKabulEdilenGun = 0;
    bool dersleriTamamladi = false;
};

struct KomisyonKaydi {
    std::string kullaniciAdi;
    std::string sifre;
    std::string ad;
    std::string soyad;
};

class DosyaYoneticisi {
private:
    std::string veriDizini_;

    std::string dosyaYolu(const std::string& dosyaAdi) const;
    bool atomikYaz(const std::string& yol, const std::string& icerik, std::string& hata) const;

public:
    explicit DosyaYoneticisi(const std::string& veriDizini = "data");
    const std::string& getVeriDizini() const;

    static std::string trim(const std::string& s);
    static std::string kucukHarfAscii(const std::string& s);
    static std::string ayracTemizle(const std::string& s);
    static std::vector<std::string> satirBol(const std::string& satir, char ayrac);
    static bool tamSayiCevir(const std::string& s, int& cikti);
    static bool boolCevir(const std::string& s, bool& cikti);

    // ogrenciler.txt
    bool ogrencileriOku(std::vector<OgrenciKaydi>& liste, std::string& hata) const;
    bool ogrencileriYaz(const std::vector<OgrenciKaydi>& liste, std::string& hata) const;
    bool ogrenciGuncelle(const OgrenciKaydi& kayit, std::string& hata) const;

    // komisyon.txt
    bool komisyonOku(std::vector<KomisyonKaydi>& liste, std::string& hata) const;
    bool komisyonYaz(const std::vector<KomisyonKaydi>& liste, std::string& hata) const;

    // basvurular.txt
    bool basvurulariOku(std::vector<StajBasvurusu>& liste, std::string& hata) const;
    bool basvurulariYaz(const std::vector<StajBasvurusu>& liste, std::string& hata) const;
    bool basvuruEkle(StajBasvurusu& basvuru, std::string& hata) const;
    bool basvuruGuncelle(const StajBasvurusu& basvuru, std::string& hata) const;
    int sonrakiBasvuruNo() const;

    // sonlandirma_XXXX.txt (anahtar=deger)
    bool sonlandirmaOku(int basvuruNo, StajSonlandirma& cikti, std::string& hata) const;
    bool sonlandirmaSablonuOlustur(const StajBasvurusu& basvuru, std::string& hata) const;

    // degerlendirmeler.txt
    bool degerlendirmeleriOku(std::vector<StajDegerlendirme>& liste, std::string& hata) const;
    bool degerlendirmeleriYaz(const std::vector<StajDegerlendirme>& liste, std::string& hata) const;
    bool degerlendirmeKaydet(const StajDegerlendirme& kayit, std::string& hata) const;

    // staj_sonuclari.txt
    bool sonuclariOku(std::vector<StajSonucKaydi>& liste, std::string& hata) const;
    bool sonuclariYaz(const std::vector<StajSonucKaydi>& liste, std::string& hata) const;
    bool sonucKaydet(const StajSonucKaydi& kayit, std::string& hata) const;

    // resmi_tatiller.txt
    bool resmiTatilleriOku(std::vector<Tarih>& liste, std::string& hata) const;
};

#endif
