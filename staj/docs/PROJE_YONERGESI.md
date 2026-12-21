# PROJE_YONERGESI.md: Staj Yonetim Sistemi (C++ OOP Donem Projesi)

Bu dosya, projeyi yurutecek tum ajanlarin tek referansidir. Her ajan gorevine baslamadan once bu dosyayi bastan sona okur. Celiski halinde oncelik sirasi: (1) odev metni, (2) bu dosyadaki "Degismez Kurallar", (3) "Kararlar" tablosu, (4) asama direktifleri.


Odev, Odevdeki ornek kodlar veya ogretmen kodlari olarak kastedilen kaynak NESNE_YONETIMLI_PROGRAMLAMA.pdf dosyasidir.

---

## 1. Proje Ozeti ve Degismez Kurallar

Konsol tabanli bir C++ uygulamasi. Ogrenci staj basvurusu yapar, komisyon onaylar veya iade eder, tamamlanan staj sonlandirilir ve komisyon KABUL EDILEN IS GUNU sayisini belirler. Veriler `.txt` dosyalarinda tutulur; program yeniden acildiginda kayitlar korunur.

**D1. Nihai sonuc not degil, kabul edilen is gunudur.** Ogrenci ekraninda puan gosterilmez.

**D2. Durum kodlari (aynen):** `BASVURU_BEKLIYOR`, `BASVURU_IADE`, `BASVURU_ONAYLANDI`, `SONLANDIRMA_BEKLIYOR`, `SONLANDIRMA_IADE`, `STAJ_DEGERLENDIRILDI`.

Gecisler:
`BASVURU_BEKLIYOR` -> `BASVURU_ONAYLANDI` | `BASVURU_IADE`
`BASVURU_IADE` -> (ogrenci duzenler) -> `BASVURU_BEKLIYOR`
`BASVURU_ONAYLANDI` -> (sonlandirma gecerli) -> `SONLANDIRMA_BEKLIYOR`
`SONLANDIRMA_BEKLIYOR` -> (komisyon uygun bulur) -> degerlendirme asamasi | `SONLANDIRMA_IADE`
`SONLANDIRMA_IADE` -> (ogrenci duzeltir) -> `SONLANDIRMA_BEKLIYOR`
degerlendirme tamamlaninca -> `STAJ_DEGERLENDIRILDI`

**D3. Degerlendirme formulu (kesirli, tam sayi aritmetigiyle):**

```
P = (3/20)*Proje + (1/20)*Duzen + (1/20)*Sunum + (3/20)*Icerik + (2/5)*Mulakat + (1/5)*IsYeri
P_x100 = 15*Proje + 5*Duzen + 5*Sunum + 15*Icerik + 40*Mulakat + 20*IsYeri   (P_x100 = 100*P)
G_d    = min(onaylanan_is_gunu, takvimden_hesaplanan_is_gunu, fiili_is_gunu)
G_k    = floor( (P_x100 * G_d) / 10000 )        (kabul edilen gun)
```

- Puanlar 0-100 arasi TAM SAYI kabul edilir; disindaki deger reddedilir.
- Floating point (`double`) ile gun hesabi YAPILMAZ. Tek bolme: tam sayi bolme (taban).
- Dogrulama ornekleri: G_d=20, P=75 -> P_x100=7500 -> 7500*20/10000 = 15. G_d=20, P=100 -> 20. G_d=17, P=82 -> 8200*17/10000 = 13 (13,94 tabana yuvarlanir).

**D4. Is gunu kurallari:** Pazar sayilmaz. Cumartesi yalnizca kurum cumartesi calisiyorsa sayilir. `resmi_tatiller.txt` icindeki gunler sayilmaz. Baslangic ve bitis tarihleri dahildir.

**D5. Basvuru kurallari (12):**
1. En az 4 tamamlanmis yariyil.
2. Tek basvuru en az 10 is gunu.
3. Ayni kurumda toplam en fazla 40 is gunu (normal kurum).
4. AR-GE yapan kurumda ayni kurumda toplam en fazla 60 is gunu.
5. Toplam zorunlu staj 60 is gunu olarak takip edilir.
6. Basvuru, baslangictan en az 20 gun once yapilir.
7. Baslangic ve bitis tarihleri gecerli (gercek takvim tarihi, bitis >= baslangic).
8. Pazar is gunu degil.
9. Cumartesi yalnizca kurum calisiyorsa is gunu.
10. Resmi tatiller is gunu degil.
11. Yetkili muhendis unvani uygun: Bilgisayar, Yazilim, Elektronik, Elektrik-Elektronik, Elektronik-Haberlesme Muhendisligi. Yalnizca "Elektrik Muhendisligi" YETERSIZ.
12. Staj yaz veya yariyil tatilinde yapilir; dersleri tamamlamis ogrenci icin donem ici istisna bayragi vardir.

Kullanicinin girdigi talep edilen gun ile hesaplanan gun uyusmuyorsa kullanici bilgilendirilir.

**D6. Menu metinleri ODEVDEKI GIBI, ASCII, aynen kullanilir** ("Ogrenci Girisi", "Seciminiz:", panel basliklari vb.).

**D7. Hicbir hata programi cokertmemeli.** Hatali girdi, eksik dosya, bozuk satir: aciklayici mesaj, program devam eder.

**D8. OOP zorunlulari:** class/object, encapsulation (private/protected), constructor, inheritance (`Kullanici` -> `Ogrenci`, `KomisyonUyesi`), en az bir saf virtual fonksiyon (`virtual void menuGoster() = 0;`), polymorphism (`Kullanici*` veya `Kullanici&` uzerinden CALISAN bir cagri), file I/O.

**D9. Ayni degerlendirme sonucu toplam staj gunune ikinci kez eklenmez.** Degerlendirme yeniden acilirsa eski kabul edilen gun duser, yenisi eklenir (fark uygulanir).

**D10. Ogrenci yalnizca kendi basvurusunu gorur ve degistirir.** Yalnizca `BASVURU_IADE` duzenlenebilir.

---

## 2. Kararlar (Asama 0)

| # | Konu | Karar | Durum |
|---|------|-------|-------|
| 1 | Yuvarlama | Taban (floor), tam sayi aritmetigi | Onayli (dokumanda teyit sorusu var) |
| 2 | Platform / derleyici | Linux (g++) | Onayli |
| 3 | Tatil donemleri | Yaz: 15 Haz - 15 Eyl, yariyil: 25 Oca - 10 Sub (sabit sabitler, `Tarih`/kural kodunda tek yerde). Ogrenci kaydinda `dersleriTamamladi` bayragi donem ici istisna icin | Onayli |
| 4 | Dosya formatlari | Noktali virgul ayracli satirlar (bkz. Bolum 5) | Onayli |
| 5 | Ayni kurum siniri | Kabul edilen gunler + onayli + bekleyen basvurularin gunleri toplanir | Onayli |
| 6 | Puan girisi | Komisyon bes olcutu girer (0-100 tam sayi); is yeri puani sonlandirma dosyasindan | Onayli |
| 7 | Kurum eslestirme | Kurum adi buyuk/kucuk harf duyarsiz, bas/son bosluklar kirpilarak karsilastirilir | Onayli |
| 8 | Karakter seti | ASCII (Turkce karakter yok) | Onayli |
| 9 | Grup bilgisi | Kerim ORUC 434384, Ahmet Faruk Bayram 443562 (rapor kapagi, Asama 11) | Onayli |
| 10 | Calisma bicimi | Kod calisma alaninda yazilip `g++` ile derlenebilir; kullanici kendi bilgisayarinda derler | Onayli |




## 3. Ajanlar Icin Ortak Kurallar

Her ajan prompt'u su cekirdegi icerir:

1. Once `PROJE_YONERGESI.md` ve ilgili asamanin girdi dosyalarini oku.
2. Yalnizca kendi asamanin dosyalarini olustur veya degistir. Baska asamanin dosyasina dokunman gerekiyorsa yapma, orkestratore raporla.
3. `TASARIM.md` icindeki `.h` imzalarina sadik kal. Imza degisikligi onerisi varsa kodu degistirme, raporla.
4. Her sinif icin `.h` ve `.cpp` ayri. Veri uyeleri private/protected. Constructor ile ilk deger.
5. Menu ve ekran metinleri odevdeki gibi, ASCII, nesne yonelimli programlama pdf belgesinden verileri cek.
6. Gun/puan hesaplarinda `double` kullanma, tam sayi aritmetigi (Degismez Kural D3).
7. Her dosya islemi hata kontrollu; basarisizlikta mesaj, cokme yok.
8. Isin sonunda derle (`g++ -std=c++17 -Wall -Wextra`), uyari ve hata sifir olmali. Derleme ciktisini raporla.
9. Raporun sonunda: olusturulan dosyalar, bitirme olcutu kontrolu (madde madde gecti/kaldi), orkestratore sorular.
10. Tahmin yurutme: belirsizlik varsa varsayim yapma, raporla.

Rapor sablonu (her ajan teslimi):

```
ASAMA: <no ve ad>
DOSYALAR: <liste>
DERLEME: <komut + sonuc>
BITIRME OLCUTLERI: <her madde: GECTI/KALDI + kanit>
SORULAR/SAPMALAR: <varsa>
```

Her asama sonunda Denetci ajan calisir: asamanin bitirme olcutlerini ve ilgili odev maddelerini kontrol listesine karsi isaretler. Denetci GECTI demeden sonraki asama baslamaz.

---

## 4. Asama Direktifleri

Dizin yapisi (Asama 1'de kesinlesir):

```
oop_donem_odev/
  include/*.h   src/*.cpp   main.cpp   Makefile
  data/staj_yonetim_test_verileri/ ogrenciler.txt komisyon.txt basvurular.txt degerlendirmeler.txt
        staj_sonuclari.txt resmi_tatiller.txt sonlandirma_XXXX.txt
  docs/ TASARIM.md test_raporu.md rapor.*
```

### Asama 0: Karar ve netlestirme
- Girdi: bu dosya, Bolum 2.
- Cikti: Bolum 2'deki ACIK maddelerin kapanmasi.
- Bitirme: 2, 9, 10 numarali maddeler kullanici tarafindan yanitlandi.

### Asama 1: Tasarim (Mimar ajan)
- Girdi: odev metni, Bolum 1, 2.
- Cikti: `docs/TASARIM.md`: sinif listesi ve tam `.h` imzalari, dosya formatlari, durum makinesi, hata kodlari/mesajlari, dizin yapisi, Makefile plani.
- Bitirme: tum odev gereksinimleri (D1-D10, 13 hata kontrolu) en az bir sinifa/metoda eslendi; imzalar celiskisiz.
- Prompt:
  > Mimar ajansin. PROJE_YONERGESI.md'yi oku. Staj Yonetim Sistemi icin TASARIM.md uret. Sinif listesi: Kullanici (soyut), Ogrenci, KomisyonUyesi, StajBasvurusu, StajSonlandirma, StajDegerlendirme, DosyaYoneticisi, Tarih. Her sinif icin tam `.h` imzasi yaz (uye degiskenler, constructor, getter/setter, metotlar). Durum makinesini ve dosya formatlarini (Bolum 5) metoda eslestir. Her odev maddesini (OOP tablosu, 13 hata kontrolu, 11 test) hangi metodun karsiladigini gosteren bir izlenebilirlik tablosu ekle. Kod yazma.

### Asama 2: Tarih ve is gunu (Cekirdek ajan A)
- Girdi: TASARIM.md. Cikti: `Tarih.h/.cpp`, `data/resmi_tatiller.txt`, kucuk test programi.
- Bitirme: GG.AA.YYYY ayristirma ve dogrulama (artik yil dahil); gun farki; `isGunuSay(bas, bit, cumartesiCalisir, tatiller)`; en az 6 el hesabi ile dogrulanmis test (Pazar, Cumartesi acik/kapali, tatil, ay/yil gecisi, gecersiz tarih 31.02).
- Prompt:
  > Cekirdek ajan A: Tarih sinifini TASARIM.md'ye gore yaz. Tarihleri takvim algoritmasiyla (gun sayisina cevirme) isle, harici kutuphane kullanma. Is gunu sayimi Degismez Kural D4'e uysun. `resmi_tatiller.txt` icin 2026 ve 2027 resmi tatillerini yaz (dini bayramlar icin dogru tarihleri arastir veya belirsizse orkestratore sor). Test ciktisini ve elle dogruladigin ornekleri raporla.

### Asama 3: Kullanici hiyerarsisi ve polimorfizm (Cekirdek ajan B)
- Girdi: TASARIM.md. Cikti: `Kullanici`, `Ogrenci`, `KomisyonUyesi` iskeleti (menuGoster override, giris), `main.cpp` ana menusu.
- Bitirme: ana menu odevdeki gibi; `Kullanici*` ile `menuGoster()` main'de cagriliyor; hatali giris mesaji; panel islemleri henuz stub.
- Prompt:
  > Cekirdek ajan B: Kullanici soyut sinifi (`virtual void menuGoster() = 0;`, virtual destructor), Ogrenci ve KomisyonUyesi turetilmis siniflarini yaz. Odevdeki ana menu, ogrenci paneli ve komisyon paneli basliklarini aynen kullan. `main` icinde giris basarili olunca `Kullanici* k` uzerinden `k->menuGoster()` cagir (polimorfizm calisan kodda gorunmeli). Panel secimleri simdilik "yapim asamasinda" stub'i olsun.

### Asama 4: DosyaYoneticisi (Cekirdek ajan C)
- Girdi: TASARIM.md Bolum dosya formatlari. Cikti: `DosyaYoneticisi.h/.cpp`.
- Bitirme: tum dosyalar icin oku/yaz/guncelle; bozuk satir atlanir ve uyari verilir; eksik dosya cokme yapmaz; guncelleme sirasinda veri kaybi yok (gecici dosyaya yazip yeniden adlandir); sonlandirma_XXXX.txt `anahtar=deger` ayristirma.
- Prompt:
  > Cekirdek ajan C: DosyaYoneticisi'ni yaz. Bolum 5'teki satir formatlarini birebir uygula. Alan icinde `;` gecmemesi icin yazarken temizle. Okuma hatalarinda exception firlatma yerine `bool`/hata mesaji dondur. Basvuru numarasi uretimi: dosyadaki en buyuk numara + 1 (ilk numara 1001). Ayri bir test programiyla yaz-oku-yaz dongusunun veriyi bozmadigini goster.

### Asama 5: StajBasvurusu ve kurallar (Ozellik ajani 1)
- Girdi: Asama 2 ve 4 ciktilari. Cikti: `StajBasvurusu.h/.cpp` ve dogrulama metodlari.
- Bitirme: D5'teki 12 kuralin her biri ayri, mesajli bir kontrol; kurum toplam gun sorgusu Karar 5'e gore; hesaplanan gun ile talep edilen gun uyusmazligi bildirimi; odev test senaryolari 1-6 birim testle gecti.
- Prompt:
  > Ozellik ajani 1: StajBasvurusu sinifini ve `dogrula(...)` kontrollerini yaz. Her kural ihlalinde hangi kuralin ihlal edildigini soyleyen mesaj dondur. Ayni kurum toplami hesaplanirken kurum adini Karar 7'ye gore normalize et. Test senaryolari 1-6'yi (odev Bolum 11) ve en az uc kendi sinir durumunu (ornek: tam 10 gun, tam 20 gun once, tam 40/60 gun) otomatik testle kanitla.

### Asama 6: Ogrenci paneli (Ozellik ajani 2)
- Girdi: Asama 3, 5. Cikti: Ogrenci menu 1-3 islemleri.
- Bitirme: yeni basvuru (ogrenci bilgileri kayittan), basvurulari goruntule (iade gerekcesi gorunur), iade edileni duzenle (yalniz `BASVURU_IADE`, sonra `BASVURU_BEKLIYOR`), baska ogrencinin basvurusuna erisim engeli.
- Prompt:
  > Ozellik ajani 2: Ogrenci panelinin 1, 2 ve 3. secimlerini yaz. Kullanicidan alinan her girdiyi dogrula (bos alan, tarih formati, 0/1 secimleri). Basarili basvuruda dosyaya yaz ve durumu `BASVURU_BEKLIYOR` yap. Kurallara uymayan basvuruyu kaydetme.

### Asama 7: StajSonlandirma (Ozellik ajani 3)
- Girdi: Asama 4, 6. Cikti: `StajSonlandirma.h/.cpp`, menu 4.
- Bitirme: odevdeki 6 adim sirayla uygulanir; basvuru no/ogrenci no eslesmesi; belge ve imza/sigorta kontrolu; fiili gun <= basvuru gunu tutarliligi; basarida `SONLANDIRMA_BEKLIYOR`, hatada ilgili hata mesaji; olmayan veya eksik dosya yonetilir; test 7 ve 8 gecti.
- Prompt:
  > Ozellik ajani 3: Staj sonlandirma islemini yaz. Yalniz `BASVURU_ONAYLANDI` ve (duzeltme icin) `SONLANDIRMA_IADE` durumundaki basvurulara izin ver. sonlandirma_<basvuruNo>.txt dosyasini DosyaYoneticisi uzerinden oku. Fiili gun, basvurudaki onayli gunden buyukse tutarsizlik hatasi ver. Her eksiklik icin ayri mesaj uret.

### Asama 8: Komisyon paneli (Ozellik ajani 4)
- Girdi: Asama 5, 7. Cikti: komisyon menu 1-6.
- Bitirme: bekleyenleri listele; detay goster; onayla; gerekceli iade (gerekce bos olamaz); sonlandirma taleplerini listele ve incele; sonlandirma iadesi gerekceli; uygun sonlandirma degerlendirme asamasina alinir; komisyon girisi `komisyon.txt` ile.
- Prompt:
  > Ozellik ajani 4: KomisyonUyesi panelinin 1-6. secimlerini yaz. Odevdeki "Basvuru No / Ogrenci / Kurum / Staj Suresi" ornek ekranini kullan. Iade gerekcesi bos kabul edilmez. Her islem basvuru kaydina islenir ve hemen dosyaya yazilir.

### Asama 9: StajDegerlendirme (Ozellik ajani 5)
- Girdi: Asama 8. Cikti: `StajDegerlendirme.h/.cpp`, komisyon menu 7-8, `degerlendirmeler.txt`, `staj_sonuclari.txt`, ogrenci menu 5.
- Bitirme: D3 formulu tam sayi aritmetigiyle; puan 0-100 disi reddedilir; degerlendirme puanlari ayri dosyada, sonuc dosyasinda yalniz gun bilgileri; ogrenci ekraninda odevdeki "STAJ DEGERLENDIRME SONUCU" formati ve puan yok; yeniden degerlendirmede toplam gun cift eklenmez (D9); test 9 ve 10 gecti.
- Prompt:
  > Ozellik ajani 5: Degerlendirmeyi D3'e gore yaz. `P_x100` ve `G_k` hesabini tek bir saf fonksiyonda topla ve odev ornekleri (75 -> 15, 100 -> 20) ile ek ornekle (82 puan, 17 gun -> 13) birim testle dogrula. Ogrencinin onceki kabul edilen toplam gunu, ayni basvuru yeniden degerlendirilirse eski deger cikarilarak guncellenir.

### Asama 10: Veri ve test (Test ajani)
- Girdi: Asama 9 sonrasi tam program. Cikti: ornek veri (en az 2 ogrenci, 1 komisyon, 2 basvuru, 2 sonlandirma), `docs/test_raporu.md`.
- Bitirme: odevdeki 11 senaryonun tamami calistirildi, her biri beklenen/gercek sonuc ile tabloda; en az 3 ek sinir durumu; program kapat-ac testinde kayitlar korundu; hicbir senaryoda cokme yok.
- Prompt:
  > Test ajani: Programi derle, odevdeki 11 senaryoyu girdi dosyalari ve stdin betikleriyle calistir, sonuclari `test_raporu.md` tablosuna yaz. Basarisiz senaryoda kodu duzeltme, hatayi ilgili asama ajanina atamak uzere raporla.

### Asama 11: Proje raporu (Rapor ajani)
- Girdi: tum kod ve test raporu, grup bilgisi (Karar 9). Cikti: en fazla 5 sayfa rapor.
- Bitirme: ilk sayfada grup bilgisi; amac, sinif yapisi, OOP kullanimi, dosya duzeni, test sonuclari; gereksiz bilgi yok; 5 sayfayi asmiyor.

### Asama 12: Son denetim ve teslim (Denetci ajan)
- Cikti: teslim zip'i: `.h/.cpp`, calistirilabilir proje, ornek `.txt` dosyalari, rapor.
- Bitirme: temiz dizinde sifirdan derleme gecti; Bolum 6 ve 7 kontrol listeleri tamam.

---

## 5. Dosya Formati Sozlesmeleri

Ayrac `;`. Alan icinde `;` kullanilamaz (yazarken temizlenir). Boolean alanlar `0/1`. Tarihler `GG.AA.YYYY`. Satir basi `#` yorum satiridir.

| Dosya | Satir yapisi |
|-------|--------------|
| `ogrenciler.txt` | `ogrNo;ad;soyad;bolum;tamamlananYariyil;oncekiKabulEdilenGun;dersleriTamamladi` |
| `komisyon.txt` | `kullaniciAdi;sifre;ad;soyad` (sifre duz metin, odev kapsami) |
| `basvurular.txt` | `basvuruNo;ogrNo;kurumAdi;kurumAdres;uretimAlani;telefon;eposta;web;yetkiliAdSoyad;yetkiliGorev;yetkiliEposta;muhendisUnvan;argeVar;cumartesiCalisir;basvuruTarihi;baslangic;bitis;talepEdilenGun;hesaplananGun;durum;basvuruIadeGerekce;sonlandirmaIadeGerekce` |
| `sonlandirma_XXXX.txt` | `anahtar=deger` satirlari (odevdeki ornek aynen); XXXX = basvuru no |
| `degerlendirmeler.txt` | `basvuruNo;pProje;pDuzen;pSunum;pIcerik;pMulakat;pIsYeri;pX100` |
| `staj_sonuclari.txt` | `ogrNo;ad;soyad;basvuruNo;kurum;basvurulanGun;hesaplananGun;fiiliGun;kabulEdilenGun` |
| `resmi_tatiller.txt` | `GG.AA.YYYY` |

Basvuru numarasi: 1001'den baslar, dosyadaki en buyuk numara + 1.

---

## 6. Denetim Kontrol Listesi

**OOP:** class/object, encapsulation, constructor, inheritance, virtual, polymorphism (calisan cagri), file I/O: her biri icin dosya:satir kaniti.

**13 hata kontrolu:** (1) 4 yariyil, (2) 10 gun minimum, (3) kurum toplam siniri, (4) 20 gun once, (5) gecersiz tarih, (6) zorunlu kurum bilgisi, (7) muhendis unvani, (8) onaysiz basvuruya sonlandirma, (9) sonlandirma dosyasi yok/eksik, (10) puan 0-100, (11) baska ogrencinin basvurusu, (12) cift toplama, (13) dosya okuma/yazma hatasi.

**11 test senaryosu:** odev Bolum 11, madde 1-11 + en az 3 ek sinir durumu.

---

## 7. Teslim Kontrol Listesi

- [ ] `.h` ve `.cpp` dosyalari, calistirilabilir proje 
- [ ] Ornek `.txt` dosyalari: en az 2 ogrenci, 1 komisyon kullanicisi, 2 basvuru, 2 sonlandirma kaydi
- [ ] Rapor: en fazla 5 sayfa, ilk sayfada grup bilgisi
- [ ] Temiz derleme, sifir uyari
- [ ] Program kapat-ac sonrasi kayitlar korunuyor
