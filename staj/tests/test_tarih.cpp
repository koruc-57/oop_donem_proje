#include "Tarih.h"

#include <iostream>
#include <vector>

static int gecen = 0;
static int kalan = 0;

static void kontrol(bool kosul, const std::string& ad, const std::string& detay = "") {
    if (kosul) {
        ++gecen;
        std::cout << "[GECTI] " << ad << '\n';
    } else {
        ++kalan;
        std::cout << "[KALDI] " << ad << (detay.empty() ? "" : " -> " + detay) << '\n';
    }
}

int main() {
    Tarih t;

    // 1. Artik yil ve gecersiz tarihler
    kontrol(Tarih::ayristir("29.02.2024", t) && t.toString() == "29.02.2024", "Artik yil 29.02.2024 gecerli");
    kontrol(!Tarih::ayristir("29.02.2026", t), "Artik olmayan yil 29.02.2026 gecersiz");
    kontrol(!Tarih::ayristir("31.02.2026", t), "Gecersiz tarih 31.02.2026 reddedildi");
    kontrol(!Tarih::ayristir("32.01.2026", t), "Gecersiz tarih 32.01.2026 reddedildi");
    kontrol(!Tarih::ayristir("1.1.2026", t), "Hatali format 1.1.2026 reddedildi");
    kontrol(Tarih::ayristir("29.02.2000", t), "400'e bolunen 2000 artik yil");
    kontrol(!Tarih::ayristir("29.02.1900", t), "100'e bolunen 1900 artik yil degil");

    // 2. Haftanin gunu ve gun farki
    Tarih pzt, paz, b2;
    Tarih::ayristir("03.08.2026", pzt);
    Tarih::ayristir("30.08.2026", paz);
    kontrol(pzt.haftaninGunu() == 1, "03.08.2026 Pazartesi (1)");
    kontrol(paz.haftaninGunu() == 0, "30.08.2026 Pazar (0)");

    Tarih::ayristir("01.07.2026", b2);
    kontrol(Tarih::gunFarki(b2, pzt) == 33, "01.07.2026 -> 03.08.2026 fark = 33 gun");

    // 3. El hesabi ile dogrulanan is gunu sayimi testleri (en az 6 senaryo)
    std::vector<Tarih> tatiller;
    Tarih tatil1, tatil2;
    Tarih::ayristir("15.07.2026", tatil1); // Carsamba
    Tarih::ayristir("01.01.2027", tatil2); // Cuma
    tatiller.push_back(tatil1);
    tatiller.push_back(tatil2);

    Tarih bas, bit;
    // Test A: Standart 4 hafta (03.08.2026 Pzt - 28.08.2026 Cum), Cmt kapali -> 20
    Tarih::ayristir("03.08.2026", bas);
    Tarih::ayristir("28.08.2026", bit);
    int gA = Tarih::isGunuSay(bas, bit, false, tatiller);
    kontrol(gA == 20, "Is gunu: 03.08-28.08.2026 Cmt kapali = 20", "gercek=" + std::to_string(gA));

    // Test B: Ayni aralikta Cmt acik (3 Cmt: 8, 15, 22 Agu) -> 23
    int gB = Tarih::isGunuSay(bas, bit, true, tatiller);
    kontrol(gB == 23, "Is gunu: 03.08-28.08.2026 Cmt acik = 23", "gercek=" + std::to_string(gB));

    // Test C: Tek Pazar gunu (30.08.2026) -> 0
    int gC = Tarih::isGunuSay(paz, paz, true, tatiller);
    kontrol(gC == 0, "Is gunu: tek Pazar gunu = 0", "gercek=" + std::to_string(gC));

    // Test D: Resmi tatil iceren hafta (13.07 Pzt - 17.07 Cum, 15.07 tatil) -> 4
    Tarih::ayristir("13.07.2026", bas);
    Tarih::ayristir("17.07.2026", bit);
    int gD = Tarih::isGunuSay(bas, bit, false, tatiller);
    kontrol(gD == 4, "Is gunu: 15.07.2026 tatilli hafta = 4", "gercek=" + std::to_string(gD));

    // Test E: Ay ve yil gecisi + resmi tatil (29.12.2026 Sal - 04.01.2027 Pzt)
    // Gunler: 29 Sal(1), 30 Car(2), 31 Per(3), 01 Cum(tatil), 02 Cmt(0), 03 Paz(0), 04 Pzt(4) -> 4
    Tarih::ayristir("29.12.2026", bas);
    Tarih::ayristir("04.01.2027", bit);
    int gE = Tarih::isGunuSay(bas, bit, false, tatiller);
    kontrol(gE == 4, "Is gunu: yil gecisi 29.12.2026-04.01.2027 (Cmt kapali) = 4", "gercek=" + std::to_string(gE));

    // Test F: Ayni aralik Cmt acik (02.01 Cmt eklenir) -> 5
    int gF = Tarih::isGunuSay(bas, bit, true, tatiller);
    kontrol(gF == 5, "Is gunu: yil gecisi 29.12.2026-04.01.2027 (Cmt acik) = 5", "gercek=" + std::to_string(gF));

    // Test G: 17.08.2026 - 11.09.2026 (ay gecisi) = 20
    Tarih::ayristir("17.08.2026", bas);
    Tarih::ayristir("11.09.2026", bit);
    int gG = Tarih::isGunuSay(bas, bit, false, tatiller);
    kontrol(gG == 20, "Is gunu: ay gecisi 17.08-11.09.2026 = 20", "gercek=" + std::to_string(gG));

    // Test H: 02.08.2027 - 27.08.2027 = 20
    Tarih::ayristir("02.08.2027", bas);
    Tarih::ayristir("27.08.2027", bit);
    int gH = Tarih::isGunuSay(bas, bit, false, tatiller);
    kontrol(gH == 20, "Is gunu: 02.08-27.08.2027 = 20", "gercek=" + std::to_string(gH));

    // Test I: Bitis < baslangic -> -1
    kontrol(Tarih::isGunuSay(bit, bas, false, tatiller) == -1, "Bitis < baslangic = -1");

    // 4. Tatil donemleri (Karar 3)
    Tarih t1, t2, t3, t4;
    Tarih::ayristir("15.06.2026", t1);
    Tarih::ayristir("15.09.2026", t2);
    Tarih::ayristir("16.09.2026", t3);
    Tarih::ayristir("25.01.2027", t4);
    kontrol(Tarih::tatilDonemindeMi(t1, t2), "Yaz donemi 15.06-15.09 gecerli");
    kontrol(!Tarih::tatilDonemindeMi(t1, t3), "16.09 yaz donemi disinda");
    Tarih t5;
    Tarih::ayristir("10.02.2027", t5);
    kontrol(Tarih::tatilDonemindeMi(t4, t5), "Yariyil donemi 25.01-10.02 gecerli");

    std::cout << "\nToplam: " << gecen << " gecti, " << kalan << " kaldi.\n";
    return kalan == 0 ? 0 : 1;
}
