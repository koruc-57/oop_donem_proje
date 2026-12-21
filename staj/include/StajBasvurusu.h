#ifndef STAJ_BASVURUSU_H
#define STAJ_BASVURUSU_H

#include "Tarih.h"

#include <ostream>
#include <string>
#include <vector>

struct StajSonucKaydi;

class StajBasvurusu {
private:
    int basvuruNo_;
    std::string ogrNo_;
    std::string kurumAdi_;
    std::string kurumAdres_;
    std::string uretimAlani_;
    std::string telefon_;
    std::string eposta_;
    std::string web_;
    std::string yetkiliAdSoyad_;
    std::string yetkiliGorev_;
    std::string yetkiliEposta_;
    std::string muhendisUnvan_;
    bool argeVar_;
    bool cumartesiCalisir_;
    Tarih basvuruTarihi_;
    Tarih baslangic_;
    Tarih bitis_;
    int talepEdilenGun_;
    int hesaplananGun_;
    std::string durum_;
    std::string basvuruIadeGerekce_;
    std::string sonlandirmaIadeGerekce_;

public:
    static constexpr const char* DURUM_BASVURU_BEKLIYOR     = "BASVURU_BEKLIYOR";
    static constexpr const char* DURUM_BASVURU_IADE         = "BASVURU_IADE";
    static constexpr const char* DURUM_BASVURU_ONAYLANDI    = "BASVURU_ONAYLANDI";
    static constexpr const char* DURUM_SONLANDIRMA_BEKLIYOR = "SONLANDIRMA_BEKLIYOR";
    static constexpr const char* DURUM_SONLANDIRMA_IADE     = "SONLANDIRMA_IADE";
    static constexpr const char* DURUM_STAJ_DEGERLENDIRILDI = "STAJ_DEGERLENDIRILDI";

    static constexpr int MIN_YARIYIL           = 4;
    static constexpr int MIN_STAJ_GUNU         = 10;
    static constexpr int MAX_AYNI_KURUM_NORMAL = 40;
    static constexpr int MAX_AYNI_KURUM_ARGE   = 60;
    static constexpr int TOPLAM_ZORUNLU_GUN    = 60;
    static constexpr int MIN_ONCEKI_GUN        = 20;

    StajBasvurusu();

    int getBasvuruNo() const;
    void setBasvuruNo(int v);

    const std::string& getOgrNo() const;
    void setOgrNo(const std::string& v);

    const std::string& getKurumAdi() const;
    void setKurumAdi(const std::string& v);

    const std::string& getKurumAdres() const;
    void setKurumAdres(const std::string& v);

    const std::string& getUretimAlani() const;
    void setUretimAlani(const std::string& v);

    const std::string& getTelefon() const;
    void setTelefon(const std::string& v);

    const std::string& getEposta() const;
    void setEposta(const std::string& v);

    const std::string& getWeb() const;
    void setWeb(const std::string& v);

    const std::string& getYetkiliAdSoyad() const;
    void setYetkiliAdSoyad(const std::string& v);

    const std::string& getYetkiliGorev() const;
    void setYetkiliGorev(const std::string& v);

    const std::string& getYetkiliEposta() const;
    void setYetkiliEposta(const std::string& v);

    const std::string& getMuhendisUnvan() const;
    void setMuhendisUnvan(const std::string& v);

    bool isArgeVar() const;
    void setArgeVar(bool v);

    bool isCumartesiCalisir() const;
    void setCumartesiCalisir(bool v);

    const Tarih& getBasvuruTarihi() const;
    void setBasvuruTarihi(const Tarih& v);

    const Tarih& getBaslangic() const;
    void setBaslangic(const Tarih& v);

    const Tarih& getBitis() const;
    void setBitis(const Tarih& v);

    int getTalepEdilenGun() const;
    void setTalepEdilenGun(int v);

    int getHesaplananGun() const;
    void setHesaplananGun(int v);

    const std::string& getDurum() const;
    void setDurum(const std::string& v);

    const std::string& getBasvuruIadeGerekce() const;
    void setBasvuruIadeGerekce(const std::string& v);

    const std::string& getSonlandirmaIadeGerekce() const;
    void setSonlandirmaIadeGerekce(const std::string& v);

    static std::string kurumAdiNormalize(const std::string& kurumAdi);
    static bool muhendisUnvaniUygunMu(const std::string& unvan);
    static bool gecerliDurumMu(const std::string& durum);
    static int kurumToplamGunHesapla(const std::string& ogrNo,
                                     const std::string& kurumAdi,
                                     const std::vector<StajBasvurusu>& tumBasvurular,
                                     const std::vector<StajSonucKaydi>& sonuclar,
                                     int haricBasvuruNo = -1);

    bool dogrula(int tamamlananYariyil,
                 int ogrenciOncekiKabulGun,
                 bool dersleriTamamladi,
                 const std::vector<Tarih>& tatiller,
                 const std::vector<StajBasvurusu>& tumBasvurular,
                 const std::vector<StajSonucKaydi>& sonuclar,
                 std::vector<std::string>& hatalar,
                 std::vector<std::string>& uyarilar,
                 int haricBasvuruNo = -1) const;

    void ozetYazdir(std::ostream& out) const;
    void detayYazdir(std::ostream& out) const;
    void komisyonOnayBaslikYazdir(std::ostream& out, const std::string& ogrenciAdSoyad) const;
};

#endif
