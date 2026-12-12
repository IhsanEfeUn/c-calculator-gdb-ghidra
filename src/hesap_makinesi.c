#include <stdio.h>

float islemisareti(float dizi[], int n, char isaret) {
    float sonuc = dizi[0];          // her işlem ilk elemandan başlar

    for (int i = 1; i < n; i++) {
        switch (isaret) {
            case '+': sonuc += dizi[i]; break;
            case '-': sonuc -= dizi[i]; break;
            case '*': sonuc *= dizi[i]; break;
            case '/': sonuc /= dizi[i]; break;
        }
    }

    return sonuc;
}

int main() {
    float girileceksayi[100];
    int k, i;
    char isaret;

    do {
        printf("Kac tane sayi gireceksiniz (1-100)? ");
        scanf("%d", &k);
    } while (k < 1 || k > 100);

    printf("Sayilari girin:\n");
    for (i = 0; i < k; i++) {
        scanf("%f", &girileceksayi[i]);
    }

    printf("Islem girin (+, -, *, /): ");
    scanf(" %c", &isaret);

    if (isaret != '+' && isaret != '-' && isaret != '*' && isaret != '/') {
        printf("Yanlis islem girdiniz.\n");
        return 1;
    }

    if (isaret == '/') {
        for (i = 1; i < k; i++) {
            if (girileceksayi[i] == 0) {
                printf("Bir sayi 0 ile bolunemez.\n");
                return 1;
            }
        }
    }

    float islemsonucu = islemisareti(girileceksayi, k, isaret);

    printf("Islem sonucunuz: %.2f\n", islemsonucu);
    return 0;
}
