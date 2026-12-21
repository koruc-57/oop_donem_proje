# Test Raporu: Staj Yonetim Sistemi

Derleyici ve bayraklar: `g++ (GCC) 16.2.1`, `-std=c++17 -Wall -Wextra -Iinclude` (sifir hata, sifir uyari).
Tum testler izole gecici dizinlerde ve gercek `staj_app` ikili dosyasi uzerinde calistirilmistir.

## 1. Birim Testleri

| Test Paketi | Calistirilan Test | Gecen | Kalan | Kapsam |
|-------------|-------------------|-------|-------|--------|
| `tests/test_tarih` | 22 | 22 | 0 | Artik yil (2000, 1900, 2024, 2026), gecersiz tarih (31.02, 32.01), haftanin gunu, gun farki, Cumartesi acik/kapali, Pazar, resmi tatil, ay/yil gecisi, yaz/yariyil tatil donemi |
| `tests/test_dosya` | 26 | 26 | 0 | Eksik dosya hata yonetimi, ilk numara 1001, bozuk satir atlama, `;` temizleme, 5-alanli PDF uyumlulugu, yaz-oku-yaz dongusu, `sonlandirma_XXXX.txt` eksik alan/deger icinde `=`, cift kayitsiz guncelleme, yazilamayan dizin |
| `tests/test_basvuru` | 21 | 21 | 0 | Senaryo 1-6, tum muhendis unvani kombinasyonlari, tam 10 gun siniri, tam 20 gun / 19 gun once siniri, tam 40 / 41 gun normal siniri, talep-hesap uyusmazlik uyarisi, donem ici istisna |
| `tests/test_degerlendirme` | 9 | 9 | 0 | D3 tam sayi formulu (75->15, 100->20, 82/17->13, 1001->7975/15), `G_d = min(...)`, 0-100 disi red, ogrenci ekraninda puan olmamasi |
| **Toplam** | **78** | **78** | **0** | |

## 2. Uctan Uca Senaryo Testleri (`tests/run_senaryo_tests.py`)

| Test | Senaryo | Beklenen Sonuc | Gercek Sonuc | Durum |
|------|---------|-----------------|--------------|-------|
| 1 | 4 yariyil tamamlamis ogrencinin uygun kuruma 20 is gunluk basvurusu | Basvuru 1005 olusturulur (`BASVURU_BEKLIYOR`) | `rc=0`, `1005;123456;Omega Yazilim A.S.` kaydedildi | GECTI |
| 2 | 2 yariyil tamamlamis ogrencinin basvurusu | `KURAL-01` ile reddedilir | `KURAL-01` goruldu, kayit olusmadi | GECTI |
| 3 | 8 is gunluk staj basvurusu | `KURAL-02` ile reddedilir | `KURAL-02` goruldu, kayit olusmadi | GECTI |
| 4 | Ayni normal kurumda 30 gun kabul + 20 gun talep | `KURAL-03` ile reddedilir (40 gun siniri) | `KURAL-03` ve `toplam: 50` goruldu | GECTI |
| 5 | AR-GE firmasinda 40 gun kabul + 20 gun talep (toplam 60) | Kabul edilir | `1006;123457;ARGE A.S.` olusturuldu | GECTI |
| 6 | Yetkili muhendis bilgisi eksik basvuru ve 1004 iade gerekcesi | Eksiklik gosterilir; iade gerekcesi gorunur | `Zorunlu kurum bilgisi eksik: Yetkili muhendis unvani` ve 1004 gerekcesi goruldu | GECTI |
| 7 | Onaylanmamis basvuru (1003) icin sonlandirma | `SONL-01` ile engellenir | `SONL-01` goruldu | GECTI |
| 8 | Sonlandirma dosyasinda muhendis belgesi eksik (`0`) | Hata gosterilir, durum degismez | `Muhendis belgesi teslim edilmemis` goruldu, durum `BASVURU_ONAYLANDI` kaldi | GECTI |
| 9 | 20 is gunluk stajin degerlendirme puani 75 | 15 is gunu kabul; ogrenci ekraninda puan yok | `staj_sonuclari.txt`: `15`; ogrenci ekraninda `P_x100`/`Mulakat`/`75` yok | GECTI |
| 10 | 20 is gunluk stajin degerlendirme puani 100 | 20 is gunu kabul | `staj_sonuclari.txt`: `20` | GECTI |
| 11 | Program kapatilip yeniden acilir | Onaylanan 1003 ikinci acilista korunur | Ikinci oturumda `BASVURU_ONAYLANDI` ve `GHI Bilisim Ltd.` goruldu | GECTI |
| E1 | Baska ogrencinin basvurusuna (123456 -> 1004) erisim | `ERISIM-01` ile duzenleme ve sonlandirma engellenir | 2 kez `ERISIM-01` goruldu | GECTI |
| E2 | Yeniden degerlendirmede cift toplama (D9) | Ayni puan fark=0 (15), yeni puan fark=+4 (19), tek satir | `ogrenciler.txt` once `15`, sonra `19`; `staj_sonuclari.txt` tek `1001` satiri | GECTI |
| E3 | Puan 0-100 sinir disi (105, -5) | `DEGER-01` hatasi verir, gecerli giriste devam eder | 2 kez `DEGER-01` goruldu, degerlendirme tamamlandi | GECTI |
| E4 | Iade edilen 1004'u duzenleme, bos gerekce reddi ve hatali menu girdisi (`abc`) | 1004 `BASVURU_BEKLIYOR` olur, bos gerekce reddedilir, cokme yok | Tum kosullar saglandi (`rc=0`) | GECTI |
| E5 | Olmayan sonlandirma dosyasi ve fiili gun > onaylanan gun | Her iki hata cokmeden raporlanir | `Sonlandirma dosyasi bulunamadi` ve `SONL-05` goruldu | GECTI |

**Sonuc:** 16/16 uctan uca senaryo `GECTI`, 78/78 birim testi `GECTI`, hicbir senaryoda cokme olmadi.
