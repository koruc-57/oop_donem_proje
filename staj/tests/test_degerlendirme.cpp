#include "StajDegerlendirme.h"

#include <iostream>
#include <sstream>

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
    // D3 dogrulama ornekleri
    // 1) G_d = 20, P = 75 -> P_x100 = 7500 -> 15
    int px1 = StajDegerlendirme::pX100Hesapla(75, 75, 75, 75, 75, 75);
    kontrol(px1 == 7500 && StajDegerlendirme::kabulEdilenGunHesapla(px1, 20) == 15,
            "Test 9: G_d=20, P=75 -> kabul=15");

    // 2) G_d = 20, P = 100 -> P_x100 = 10000 -> 20
    int px2 = StajDegerlendirme::pX100Hesapla(100, 100, 100, 100, 100, 100);
    kontrol(px2 == 10000 && StajDegerlendirme::kabulEdilenGunHesapla(px2, 20) == 20,
            "Test 10: G_d=20, P=100 -> kabul=20");

    // 3) G_d = 17, P = 82 -> P_x100 = 8200 -> floor(8200*17/10000) = 13 (13.94 tabana yuvarlanir)
    int px3 = StajDegerlendirme::pX100Hesapla(82, 82, 82, 82, 82, 82);
    kontrol(px3 == 8200 && StajDegerlendirme::kabulEdilenGunHesapla(px3, 17) == 13,
            "Ek ornek: G_d=17, P=82 -> kabul=13 (taban)");

    // 4) Ornek 1001: 80,90,70,85,75,85 -> P_x100 = 7975 -> 20 gun -> 15
    int px4 = StajDegerlendirme::pX100Hesapla(80, 90, 70, 85, 75, 85);
    kontrol(px4 == 7975 && StajDegerlendirme::kabulEdilenGunHesapla(px4, 20) == 15,
            "Ornek 1001: P_x100=7975, G_d=20 -> kabul=15");

    // 5) G_d = min(onaylanan, hesaplanan, fiili)
    kontrol(StajDegerlendirme::degerlendirilenGunHesapla(20, 19, 20) == 19,
            "G_d = min(20, 19, 20) = 19");
    kontrol(StajDegerlendirme::degerlendirilenGunHesapla(20, 20, 17) == 17,
            "G_d = min(20, 20, 17) = 17");

    // 6) Puan 0-100 disi reddedilir
    std::string hata;
    int gd = 0, gk = 0;
    StajDegerlendirme gecersiz1(1001, 101, 80, 80, 80, 80, 80);
    kontrol(!gecersiz1.hesapla(20, 20, 20, gd, gk, hata), "Puan 101 reddedilir");
    StajDegerlendirme gecersiz2(1001, -1, 80, 80, 80, 80, 80);
    kontrol(!gecersiz2.hesapla(20, 20, 20, gd, gk, hata), "Puan -1 reddedilir");

    // 7) Ogrenci cikti ekraninda puan YOK (D1)
    StajSonucKaydi sonuc{"123456", "Ali", "Yilmaz", 1001, "ABC Yazilim A.S.", 20, 20, 20, 15};
    std::ostringstream oss;
    StajDegerlendirme::sonucGosterOgrenci(oss, sonuc);
    std::string ekran = oss.str();
    kontrol(ekran.find("STAJ DEGERLENDIRME SONUCU") != std::string::npos &&
            ekran.find("Kabul Edilen Gun   : 15") != std::string::npos &&
            ekran.find("P_x100") == std::string::npos &&
            ekran.find("79.75") == std::string::npos &&
            ekran.find("Mulakat") == std::string::npos,
            "Ogrenci sonuc ekrani formati dogru ve puan icermiyor (D1)");

    std::cout << "\nToplam: " << gecen << " gecti, " << kalan << " kaldi.\n";
    return kalan == 0 ? 0 : 1;
}
