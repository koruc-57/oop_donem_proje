#!/usr/bin/env python3
"""End-to-end scenario test runner for staj_app.

Runs all 11 official scenarios from NESNE YONELIMLI PROGRAMLAMA.pdf Section 11
plus 4 extra boundary/error scenarios in isolated temporary data directories.
"""

import os
import shutil
import subprocess
import tempfile

BASE_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = os.path.join(BASE_DIR, "staj_app")
SEED_DATA = os.path.join(BASE_DIR, "data")


def run_app(data_dir, stdin_text):
    proc = subprocess.run(
        [BIN, data_dir],
        input=stdin_text,
        text=True,
        capture_output=True,
        timeout=10,
    )
    return proc.returncode, proc.stdout, proc.stderr


def copy_seed(tmp_root, name):
    d = os.path.join(tmp_root, name)
    shutil.copytree(SEED_DATA, d)
    return d


def read_file(path):
    with open(path, "r", encoding="utf-8") as f:
        return f.read()


def write_file(path, content):
    with open(path, "w", encoding="utf-8") as f:
        f.write(content)


def main():
    results = []

    def record(tid, desc, expected, passed, evidence):
        results.append((tid, desc, expected, "GECTI" if passed else "KALDI", evidence))
        status = "GECTI" if passed else "KALDI"
        print(f"[{status}] {tid}: {desc} | {evidence}")

    with tempfile.TemporaryDirectory(prefix="staj_e2e_") as tmp:
        # Test 1: 4 yariyil tamamlamis ogrencinin uygun kuruma 20 is gunluk basvurusu
        d1 = copy_seed(tmp, "t1")
        inp1 = "\n".join([
            "1", "123456",
            "1",
            "Omega Yazilim A.S.",
            "Teknokent, Trabzon",
            "Yazilim gelistirme",
            "04625551122",
            "ik@omega.com",
            "https://omega.example",
            "Kemal Kaya",
            "Takim Lideri",
            "kemal@omega.com",
            "Bilgisayar Muhendisi",
            "0", "0",
            "01.07.2026",
            "03.08.2026",
            "28.08.2026",
            "20",
            "0", "0", ""
        ])
        rc, out, err = run_app(d1, inp1)
        btxt = read_file(os.path.join(d1, "basvurular.txt"))
        ok = rc == 0 and "Basvuru basariyla olusturuldu." in out and "1005;123456;Omega Yazilim A.S." in btxt and "BASVURU_BEKLIYOR" in out
        record("1", "4 yariyil ogrencinin 20 is gunluk uygun basvurusu", "Basvuru 1005 olusturulur (BASVURU_BEKLIYOR)", ok,
               "rc=" + str(rc) + ", 1005 kaydedildi=" + str("1005;123456;Omega Yazilim A.S." in btxt))

        # Test 2: 2 yariyil tamamlamis ogrencinin basvurusu reddedilir
        d2 = copy_seed(tmp, "t2")
        inp2 = "\n".join(["1", "123458", "1", "0", "0", ""])
        rc, out, _ = run_app(d2, inp2)
        btxt = read_file(os.path.join(d2, "basvurular.txt"))
        ok = rc == 0 and "KURAL-01" in out and "1005;" not in btxt
        record("2", "2 yariyil ogrencinin basvurusu", "KURAL-01 ile reddedilir", ok,
               "KURAL-01 goruldu=" + str("KURAL-01" in out))

        # Test 3: 8 is gunluk staj basvurusu reddedilir
        d3 = copy_seed(tmp, "t3")
        inp3 = "\n".join([
            "1", "123457",
            "1",
            "Kisa Staj A.S.", "Trabzon", "Yazilim", "04621112233", "a@b.com", "",
            "Ali Veli", "Mudur", "av@b.com", "Yazilim Muhendisi",
            "0", "0",
            "01.07.2026", "03.08.2026", "12.08.2026", "8",
            "0", "0", ""
        ])
        rc, out, _ = run_app(d3, inp3)
        ok = rc == 0 and "KURAL-02" in out and "Kisa Staj A.S." not in read_file(os.path.join(d3, "basvurular.txt"))
        record("3", "8 is gunluk staj basvurusu", "KURAL-02 ile reddedilir", ok,
               "KURAL-02 goruldu=" + str("KURAL-02" in out))

        # Test 4: Ayni normal kurumda 30 gun kabul edilmisken 20 gun daha -> 40 siniri asimi
        d4 = copy_seed(tmp, "t4")
        with open(os.path.join(d4, "basvurular.txt"), "a", encoding="utf-8") as f:
            f.write("1005;123457;Norm A.S.;Trabzon;Yazilim;04620001122;a@n.com;;Can Oz;Lider;c@n.com;Bilgisayar Muhendisi;0;0;01.05.2026;15.06.2026;24.07.2026;30;30;STAJ_DEGERLENDIRILDI;;\n")
        with open(os.path.join(d4, "staj_sonuclari.txt"), "a", encoding="utf-8") as f:
            f.write("123457;Ayse;Demir;1005;Norm A.S.;30;30;30;30\n")
        inp4 = "\n".join([
            "1", "123457",
            "1",
            "  norm a.s.  ", "Trabzon", "Yazilim", "04620001122", "a@n.com", "",
            "Can Oz", "Lider", "c@n.com", "Bilgisayar Muhendisi",
            "0", "0",
            "01.07.2026", "03.08.2026", "28.08.2026", "20",
            "0", "0", ""
        ])
        rc, out, _ = run_app(d4, inp4)
        ok = rc == 0 and "KURAL-03" in out and "toplam: 50" in out
        record("4", "Normal kurumda 30+20 = 50 > 40", "KURAL-03 ile reddedilir", ok,
               "KURAL-03/toplam 50 goruldu=" + str("KURAL-03" in out and "toplam: 50" in out))

        # Test 5: AR-GE firmasinda toplam 60 gune ulasacak basvuru kabul edilir
        d5 = copy_seed(tmp, "t5")
        with open(os.path.join(d5, "basvurular.txt"), "a", encoding="utf-8") as f:
            f.write("1005;123457;Arge A.S.;Trabzon;AR-GE;04620001133;a@ar.com;;Can Oz;Lider;c@ar.com;Yazilim Muhendisi;1;0;01.05.2026;15.06.2026;07.08.2026;40;40;STAJ_DEGERLENDIRILDI;;\n")
        with open(os.path.join(d5, "staj_sonuclari.txt"), "a", encoding="utf-8") as f:
            f.write("123457;Ayse;Demir;1005;Arge A.S.;40;40;40;40\n")
        inp5 = "\n".join([
            "1", "123457",
            "1",
            "ARGE A.S.", "Trabzon", "AR-GE", "04620001133", "a@ar.com", "",
            "Can Oz", "Lider", "c@ar.com", "Yazilim Muhendisi",
            "1", "0",
            "01.07.2027", "02.08.2027", "27.08.2027", "20",
            "0", "0", ""
        ])
        rc, out, _ = run_app(d5, inp5)
        ok = rc == 0 and "Basvuru basariyla olusturuldu." in out and "1006;123457;ARGE A.S." in read_file(os.path.join(d5, "basvurular.txt"))
        record("5", "AR-GE kurumda 40+20 = 60", "Kabul edilir (1006 olusturulur)", ok,
               "1006 olusturuldu=" + str("1006;123457;ARGE A.S." in read_file(os.path.join(d5, "basvurular.txt"))))

        # Test 6: Yetkili muhendis bilgisi eksik basvuru (ve iade edilen 1004'un goruntulenmesi)
        d6 = copy_seed(tmp, "t6")
        inp6 = "\n".join([
            "1", "123459",
            "1",
            "Eksik A.S.", "Trabzon", "Yazilim", "04621112233", "a@e.com", "",
            "Ali Veli", "Mudur", "av@e.com", "",
            "0", "0",
            "01.07.2026", "03.08.2026", "28.08.2026", "20",
            "2", "0", "0", ""
        ])
        rc, out, _ = run_app(d6, inp6)
        ok = rc == 0 and "Zorunlu kurum bilgisi eksik: Yetkili muhendis unvani" in out and "Yetkili muhendisin unvani eksik." in out
        record("6", "Yetkili muhendis bilgisi eksik basvuru", "Eksiklik gosterilir ve reddedilir; iade gerekcesi gorunur", ok,
               "Eksik unvan mesaji ve 1004 iade gerekcesi goruldu=" + str(ok))

        # Test 7: Onaylanmamis basvuru (1003 BASVURU_BEKLIYOR) icin sonlandirma engellenir
        d7 = copy_seed(tmp, "t7")
        inp7 = "\n".join(["1", "123456", "4", "1003", "0", "0", ""])
        rc, out, _ = run_app(d7, inp7)
        ok = rc == 0 and "SONL-01" in out and "1003;" in read_file(os.path.join(d7, "basvurular.txt"))
        record("7", "Onaylanmamis basvuru (1003) icin sonlandirma", "SONL-01 ile engellenir", ok,
               "SONL-01 goruldu=" + str("SONL-01" in out))

        # Test 8: Sonlandirma dosyasinda muhendis belgesi eksik (muhendisBelgesiTeslim=0)
        d8 = copy_seed(tmp, "t8")
        with open(os.path.join(d8, "basvurular.txt"), "a", encoding="utf-8") as f:
            f.write("1005;123457;Belge A.S.;Trabzon;Yazilim;04621112233;a@b.com;;Ece;Lider;e@b.com;Bilgisayar Muhendisi;0;0;01.07.2026;03.08.2026;28.08.2026;20;20;BASVURU_ONAYLANDI;;\n")
        write_file(os.path.join(d8, "sonlandirma_1005.txt"), "\n".join([
            "basvuruNo=1005", "ogrenciNo=123457",
            "stajDefteriTeslim=1", "muhendisBelgesiTeslim=0", "imzalarTam=1", "sigortaUygun=1",
            "fiiliStajGunu=20", "projeAdi=Test", "projeAciklamasi=Test", "raporAciklamasi=Test",
            "isYeriPuani=80"
        ]) + "\n")
        inp8 = "\n".join(["1", "123457", "4", "1005", "0", "0", ""])
        rc, out, _ = run_app(d8, inp8)
        ok = rc == 0 and "Muhendis belgesi teslim edilmemis" in out and "1005;123457;Belge A.S." in read_file(os.path.join(d8, "basvurular.txt")) and "BASVURU_ONAYLANDI" in read_file(os.path.join(d8, "basvurular.txt"))
        record("8", "Sonlandirma dosyasinda muhendis belgesi eksik", "Hata gosterilir ve durum degismez", ok,
               "muhendisBelgesiTeslim hatasi=" + str("Muhendis belgesi teslim edilmemis" in out))

        # Test 9: 20 is gunluk stajin degerlendirme puani 75 -> 15 kabul edilir
        d9 = copy_seed(tmp, "t9")
        # 1002'nin isYeriPuani=90 oldugundan P=75 icin komisyon puanlarini sec:
        # 20*90=1800, kalan %80 toplam 5700 olmali -> 71.25 -> or. Proje=70(1050), Duzen=75(375), Sunum=75(375), Icerik=70(1050), Mulakat=71.25?
        # Tam sayi icin isYeriPuani=75 ayarlayalim -> hepsi 75 -> P_x100=7500 -> 15!
        write_file(os.path.join(d9, "sonlandirma_1002.txt"),
                   read_file(os.path.join(d9, "sonlandirma_1002.txt")).replace("isYeriPuani=90", "isYeriPuani=75"))
        inp9 = "\n".join([
            "2", "komisyon1", "1234",
            "7", "1002", "75", "75", "75", "75", "75",
            "0",
            "1", "123457", "5", "0",
            "0", ""
        ])
        rc, out, _ = run_app(d9, inp9)
        stxt = read_file(os.path.join(d9, "staj_sonuclari.txt"))
        ok = (rc == 0 and "Kabul Edilen Gun  : 15" in out
              and "Kabul Edilen Gun   : 15" in out
              and "123457;Ayse;Demir;1002;DEF Teknoloji A.S.;20;20;20;15" in stxt
              and "STAJ DEGERLENDIRME SONUCU" in out)
        # Ogrenci bolumunde puan olmamali
        ogr_part = out.split("STAJ DEGERLENDIRME SONUCU")[-1]
        ok = ok and ("P_x100" not in ogr_part and "Mulakat" not in ogr_part and "75" not in ogr_part)
        record("9", "20 is gunluk stajin puani 75", "15 is gunu kabul edilir; ogrenci ekraninda puan yok", ok,
               "sonuc satiri 15=" + str("1002;DEF Teknoloji A.S.;20;20;20;15" in stxt))

        # Test 10: 20 is gunluk stajin degerlendirme puani 100 -> 20 kabul edilir
        d10 = copy_seed(tmp, "t10")
        write_file(os.path.join(d10, "sonlandirma_1002.txt"),
                   read_file(os.path.join(d10, "sonlandirma_1002.txt")).replace("isYeriPuani=90", "isYeriPuani=100"))
        inp10 = "\n".join([
            "2", "komisyon1", "1234",
            "7", "1002", "100", "100", "100", "100", "100",
            "0", "0", ""
        ])
        rc, out, _ = run_app(d10, inp10)
        stxt = read_file(os.path.join(d10, "staj_sonuclari.txt"))
        ok = rc == 0 and "Kabul Edilen Gun  : 20" in out and "123457;Ayse;Demir;1002;DEF Teknoloji A.S.;20;20;20;20" in stxt
        record("10", "20 is gunluk stajin puani 100", "20 is gunu kabul edilir", ok,
               "sonuc satiri 20=" + str("1002;DEF Teknoloji A.S.;20;20;20;20" in stxt))

        # Test 11: Program kapatilip yeniden acildiginda onceki kayitlar korunur
        d11 = copy_seed(tmp, "t11")
        # 1. oturum: komisyon 1003'u onaylar ve kapatir
        run_app(d11, "\n".join(["2", "komisyon1", "1234", "3", "1003", "1", "0", "0", ""]))
        # 2. oturum: ogrenci 123456 girer ve basvurulari goruntuler
        rc, out, _ = run_app(d11, "\n".join(["1", "123456", "2", "0", "0", ""]))
        ok = rc == 0 and "BASVURU_ONAYLANDI" in out and "GHI Bilisim Ltd." in out
        record("11", "Program kapat-ac sonrasi kalicilik", "Onaylanan 1003 ikinci acilista korunur", ok,
               "BASVURU_ONAYLANDI goruldu=" + str("BASVURU_ONAYLANDI" in out))

        # Ek Sinir Test 1 (E1): Baska ogrencinin basvurusuna erisim engeli (123456 -> 1004)
        de1 = copy_seed(tmp, "e1")
        rc, out, _ = run_app(de1, "\n".join(["1", "123456", "3", "1004", "4", "1004", "0", "0", ""]))
        ok = rc == 0 and out.count("ERISIM-01") >= 2
        record("E1", "Baska ogrencinin basvurusuna erisim", "ERISIM-01 ile duzenleme ve sonlandirma engellenir", ok,
               "ERISIM-01 sayisi=" + str(out.count("ERISIM-01")))

        # Ek Sinir Test 2 (E2): Yeniden degerlendirmede cift toplama engeli (D9)
        de2 = copy_seed(tmp, "e2")
        # 1001'i ayni puanlarla tekrar degerlendir (onceki kabul=15, yeni=15 -> fark=0, ogrenciler.txt hala 15)
        inp_e2a = "\n".join(["2", "komisyon1", "1234", "7", "1001", "80", "90", "70", "85", "75", "0", "0", ""])
        run_app(de2, inp_e2a)
        otxt_a = read_file(os.path.join(de2, "ogrenciler.txt"))
        # Sonra 100 puanlarla yeniden degerlendir -> 1001 kabul: 15 -> 17 (isYeri=85 -> 8000+1700=9700 -> 19!)
        # 15*100+5*100+5*100+15*100+40*100+20*85 = 9700 -> floor(9700*20/10000) = 19, fark = +4 -> toplam 19
        inp_e2b = "\n".join(["2", "komisyon1", "1234", "7", "1001", "100", "100", "100", "100", "100", "0", "0", ""])
        rc, out, _ = run_app(de2, inp_e2b)
        otxt_b = read_file(os.path.join(de2, "ogrenciler.txt"))
        stxt_b = read_file(os.path.join(de2, "staj_sonuclari.txt"))
        ok = (rc == 0
              and "123456;Ali;Yilmaz;Bilgisayar Muhendisligi;4;15;0" in otxt_a
              and "123456;Ali;Yilmaz;Bilgisayar Muhendisligi;4;19;0" in otxt_b
              and stxt_b.count(";1001;") == 1)
        record("E2", "Yeniden degerlendirmede cift toplama (D9)", "Ayni puan fark=0 (15), yeni puan fark=+4 (19), tek satir", ok,
               "ayni=15:" + str(";4;15;0" in otxt_a) + ", yeni=19:" + str(";4;19;0" in otxt_b))

        # Ek Sinir Test 3 (E3): Puan 0-100 disinda reddedilir (105 ve -5)
        de3 = copy_seed(tmp, "e3")
        inp_e3 = "\n".join(["2", "komisyon1", "1234", "7", "1002", "105", "-5", "80", "80", "80", "80", "80", "0", "0", ""])
        rc, out, _ = run_app(de3, inp_e3)
        ok = rc == 0 and out.count("DEGER-01") >= 2 and "Degerlendirme Tamamlandi" in out
        record("E3", "Puan 0-100 sinir disi (105, -5)", "DEGER-01 hatasi verir, gecerli giriste devam eder", ok,
               "DEGER-01 sayisi=" + str(out.count("DEGER-01")))

        # Ek Sinir Test 4 (E4): Iade edilen 1004'un duzenlenmesi ve bos gerekce reddi + gecersiz menu girdisi
        de4 = copy_seed(tmp, "e4")
        # 1004'te yalnizca muhendis unvanini "Bilgisayar Muhendisi" olarak guncelle (digerleri Enter)
        inp_e4 = "\n".join([
            "1", "123459",
            "abc",  # hatali menu girdisi -> cokmemeli
            "3", "1004",
            "", "", "", "", "", "", "", "", "",  # ilk 9 alan ayni
            "Bilgisayar Muhendisi",
            "", "", "", "", "", "",  # kalan 6 alan ayni
            "0",
            # Komisyon bos gerekceyle 1003 iade etmeyi dener -> iptal
            "2", "komisyon1", "1234",
            "4", "1003", "",
            "0", "0", ""
        ])
        rc, out, _ = run_app(de4, inp_e4)
        btxt = read_file(os.path.join(de4, "basvurular.txt"))
        ok = (rc == 0
              and "1004;123459;" in btxt
              and "BASVURU_BEKLIYOR;;" in btxt
              and "Iade gerekcesi bos olamaz" in out
              and "1003;123456;" in btxt
              and "GHI Bilisim Ltd.;Akcaabat, Trabzon;Web uygulamalari;04623456789;info@ghibilisim.com;https://www.ghibilisim.example;Ece Koc;Teknik Mudur;ece@ghibilisim.com;Elektrik-Elektronik Muhendisi;0;0;01.07.2027;02.08.2027;27.08.2027;20;20;BASVURU_BEKLIYOR" in btxt)
        record("E4", "Iade duzenleme, bos gerekce ve hatali girdi", "1004 BASVURU_BEKLIYOR olur; 1003 bos gerekce reddedilir; cokme yok", ok,
               "ok=" + str(ok))

        # Ek Sinir Test 5 (E5): Olmayan sonlandirma dosyasi ve fiili gun > onaylanan gun
        de5 = copy_seed(tmp, "e5")
        with open(os.path.join(de5, "basvurular.txt"), "a", encoding="utf-8") as f:
            f.write("1005;123457;EksikDosya A.S.;Trabzon;Yazilim;04621112233;a@x.com;;E;L;e@x.com;Bilgisayar Muhendisi;0;0;01.07.2026;03.08.2026;28.08.2026;20;20;BASVURU_ONAYLANDI;;\n")
            f.write("1006;123457;FazlaGun A.S.;Trabzon;Yazilim;04621112233;a@y.com;;E;L;e@y.com;Bilgisayar Muhendisi;0;0;01.07.2026;03.08.2026;28.08.2026;20;20;BASVURU_ONAYLANDI;;\n")
        write_file(os.path.join(de5, "sonlandirma_1006.txt"), "\n".join([
            "basvuruNo=1006", "ogrenciNo=123457",
            "stajDefteriTeslim=1", "muhendisBelgesiTeslim=1", "imzalarTam=1", "sigortaUygun=1",
            "fiiliStajGunu=25", "projeAdi=T", "projeAciklamasi=T", "raporAciklamasi=T", "isYeriPuani=80"
        ]) + "\n")
        rc, out, _ = run_app(de5, "\n".join(["1", "123457", "4", "1005", "4", "1006", "0", "0", ""]))
        ok = rc == 0 and "Sonlandirma dosyasi bulunamadi" in out and "SONL-05" in out
        record("E5", "Olmayan sonlandirma dosyasi ve fiili>onayli", "Iki hata da cokmeden raporlanir", ok,
               "dosya yok=" + str("Sonlandirma dosyasi bulunamadi" in out) + ", SONL-05=" + str("SONL-05" in out))

    passed = sum(1 for r in results if r[3] == "GECTI")
    failed = len(results) - passed
    print(f"\nE2E SONUC: {passed} GECTI, {failed} KALDI (toplam {len(results)})")
    raise SystemExit(0 if failed == 0 else 1)


if __name__ == "__main__":
    main()
