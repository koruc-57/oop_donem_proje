#include "StajBasvurusu.h"
#include "StajDegerlendirme.h"

#include <iostream>
#include <vector>

static int gecen = 0;
static int kalan = 0;

static void kontrol(bool kosul, const std::string& ad) {
    if (kosul) {
        ++gecen;
        std::cout << "[GECTI] " << ad << '\n';
    } else {
        ++kalan;
        std::cout << "[KALDI] " << ad << '\n';
    }
}

static StajBasvurusu temelGecerliBasvuru() {
    StajBasvurusu b;
    b.setBasvuruNo(1010);
    b.setOgrNo("123456");
    b.setKurumAdi("ABC Yazilim A.S.");
    b.setKurumAdres("Teknokent, Trabzon");
    b.setUretimAlani("Yazilim");
    b.setTelefon("04621234567");
    b.setEposta("ik@abc.com");
    b.setWeb("");
    b.setYetkiliAdSoyad("Murat Acar");
    b.setYetkiliGorev("Lider");
    b.setYetkiliEposta("murat@abc.com");
    b.setMuhendisUnvan("Yazilim Muhendisi");
    b.setArgeVar(false);
    b.setCumartesiCalisir(false);
    Tarih tBasv, tBas, tBit;
    Tarih::ayristir("01.07.2026", tBasv);
    Tarih::ayristir("03.08.2026", tBas);
    Tarih::ayristir("28.08.2026", tBit);
    b.setBasvuruTarihi(tBasv);
    b.setBaslangic(tBas);
    b.setBitis(tBit);
    b.setTalepEdilenGun(20);
    b.setHesaplananGun(20);
    b.setDurum(StajBasvurusu::DURUM_BASVURU_BEKLIYOR);
    return b;
}

static bool mesajVar(const std::vector<std::string>& liste, const std::string& aranan) {
    for (const std::string& s : liste) {
        if (s.find(aranan) != std::string::npos) {
            return true;
        }
    }
    return false;
}

int main() {
    std::vector<Tarih> tatiller;
    std::vector<StajBasvurusu> tum;
    std::vector<StajSonucKaydi> sonuclar;
    std::vector<std::string> hatalar;
    std::vector<std::string> uyarilar;

    // Senaryo 1: 4 yariyil, uygun kurum, 20 is gunu -> gecerli
    {
        StajBasvurusu b = temelGecerliBasvuru();
        kontrol(b.dogrula(4, 0, false, tatiller, tum, sonuclar, hatalar, uyarilar),
                "Senaryo 1: 4 yariyil uygun kuruma 20 is gunu kabul edilir");
    }

    // Senaryo 2: 2 yariyil -> reddedilir
    {
        StajBasvurusu b = temelGecerliBasvuru();
        bool ok = b.dogrula(2, 0, false, tatiller, tum, sonuclar, hatalar, uyarilar);
        kontrol(!ok && mesajVar(hatalar, "KURAL-01"),
                "Senaryo 2: 2 yariyil reddedilir (KURAL-01)");
    }

    // Senaryo 3: 8 is gunu -> reddedilir (03.08 Pzt - 12.08 Car = 8 is gunu)
    {
        StajBasvurusu b = temelGecerliBasvuru();
        Tarih bit;
        Tarih::ayristir("12.08.2026", bit);
        b.setBitis(bit);
        b.setTalepEdilenGun(8);
        bool ok = b.dogrula(4, 0, false, tatiller, tum, sonuclar, hatalar, uyarilar);
        kontrol(!ok && mesajVar(hatalar, "KURAL-02"),
                "Senaryo 3: 8 is gunu reddedilir (KURAL-02)");
    }

    // Senaryo 4: Normal kurumda onceki 30 gun + yeni 20 gun = 50 > 40 -> reddedilir (buyuk/kucuk harf + bosluk normalizasyonu ile)
    {
        StajBasvurusu eski = temelGecerliBasvuru();
        eski.setBasvuruNo(1001);
        eski.setKurumAdi("  abc yazilim a.s.  ");
        eski.setHesaplananGun(30);
        eski.setDurum(StajBasvurusu::DURUM_STAJ_DEGERLENDIRILDI);
        StajSonucKaydi sc{"123456", "Ali", "Yilmaz", 1001, "ABC Yazilim A.S.", 30, 30, 30, 30};

        StajBasvurusu yeni = temelGecerliBasvuru();
        yeni.setBasvuruNo(1002);
        yeni.setArgeVar(false);
        bool ok = yeni.dogrula(4, 30, false, tatiller, {eski}, {sc}, hatalar, uyarilar);
        kontrol(!ok && mesajVar(hatalar, "KURAL-03"),
                "Senaryo 4: Normal kurumda 30+20 > 40 reddedilir (Karar 7 normalizasyon dahil)");
    }

    // Senaryo 5: AR-GE kurumda 40 kabul + 20 yeni = 60 <= 60 -> kabul edilir
    {
        StajBasvurusu eski = temelGecerliBasvuru();
        eski.setBasvuruNo(1001);
        eski.setArgeVar(true);
        eski.setHesaplananGun(40);
        eski.setDurum(StajBasvurusu::DURUM_STAJ_DEGERLENDIRILDI);
        StajSonucKaydi sc{"123456", "Ali", "Yilmaz", 1001, "ABC Yazilim A.S.", 40, 40, 40, 40};

        StajBasvurusu yeni = temelGecerliBasvuru();
        yeni.setBasvuruNo(1002);
        yeni.setArgeVar(true);
        bool ok = yeni.dogrula(4, 40, false, tatiller, {eski}, {sc}, hatalar, uyarilar);
        kontrol(ok, "Senaryo 5: AR-GE kurumda toplam 60 is gunu kabul edilir");
    }

    // Senaryo 6: Yetkili muhendis bilgisi eksik / Elektrik Muhendisi yetersiz
    {
        StajBasvurusu b = temelGecerliBasvuru();
        b.setMuhendisUnvan("");
        bool ok = b.dogrula(4, 0, false, tatiller, tum, sonuclar, hatalar, uyarilar);
        kontrol(!ok && mesajVar(hatalar, "ZORUNLU"),
                "Senaryo 6: Bos muhendis unvani reddedilir");

        b.setMuhendisUnvan("Elektrik Muhendisi");
        ok = b.dogrula(4, 0, false, tatiller, tum, sonuclar, hatalar, uyarilar);
        kontrol(!ok && mesajVar(hatalar, "KURAL-11"),
                "Yalnizca Elektrik Muhendisi reddedilir (KURAL-11)");

        kontrol(StajBasvurusu::muhendisUnvaniUygunMu("Bilgisayar Muhendisi"), "Bilgisayar Muhendisi uygun");
        kontrol(StajBasvurusu::muhendisUnvaniUygunMu("Yazilim Muhendisligi"), "Yazilim Muhendisligi uygun");
        kontrol(StajBasvurusu::muhendisUnvaniUygunMu("Elektronik Muhendisi"), "Elektronik Muhendisi uygun");
        kontrol(StajBasvurusu::muhendisUnvaniUygunMu("Elektrik-Elektronik Muhendisi"), "Elektrik-Elektronik uygun");
        kontrol(StajBasvurusu::muhendisUnvaniUygunMu("Elektronik-Haberlesme Muhendisi"), "Elektronik-Haberlesme uygun");
        kontrol(StajBasvurusu::muhendisUnvaniUygunMu("Bilgisayar Mühendisi"), "Turkce UTF-8 Bilgisayar Mühendisi uygun");
        kontrol(StajBasvurusu::muhendisUnvaniUygunMu("Yazılım Mühendisi"), "Turkce UTF-8 Yazılım Mühendisi uygun");
        kontrol(StajBasvurusu::muhendisUnvaniUygunMu("BİLGİSAYAR MÜHENDİSİ"), "Turkce buyuk harf BİLGİSAYAR MÜHENDİSİ uygun");
        kontrol(StajBasvurusu::muhendisUnvaniUygunMu("Elektronik-Haberleşme Mühendisi"), "Turkce UTF-8 Elektronik-Haberleşme Mühendisi uygun");
        kontrol(StajBasvurusu::muhendisUnvaniUygunMu("Elektrik-Elektronik Mühendisliği"), "Turkce UTF-8 Elektrik-Elektronik Mühendisliği uygun");
        kontrol(StajBasvurusu::muhendisUnvaniUygunMu("Bilgisayar"), "Kisa ad Bilgisayar uygun");
        kontrol(StajBasvurusu::muhendisUnvaniUygunMu("Yazılım"), "Kisa ad Yazılım uygun");
        kontrol(StajBasvurusu::muhendisUnvaniUygunMu("Elektronik-Haberlesme"), "Kisa ad Elektronik-Haberlesme uygun");
        kontrol(!StajBasvurusu::muhendisUnvaniUygunMu("Bilgisayar Teknikeri"), "Bilgisayar Teknikeri uygun degil");
        kontrol(!StajBasvurusu::muhendisUnvaniUygunMu("Elektrik"), "Yalnizca Elektrik uygun degil");
        kontrol(!StajBasvurusu::muhendisUnvaniUygunMu("Elektrik Muhendisligi"), "Elektrik Muhendisligi uygun degil");
        kontrol(!StajBasvurusu::muhendisUnvaniUygunMu("Makine Muhendisi"), "Makine Muhendisi uygun degil");
    }

    // Sinir durumu 1: Tam 10 is gunu (03.08 Pzt - 14.08 Cum) -> kabul edilir
    {
        StajBasvurusu b = temelGecerliBasvuru();
        Tarih bit;
        Tarih::ayristir("14.08.2026", bit);
        b.setBitis(bit);
        b.setTalepEdilenGun(10);
        kontrol(b.dogrula(4, 0, false, tatiller, tum, sonuclar, hatalar, uyarilar),
                "Sinir 1: Tam 10 is gunu kabul edilir");
    }

    // Sinir durumu 2: Tam 20 gun once (14.07.2026 -> 03.08.2026) -> kabul edilir; 19 gun -> red
    {
        StajBasvurusu b = temelGecerliBasvuru();
        Tarih bt;
        Tarih::ayristir("14.07.2026", bt);
        b.setBasvuruTarihi(bt);
        kontrol(b.dogrula(4, 0, false, tatiller, tum, sonuclar, hatalar, uyarilar),
                "Sinir 2a: Tam 20 gun once kabul edilir");

        Tarih::ayristir("15.07.2026", bt);
        b.setBasvuruTarihi(bt);
        bool ok = b.dogrula(4, 0, false, tatiller, tum, sonuclar, hatalar, uyarilar);
        kontrol(!ok && mesajVar(hatalar, "KURAL-06"),
                "Sinir 2b: 19 gun once reddedilir (KURAL-06)");
    }

    // Sinir durumu 3: Normal kurum tam 40 gun kabul; 41 gun red
    {
        StajBasvurusu eski = temelGecerliBasvuru();
        eski.setBasvuruNo(1001);
        eski.setHesaplananGun(20);
        eski.setDurum(StajBasvurusu::DURUM_BASVURU_ONAYLANDI);

        StajBasvurusu yeni = temelGecerliBasvuru();
        yeni.setBasvuruNo(1002);
        kontrol(yeni.dogrula(4, 0, false, tatiller, {eski}, sonuclar, hatalar, uyarilar),
                "Sinir 3a: Normal kurum tam 20+20 = 40 kabul edilir");

        eski.setHesaplananGun(21);
        bool ok = yeni.dogrula(4, 0, false, tatiller, {eski}, sonuclar, hatalar, uyarilar);
        kontrol(!ok && mesajVar(hatalar, "KURAL-03"),
                "Sinir 3b: Normal kurum 21+20 = 41 reddedilir");
    }

    // Sinir durumu 4: Talep edilen gun != hesaplanan gun -> uyari verir ama kabul eder
    {
        StajBasvurusu b = temelGecerliBasvuru();
        b.setTalepEdilenGun(18);
        bool ok = b.dogrula(4, 0, false, tatiller, tum, sonuclar, hatalar, uyarilar);
        kontrol(ok && mesajVar(uyarilar, "uyusmuyor"),
                "Sinir 4: Talep (18) != hesaplanan (20) uyari uretir");
    }

    // Sinir durumu 5: Donem ici istisna (dersleriTamamladi=true vs false)
    {
        StajBasvurusu b = temelGecerliBasvuru();
        Tarih bt, bas, bit;
        Tarih::ayristir("01.10.2026", bt);
        Tarih::ayristir("02.11.2026", bas);
        Tarih::ayristir("27.11.2026", bit);
        b.setBasvuruTarihi(bt);
        b.setBaslangic(bas);
        b.setBitis(bit);
        bool red = !b.dogrula(4, 0, false, tatiller, tum, sonuclar, hatalar, uyarilar)
                   && mesajVar(hatalar, "KURAL-12");
        bool istisna = b.dogrula(8, 0, true, tatiller, tum, sonuclar, hatalar, uyarilar)
                       && mesajVar(uyarilar, "istisna");
        kontrol(red && istisna, "Sinir 5: Donem ici normalde red, dersleriTamamladi=1 ise istisna ile kabul");
    }

    std::cout << "\nToplam: " << gecen << " gecti, " << kalan << " kaldi.\n";
    return kalan == 0 ? 0 : 1;
}
