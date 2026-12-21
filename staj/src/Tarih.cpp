#include "Tarih.h"

#include <cctype>
#include <iomanip>
#include <sstream>
#include <unordered_set>

Tarih::Tarih() : gun_(0), ay_(0), yil_(0) {}

Tarih::Tarih(int gun, int ay, int yil) : gun_(gun), ay_(ay), yil_(yil) {}

int Tarih::getGun() const { return gun_; }
int Tarih::getAy() const { return ay_; }
int Tarih::getYil() const { return yil_; }

bool Tarih::artikYilMi(int yil) {
    return (yil % 4 == 0 && yil % 100 != 0) || (yil % 400 == 0);
}

int Tarih::ayinGunSayisi(int ay, int yil) {
    switch (ay) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return artikYilMi(yil) ? 29 : 28;
        default:
            return 0;
    }
}

bool Tarih::gecerliMi() const {
    if (yil_ < 1900 || yil_ > 2200) {
        return false;
    }
    if (ay_ < 1 || ay_ > 12) {
        return false;
    }
    int maxGun = ayinGunSayisi(ay_, yil_);
    return gun_ >= 1 && gun_ <= maxGun;
}

std::string Tarih::toString() const {
    if (!gecerliMi()) {
        return "";
    }
    std::ostringstream oss;
    oss << std::setfill('0')
        << std::setw(2) << gun_ << '.'
        << std::setw(2) << ay_ << '.'
        << std::setw(4) << yil_;
    return oss.str();
}

// Howard Hinnant civil-from/to-days algoritmasi (1970-01-01 = 0)
long long Tarih::gunSayisinaCevir(int y, int m, int d) {
    long long yy = static_cast<long long>(y) - (m <= 2 ? 1 : 0);
    long long era = (yy >= 0 ? yy : yy - 399) / 400;
    long long yoe = yy - era * 400;
    long long mp = m + (m > 2 ? -3 : 9);
    long long doy = (153 * mp + 2) / 5 + d - 1;
    long long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

long long Tarih::epochGunu() const {
    return gunSayisinaCevir(yil_, ay_, gun_);
}

int Tarih::haftaninGunu() const {
    if (!gecerliMi()) {
        return -1;
    }
    long long d = epochGunu();
    // 1970-01-01 Persembe (4): 0=Pazar, 1=Pazartesi, ..., 6=Cumartesi
    return static_cast<int>(((d + 4) % 7 + 7) % 7);
}

bool Tarih::operator==(const Tarih& diger) const {
    return gun_ == diger.gun_ && ay_ == diger.ay_ && yil_ == diger.yil_;
}

bool Tarih::operator!=(const Tarih& diger) const {
    return !(*this == diger);
}

bool Tarih::operator<(const Tarih& diger) const {
    return epochGunu() < diger.epochGunu();
}

bool Tarih::operator<=(const Tarih& diger) const {
    return epochGunu() <= diger.epochGunu();
}

bool Tarih::operator>(const Tarih& diger) const {
    return epochGunu() > diger.epochGunu();
}

bool Tarih::operator>=(const Tarih& diger) const {
    return epochGunu() >= diger.epochGunu();
}

bool Tarih::ayristir(const std::string& metin, Tarih& cikti) {
    size_t bas = 0;
    size_t son = metin.size();
    while (bas < son && std::isspace(static_cast<unsigned char>(metin[bas]))) {
        ++bas;
    }
    while (son > bas && std::isspace(static_cast<unsigned char>(metin[son - 1]))) {
        --son;
    }
    std::string s = metin.substr(bas, son - bas);

    // Tam olarak GG.AA.YYYY formati (10 karakter)
    if (s.size() != 10 || s[2] != '.' || s[5] != '.') {
        return false;
    }
    for (size_t i = 0; i < s.size(); ++i) {
        if (i == 2 || i == 5) {
            continue;
        }
        if (!std::isdigit(static_cast<unsigned char>(s[i]))) {
            return false;
        }
    }

    int g = (s[0] - '0') * 10 + (s[1] - '0');
    int a = (s[3] - '0') * 10 + (s[4] - '0');
    int y = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');

    Tarih aday(g, a, y);
    if (!aday.gecerliMi()) {
        return false;
    }
    cikti = aday;
    return true;
}

long long Tarih::gunFarki(const Tarih& baslangic, const Tarih& bitis) {
    return bitis.epochGunu() - baslangic.epochGunu();
}

int Tarih::isGunuSay(const Tarih& baslangic,
                     const Tarih& bitis,
                     bool cumartesiCalisir,
                     const std::vector<Tarih>& tatiller) {
    if (!baslangic.gecerliMi() || !bitis.gecerliMi() || bitis < baslangic) {
        return -1;
    }

    std::unordered_set<long long> tatilSet;
    for (const Tarih& t : tatiller) {
        if (t.gecerliMi()) {
            tatilSet.insert(t.epochGunu());
        }
    }

    long long bas = baslangic.epochGunu();
    long long bit = bitis.epochGunu();
    int isGunu = 0;

    for (long long d = bas; d <= bit; ++d) {
        int dow = static_cast<int>(((d + 4) % 7 + 7) % 7);
        if (dow == 0) {
            continue; // Pazar
        }
        if (dow == 6 && !cumartesiCalisir) {
            continue; // Cumartesi
        }
        if (tatilSet.find(d) != tatilSet.end()) {
            continue; // Resmi tatil
        }
        ++isGunu;
    }

    return isGunu;
}

namespace {
bool yazDonemindeMi(const Tarih& t) {
    int kod = t.getAy() * 100 + t.getGun();
    int bas = Tarih::YAZ_BAS_AY * 100 + Tarih::YAZ_BAS_GUN;
    int bit = Tarih::YAZ_BIT_AY * 100 + Tarih::YAZ_BIT_GUN;
    return kod >= bas && kod <= bit;
}

bool yariyilDonemindeMi(const Tarih& t) {
    int kod = t.getAy() * 100 + t.getGun();
    int bas = Tarih::YARIYIL_BAS_AY * 100 + Tarih::YARIYIL_BAS_GUN;
    int bit = Tarih::YARIYIL_BIT_AY * 100 + Tarih::YARIYIL_BIT_GUN;
    return kod >= bas && kod <= bit;
}
} // namespace

bool Tarih::gunTatilDonemindeMi(const Tarih& tarih) {
    if (!tarih.gecerliMi()) {
        return false;
    }
    return yazDonemindeMi(tarih) || yariyilDonemindeMi(tarih);
}

bool Tarih::tatilDonemindeMi(const Tarih& baslangic, const Tarih& bitis) {
    if (!baslangic.gecerliMi() || !bitis.gecerliMi() || bitis < baslangic) {
        return false;
    }
    if (baslangic.getYil() != bitis.getYil()) {
        return false;
    }
    bool yaz = yazDonemindeMi(baslangic) && yazDonemindeMi(bitis);
    bool yariyil = yariyilDonemindeMi(baslangic) && yariyilDonemindeMi(bitis);
    return yaz || yariyil;
}
