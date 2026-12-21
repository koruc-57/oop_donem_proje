#ifndef STAJ_SONLANDIRMA_H
#define STAJ_SONLANDIRMA_H

#include "StajBasvurusu.h"

#include <ostream>
#include <string>
#include <vector>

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

    bool alanlarTam_;
    std::vector<std::string> eksikAlanlar_;

public:
    StajSonlandirma();

    int getBasvuruNo() const;
    void setBasvuruNo(int v);

    const std::string& getOgrenciNo() const;
    void setOgrenciNo(const std::string& v);

    int getStajDefteriTeslim() const;
    void setStajDefteriTeslim(int v);

    int getMuhendisBelgesiTeslim() const;
    void setMuhendisBelgesiTeslim(int v);

    int getImzalarTam() const;
    void setImzalarTam(int v);

    int getSigortaUygun() const;
    void setSigortaUygun(int v);

    int getFiiliStajGunu() const;
    void setFiiliStajGunu(int v);

    const std::string& getProjeAdi() const;
    void setProjeAdi(const std::string& v);

    const std::string& getProjeAciklamasi() const;
    void setProjeAciklamasi(const std::string& v);

    const std::string& getRaporAciklamasi() const;
    void setRaporAciklamasi(const std::string& v);

    int getIsYeriPuani() const;
    void setIsYeriPuani(int v);

    bool isAlanlarTam() const;
    void setAlanlarTam(bool v);

    const std::vector<std::string>& getEksikAlanlar() const;
    void setEksikAlanlar(const std::vector<std::string>& v);

    // 6 adimli sonlandirma dogrulamasi
    bool dogrula(const StajBasvurusu& basvuru,
                 const std::string& girisYapanOgrNo,
                 std::vector<std::string>& hatalar) const;

    void detayYazdir(std::ostream& out) const;
};

#endif
