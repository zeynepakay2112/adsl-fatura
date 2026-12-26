#include <stdio.h>
#include <string.h>

// Internet baglantisinin bilgilerini tutan yapi
struct InternetKaydi {
    char ay[20];
    int gun;
    double upload;
    double download;
};

// Secilen aya ait kullanimlari hesaplayan fonksiyon
// Ay adi dosyada "Aralik" veya "Aralık" seklinde yazilmis olabilir
int kullanimlariTopla(const char ayAdi[],
                     const char ayAdiTurkce[],
                     double *toplamUpload,
                     double *toplamDownload) {

    struct InternetKaydi kayit;
    int okunan;
    int bulundu = 0;

    // Internet kullanim dosyasini acma
    FILE *dosya = fopen("adsl.txt", "r");

    if (dosya == NULL) {
        printf("Dosya acilamadi!\n");
        return 0;
    }

    // Dosyadaki kayitlari sirayla okuma
    while ((okunan = fscanf(dosya, "%19s %d %lf %lf",
                            kayit.ay, &kayit.gun,
                            &kayit.upload, &kayit.download)) == 4) {

        // Verilerin gecerliligini kontrol etme
        if (kayit.gun < 1 || kayit.gun > 31 ||
            kayit.upload < 0 || kayit.download < 0) {

            printf("Dosyada gecersiz veri bulunuyor!\n");
            fclose(dosya);
            return 0;
        }

        // Secilen aya ait kullanimlari toplama
        if (strcmp(kayit.ay, ayAdi) == 0 ||
            strcmp(kayit.ay, ayAdiTurkce) == 0) {

            bulundu = 1;
            *toplamUpload += kayit.upload;
            *toplamDownload += kayit.download;
        }
    }

    // Dosya okuma hatasini kontrol etme
    if (okunan != EOF || ferror(dosya)) {
        printf("Dosyada okuma hatasi olustu!\n");
        fclose(dosya);
        return 0;
    }

    fclose(dosya);

    // Secilen aya ait kayit yoksa fatura olusturulmaz
    if (bulundu == 0) {
        printf("Bu aya ait kayit bulunamadi!\n");
        return 0;
    }

    return 1;
}

int main(void) {

    char secilenAy[20];

    // Ay isimlerini tutan iki boyutlu dizi
    const char aylar[12][20] = {
        "Ocak", "Subat", "Mart", "Nisan",
        "Mayis", "Haziran", "Temmuz", "Agustos",
        "Eylul", "Ekim", "Kasim", "Aralik"
    };

    // Ayni aylarin Turkce harflerle yazilisi
    const char aylarTurkce[12][20] = {
        "Ocak", "Şubat", "Mart", "Nisan",
        "Mayıs", "Haziran", "Temmuz", "Ağustos",
        "Eylül", "Ekim", "Kasım", "Aralık"
    };

    // Secilen ayin dizideki sirasi (-1: bulunamadi)
    int ayNo = -1;

    double toplamUpload = 0;
    double toplamDownload = 0;
    double kotaAsimUcreti = 0;

    // Sabit kota ve birim ucret bilgileri
    const double kotaMB = 6 * 1024;
    const double birimUcret = 0.011719;

    // Kullanicidan ay bilgisi alma
    printf("Hangi ayin faturasini istiyorsunuz: ");

    if (scanf("%19s", secilenAy) != 1) {
        printf("Ay bilgisi okunamadi!\n");
        return 1;
    }

    // Girilen ayin gecerliligini kontrol etme
    for (int i = 0; i < 12; i++) {
        if (strcmp(secilenAy, aylar[i]) == 0 ||
            strcmp(secilenAy, aylarTurkce[i]) == 0) {
            ayNo = i;
            break;
        }
    }

    if (ayNo == -1) {
        printf("Gecersiz ay ismi girdiniz!\n");
        return 1;
    }

    // Kullanimlari hesaplayan fonksiyonu cagirma
    if (kullanimlariTopla(aylar[ayNo],
                         aylarTurkce[ayNo],
                         &toplamUpload,
                         &toplamDownload) == 0) {
        return 1;
    }

    // Kota asim ucretini hesaplama
    if (toplamDownload > kotaMB) {
        kotaAsimUcreti = (toplamDownload - kotaMB) * birimUcret;
    }

    // MB degerlerini GB'ye donusturme
    double uploadGB = toplamUpload / 1024;
    double downloadGB = toplamDownload / 1024;

    // Fatura dosyasini olusturma
    FILE *fatura = fopen("fatura.txt", "w");

    if (fatura == NULL) {
        printf("Fatura dosyasi olusturulamadi!\n");
        return 1;
    }

    // Hesaplanan bilgileri fatura dosyasina yazma
    fprintf(fatura, "%s 2012\n", secilenAy);
    fprintf(fatura, "Toplam yukleme (upload): %.2f GB\n", uploadGB);
    fprintf(fatura, "Toplam indirme (download): %.2f GB\n", downloadGB);
    fprintf(fatura, "Kota asim ucreti: %.2f TL\n", kotaAsimUcreti);

    // Fatura dosyasini kapatma
    fclose(fatura);

    printf("%s 2012 faturaniz olusturulmustur.\n", secilenAy);

    return 0;
}
