# TASARIM.md: Staj Yonetim Sistemi Teknik Tasarim Belgesi

Bu belge `PROJE_YONERGESI.md` (Degismez Kurallar D1-D10, Kararlar Tablosu, Bolum 5 dosya formatlari) ve `NESNE YONELIMLI PROGRAMLAMA.pdf` odev metni esas alinarak hazirlanmistir. Tum kod ASCII karakter seti ve C++17 (`g++ -std=c++17 -Wall -Wextra`) ile yazilir; hicbir gun veya puan hesabinda floating point (`float`/`double`) kullanilmaz.

---

## 1. Dizin Yapisi ve Makefile Plani

```
staj/
  include/
    Tarih.h
    DosyaYoneticisi.h
    StajBasvurusu.h
    StajSonlandirma.h
    StajDegerlendirme.h
    Kullanici.h
    Ogrenci.h
    KomisyonUyesi.h
  src/
    Tarih.cpp
    DosyaYoneticisi.cpp
    StajBasvurusu.cpp
    StajSonlandirma.cpp
    StajDegerlendirme.cpp
    Kullanici.cpp
    Ogrenci.cpp
    KomisyonUyesi.cpp
  main.cpp
  Makefile
  data/
    ogrenciler.txt
    komisyon.txt
    basvurular.txt
    degerlendirmeler.txt
    staj_sonuclari.txt
    resmi_tatiller.txt
    sonlandirma_1001.txt
    sonlandirma_1002.txt
    sonlandirma_1005.txt
  tests/
    test_tarih.cpp
    test_dosya.cpp
    test_basvuru.cpp
    test_degerlendirme.cpp
    run_senaryo_tests.py
  docs/
    TASARIM.md
    test_raporu.md
    rapor.html
    rapor.pdf
```

### Makefile Hedefleri
- `CXX = g++`, `CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude`
- `all` (varsayilan): `src/*.cpp` + `main.cpp` -> `staj_app`
- `tests`: `tests/test_tarih`, `tests/test_dosya`, `tests/test_basvuru`, `tests/test_degerlendirme` derler
- `test`: birim testlerini calistirir
- `clean`: `build/`, `staj_app` ve test ikili dosyalarini siler

---

## 2. Sinif Listesi ve Tam `.h` Imzalari

### 2.1. `Tarih` (`include/Tarih.h`)
Harici kutuphane olmadan takvim aritmetigi (Howard Hinnant sivil tarih -> gun sayisi algoritmasi) uygular.

```cpp
class Tarih {
private:
    int gun_;
    int ay_;
    int yil_;

    static long long gunSayisinaCevir(int y, int m, int d);

public:
    Tarih();
    Tarih(int gun, int ay, int yil);

    int getGun() const;
    int getAy() const;
    int getYil() const;

    bool gecerliMi() const;
    std::string toString() const; // GG.AA.YYYY

    // 0 = Pazar, 1 = Pazartesi, ..., 6 = Cumartesi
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
    static long long gunFarki(const Tarih& baslangic, const Tarih& bitis); // bitis - baslangic

    // D4: baslangic ve bitis dahil; Pazar sayilmaz; Cumartesi yalnizca cumartesiCalisir=true ise; tatiller sayilmaz
    static int isGunuSay(const Tarih& baslangic,
                         const Tarih& bitis,
                         bool cumartesiCalisir,
                         const std::vector<Tarih>& tatiller);

    // Karar 3: Yaz: 15 Haz - 15 Eyl, Yariyil: 25 Oca - 10 Sub
    static bool tatilDonemindeMi(const Tarih& baslangic, const Tarih& bitis);
    static bool gunTatilDonemindeMi(const Tarih& tarih);
};
```

### 2.2. `StajBasvurusu` (`include/StajBasvurusu.h`)
Durum sabitleri (D2 aynen), kurum/tarih bilgileri, 12 kural dogrulamasi ve kurum adi normalizasyonu.

```cpp
struct OgrenciKaydi; // DosyaYoneticisi.h icinde de tam tanimli (ortak veri yapisi)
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

    // Getter ve Setter metotlari tum private uyeler icin
    int getBasvuruNo() const;               void setBasvuruNo(int v);
    const std::string& getOgrNo() const;    void setOgrNo(const std::string& v);
    const std::string& getKurumAdi() const; void setKurumAdi(const std::string& v);
    const std::string& getKurumAdres() const; void setKurumAdres(const std::string& v);
    const std::string& getUretimAlani() const; void setUretimAlani(const std::string& v);
    const std::string& getTelefon() const;  void setTelefon(const std::string& v);
    const std::string& getEposta() const;   void setEposta(const std::string& v);
    const std::string& getWeb() const;      void setWeb(const std::string& v);
    const std::string& getYetkiliAdSoyad() const; void setYetkiliAdSoyad(const std::string& v);
    const std::string& getYetkiliGorev() const; void setYetkiliGorev(const std::string& v);
    const std::string& getYetkiliEposta() const; void setYetkiliEposta(const std::string& v);
    const std::string& getMuhendisUnvan() const; void setMuhendisUnvan(const std::string& v);
    bool isArgeVar() const;                 void setArgeVar(bool v);
    bool isCumartesiCalisir() const;        void setCumartesiCalisir(bool v);
    const Tarih& getBasvuruTarihi() const;  void setBasvuruTarihi(const Tarih& v);
    const Tarih& getBaslangic() const;      void setBaslangic(const Tarih& v);
    const Tarih& getBitis() const;          void setBitis(const Tarih& v);
    int getTalepEdilenGun() const;          void setTalepEdilenGun(int v);
    int getHesaplananGun() const;           void setHesaplananGun(int v);
    const std::string& getDurum() const;    void setDurum(const std::string& v);
    const std::string& getBasvuruIadeGerekce() const; void setBasvuruIadeGerekce(const std::string& v);
    const std::string& getSonlandirmaIadeGerekce() const; void setSonlandirmaIadeGerekce(const std::string& v);

    // Kural yardimcilari
    static std::string kurumAdiNormalize(const std::string& kurumAdi);
    static bool muhendisUnvaniUygunMu(const std::string& unvan);
    static bool gecerliDurumMu(const std::string& durum);
    static int kurumToplamGunHesapla(const std::string& ogrNo,
                                     const std::string& kurumAdi,
                                     const std::vector<StajBasvurusu>& tumBasvurular,
                                     const std::vector<StajSonucKaydi>& sonuclar,
                                     int haricBasvuruNo = -1);

    // 12 kural + zorunlu alan kontrolu
    // hatalar: engelleyici hatalar; uyarilar: bilgilendirici mesajlar (or. gun uyusmazligi, donem ici istisna)
    bool dogrula(int tamamlananYariyil,
                 int ogrenciOncekiKabulGun,
                 bool dersleriTamamladi,
                 const std::vector<Tarih>& tatiller,
                 const std::vector<StajBasvurusu>& tumBasvurular,
                 const std::vector<StajSonucKaydi>& sonuclar,
                 std::vector<std::string>& hatalar,
                 std::vector<std::string>& uyarilar,
                 int haricBasvuruNo = -1) const;

    // Goruntuleme yardimcilari
    void ozetYazdir(std::ostream& out) const;
    void detayYazdir(std::ostream& out) const;
    void komisyonOnayBaslikYazdir(std::ostream& out, const std::string& ogrenciAdSoyad) const;
};
```

### 2.3. `StajSonlandirma` (`include/StajSonlandirma.h`)
```cpp
class StajSonlandirma {
private:
    int basvuruNo_;
    std::string ogrenciNo_;
    int stajDefteriTeslim_;
    int muhendisBelgesiTeslim_;
    int imzalarTam_;
    int sigortaUygun_;
    int fiiliStajGunu_;
    std::string projeAdi_;
    std::string projeAciklamasi_;
    std::string raporAciklamasi_;
    int isYeriPuani_;

    // Zorunlu anahtarlarin dosyada bulunma durumu
    bool alanlarTam_;
    std::vector<std::string> eksikAlanlar_;

public:
    StajSonlandirma();

    int getBasvuruNo() const;               void setBasvuruNo(int v);
    const std::string& getOgrenciNo() const; void setOgrenciNo(const std::string& v);
    int getStajDefteriTeslim() const;       void setStajDefteriTeslim(int v);
    int getMuhendisBelgesiTeslim() const;   void setMuhendisBelgesiTeslim(int v);
    int getImzalarTam() const;              void setImzalarTam(int v);
    int getSigortaUygun() const;            void setSigortaUygun(int v);
    int getFiiliStajGunu() const;           void setFiiliStajGunu(int v);
    const std::string& getProjeAdi() const; void setProjeAdi(const std::string& v);
    const std::string& getProjeAciklamasi() const; void setProjeAciklamasi(const std::string& v);
    const std::string& getRaporAciklamasi() const; void setRaporAciklamasi(const std::string& v);
    int getIsYeriPuani() const;             void setIsYeriPuani(int v);
    bool isAlanlarTam() const;              void setAlanlarTam(bool v);
    const std::vector<std::string>& getEksikAlanlar() const;
    void setEksikAlanlar(const std::vector<std::string>& v);

    // 6 adimlik sonlandirma kontrolu
    bool dogrula(const StajBasvurusu& basvuru,
                 const std::string& girisYapanOgrNo,
                 std::vector<std::string>& hatalar) const;

    void detayYazdir(std::ostream& out) const;
};
```

### 2.4. `StajDegerlendirme` (`include/StajDegerlendirme.h`)
Tam sayi aritmetigi (D3). `double`/`float` kullanilmaz.

```cpp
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

    int getBasvuruNo() const; void setBasvuruNo(int v);
    int getPProje() const;    void setPProje(int v);
    int getPDuzen() const;    void setPDuzen(int v);
    int getPSunum() const;    void setPSunum(int v);
    int getPIcerik() const;   void setPIcerik(int v);
    int getPMulakat() const;  void setPMulakat(int v);
    int getPIsYeri() const;   void setPIsYeri(int v);
    int getPX100() const;     void setPX100(int v);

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
    // Komisyon ekraninda puanlar gorunebilir
    void detayYazdirKomisyon(std::ostream& out, int kabulEdilenGun) const;
};
```

### 2.5. `DosyaYoneticisi` (`include/DosyaYoneticisi.h`)
Tum `.txt` dosyalari icin atomik yazma, bozuk satir atlama, `;` temizleme ve `key=value` ayristirma.

```cpp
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

    // Metin / ayristirma yardimcilari
    static std::string trim(const std::string& s);
    static std::string kucukHarfAscii(const std::string& s);
    static std::string ayracTemizle(const std::string& s); // ';' ve satir sonlarini temizler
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
    int sonrakiBasvuruNo() const; // en buyuk + 1, ilk 1001

    // sonlandirma_XXXX.txt (anahtar=deger)
    bool sonlandirmaOku(int basvuruNo, StajSonlandirma& cikti, std::string& hata) const;

    // degerlendirmeler.txt
    bool degerlendirmeleriOku(std::vector<StajDegerlendirme>& liste, std::string& hata) const;
    bool degerlendirmeleriYaz(const std::vector<StajDegerlendirme>& liste, std::string& hata) const;
    bool degerlendirmeKaydet(const StajDegerlendirme& kayit, std::string& hata) const; // varsa gunceller

    // staj_sonuclari.txt
    bool sonuclariOku(std::vector<StajSonucKaydi>& liste, std::string& hata) const;
    bool sonuclariYaz(const std::vector<StajSonucKaydi>& liste, std::string& hata) const;
    bool sonucKaydet(const StajSonucKaydi& kayit, std::string& hata) const; // varsa gunceller

    // resmi_tatiller.txt
    bool resmiTatilleriOku(std::vector<Tarih>& liste, std::string& hata) const;
};
```

### 2.6. `Kullanici` (`include/Kullanici.h`) — Soyut Temel Sinif
```cpp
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

    // Saf sanal fonksiyon (D8)
    virtual void menuGoster() = 0;
};
```

### 2.7. `Ogrenci` (`include/Ogrenci.h`)
```cpp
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
```

### 2.8. `KomisyonUyesi` (`include/KomisyonUyesi.h`)
```cpp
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
```

---

## 3. Durum Makinesi (D2)

| Mevcut Durum | Islem | Yetkili | Hedef Durum | Metot |
|--------------|-------|---------|-------------|-------|
| (yeni) | Kurallari gecen basvuru | Ogrenci | `BASVURU_BEKLIYOR` | `Ogrenci::yeniStajBasvurusu` |
| `BASVURU_BEKLIYOR` | Onayla | Komisyon | `BASVURU_ONAYLANDI` | `KomisyonUyesi::basvuruyuOnayla` |
| `BASVURU_BEKLIYOR` | Gerekceli Iade | Komisyon | `BASVURU_IADE` | `KomisyonUyesi::basvuruyuIadeEt` |
| `BASVURU_IADE` | Duzenle & gonder | Ogrenci (sahibi) | `BASVURU_BEKLIYOR` | `Ogrenci::iadeEdilenBasvuruyuDuzenle` |
| `BASVURU_ONAYLANDI` | Gecerli sonlandirma | Ogrenci (sahibi) | `SONLANDIRMA_BEKLIYOR` | `Ogrenci::stajSonlandirmaIslemi` |
| `SONLANDIRMA_IADE` | Duzeltilmis sonlandirma | Ogrenci (sahibi) | `SONLANDIRMA_BEKLIYOR` | `Ogrenci::stajSonlandirmaIslemi` |
| `SONLANDIRMA_BEKLIYOR` | Uygun bul (degerlendirmeye al) | Komisyon | `SONLANDIRMA_BEKLIYOR` | `KomisyonUyesi::sonlandirmaTalebiniIncele` |
| `SONLANDIRMA_BEKLIYOR` | Gerekceli iade | Komisyon | `SONLANDIRMA_IADE` | `KomisyonUyesi::sonlandirmaTalebiniIncele` |
| `SONLANDIRMA_BEKLIYOR` | Degerlendir (puanla) | Komisyon | `STAJ_DEGERLENDIRILDI` | `KomisyonUyesi::stajDegerlendirmesiYap` |
| `STAJ_DEGERLENDIRILDI` | Yeniden degerlendir (D9 fark) | Komisyon | `STAJ_DEGERLENDIRILDI` | `KomisyonUyesi::stajDegerlendirmesiYap` |

---

## 4. Dosya Formati Eslemesi (Bolum 5)

| Dosya | Format | Okuma / Yazma Metotlari |
|-------|--------|-------------------------|
| `ogrenciler.txt` | `ogrNo;ad;soyad;bolum;tamamlananYariyil;oncekiKabulEdilenGun;dersleriTamamladi` (PDF uyumlulugu icin 5 alanli satirlar da varsayilan `0;0` ile okunur; yazim her zaman 7 alan) | `ogrencileriOku`, `ogrencileriYaz`, `ogrenciGuncelle` |
| `komisyon.txt` | `kullaniciAdi;sifre;ad;soyad` | `komisyonOku`, `komisyonYaz` |
| `basvurular.txt` | `basvuruNo;ogrNo;kurumAdi;kurumAdres;uretimAlani;telefon;eposta;web;yetkiliAdSoyad;yetkiliGorev;yetkiliEposta;muhendisUnvan;argeVar;cumartesiCalisir;basvuruTarihi;baslangic;bitis;talepEdilenGun;hesaplananGun;durum;basvuruIadeGerekce;sonlandirmaIadeGerekce` (22 alan) | `basvurulariOku`, `basvurulariYaz`, `basvuruEkle`, `basvuruGuncelle`, `sonrakiBasvuruNo` |
| `sonlandirma_XXXX.txt` | `anahtar=deger` (`basvuruNo`, `ogrenciNo`, `stajDefteriTeslim`, `muhendisBelgesiTeslim`, `imzalarTam`, `sigortaUygun`, `fiiliStajGunu`, `projeAdi`, `projeAciklamasi`, `raporAciklamasi`, `isYeriPuani`) | `sonlandirmaOku` |
| `degerlendirmeler.txt` | `basvuruNo;pProje;pDuzen;pSunum;pIcerik;pMulakat;pIsYeri;pX100` (8 alan) | `degerlendirmeleriOku`, `degerlendirmeleriYaz`, `degerlendirmeKaydet` |
| `staj_sonuclari.txt` | `ogrNo;ad;soyad;basvuruNo;kurum;basvurulanGun;hesaplananGun;fiiliGun;kabulEdilenGun` (9 alan, puan icermez) | `sonuclariOku`, `sonuclariYaz`, `sonucKaydet` |
| `resmi_tatiller.txt` | `GG.AA.YYYY` (`#` ile baslayan satirlar yorum) | `resmiTatilleriOku` |

---

## 5. Hata Kodlari ve Mesaj Standartlari

Tum hatalar programi sonlandirmadan `HATA:` onekiyle aciklayici ASCII mesaj uretir; bilgilendirici mesajlar `UYARI:` veya `BILGI:` onekiyle gosterilir.

- `KURAL-01`: `Ogrenci en az 4 yariyil tamamlamis olmalidir.`
- `KURAL-02`: `Tek bir staj basvurusu en az 10 is gunu olmalidir.`
- `KURAL-03`: `Ayni kurumda normal kosullarda toplam en fazla 40 is gunu staj yapilabilir.`
- `KURAL-04`: `AR-GE yapan kurumda ayni kurumda toplam en fazla 60 is gunu staj yapilabilir.`
- `KURAL-05`: `Zorunlu toplam staj suresi 60 is gunu olarak takip edilir` (kalan/tamamlanan bilgisi).
- `KURAL-06`: `Basvuru, staj baslangic tarihinden en az 20 gun once yapilmalidir.`
- `KURAL-07`: `Gecersiz basvuru/baslangic/bitis tarihi veya bitis tarihi baslangictan once.`
- `KURAL-11`: `Yetkili muhendis unvani uygun degil.` / `Zorunlu kurum bilgisi eksik.`
- `KURAL-12`: `Staj yaz (15.06-15.09) veya yariyil (25.01-10.02) tatilinde yapilmalidir.`
- `SONL-01..06`: `Durum uygun degil`, `Dosya bulunamadi/eksik`, `Basvuru/ogrenci no eslesmiyor`, `Belge/imza/sigorta eksik`, `Fiili gun > onayli gun`, `isYeriPuani 0-100 disi`.
- `DEGER-01`: `Puan 0-100 arasinda tam sayi olmalidir.`
- `ERISIM-01`: `Bu basvuru size ait degil veya erisim izniniz yok.`
- `DOSYA-01`: `Dosya okuma/yazma hatasi.`

---

## 6. Izlenebilirlik Tablosu

### 6.1. OOP Gereksinimleri (D8)
| Kavram | Sinif / Metot |
|--------|---------------|
| Class ve Object | `Tarih`, `DosyaYoneticisi`, `StajBasvurusu`, `StajSonlandirma`, `StajDegerlendirme`, `Kullanici`, `Ogrenci`, `KomisyonUyesi` |
| Encapsulation | Tum veri uyeleri `private` (temel sinif ortak alanlari `protected`), erisim getter/setter |
| Constructor | Her sinifta kurucu (varsayilan ve/veya parametreli) |
| Inheritance | `Ogrenci : public Kullanici`, `KomisyonUyesi : public Kullanici` |
| Virtual Function | `Kullanici::menuGoster() = 0` ve `virtual ~Kullanici()` |
| Polymorphism | `main.cpp` icinde `Kullanici* kullanici = ...; kullanici->menuGoster();` |
| File I/O | `DosyaYoneticisi` tum `.txt` okuma/yazma/guncelleme islemleri |

### 6.2. Degismez Kurallar (D1-D10)
| Kural | Karsilayan Sinif / Metot |
|-------|--------------------------|
| D1 | `StajDegerlendirme::sonucGosterOgrenci` (puan yazilmaz), `staj_sonuclari.txt` |
| D2 | `StajBasvurusu::DURUM_*` sabitleri, `Ogrenci`, `KomisyonUyesi` gecisleri |
| D3 | `StajDegerlendirme::pX100Hesapla`, `degerlendirilenGunHesapla`, `kabulEdilenGunHesapla` |
| D4 | `Tarih::isGunuSay`, `data/resmi_tatiller.txt` |
| D5 | `StajBasvurusu::dogrula`, `muhendisUnvaniUygunMu`, `kurumToplamGunHesapla`, `Tarih::tatilDonemindeMi` |
| D6 | `main.cpp`, `Ogrenci::menuGoster`, `KomisyonUyesi::menuGoster`, `StajDegerlendirme::sonucGosterOgrenci` |
| D7 | `Kullanici::tamSayiOku`, `DosyaYoneticisi` `bool` donuslu guvenli I/O |
| D8 | `Kullanici`, `Ogrenci`, `KomisyonUyesi`, `main.cpp` |
| D9 | `KomisyonUyesi::stajDegerlendirmesiYap` (eski kabul edilen gun cikarilir, fark eklenir), `DosyaYoneticisi::sonucKaydet` |
| D10 | `Ogrenci::basvurularimiGoruntule`, `Ogrenci::iadeEdilenBasvuruyuDuzenle`, `Ogrenci::stajSonlandirmaIslemi` |

### 6.3. 13 Hata Kontrolu (Odev Bolum 10)
| # | Hata Kontrolu | Karsilayan Metot |
|---|---------------|------------------|
| 1 | 4 yariyil tamamlanmamis | `StajBasvurusu::dogrula` |
| 2 | 10 is gunu minimum | `StajBasvurusu::dogrula` |
| 3 | Ayni kurum toplam siniri (40 / 60) | `StajBasvurusu::kurumToplamGunHesapla` + `dogrula` |
| 4 | Baslangictan 20 gun once | `Tarih::gunFarki` + `StajBasvurusu::dogrula` |
| 5 | Gecersiz baslangic/bitis tarihi | `Tarih::ayristir`, `gecerliMi` + `StajBasvurusu::dogrula` |
| 6 | Zorunlu kurum bilgisi eksik | `StajBasvurusu::dogrula` |
| 7 | Yetkili muhendis unvani uygunsuz | `StajBasvurusu::muhendisUnvaniUygunMu` |
| 8 | Onaysiz basvuruya sonlandirma | `Ogrenci::stajSonlandirmaIslemi` + `StajSonlandirma::dogrula` |
| 9 | Sonlandirma dosyasi yok/eksik | `DosyaYoneticisi::sonlandirmaOku` + `StajSonlandirma::dogrula` |
| 10 | Puan 0-100 disinda | `StajDegerlendirme::puanGecerliMi`, `hesapla` + `KomisyonUyesi::stajDegerlendirmesiYap` |
| 11 | Baska ogrencinin basvurusuna erisim | `Ogrenci::basvurularimiGoruntule`, `iadeEdilenBasvuruyuDuzenle`, `stajSonlandirmaIslemi`, `stajSonucumuGoruntule` |
| 12 | Cift toplama | `KomisyonUyesi::stajDegerlendirmesiYap` (fark uygulamasi) + `DosyaYoneticisi::sonucKaydet` |
| 13 | Dosya okuma/yazma hatasi | `DosyaYoneticisi` tum I/O metotlari + `atomikYaz` |

### 6.4. 11 Test Senaryosu (Odev Bolum 11)
| Test | Karsilayan Bilesen |
|------|--------------------|
| 1 | `StajBasvurusu::dogrula` + `Ogrenci::yeniStajBasvurusu` |
| 2 | `StajBasvurusu::dogrula` (yariyil = 2 < 4) |
| 3 | `StajBasvurusu::dogrula` (is gunu = 8 < 10) |
| 4 | `StajBasvurusu::kurumToplamGunHesapla` (normal 30+20 > 40) |
| 5 | `StajBasvurusu::kurumToplamGunHesapla` (AR-GE 40+20 <= 60) |
| 6 | `StajBasvurusu::muhendisUnvaniUygunMu` + `KomisyonUyesi::basvuruyuIadeEt` |
| 7 | `Ogrenci::stajSonlandirmaIslemi` + `StajSonlandirma::dogrula` |
| 8 | `DosyaYoneticisi::sonlandirmaOku` + `StajSonlandirma::dogrula` |
| 9 | `StajDegerlendirme::kabulEdilenGunHesapla` (75, 20 -> 15) |
| 10 | `StajDegerlendirme::kabulEdilenGunHesapla` (100, 20 -> 20) |
| 11 | `DosyaYoneticisi` kapat-ac kalicilik testi |
