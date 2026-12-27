# ADSL İnternet Kullanım Faturası Programı

Gazi Üniversitesi, Teknoloji Fakültesi, Bilgisayar Mühendisliği — Algoritma ve Programlamaya Giriş dönem projesi.

**1. Şube · Grup 11 · Soru 19.36**

## Projenin amacı

C dilinde geliştirilen program, `adsl.txt` dosyasındaki 2012 yılı internet kullanım kayıtlarını okuyarak kullanıcının seçtiği aya ait toplam yükleme (upload), toplam indirme (download) ve varsa kota aşım ücretini hesaplar. Sonuçları `fatura.txt` dosyasına yazar.

- Aylık indirme kotası: 6 GB (6144 MB)
- Kota aşım ücreti: 0,011719 TL/MB
- 1 GB = 1024 MB
- Yükleme miktarı kotaya dahil değildir.

## Grup üyeleri

- Zeynep Akay
- Eylül Demir

## Proje dosyaları

| Dosya | Açıklama |
| --- | --- |
| [`main.c`](main.c) | C kaynak kodu |
| [`adsl.txt`](adsl.txt) | 12 aya ait 48 örnek internet kullanım kaydı |
| [`fatura.txt`](fatura.txt) | Örnek fatura çıktısı (program çalıştığında yeniden oluşturulur) |
| [`akis-semasi-1-ana-program.png`](akis-semasi-1-ana-program.png) | Ana programın ilk bölümü |
| [`akis-semasi-2-ana-program-devam.png`](akis-semasi-2-ana-program-devam.png) | Ana programın devamı |
| [`akis-semasi-3-fonksiyon.png`](akis-semasi-3-fonksiyon.png) | Kullanımları toplayan fonksiyonun akış şeması |

## Programın çalıştırılması

1. `main.c` ve `adsl.txt` dosyalarını aynı klasöre kaydedin.
2. Terminali bu klasörde açıp programı derleyin ve çalıştırın:

   ```sh
   cc -std=c11 -Wall -Wextra main.c -o fatura
   ./fatura
   ```

3. İstenen ayın adını ilk harfi büyük olacak şekilde girin (ör. `Haziran`, `Şubat` veya `Subat`).
4. Oluşturulan `fatura.txt` dosyasını açarak sonucu inceleyin.

## Örnek fatura (Haziran)

```text
Haziran 2012
Toplam yukleme (upload): 0.79 GB
Toplam indirme (download): 7.00 GB
Kota asim ucreti: 12.00 TL
```

## Kullanılan C konuları

Fonksiyonlar, diziler, struct, pointer, döngüler, koşul ifadeleri, string karşılaştırma ve dosya işlemleri.

## Yararlanılan kaynaklar

- Ders kitabı, Dosyalar bölümü, 19.36 numaralı çalışma sorusu.
- Proje geliştirme, kod açıklamaları, test ve rapor hazırlığı için ChatGPT ve Claude yardımcı araç olarak kullanılmıştır.
