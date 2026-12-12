# GDB Çıktısı – Hesap Makinesi Programı

- **Araç:** GNU gdb (Ubuntu 15.1-1ubuntu1~24.04.1) 15.1
- **Derleme:** `gcc -g -O0 p.c -o p` (Linux x86-64, 64 bit)
- **Ortam:** GDB çalıştırmaları Claude (yapay zekâ asistanı) aracılığıyla, Claude'un bulut üzerindeki Linux test ortamında yapıldı.

> **Not:** Ghidra analizi Windows/MinGW derlemesi üzerinde yapıldı, GDB ise aynı kaynak kodun Linux derlemesinde çalıştırıldı. Bu yüzden bellek adresleri farklıdır, programın mantığı aynıdır. Satır numaraları makalenin ekindeki kaynak kodla aynıdır.

## Senaryo 1 - Normal toplama (değer seti A)

**Girdi (klavyeden verilen):** `3 10 5 2 +`

```text
Breakpoint 1 at 0x11bd: file p.c, line 4.

Breakpoint 1, islemisareti (dizi=0x7fffffff49a0, n=3, isaret=43 '+') at p.c:4
4	    float sonuc = dizi[0];          // her işlem ilk elemandan başlar
$1 = 3
$2 = 43 '+'
$3 = {10, 5, 2}
6	    for (int i = 1; i < n; i++) {
7	        switch (isaret) {
i = 1
sonuc = 10
0x000055555555547e in main () at p.c:50
50	    float islemsonucu = islemisareti(girileceksayi, k, isaret);
Value returned is $4 = 17
Kac tane sayi gireceksiniz (1-100)? Sayilari girin:
Islem girin (+, -, *, /): Islem sonucunuz: 17.00
[Inferior 1 (process 539) exited normally]
```

## Senaryo 2 - Normal bölme (değer seti B)

**Girdi (klavyeden verilen):** `4 8 2 2 2 /`

```text
Breakpoint 1 at 0x11bd: file p.c, line 4.

Breakpoint 1, islemisareti (dizi=0x7fffffff49a0, n=4, isaret=47 '/') at p.c:4
4	    float sonuc = dizi[0];          // her işlem ilk elemandan başlar
$1 = 4
$2 = 47 '/'
$3 = {8, 2, 2, 2}
6	    for (int i = 1; i < n; i++) {
7	        switch (isaret) {
i = 1
sonuc = 8
0x000055555555547e in main () at p.c:50
50	    float islemsonucu = islemisareti(girileceksayi, k, isaret);
Value returned is $4 = 1
Kac tane sayi gireceksiniz (1-100)? Sayilari girin:
Islem girin (+, -, *, /): Islem sonucunuz: 1.00
[Inferior 1 (process 552) exited normally]
```

## Senaryo 3a - Sıfıra bölme: ortadaki eleman 0

**Girdi (klavyeden verilen):** `3 10 0 2 /`

```text
Breakpoint 1 at 0x13f8: file p.c, line 41.

Breakpoint 1, main () at p.c:41
41	    if (isaret == '/') {
$1 = 3
$2 = 47 '/'
$3 = {10, 0, 2}
Breakpoint 2 at 0x55555555540f: file p.c, line 43.
  kontrol: i=1, girileceksayi[i]=0, == 0 mı? 1
Kac tane sayi gireceksiniz (1-100)? Sayilari girin:
Islem girin (+, -, *, /): Bir sayi 0 ile bolunemez.
[Inferior 1 (process 565) exited with code 01]
```

## Senaryo 3b - Sıfıra bölme: son eleman 0

**Girdi (klavyeden verilen):** `3 5 3 0 /`

```text
Breakpoint 1 at 0x13f8: file p.c, line 41.

Breakpoint 1, main () at p.c:41
41	    if (isaret == '/') {
$1 = 3
$2 = 47 '/'
$3 = {5, 3, 0}
Breakpoint 2 at 0x55555555540f: file p.c, line 43.
  kontrol: i=1, girileceksayi[i]=3, == 0 mı? 0
  kontrol: i=2, girileceksayi[i]=0, == 0 mı? 1
Kac tane sayi gireceksiniz (1-100)? Sayilari girin:
Islem girin (+, -, *, /): Bir sayi 0 ile bolunemez.
[Inferior 1 (process 578) exited with code 01]
```

## Senaryo 3c - İlk eleman 0 (bölünen, engellenmez, sonuç 0 beklenir)

**Girdi (klavyeden verilen):** `3 0 5 2 /`

```text
Breakpoint 1 at 0x13f8: file p.c, line 41.

Breakpoint 1, main () at p.c:41
41	    if (isaret == '/') {
$1 = 3
$2 = 47 '/'
$3 = {0, 5, 2}
Breakpoint 2 at 0x55555555540f: file p.c, line 43.
  kontrol: i=1, girileceksayi[i]=5, == 0 mı? 0
  kontrol: i=2, girileceksayi[i]=2, == 0 mı? 0
Kac tane sayi gireceksiniz (1-100)? Sayilari girin:
Islem girin (+, -, *, /): Islem sonucunuz: 0.00
[Inferior 1 (process 591) exited normally]
```

## Senaryo 4a - Geçersiz işlem: %

**Girdi (klavyeden verilen):** `2 1 2 %`

```text
Breakpoint 1 at 0x13b3: file p.c, line 36.

Breakpoint 1, main () at p.c:36
36	    if (isaret != '+' && isaret != '-' && isaret != '*' && isaret != '/') {
$1 = 37 '%'
$2 = 37
$3 = 1
Kac tane sayi gireceksiniz (1-100)? Sayilari girin:
Islem girin (+, -, *, /): Yanlis islem girdiniz.
[Inferior 1 (process 604) exited with code 01]
```

## Senaryo 4b - Geçersiz işlem: x

**Girdi (klavyeden verilen):** `2 1 2 x`

```text
Breakpoint 1 at 0x13b3: file p.c, line 36.

Breakpoint 1, main () at p.c:36
36	    if (isaret != '+' && isaret != '-' && isaret != '*' && isaret != '/') {
$1 = 120 'x'
$2 = 120
$3 = 1
Kac tane sayi gireceksiniz (1-100)? Sayilari girin:
Islem girin (+, -, *, /): Yanlis islem girdiniz.
[Inferior 1 (process 617) exited with code 01]
```

## Senaryo 5a - Sınır dışı eleman sayısı: 0, sonra 101, sonra 2

**Girdi (klavyeden verilen):** `0 101 2 3 4 *`

```text
Breakpoint 1 at 0x130e: file p.c, line 26.
Breakpoint 2 at 0x1323: file p.c, line 28.
  scanf sonrası k = 0 -> döngü tekrar mı? 1
  scanf sonrası k = 101 -> döngü tekrar mı? 1
  scanf sonrası k = 2 -> döngü tekrar mı? 0

Breakpoint 2, main () at p.c:28
28	    printf("Sayilari girin:\n");
$1 = 2
Kac tane sayi gireceksiniz (1-100)? Kac tane sayi gireceksiniz (1-100)? Kac tane sayi gireceksiniz (1-100)? Sayilari girin:
Islem girin (+, -, *, /): Islem sonucunuz: 12.00
[Inferior 1 (process 630) exited normally]
```

## Senaryo 5b - Sınır dışı eleman sayısı: -5, sonra 150, sonra 1

**Girdi (klavyeden verilen):** `-5 150 1 7 +`

```text
Breakpoint 1 at 0x130e: file p.c, line 26.
Breakpoint 2 at 0x1323: file p.c, line 28.
  scanf sonrası k = -5 -> döngü tekrar mı? 1
  scanf sonrası k = 150 -> döngü tekrar mı? 1
  scanf sonrası k = 1 -> döngü tekrar mı? 0

Breakpoint 2, main () at p.c:28
28	    printf("Sayilari girin:\n");
$1 = 1
Kac tane sayi gireceksiniz (1-100)? Kac tane sayi gireceksiniz (1-100)? Kac tane sayi gireceksiniz (1-100)? Sayilari girin:
Islem girin (+, -, *, /): Islem sonucunuz: 7.00
[Inferior 1 (process 643) exited normally]
```

## Senaryo 6a - Float taşması (çarpma): 1e38 * 10

**Girdi (klavyeden verilen):** `2 1e38 10 *`

```text
Breakpoint 1 at 0x11bd: file p.c, line 4.

Breakpoint 1, islemisareti (dizi=0x7fffffff49a0, n=2, isaret=42 '*') at p.c:4
4	    float sonuc = dizi[0];          // her işlem ilk elemandan başlar
$1 = 2
$2 = 42 '*'
$3 = {9.99999968e+37, 10}
0x000055555555547e in main () at p.c:50
50	    float islemsonucu = islemisareti(girileceksayi, k, isaret);
Value returned is $4 = inf
Kac tane sayi gireceksiniz (1-100)? Sayilari girin:
Islem girin (+, -, *, /): Islem sonucunuz: inf
[Inferior 1 (process 656) exited normally]
```

## Senaryo 6b - Float taşması (toplama): 3e38 + 3e38

**Girdi (klavyeden verilen):** `2 3e38 3e38 +`

```text
Breakpoint 1 at 0x11bd: file p.c, line 4.

Breakpoint 1, islemisareti (dizi=0x7fffffff49a0, n=2, isaret=43 '+') at p.c:4
4	    float sonuc = dizi[0];          // her işlem ilk elemandan başlar
$1 = 2
$2 = 43 '+'
$3 = {3.00000001e+38, 3.00000001e+38}
0x000055555555547e in main () at p.c:50
50	    float islemsonucu = islemisareti(girileceksayi, k, isaret);
Value returned is $4 = inf
Kac tane sayi gireceksiniz (1-100)? Sayilari girin:
Islem girin (+, -, *, /): Islem sonucunuz: inf
[Inferior 1 (process 669) exited normally]
```

## Senaryo 6c - Çok küçük sayı (underflow): 1e-40 / 1e30

**Girdi (klavyeden verilen):** `2 1e-40 1e30 /`

```text
Breakpoint 1 at 0x11bd: file p.c, line 4.

Breakpoint 1, islemisareti (dizi=0x7fffffff49a0, n=2, isaret=47 '/') at p.c:4
4	    float sonuc = dizi[0];          // her işlem ilk elemandan başlar
$1 = 2
$2 = 47 '/'
$3 = {9.9999461e-41, 1.00000002e+30}
0x000055555555547e in main () at p.c:50
50	    float islemsonucu = islemisareti(girileceksayi, k, isaret);
Value returned is $4 = 0
Kac tane sayi gireceksiniz (1-100)? Sayilari girin:
Islem girin (+, -, *, /): Islem sonucunuz: 0.00
[Inferior 1 (process 682) exited normally]
```

## Senaryo 7 - Kontrolü atlatma simülasyonu: çalışma anında dizi[2]=0 yapıldı (8 / 2 / 2 / 2)

**Girdi (klavyeden verilen):** `4 8 2 2 2 /`

```text
Breakpoint 1 at 0x11bd: file p.c, line 4.

Breakpoint 1, islemisareti (dizi=0x7fffffff49a0, n=4, isaret=47 '/') at p.c:4
4	    float sonuc = dizi[0];          // her işlem ilk elemandan başlar
$1 = 4
$2 = 47 '/'
$3 = {8, 2, 2, 2}
$4 = {8, 2, 0, 2}
0x000055555555547e in main () at p.c:50
50	    float islemsonucu = islemisareti(girileceksayi, k, isaret);
Value returned is $5 = inf
Kac tane sayi gireceksiniz (1-100)? Sayilari girin:
Islem girin (+, -, *, /): Islem sonucunuz: inf
[Inferior 1 (process 695) exited normally]
```

## Senaryo 8 - Eleman sayısı yerine harf girilmesi (abc)

**Girdi (klavyeden verilen):** `abc`

```text
Breakpoint 1 at 0x130e: file p.c, line 26.

Breakpoint 1, main () at p.c:26
26	    } while (k < 1 || k > 100);
1. tur: scanf sonrası k = 2432 (k'nın başlangıç değeri çöp, değişmedi)

Breakpoint 1, main () at p.c:26
26	    } while (k < 1 || k > 100);
2. tur: k = 2432

Breakpoint 1, main () at p.c:26
26	    } while (k < 1 || k > 100);
3. tur: k = 2432

Breakpoint 1, main () at p.c:26
26	    } while (k < 1 || k > 100);
4. tur: k = 2432

Sonuç: scanf harfi okuyamadığı için tampondaki 'abc' tüketilmiyor, k değişmiyor ve döngü sonsuza kadar dönüyor. Program kill ile sonlandırıldı.
[Inferior 1 (process 706) killed]
```

## Senaryo 9 - Sayı yerine harf girilmesi (2 sayı: 1 ve abc, işlem +)

**Girdi (klavyeden verilen):** `2 1 abc +`

```text
Breakpoint 1 at 0x1381: file p.c, line 33.

Breakpoint 1, main () at p.c:33
33	    printf("Islem girin (+, -, *, /): ");

[for döngüsü bitti]
$1 = {1, 0}
(girileceksayi[1] hiç yazılmadı: ilklenmemiş bellek)
34	    scanf(" %c", &isaret);
36	    if (isaret != '+' && isaret != '-' && isaret != '*' && isaret != '/') {
$2 = 97 'a'
$3 = 97
Kac tane sayi gireceksiniz (1-100)? Sayilari girin:
Islem girin (+, -, *, /): Yanlis islem girdiniz.
[Inferior 1 (process 716) exited with code 01]
```

## Senaryo 10 - Bellek düzeni (stack)

**Girdi (klavyeden verilen):** `3 10 5 2 +`

```text
Breakpoint 1 at 0x145d: file p.c, line 50.

Breakpoint 1, main () at p.c:50
50	    float islemsonucu = islemisareti(girileceksayi, k, isaret);
$1 = 400
$2 = (float *) 0x7fffffff49a0
$3 = (float *) 0x7fffffff4b2c
$4 = (int *) 0x7fffffff4994
$5 = 0x7fffffff4993 "+\003"
Stack level 0, frame at 0x7fffffff4b50:
 rip = 0x55555555545d in main (p.c:50); saved rip = 0x7ffff7c2a1ca
 source language c.
 Arglist at 0x7fffffff4b40, args: 
 Locals at 0x7fffffff4b40, Previous frame's sp is 0x7fffffff4b50
 Saved registers:
  rbp at 0x7fffffff4b40, rip at 0x7fffffff4b48
```
