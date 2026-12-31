#include "DosyaYoneticisi.h"

#include <algorithm>
#include <cctype>
#include <climits>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <unordered_map>

DosyaYoneticisi::DosyaYoneticisi(const std::string& veriDizini)
    : veriDizini_(veriDizini) {}

const std::string& DosyaYoneticisi::getVeriDizini() const {
    return veriDizini_;
}

std::string DosyaYoneticisi::dosyaYolu(const std::string& dosyaAdi) const {
    if (veriDizini_.empty()) {
        return dosyaAdi;
    }
    char son = veriDizini_.back();
    if (son == '/' || son == '\\') {
        return veriDizini_ + dosyaAdi;
    }
    return veriDizini_ + "/" + dosyaAdi;
}

bool DosyaYoneticisi::atomikYaz(const std::string& yol, const std::string& icerik, std::string& hata) const {
    std::string geciciYol = yol + ".tmp";
    std::ofstream out(geciciYol, std::ios::out | std::ios::trunc | std::ios::binary);
    if (!out.is_open()) {
        hata = "HATA: Dosya yazmak icin acilamadi: " + geciciYol;
        return false;
    }

    out.write(icerik.data(), static_cast<std::streamsize>(icerik.size()));
    out.flush();
    if (!out.good()) {
        out.close();
        std::remove(geciciYol.c_str());
        hata = "HATA: Dosyaya veri yazilirken hata olustu: " + geciciYol;
        return false;
    }
    out.close();
    if (out.fail()) {
        std::remove(geciciYol.c_str());
        hata = "HATA: Dosya kapatilirken hata olustu: " + geciciYol;
        return false;
    }

    std::error_code ec;
    std::filesystem::rename(geciciYol, yol, ec);
    if (ec) {
        std::remove(geciciYol.c_str());
        hata = "HATA: Gecici dosya hedefe tasinamadi: " + yol + " (" + ec.message() + ")";
        return false;
    }
    return true;
}

std::string DosyaYoneticisi::trim(const std::string& s) {
    size_t bas = 0;
    size_t son = s.size();
    while (bas < son && std::isspace(static_cast<unsigned char>(s[bas]))) {
        ++bas;
    }
    while (son > bas && std::isspace(static_cast<unsigned char>(s[son - 1]))) {
        --son;
    }
    return s.substr(bas, son - bas);
}

std::string DosyaYoneticisi::kucukHarfAscii(const std::string& s) {
    std::string sonuc;
    sonuc.reserve(s.size());
    for (std::size_t i = 0; i < s.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (i + 1 < s.size()) {
            unsigned char n = static_cast<unsigned char>(s[i + 1]);
            if (c == 0xC3) {
                if (n == 0x87 || n == 0xA7) { sonuc.push_back('c'); ++i; continue; } // Ç / ç
                if (n == 0x96 || n == 0xB6) { sonuc.push_back('o'); ++i; continue; } // Ö / ö
                if (n == 0x9C || n == 0xBC) { sonuc.push_back('u'); ++i; continue; } // Ü / ü
            } else if (c == 0xC4) {
                if (n == 0x9E || n == 0x9F) { sonuc.push_back('g'); ++i; continue; } // Ğ / ğ
                if (n == 0xB0 || n == 0xB1) { sonuc.push_back('i'); ++i; continue; } // İ / ı
            } else if (c == 0xC5) {
                if (n == 0x9E || n == 0x9F) { sonuc.push_back('s'); ++i; continue; } // Ş / ş
            }
        }
        sonuc.push_back(static_cast<char>(std::tolower(c)));
    }
    return sonuc;
}

std::string DosyaYoneticisi::ayracTemizle(const std::string& s) {
    std::string temiz;
    temiz.reserve(s.size());
    for (char c : s) {
        if (c == ';') {
            temiz.push_back(',');
        } else if (c == '\r' || c == '\n') {
            temiz.push_back(' ');
        } else {
            temiz.push_back(c);
        }
    }
    return trim(temiz);
}

std::vector<std::string> DosyaYoneticisi::satirBol(const std::string& satir, char ayrac) {
    std::vector<std::string> parcalar;
    std::string aktif;
    for (char c : satir) {
        if (c == ayrac) {
            parcalar.push_back(aktif);
            aktif.clear();
        } else {
            aktif.push_back(c);
        }
    }
    parcalar.push_back(aktif);
    return parcalar;
}

bool DosyaYoneticisi::tamSayiCevir(const std::string& s, int& cikti) {
    std::string t = trim(s);
    if (t.empty()) {
        return false;
    }
    size_t idx = 0;
    bool negatif = false;
    if (t[0] == '-' || t[0] == '+') {
        negatif = (t[0] == '-');
        idx = 1;
    }
    if (idx >= t.size()) {
        return false;
    }
    long long deger = 0;
    for (; idx < t.size(); ++idx) {
        if (!std::isdigit(static_cast<unsigned char>(t[idx]))) {
            return false;
        }
        deger = deger * 10 + (t[idx] - '0');
        if (!negatif && deger > INT_MAX) {
            return false;
        }
        if (negatif && -deger < INT_MIN) {
            return false;
        }
    }
    cikti = static_cast<int>(negatif ? -deger : deger);
    return true;
}

bool DosyaYoneticisi::boolCevir(const std::string& s, bool& cikti) {
    std::string t = trim(s);
    if (t == "1") {
        cikti = true;
        return true;
    }
    if (t == "0") {
        cikti = false;
        return true;
    }
    return false;
}

static std::string satirSonuTemizle(const std::string& satir) {
    if (!satir.empty() && satir.back() == '\r') {
        return satir.substr(0, satir.size() - 1);
    }
    return satir;
}

bool DosyaYoneticisi::ogrencileriOku(std::vector<OgrenciKaydi>& liste, std::string& hata) const {
    liste.clear();
    std::string yol = dosyaYolu("ogrenciler.txt");
    std::ifstream in(yol);
    if (!in.is_open()) {
        hata = "HATA: Dosya okunamadi: " + yol;
        return false;
    }

    std::string ham;
    int satirNo = 0;
    while (std::getline(in, ham)) {
        ++satirNo;
        std::string satir = trim(satirSonuTemizle(ham));
        if (satir.empty() || satir[0] == '#') {
            continue;
        }
        std::vector<std::string> a = satirBol(satir, ';');
        if (a.size() != 5 && a.size() != 7) {
            std::cerr << "UYARI: ogrenciler.txt satir " << satirNo << " bozuk (alan sayisi=" << a.size() << "), atlandi.\n";
            continue;
        }

        OgrenciKaydi k;
        k.ogrNo = trim(a[0]);
        k.ad = trim(a[1]);
        k.soyad = trim(a[2]);
        k.bolum = trim(a[3]);
        if (k.ogrNo.empty() || k.ad.empty() || k.soyad.empty() || k.bolum.empty()) {
            std::cerr << "UYARI: ogrenciler.txt satir " << satirNo << " zorunlu alan bos, atlandi.\n";
            continue;
        }
        if (!tamSayiCevir(a[4], k.tamamlananYariyil) || k.tamamlananYariyil < 0) {
            std::cerr << "UYARI: ogrenciler.txt satir " << satirNo << " gecersiz yariyil, atlandi.\n";
            continue;
        }
        if (a.size() == 7) {
            if (!tamSayiCevir(a[5], k.oncekiKabulEdilenGun) || k.oncekiKabulEdilenGun < 0) {
                std::cerr << "UYARI: ogrenciler.txt satir " << satirNo << " gecersiz onceki gun, atlandi.\n";
                continue;
            }
            if (!boolCevir(a[6], k.dersleriTamamladi)) {
                std::cerr << "UYARI: ogrenciler.txt satir " << satirNo << " gecersiz dersleriTamamladi bayragi, atlandi.\n";
                continue;
            }
        }
        liste.push_back(k);
    }
    return true;
}

bool DosyaYoneticisi::ogrencileriYaz(const std::vector<OgrenciKaydi>& liste, std::string& hata) const {
    std::ostringstream oss;
    for (const OgrenciKaydi& k : liste) {
        oss << ayracTemizle(k.ogrNo) << ';'
            << ayracTemizle(k.ad) << ';'
            << ayracTemizle(k.soyad) << ';'
            << ayracTemizle(k.bolum) << ';'
            << k.tamamlananYariyil << ';'
            << k.oncekiKabulEdilenGun << ';'
            << (k.dersleriTamamladi ? 1 : 0) << '\n';
    }
    return atomikYaz(dosyaYolu("ogrenciler.txt"), oss.str(), hata);
}

bool DosyaYoneticisi::ogrenciGuncelle(const OgrenciKaydi& kayit, std::string& hata) const {
    std::vector<OgrenciKaydi> liste;
    if (!ogrencileriOku(liste, hata)) {
        return false;
    }
    bool bulundu = false;
    for (OgrenciKaydi& k : liste) {
        if (k.ogrNo == kayit.ogrNo) {
            k = kayit;
            bulundu = true;
            break;
        }
    }
    if (!bulundu) {
        hata = "HATA: Guncellenecek ogrenci bulunamadi: " + kayit.ogrNo;
        return false;
    }
    return ogrencileriYaz(liste, hata);
}

bool DosyaYoneticisi::komisyonOku(std::vector<KomisyonKaydi>& liste, std::string& hata) const {
    liste.clear();
    std::string yol = dosyaYolu("komisyon.txt");
    std::ifstream in(yol);
    if (!in.is_open()) {
        hata = "HATA: Dosya okunamadi: " + yol;
        return false;
    }

    std::string ham;
    int satirNo = 0;
    while (std::getline(in, ham)) {
        ++satirNo;
        std::string satir = trim(satirSonuTemizle(ham));
        if (satir.empty() || satir[0] == '#') {
            continue;
        }
        std::vector<std::string> a = satirBol(satir, ';');
        if (a.size() != 4) {
            std::cerr << "UYARI: komisyon.txt satir " << satirNo << " bozuk (alan sayisi=" << a.size() << "), atlandi.\n";
            continue;
        }
        KomisyonKaydi k;
        k.kullaniciAdi = trim(a[0]);
        k.sifre = trim(a[1]);
        k.ad = trim(a[2]);
        k.soyad = trim(a[3]);
        if (k.kullaniciAdi.empty() || k.sifre.empty() || k.ad.empty() || k.soyad.empty()) {
            std::cerr << "UYARI: komisyon.txt satir " << satirNo << " bos alan iceriyor, atlandi.\n";
            continue;
        }
        liste.push_back(k);
    }
    return true;
}

bool DosyaYoneticisi::komisyonYaz(const std::vector<KomisyonKaydi>& liste, std::string& hata) const {
    std::ostringstream oss;
    for (const KomisyonKaydi& k : liste) {
        oss << ayracTemizle(k.kullaniciAdi) << ';'
            << ayracTemizle(k.sifre) << ';'
            << ayracTemizle(k.ad) << ';'
            << ayracTemizle(k.soyad) << '\n';
    }
    return atomikYaz(dosyaYolu("komisyon.txt"), oss.str(), hata);
}

bool DosyaYoneticisi::basvurulariOku(std::vector<StajBasvurusu>& liste, std::string& hata) const {
    liste.clear();
    std::string yol = dosyaYolu("basvurular.txt");
    std::ifstream in(yol);
    if (!in.is_open()) {
        hata = "HATA: Dosya okunamadi: " + yol;
        return false;
    }

    std::string ham;
    int satirNo = 0;
    while (std::getline(in, ham)) {
        ++satirNo;
        std::string satir = trim(satirSonuTemizle(ham));
        if (satir.empty() || satir[0] == '#') {
            continue;
        }
        std::vector<std::string> a = satirBol(satir, ';');
        if (a.size() != 22) {
            std::cerr << "UYARI: basvurular.txt satir " << satirNo << " bozuk (alan sayisi=" << a.size() << "), atlandi.\n";
            continue;
        }

        int bNo = 0;
        int talepGun = 0;
        int hesapGun = 0;
        bool arge = false;
        bool cmt = false;
        Tarih basvuruTarihi;
        Tarih baslangic;
        Tarih bitis;

        if (!tamSayiCevir(a[0], bNo) || bNo <= 0 ||
            !boolCevir(a[12], arge) ||
            !boolCevir(a[13], cmt) ||
            !Tarih::ayristir(a[14], basvuruTarihi) ||
            !Tarih::ayristir(a[15], baslangic) ||
            !Tarih::ayristir(a[16], bitis) ||
            !tamSayiCevir(a[17], talepGun) ||
            !tamSayiCevir(a[18], hesapGun)) {
            std::cerr << "UYARI: basvurular.txt satir " << satirNo << " gecersiz alan degeri, atlandi.\n";
            continue;
        }

        std::string durum = trim(a[19]);
        if (!StajBasvurusu::gecerliDurumMu(durum)) {
            std::cerr << "UYARI: basvurular.txt satir " << satirNo << " gecersiz durum (" << durum << "), atlandi.\n";
            continue;
        }

        StajBasvurusu b;
        b.setBasvuruNo(bNo);
        b.setOgrNo(trim(a[1]));
        b.setKurumAdi(trim(a[2]));
        b.setKurumAdres(trim(a[3]));
        b.setUretimAlani(trim(a[4]));
        b.setTelefon(trim(a[5]));
        b.setEposta(trim(a[6]));
        b.setWeb(trim(a[7]));
        b.setYetkiliAdSoyad(trim(a[8]));
        b.setYetkiliGorev(trim(a[9]));
        b.setYetkiliEposta(trim(a[10]));
        b.setMuhendisUnvan(trim(a[11]));
        b.setArgeVar(arge);
        b.setCumartesiCalisir(cmt);
        b.setBasvuruTarihi(basvuruTarihi);
        b.setBaslangic(baslangic);
        b.setBitis(bitis);
        b.setTalepEdilenGun(talepGun);
        b.setHesaplananGun(hesapGun);
        b.setDurum(durum);
        b.setBasvuruIadeGerekce(trim(a[20]));
        b.setSonlandirmaIadeGerekce(trim(a[21]));

        liste.push_back(b);
    }
    return true;
}

bool DosyaYoneticisi::basvurulariYaz(const std::vector<StajBasvurusu>& liste, std::string& hata) const {
    std::ostringstream oss;
    for (const StajBasvurusu& b : liste) {
        oss << b.getBasvuruNo() << ';'
            << ayracTemizle(b.getOgrNo()) << ';'
            << ayracTemizle(b.getKurumAdi()) << ';'
            << ayracTemizle(b.getKurumAdres()) << ';'
            << ayracTemizle(b.getUretimAlani()) << ';'
            << ayracTemizle(b.getTelefon()) << ';'
            << ayracTemizle(b.getEposta()) << ';'
            << ayracTemizle(b.getWeb()) << ';'
            << ayracTemizle(b.getYetkiliAdSoyad()) << ';'
            << ayracTemizle(b.getYetkiliGorev()) << ';'
            << ayracTemizle(b.getYetkiliEposta()) << ';'
            << ayracTemizle(b.getMuhendisUnvan()) << ';'
            << (b.isArgeVar() ? 1 : 0) << ';'
            << (b.isCumartesiCalisir() ? 1 : 0) << ';'
            << b.getBasvuruTarihi().toString() << ';'
            << b.getBaslangic().toString() << ';'
            << b.getBitis().toString() << ';'
            << b.getTalepEdilenGun() << ';'
            << b.getHesaplananGun() << ';'
            << ayracTemizle(b.getDurum()) << ';'
            << ayracTemizle(b.getBasvuruIadeGerekce()) << ';'
            << ayracTemizle(b.getSonlandirmaIadeGerekce()) << '\n';
    }
    return atomikYaz(dosyaYolu("basvurular.txt"), oss.str(), hata);
}

int DosyaYoneticisi::sonrakiBasvuruNo() const {
    std::vector<StajBasvurusu> liste;
    std::string hata;
    int maxNo = 1000;
    if (basvurulariOku(liste, hata)) {
        for (const StajBasvurusu& b : liste) {
            if (b.getBasvuruNo() > maxNo) {
                maxNo = b.getBasvuruNo();
            }
        }
    }
    return maxNo + 1;
}

bool DosyaYoneticisi::basvuruEkle(StajBasvurusu& basvuru, std::string& hata) const {
    std::vector<StajBasvurusu> liste;
    std::string yol = dosyaYolu("basvurular.txt");
    std::error_code ec;
    if (std::filesystem::exists(yol, ec) && !ec) {
        if (!basvurulariOku(liste, hata)) {
            return false;
        }
    }
    int maxNo = 1000;
    for (const StajBasvurusu& b : liste) {
        if (b.getBasvuruNo() > maxNo) {
            maxNo = b.getBasvuruNo();
        }
    }
    basvuru.setBasvuruNo(maxNo + 1);
    liste.push_back(basvuru);
    return basvurulariYaz(liste, hata);
}

bool DosyaYoneticisi::basvuruGuncelle(const StajBasvurusu& basvuru, std::string& hata) const {
    std::vector<StajBasvurusu> liste;
    if (!basvurulariOku(liste, hata)) {
        return false;
    }
    bool bulundu = false;
    for (StajBasvurusu& b : liste) {
        if (b.getBasvuruNo() == basvuru.getBasvuruNo()) {
            b = basvuru;
            bulundu = true;
            break;
        }
    }
    if (!bulundu) {
        hata = "HATA: Guncellenecek basvuru bulunamadi: " + std::to_string(basvuru.getBasvuruNo());
        return false;
    }
    return basvurulariYaz(liste, hata);
}

bool DosyaYoneticisi::sonlandirmaOku(int basvuruNo, StajSonlandirma& cikti, std::string& hata) const {
    cikti = StajSonlandirma();
    std::string dosyaAdi = "sonlandirma_" + std::to_string(basvuruNo) + ".txt";
    std::string yol = dosyaYolu(dosyaAdi);
    std::ifstream in(yol);
    if (!in.is_open()) {
        hata = "HATA: Sonlandirma dosyasi bulunamadi veya acilamadi: " + yol;
        return false;
    }

    std::unordered_map<std::string, std::string> veriler;
    std::string ham;
    int satirNo = 0;
    while (std::getline(in, ham)) {
        ++satirNo;
        std::string satir = trim(satirSonuTemizle(ham));
        if (satir.empty() || satir[0] == '#') {
            continue;
        }
        size_t esit = satir.find('=');
        if (esit == std::string::npos) {
            std::cerr << "UYARI: " << dosyaAdi << " satir " << satirNo << " anahtar=deger biciminde degil, atlandi.\n";
            continue;
        }
        std::string anahtar = trim(satir.substr(0, esit));
        std::string deger = trim(satir.substr(esit + 1));
        if (!anahtar.empty()) {
            veriler[anahtar] = deger;
        }
    }

    const std::vector<std::string> zorunluAnahtarlar = {
        "basvuruNo", "ogrenciNo", "stajDefteriTeslim", "muhendisBelgesiTeslim",
        "imzalarTam", "sigortaUygun", "fiiliStajGunu",
        "projeAdi", "projeAciklamasi", "raporAciklamasi", "isYeriPuani"
    };

    std::vector<std::string> eksikler;
    for (const std::string& k : zorunluAnahtarlar) {
        auto it = veriler.find(k);
        if (it == veriler.end() || it->second.empty()) {
            eksikler.push_back(k);
        }
    }

    auto okuSayi = [&](const std::string& key, int& hedef) {
        auto it = veriler.find(key);
        if (it == veriler.end() || it->second.empty()) {
            return;
        }
        if (!tamSayiCevir(it->second, hedef)) {
            eksikler.push_back(key + " (gecersiz sayi)");
        }
    };

    auto okuBool = [&](const std::string& key, int& hedef) {
        auto it = veriler.find(key);
        if (it == veriler.end() || it->second.empty()) {
            return;
        }
        bool b = false;
        if (!boolCevir(it->second, b)) {
            eksikler.push_back(key + " (0 veya 1 olmali)");
        } else {
            hedef = b ? 1 : 0;
        }
    };

    int bNo = 0;
    int defter = 0;
    int muhendis = 0;
    int imza = 0;
    int sigorta = 0;
    int fiili = 0;
    int isYeriPuan = -1;

    okuSayi("basvuruNo", bNo);
    okuBool("stajDefteriTeslim", defter);
    okuBool("muhendisBelgesiTeslim", muhendis);
    okuBool("imzalarTam", imza);
    okuBool("sigortaUygun", sigorta);
    okuSayi("fiiliStajGunu", fiili);
    okuSayi("isYeriPuani", isYeriPuan);

    cikti.setBasvuruNo(bNo);
    if (veriler.count("ogrenciNo")) cikti.setOgrenciNo(veriler["ogrenciNo"]);
    cikti.setStajDefteriTeslim(defter);
    cikti.setMuhendisBelgesiTeslim(muhendis);
    cikti.setImzalarTam(imza);
    cikti.setSigortaUygun(sigorta);
    cikti.setFiiliStajGunu(fiili);
    if (veriler.count("projeAdi")) cikti.setProjeAdi(veriler["projeAdi"]);
    if (veriler.count("projeAciklamasi")) cikti.setProjeAciklamasi(veriler["projeAciklamasi"]);
    if (veriler.count("raporAciklamasi")) cikti.setRaporAciklamasi(veriler["raporAciklamasi"]);
    cikti.setIsYeriPuani(isYeriPuan);
    cikti.setEksikAlanlar(eksikler);
    cikti.setAlanlarTam(eksikler.empty());

    return true;
}

bool DosyaYoneticisi::sonlandirmaSablonuOlustur(const StajBasvurusu& basvuru, std::string& hata) const {
    std::string dosyaAdi = "sonlandirma_" + std::to_string(basvuru.getBasvuruNo()) + ".txt";
    std::string yol = dosyaYolu(dosyaAdi);

    std::error_code ec;
    if (std::filesystem::exists(yol, ec) && !ec) {
        return true;
    }

    std::ostringstream oss;
    oss << "basvuruNo=" << basvuru.getBasvuruNo() << '\n'
        << "ogrenciNo=" << basvuru.getOgrNo() << '\n'
        << "stajDefteriTeslim=0\n"
        << "muhendisBelgesiTeslim=0\n"
        << "imzalarTam=0\n"
        << "sigortaUygun=0\n"
        << "fiiliStajGunu=" << basvuru.getHesaplananGun() << '\n'
        << "projeAdi=\n"
        << "projeAciklamasi=\n"
        << "raporAciklamasi=\n"
        << "isYeriPuani=\n";

    return atomikYaz(yol, oss.str(), hata);
}

bool DosyaYoneticisi::degerlendirmeleriOku(std::vector<StajDegerlendirme>& liste, std::string& hata) const {
    liste.clear();
    std::string yol = dosyaYolu("degerlendirmeler.txt");
    std::ifstream in(yol);
    if (!in.is_open()) {
        hata = "HATA: Dosya okunamadi: " + yol;
        return false;
    }

    std::string ham;
    int satirNo = 0;
    while (std::getline(in, ham)) {
        ++satirNo;
        std::string satir = trim(satirSonuTemizle(ham));
        if (satir.empty() || satir[0] == '#') {
            continue;
        }
        std::vector<std::string> a = satirBol(satir, ';');
        if (a.size() != 8) {
            std::cerr << "UYARI: degerlendirmeler.txt satir " << satirNo << " bozuk (alan sayisi=" << a.size() << "), atlandi.\n";
            continue;
        }

        int vals[8];
        bool ok = true;
        for (int i = 0; i < 8; ++i) {
            if (!tamSayiCevir(a[i], vals[i])) {
                ok = false;
                break;
            }
        }
        if (!ok || vals[0] <= 0) {
            std::cerr << "UYARI: degerlendirmeler.txt satir " << satirNo << " gecersiz sayi, atlandi.\n";
            continue;
        }

        StajDegerlendirme d(vals[0], vals[1], vals[2], vals[3], vals[4], vals[5], vals[6]);
        d.setPX100(vals[7]);
        liste.push_back(d);
    }
    return true;
}

bool DosyaYoneticisi::degerlendirmeleriYaz(const std::vector<StajDegerlendirme>& liste, std::string& hata) const {
    std::ostringstream oss;
    for (const StajDegerlendirme& d : liste) {
        oss << d.getBasvuruNo() << ';'
            << d.getPProje() << ';'
            << d.getPDuzen() << ';'
            << d.getPSunum() << ';'
            << d.getPIcerik() << ';'
            << d.getPMulakat() << ';'
            << d.getPIsYeri() << ';'
            << d.getPX100() << '\n';
    }
    return atomikYaz(dosyaYolu("degerlendirmeler.txt"), oss.str(), hata);
}

bool DosyaYoneticisi::degerlendirmeKaydet(const StajDegerlendirme& kayit, std::string& hata) const {
    std::vector<StajDegerlendirme> liste;
    std::string yol = dosyaYolu("degerlendirmeler.txt");
    std::error_code ec;
    if (std::filesystem::exists(yol, ec) && !ec) {
        if (!degerlendirmeleriOku(liste, hata)) {
            return false;
        }
    }
    bool guncellendi = false;
    for (StajDegerlendirme& d : liste) {
        if (d.getBasvuruNo() == kayit.getBasvuruNo()) {
            d = kayit;
            guncellendi = true;
            break;
        }
    }
    if (!guncellendi) {
        liste.push_back(kayit);
    }
    return degerlendirmeleriYaz(liste, hata);
}

bool DosyaYoneticisi::sonuclariOku(std::vector<StajSonucKaydi>& liste, std::string& hata) const {
    liste.clear();
    std::string yol = dosyaYolu("staj_sonuclari.txt");
    std::ifstream in(yol);
    if (!in.is_open()) {
        hata = "HATA: Dosya okunamadi: " + yol;
        return false;
    }

    std::string ham;
    int satirNo = 0;
    while (std::getline(in, ham)) {
        ++satirNo;
        std::string satir = trim(satirSonuTemizle(ham));
        if (satir.empty() || satir[0] == '#') {
            continue;
        }
        std::vector<std::string> a = satirBol(satir, ';');
        if (a.size() != 9) {
            std::cerr << "UYARI: staj_sonuclari.txt satir " << satirNo << " bozuk (alan sayisi=" << a.size() << "), atlandi.\n";
            continue;
        }

        StajSonucKaydi s;
        s.ogrNo = trim(a[0]);
        s.ad = trim(a[1]);
        s.soyad = trim(a[2]);
        s.kurum = trim(a[4]);
        if (s.ogrNo.empty() || s.ad.empty() || s.soyad.empty() || s.kurum.empty() ||
            !tamSayiCevir(a[3], s.basvuruNo) || s.basvuruNo <= 0 ||
            !tamSayiCevir(a[5], s.basvurulanGun) ||
            !tamSayiCevir(a[6], s.hesaplananGun) ||
            !tamSayiCevir(a[7], s.fiiliGun) ||
            !tamSayiCevir(a[8], s.kabulEdilenGun)) {
            std::cerr << "UYARI: staj_sonuclari.txt satir " << satirNo << " gecersiz alan, atlandi.\n";
            continue;
        }
        liste.push_back(s);
    }
    return true;
}

bool DosyaYoneticisi::sonuclariYaz(const std::vector<StajSonucKaydi>& liste, std::string& hata) const {
    std::ostringstream oss;
    for (const StajSonucKaydi& s : liste) {
        oss << ayracTemizle(s.ogrNo) << ';'
            << ayracTemizle(s.ad) << ';'
            << ayracTemizle(s.soyad) << ';'
            << s.basvuruNo << ';'
            << ayracTemizle(s.kurum) << ';'
            << s.basvurulanGun << ';'
            << s.hesaplananGun << ';'
            << s.fiiliGun << ';'
            << s.kabulEdilenGun << '\n';
    }
    return atomikYaz(dosyaYolu("staj_sonuclari.txt"), oss.str(), hata);
}

bool DosyaYoneticisi::sonucKaydet(const StajSonucKaydi& kayit, std::string& hata) const {
    std::vector<StajSonucKaydi> liste;
    std::string yol = dosyaYolu("staj_sonuclari.txt");
    std::error_code ec;
    if (std::filesystem::exists(yol, ec) && !ec) {
        if (!sonuclariOku(liste, hata)) {
            return false;
        }
    }
    bool guncellendi = false;
    for (StajSonucKaydi& s : liste) {
        if (s.basvuruNo == kayit.basvuruNo) {
            s = kayit;
            guncellendi = true;
            break;
        }
    }
    if (!guncellendi) {
        liste.push_back(kayit);
    }
    return sonuclariYaz(liste, hata);
}

bool DosyaYoneticisi::resmiTatilleriOku(std::vector<Tarih>& liste, std::string& hata) const {
    liste.clear();
    std::string yol = dosyaYolu("resmi_tatiller.txt");
    std::ifstream in(yol);
    if (!in.is_open()) {
        hata = "HATA: Dosya okunamadi: " + yol;
        return false;
    }

    std::string ham;
    int satirNo = 0;
    while (std::getline(in, ham)) {
        ++satirNo;
        std::string satir = trim(satirSonuTemizle(ham));
        if (satir.empty() || satir[0] == '#') {
            continue;
        }
        Tarih t;
        if (!Tarih::ayristir(satir, t)) {
            std::cerr << "UYARI: resmi_tatiller.txt satir " << satirNo << " gecersiz tarih (" << satir << "), atlandi.\n";
            continue;
        }
        liste.push_back(t);
    }
    return true;
}
