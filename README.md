# C Hesap Makinesi: GDB ve Ghidra ile Analiz

Kullanıcıdan 1–100 arası sayı alıp dört işlemden birini uygulayan küçük bir C programının **GDB** (dinamik analiz) ve **Ghidra** (statik analiz) ile incelenmesi.

## İçerik

| Klasör / Dosya | Açıklama |
|---|---|
| `src/hesap_makinesi.c` | Analiz edilen programın kaynak kodu |
| `analiz/gdb_output.md` | GDB çalıştırma çıktıları (10 senaryo) |
| `analiz/ghidra_output.md` | Ghidra decompile çıktısının yorumu |
| `rapor/Hesap_Makinesi_GDB_Ghidra_Makale.md` | Bulguları anlatan 10 başlıklı makale |

## Kullanılan Araçlar

- **Dil:** C
- **Ghidra:** 12.2 (Java 25.0.5.1), Windows x64
- **GDB:** 15.1, Linux x86-64
- **Derleyici:** gcc (`-g -O0`)

## Programı Çalıştırma

```bash
gcc -g -O0 src/hesap_makinesi.c -o hesap_makinesi
./hesap_makinesi
```

Örnek kullanım:

```
Kac tane sayi gireceksiniz (1-100)? 3
Sayilari girin:
10 5 2
Islem girin (+, -, *, /): +
Islem sonucunuz: 17.00
```

## Bulunan Hatalar

- [x] Sıfıra bölme doğru şekilde engelleniyor
- [x] 1–100 dışındaki eleman sayısı reddediliyor
- [ ] Sayı yerine harf girilince program **sonsuz döngüye** giriyor (`scanf` dönüş değeri kontrol edilmiyor)
- [ ] Çok büyük sayılarda sonuç uyarı vermeden `inf` oluyor

Ayrıntılar için [makaleye](rapor/Hesap_Makinesi_GDB_Ghidra_Makale.md) bakabilirsiniz.

## Not

GDB çalıştırmaları, Claude (yapay zekâ asistanı) aracılığıyla bulut üzerindeki bir Linux ortamında yapılmıştır.

## Yazar

**İhsan Efe Ün** – Kastamonu Üniversitesi, Bilgisayar Mühendisliği

GitHub: [@IhsanEfeUn](https://github.com/IhsanEfeUn)
