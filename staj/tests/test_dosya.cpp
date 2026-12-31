#include "DosyaYoneticisi.h"

#include <filesystem>
#include <fstream>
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

int main() {
    std::string testDir = "/tmp/staj_test_dosya";
    std::error_code ec;
    std::filesystem::remove_all(testDir, ec);
    std::filesystem::create_directories(testDir, ec);

    DosyaYoneticisi dy(testDir);
    std::string hata;

    // 1. Eksik dosya cokme yapmaz
    std::vector<OgrenciKaydi> ogrList;
    kontrol(!dy.ogrencileriOku(ogrList, hata) && !hata.empty(), "Eksik dosya bool=false ve hata mesaji dondurur");
    kontrol(dy.sonrakiBasvuruNo() == 1001, "Bos/eksik basvurular.txt icin ilk numara 1001");

    // 2. Yaz-oku-yaz dongusu ve ';' temizleme
    OgrenciKaydi o1{"123456", "Ali", "Yilmaz", "Bilgisayar;Muhendisligi", 4, 15, false};
    OgrenciKaydi o2{"123457", "Ayse", "Demir", "Yazilim Muhendisligi", 6, 0, true};
    kontrol(dy.ogrencileriYaz({o1, o2}, hata), "ogrencileriYaz basarili");

    // Bozuk satir ve PDF 5-alanli satir ekle
    {
        std::ofstream app(testDir + "/ogrenciler.txt", std::ios::app);
        app << "bozuk_satir\n";
        app << "123458;Mehmet;Kaya;Bilgisayar Muhendisligi;2\n";
    }
    kontrol(dy.ogrencileriOku(ogrList, hata), "ogrencileriOku bozuk satirla cokmeden basarili");
    kontrol(ogrList.size() == 3, "Gecerli 2 + PDF-5-alanli 1 satir okundu, bozuk satir atlandi");
    kontrol(ogrList[0].bolum == "Bilgisayar,Muhendisligi", "';' karakteri yazarken temizlendi");
    kontrol(ogrList[1].dersleriTamamladi == true, "dersleriTamamladi=1 dogru okundu");
    kontrol(ogrList[2].oncekiKabulEdilenGun == 0 && !ogrList[2].dersleriTamamladi, "5-alanli satir varsayilan 0;0 aldi");

    // 3. Basvuru ekleme, guncelleme, yaz-oku-yaz
    StajBasvurusu b;
    b.setOgrNo("123456");
    b.setKurumAdi("Test;Kurum A.S.");
    b.setKurumAdres("Trabzon");
    b.setUretimAlani("Yazilim");
    b.setTelefon("04621112233");
    b.setEposta("a@b.com");
    b.setWeb("");
    b.setYetkiliAdSoyad("Veli Can");
    b.setYetkiliGorev("Mudur");
    b.setYetkiliEposta("v@b.com");
    b.setMuhendisUnvan("Bilgisayar Muhendisi");
    b.setArgeVar(true);
    b.setCumartesiCalisir(false);
    Tarih t1, t2, t3;
    Tarih::ayristir("01.07.2026", t1);
    Tarih::ayristir("03.08.2026", t2);
    Tarih::ayristir("28.08.2026", t3);
    b.setBasvuruTarihi(t1);
    b.setBaslangic(t2);
    b.setBitis(t3);
    b.setTalepEdilenGun(20);
    b.setHesaplananGun(20);
    b.setDurum(StajBasvurusu::DURUM_BASVURU_BEKLIYOR);

    kontrol(dy.basvuruEkle(b, hata) && b.getBasvuruNo() == 1001, "Ilk basvuru numarasi 1001 olarak uretildi");
    StajBasvurusu b2 = b;
    kontrol(dy.basvuruEkle(b2, hata) && b2.getBasvuruNo() == 1002, "Ikinci basvuru numarasi 1002 olarak uretildi");

    b.setDurum(StajBasvurusu::DURUM_BASVURU_IADE);
    b.setBasvuruIadeGerekce("Ornek gerekce; detay");
    kontrol(dy.basvuruGuncelle(b, hata), "basvuruGuncelle basarili");

    std::vector<StajBasvurusu> bList;
    kontrol(dy.basvurulariOku(bList, hata) && bList.size() == 2, "2 basvuru yeniden okundu");
    kontrol(bList[0].getKurumAdi() == "Test,Kurum A.S.", "Basvuruda ';' temizlendi");
    kontrol(bList[0].getDurum() == StajBasvurusu::DURUM_BASVURU_IADE, "Durum guncellemesi kalici");
    kontrol(bList[0].getBasvuruIadeGerekce() == "Ornek gerekce, detay", "Iade gerekcesi korundu");

    // 4. sonlandirma_1001.txt key=value okuma (eksik alanli)
    {
        std::ofstream s(testDir + "/sonlandirma_1001.txt");
        s << "basvuruNo=1001\n"
          << "ogrenciNo=123456\n"
          << "stajDefteriTeslim=1\n"
          << "muhendisBelgesiTeslim=0\n"
          << "imzalarTam=1\n"
          << "sigortaUygun=1\n"
          << "fiiliStajGunu=20\n"
          << "projeAdi=Deneme=1\n"
          << "projeAciklamasi=Aciklama\n"
          << "raporAciklamasi=Rapor\n";
        // isYeriPuani bilerek eksik
    }
    StajSonlandirma sonl;
    kontrol(dy.sonlandirmaOku(1001, sonl, hata), "sonlandirmaOku dosya acildi");
    kontrol(!sonl.isAlanlarTam(), "Eksik isYeriPuani tespit edildi");
    kontrol(sonl.getProjeAdi() == "Deneme=1", "Deger icindeki '=' korundu");
    kontrol(sonl.getMuhendisBelgesiTeslim() == 0, "muhendisBelgesiTeslim=0 okundu");

    // 4b. sonlandirmaSablonuOlustur (yeni olusturma ve mevcut dosyayi ezmeme)
    kontrol(dy.sonlandirmaSablonuOlustur(b2, hata), "sonlandirmaSablonuOlustur yeni dosya olusturdu");
    StajSonlandirma sablon;
    kontrol(dy.sonlandirmaOku(b2.getBasvuruNo(), sablon, hata), "Olusturulan sonlandirma sablonu okundu");
    kontrol(sablon.getBasvuruNo() == b2.getBasvuruNo() &&
            sablon.getOgrenciNo() == b2.getOgrNo() &&
            sablon.getFiiliStajGunu() == b2.getHesaplananGun() &&
            !sablon.isAlanlarTam(),
            "Sablon basvuruNo/ogrenciNo/fiiliStajGunu dolu ve diger alanlar eksik");
    kontrol(dy.sonlandirmaSablonuOlustur(b, hata), "Mevcut sonlandirma dosyasinda hata dondurmedi");
    kontrol(dy.sonlandirmaOku(1001, sonl, hata) && sonl.getProjeAdi() == "Deneme=1",
            "Mevcut sonlandirma dosyasi ezilmedi");

    // 5. Degerlendirme ve sonuc guncelleme (cift kayit yok)
    StajDegerlendirme d1(1001, 80, 90, 70, 85, 75, 85);
    kontrol(dy.degerlendirmeKaydet(d1, hata), "degerlendirmeKaydet (yeni) basarili");
    StajDegerlendirme d2(1001, 100, 100, 100, 100, 100, 100);
    kontrol(dy.degerlendirmeKaydet(d2, hata), "degerlendirmeKaydet (guncelle) basarili");
    std::vector<StajDegerlendirme> dList;
    kontrol(dy.degerlendirmeleriOku(dList, hata) && dList.size() == 1 && dList[0].getPX100() == 10000,
            "degerlendirmeler.txt cift satir olusturmadi ve guncelledi");

    StajSonucKaydi sc{"123456", "Ali", "Yilmaz", 1001, "ABC", 20, 20, 20, 15};
    kontrol(dy.sonucKaydet(sc, hata), "sonucKaydet (yeni) basarili");
    sc.kabulEdilenGun = 20;
    kontrol(dy.sonucKaydet(sc, hata), "sonucKaydet (guncelle) basarili");
    std::vector<StajSonucKaydi> scList;
    kontrol(dy.sonuclariOku(scList, hata) && scList.size() == 1 && scList[0].kabulEdilenGun == 20,
            "staj_sonuclari.txt cift satir olusturmadi ve guncelledi");

    // 6. Varolmayan dizine yazma cokme yapmaz
    DosyaYoneticisi bozukDy("/tmp/olmayan_dizin_xyz_12345/alt");
    kontrol(!bozukDy.ogrencileriYaz({o1}, hata) && !hata.empty(), "Yazilamayan dizinde cokmeden hata dondurdu");

    std::filesystem::remove_all(testDir, ec);
    std::cout << "\nToplam: " << gecen << " gecti, " << kalan << " kaldi.\n";
    return kalan == 0 ? 0 : 1;
}
