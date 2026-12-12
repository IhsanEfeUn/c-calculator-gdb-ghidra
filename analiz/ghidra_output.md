# Ghidra Çıktısı – Hesap Makinesi Programı (`main` fonksiyonu)

## Kaynak ve Kapsam

- Decompile çıktısı kullanıcı tarafından kendi bilgisayarında Ghidra ile üretildi ve paylaşıldı (Windows / MinGW x64 derlemesi, adresler `0x140014025` gibi).
- Ghidra statik analiz aracıdır: programı çalıştırmaz, bu nedenle ona girdi değeri verilmez.
- Sadece `main` fonksiyonunun decompile çıktısı paylaşıldı. `islemisareti` fonksiyonunun Ghidra çıktısı paylaşılmadı; o fonksiyon için aşağıda yalnızca kaynak kod kullanıldı ve bu ayrıca belirtildi.
- "Kullanılan değerler" bölümünde, decompile kodu elle adım adım izlenerek GDB'de denenen aynı değerlerle sonuç tahmin edildi. Bu tahminler GDB çalıştırmalarıyla karşılaştırıldı ve hepsi uyuştu.
- **Not:** Tırnak içindeki program mesajları ("Yanlis islem girdiniz." gibi) kaynak kodda Türkçe karakter olmadan yazıldığı için aynen bırakıldı.

## Ghidra'nın Gösterdiği Yapı (`main`)

| Özellik | Değer |
|---|---|
| Yerel değişkenler | `int k`, `int i`, `char isaret`, `float girileceksayi[100]`, `float islemsonucu` |
| Dizi boyutu | 100 float × 4 bayt = 400 bayt (stack üzerinde) |
| Akış | `__main()` → eleman sayısı okuma döngüsü → sayıları okuma döngüsü → işlem okuma → işlem geçerli mi? → `/` ise sıfır kontrolü → `islemisareti()` → sonucu yazdır |
| Dönüş kodları | 0 başarılı, 1 hata (geçersiz işlem veya sıfıra bölme) |

### 1) Eleman sayısı döngüsü (decompile)

```c
do { do { printf(...); scanf("%d", &k); } while (k < 1); } while (100 < k);
```

Kaynak kodda tek satır: `while (k < 1 || k > 100)`. Ghidra bunu iç içe iki döngü olarak gösterdi, mantık aynı.

### 2) Sayı okuma döngüsü

```c
for (i = 0; i < k; i++) scanf("%f", girileceksayi + i);
```

`k` en fazla 100 olduğu için dizi sınırının dışına yazılmaz (`scanf` başarılı okuduğu sürece).

### 3) İşlem kontrolü

`isaret` `+`, `-`, `*` veya `/` değilse "Yanlis islem girdiniz." yazılır ve 1 döndürülür.

### 4) Sıfıra bölme kontrolü

`isaret` `/` ise `i = 1`'den `k`'ya kadar `girileceksayi[i] == 0.0` aranır. Dizinin ilk elemanı (bölünen) kontrol dışında tutulmuştur, bu doğrudur.

### 5) Sonuç

```c
fVar3 = islemisareti(...); printf("Islem sonucunuz: %.2f\n", (double)fVar3);
```

`float` değeri `printf`'e `double` olarak gider (varargs kuralı), `(double)` dönüşümü bundan kaynaklanır.

## Ghidra'nın Yanlış / Eksik Gösterdiği Yerler (decompiler kusurları)

**a) "Unknown calling convention -- yet parameter storage is locked" uyarısı**
Ghidra `main` için çağrı biçimini belirleyemedi. Bu yüzden `main`'e `in_RDX`, `in_R8`, `in_R9` gibi var olmayan parametreler eklendi. Kaynak kodda `main` parametresizdir.

**b) `printf` fonksiyonu `.text(...)` adıyla görünüyor**
Ghidra `printf`'i (thunk) tanıyamadı. Metinlerden ve kaynak koddan bunun `printf` olduğu anlaşılıyor. `scanf` ise `__mingw_scanf` adıyla tanınıyor.

**c) `islemisareti` çağrısı YANLIŞ gösteriliyor**

```c
// Ghidra:
islemisareti(in_stack_fffffffffffffe28, in_stack_fffffffffffffe30, in_stack_fffffffffffffe38)
// Kaynak:
islemisareti(girileceksayi, k, isaret)
```

Ghidra argümanları Windows x64 yazmaçlarından (`rcx`, `edx`, `r8b`) doğru çıkaramadı ve ilklenmemiş stack değişkenlerini argüman sandı. Decompile çıktısı tek başına güvenilir kanıt değildir, kaynak kod veya assembly (Listing) ile doğrulanmalıdır.

**d) Biçim metinleri `DAT_140014025`, `DAT_140014038`, `DAT_140014056` olarak görünüyor**
Bunlar `"%d"`, `"%f"` ve `" %c"` metinleridir (kaynak koda göre). Ghidra'da bu adreslere çift tıklanarak doğrulanabilir. Değişken adlarının (`k`, `girileceksayi`, `isaret`) korunması, binary'nin `-g` ile (debug bilgisiyle) derlendiğini gösterir.

**e) `uVar2 = (ulonglong)(uint)(int)isaret`**
`char` değeri 64 bitlik yazmaca genişletilerek taşınıyor. Sadece `+ - * /` değerleri bu noktaya geldiği için sonucu etkilemez.

## Kullanılan Değerler ve Decompile Kodunun Elle İzlenmesi

### Değer seti A: `k=3`, sayılar `10 5 2`, işlem `+`

- `k=3`: `(k<1)` yanlış, `(100<k)` yanlış → döngülerden çıkılır
- `for i=0..2` ile 3 sayı okunur
- `isaret` `+` geçerli, `/` değil → sıfır kontrolü atlanır
- `islemisareti`: 10+5+2 = 17 → "Islem sonucunuz: 17.00" ✅ GDB ile doğrulandı

### Değer seti B: `k=4`, sayılar `8 2 2 2`, işlem `/`

- Döngülerden çıkılır, 4 sayı okunur
- `isaret` `/` → `i=1,2,3` için `girileceksayi[i]==0.0` yanlış → kontrol geçilir
- `islemisareti`: 8/2/2/2 = 1 → "Islem sonucunuz: 1.00" ✅ GDB ile doğrulandı

### Riskli değerler

| Girdi | Decompile koduna göre beklenen | GDB |
|---|---|---|
| `k=0`, sonra `101`, sonra `2` | `k<1` iç döngü, `100<k` dış döngü → iki kez tekrar, 2'de devam | ✅ |
| `k=-5`, sonra `150`, sonra `1` | Aynı mantık | ✅ |
| `10 0 2` ve `/` | `i=1`'de 0.0 bulunur → "Bir sayi 0 ile bolunemez.", dönüş 1 | ✅ |
| `5 3 0` ve `/` | `i=2`'de 0.0 bulunur → aynı hata | ✅ |
| `0 5 2` ve `/` | `i=0` kontrol edilmez → sonuç 0.00 | ✅ |
| `isaret` `%` veya `x` | Doğrudan "Yanlis islem girdiniz.", dönüş 1 | ✅ |

## Statik Analizde Görülen Riskler

1. **`scanf` dönüş değerleri kullanılmıyor** (decompile'da `__mingw_scanf` sonuçları hiçbir yerde saklanmıyor). Okuma başarısız olursa değişken eski/çöp değerinde kalır. En ciddi risk budur.
   - `k` için: `k` ilklenmemiş; harf girilirse döngü sonsuza kadar döner (GDB senaryo 8, EOF'ta da aynı).
   - Sayılar için: harf girilirse `girileceksayi[i]` ilklenmemiş bellek olarak kalır (GDB senaryo 9).
2. `girileceksayi` dizisi ilklenmemiş; yalnızca ilk `k` eleman yazılır. Kod `k`'dan fazlasına erişmiyor, bu yüzden sorun yok.
3. **Float taşması:** `islemisareti` sonucu `inf` olabilir; kodda kontrol yok (GDB senaryo 6).
4. **NaN:** `girileceksayi[i] == 0.0` kontrolü NaN'i yakalamaz; `nan` girişi sonucu `nan` yapar.
5. `islemisareti` içinde `switch`'in `default` dalı yok; `main` geçersiz işlemi önce elediği için şu an erişilemez, ancak fonksiyon başka yerden çağrılırsa sessizce `sonuc = dizi[0]` döner. *(Bu madde kaynak koddan; `islemisareti` decompile'ı paylaşılmadığı için Ghidra ile doğrulanmadı.)*
6. Ghidra'nın gösterdiği uyarılar ve yanlış argüman çıkarımı, binary'nin çağrı biçimi analizinin eksik olduğunu gösterir; bu program hatası değil, analiz aracının kusurudur.
