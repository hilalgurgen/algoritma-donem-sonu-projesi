#include <stdio.h>
#include <stdlib.h>
#define MAX_SERVIS 100 // maximum bu kadar servis olabilir
// define kullanma sebebimiz yazımda kolaylıktır, MAX_SERVIS gördüğümüz yerde 100 yazıyor kabul ediyoruz

struct Otobus {
    char plaka[16];
    int koltuk_sayisi;
    int yolcu_sayisi;
};

int sefer_kontrol(char *servislertxt, char *iptallertxt, char *devamtxt, double yuzde) {
    // double yuzde almak da bizim projemize dahil değildi biz kullanıcının istediği doluluk oranına göre de dosya oluşturuyoryz
    // servislertxt, iptallertxt ve devamtxt dosya adlarını tutan pointerlardır
    float doluluk_orani;
    int n = 0;
    int devam_eden_arac_sayisi = 0;
    int iptal_edilen_arac_sayisi = 0;
    FILE *servisler = fopen(servislertxt, "r"); // servisler.txt dosyasını okumak için
    FILE *iptaller = fopen(iptallertxt, "w");   // iptaller.txt dosyasına yazmak için
    FILE *devam = fopen(devamtxt, "w");         // devam.txt dosyasına yazmak için

    if (servisler == NULL || iptaller == NULL || devam == NULL) { // dosya açılamazsa fopen NULL döner
        printf("HATA: dosya acilamadi\n"); // dosyalardan en az biri bile açılmazsa kodun çökmesini engeller
        return -1; // en sonda da hata koduyla bloğu bitirir
    }

    // dosya başlıklarını yazdırdık
    fprintf(iptaller,"doluluk orani:%.2f oldugu zaman iptal olan otobusler gösterilmektedir\n",yuzde); //projeye dahil değil biz ekledik
    fprintf(devam,"doluluk orani:%.2f oldugu zaman devam eden otobusler gösterilmektedir\n",yuzde);

    // otobüsleri tutmak için mallocla dinamik bellek ayırıyoruz
    struct Otobus *otobusler = malloc(MAX_SERVIS * sizeof(struct Otobus));
    // dizinin kullanıldığı yer sefer_kontrol fonksiyonu olduğundan malloc burada
    if (otobusler == NULL) { //bellekte yer ayrılıp ayrılmadığı kontrol edilir
        printf("HATA: bellek ayrilamadi\n");
        return -1;
    }
    while (n < MAX_SERVIS &&  fscanf(servisler, "%15s %d %d", otobusler[n].plaka, &otobusler[n].koltuk_sayisi, &otobusler[n].yolcu_sayisi) == 3) {
        //dosyadan aldığımız otobüs bilgilerini otobüsler dizisine aktardık
        doluluk_orani = (float)otobusler[n].yolcu_sayisi / otobusler[n].koltuk_sayisi;
        if (doluluk_orani < yuzde) {
            fprintf(iptaller, "iptal edildi\tplaka:%15s\tdoluluk orani:%.2f\n", otobusler[n].plaka, doluluk_orani);
            iptal_edilen_arac_sayisi++;
        } else {
            fprintf(devam, "devam ediyor\tplaka:%15s\tdoluluk orani:%.2f\n", otobusler[n].plaka, doluluk_orani);
            devam_eden_arac_sayisi++;
        }
        n++;
    }
    // sonucu özetler
    fprintf(iptaller, "iptal edilen arac sayisi:%d\n", iptal_edilen_arac_sayisi);
    fprintf(devam, "devam eden arac sayisi:%d\n", devam_eden_arac_sayisi);
    // bellek sızıntısını engellemek için dosyaları kapattık
    fclose(servisler);
    fclose(iptaller);
    fclose(devam);
    free(otobusler); // ayrılan belleği boşalt

    return 0;
}

int main(void) {
    double yuzde=0;
    //fonksiyon çalışma esnasında sorun oluşup oluşmadığını kontrol eder hata varsa program 1 koduyla sonlanır
    if (sefer_kontrol("servisler.txt", "iptaller.txt", "devam.txt",  0.5) == -1)
        return 1; //hata varsa programı sonlandır


    FILE *servisler = fopen("servisler.txt", "r");
    // servisler dosyasının açılıp açılmadığını kontrol eder hata varsa program 1 koduyla sonlanır
    if (servisler == NULL) {
        printf("HATA: dosya acilamadi\n");
        return 1;
    }
    //kullanıcıdan doluluk oranı istenir
    printf("doluluk orani tercihinizi giriniz:\n");
    scanf("%lf", &yuzde);

    //fonksiyon çalışma esnasında sorun oluşup oluşmadığını kontrol eder hata varsa program 1 koduyla sonlanır
    if (sefer_kontrol("servisler.txt", "olasilik_iptaller.txt", "olasilik_devam.txt", yuzde) == -1)
        return 1;

    fclose(servisler); //servisler.txt adlı dosyayı kapatır
    return 0;
}
