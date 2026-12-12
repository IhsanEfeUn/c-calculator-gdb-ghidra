# Bir C Hesap Makinesi Programının GDB ve Ghidra ile Analizi

*Dinamik ve statik inceleme, test değerleri ve riskli girdiler*

## 1. Giriş

> **Yapılan işlem ve nedeni.** Bu bölümde çalışmanın kapsamı belirlendi: hangi programın inceleneceği, hangi iki aracın kullanılacağı ve hangi tür değerlerin deneneceği planlandı. Bu adım gerekliydi, çünkü derleyici yalnızca yazım hatalarını yakalar; girdi kontrolü eksiklikleri ve ilklenmemiş değişkenler gibi mantık hataları ancak program çalıştırılarak ya da derlenmiş kod incelenerek bulunabilir. Normal değerlerin yanında riskli değerlerin de baştan plana alınmasının nedeni, hataların çoğunlukla sınır durumlarında ortaya çıkmasıdır.

Yazılım hataları çoğu zaman kod yazılırken değil, program beklenmedik bir girdiyle karşılaştığında ortaya çıkar. Derleyici sözdizimi hatalarını yakalar; ancak eksik girdi kontrollerini, ilklenmemiş değişkenleri ve mantık boşluklarını yakalamaz. Bu çalışmada kullanıcıdan 1 ile 100 arasında sayı alıp dört işlemden birini uygulayan küçük bir C programı, birbirini tamamlayan iki araçla incelenmiştir: programı çalıştırarak izleyen **GDB** ve derlenmiş dosyayı çalıştırmadan okuyan **Ghidra**.

Amaç programın çalıştığını göstermekle sınırlı değildir. Her denemede hangi değerlerin kullanıldığı açıkça yazılmış, normal değerlerin yanında sıfır, sınır dışı sayı, geçersiz işlem, taşma ve harf girişi gibi riskli durumlar da denenmiştir. Ham çıktılar `gdb_output.txt` ve `ghidra_output.txt` dosyalarında toplanmış, bu makale ise bulguları yorumlayarak bir araya getirmektedir.

## 2. Analiz Edilen Program

> **Yapılan işlem ve nedeni.** Kaynak kod satır satır okunarak programın akışı çıkarıldı ve bir örnek hesap (10, 5, 2 ile toplama) elle yapıldı. Bunun nedeni bir referans oluşturmaktır: programın ne yapması gerektiği önceden bilinmezse, GDB veya Ghidra çıktısında görülen bir değerin doğru mu yanlış mı olduğuna karar verilemez. Bu inceleme sırasında `scanf` dönüş değerlerinin kontrol edilmediği ve `k` değişkenine başlangıç değeri verilmediği fark edildi; sonraki bölümlerdeki testler özellikle bu iki noktayı sınamak için tasarlandı.

Program önce kaç sayı girileceğini sorar (`k`). Değer 1 ile 100 arasında değilse soruyu tekrarlar. Ardından sayıları 100 elemanlı bir `float` dizisine okur ve işlemi (`+`, `-`, `*`, `/`) sorar. İşlem geçersizse "Yanlis islem girdiniz." yazıp 1 koduyla çıkar. İşlem bölme ise dizinin ilk elemanı dışındaki sayılardan biri sıfır olduğunda "Bir sayi 0 ile bolunemez." uyarısı verir. Hesabı `islemisareti` fonksiyonu yapar: ilk elemandan başlar ve diğer elemanları soldan sağa sırayla uygular. Örneğin 10, 5, 2 sayıları ve `+` işlemi için sonuç (10 + 5) + 2 = 17 olur.

Tasarımın güçlü yanları vardır: eleman sayısı sınırı dizi boyutuyla uyumludur ve bölme kontrolü ilk elemanı doğru biçimde dışarıda bırakır, çünkü ilk eleman bölen değil bölünendir. Buna karşılık `scanf` fonksiyonlarının dönüş değerleri hiç kontrol edilmez ve `k` değişkenine başlangıç değeri verilmez. Makalenin geri kalanı, bu iki eksikliğin pratikte nasıl sonuç verdiğini iki araçla göstermektedir.

## 3. Kullanılan Araçlar: GDB ve Ghidra

> **Yapılan işlem ve nedeni.** Analiz için biri dinamik (GDB), biri statik (Ghidra) iki araç seçildi ve her birinin hangi soruya cevap verdiği belirlendi. Tek bir araç yeterli olmazdı: GDB yalnızca denenen girdilerin geçtiği yolu görür, Ghidra ise bütün kodu görür ama programı çalıştırmadığı için gerçek değerleri gösteremez ve bazen yanlış tahmin yapar. Araçların sınırlarını baştan bilmek, örneğin Ghidra’nın fonksiyon argümanlarını hatalı göstermesinin bir program hatası sanılmasını önlemiştir.

**GDB** (GNU Debugger), programı gerçekten çalıştıran bir hata ayıklayıcıdır. Belirlenen satırlarda programı durdurur, değişkenlerin değerlerini, çağrı yığınını ve bellek adreslerini gösterir; hatta çalışma sırasında bir değişkenin değerini değiştirmeye izin verir. Bu yönüyle **dinamik analiz** aracıdır. Güçlü yanı, "gerçekte ne oldu" sorusuna kesin cevap vermesidir. Zayıf yanı ise yalnızca denenen girdilerin geçtiği yolları görebilmesidir.

**Ghidra**, Ulusal Güvenlik Ajansı'nın (NSA) açık kaynak olarak yayımladığı bir tersine mühendislik aracıdır. Derlenmiş programı assembly koduna ve C'ye benzeyen bir "decompile" çıktısına çevirir; programı çalıştırmadığı için **statik analiz** yapar. Bütün dalları tek bakışta görebilir, fakat decompile çıktısı bir tahmindir: değişken adlarını, veri tiplerini ve fonksiyon argümanlarını yanlış çıkarabilir. Bu nedenle iki araç birbirinin yerine değil, birbirini doğrulamak için kullanılmıştır.

## 4. Test Ortamı ve Yöntem

> **Yapılan işlem ve nedeni.** Program `gcc -g -O0` komutuyla derlendi, her senaryonun girdisi ayrı bir dosyaya yazıldı ve GDB toplu (batch) modda, önceden hazırlanmış komut dosyalarıyla çalıştırıldı. `-g` seçeneği değişken adlarının GDB’de görünmesi için, `-O0` ise derleyicinin değişkenleri kaldırmasını veya satırların sırasını değiştirmesini önlemek için kullanıldı. Girdilerin dosyadan verilmesi, aynı testin her seferinde aynı sonucu vermesini, yani tekrarlanabilirliği sağlar. Her konu için en az iki farklı değer denenmesinin nedeni de tek bir değerin tesadüfen doğru sonuç vermesi ihtimalini ortadan kaldırmaktır.

Ghidra analizi, kullanıcının Windows bilgisayarında MinGW ile derlenen programın decompile çıktısı üzerinden yapılmıştır. GDB çalıştırmaları ise aynı kaynak kodun Linux x86-64 üzerinde `gcc -g -O0` ile derlenmesiyle, GDB 15.1 kullanılarak gerçekleştirilmiştir. İki derleme farklı işletim sistemlerine ait olduğu için bellek adresleri ve bazı çağrı ayrıntıları farklıdır; programın mantığı ise aynıdır. `-O0` optimizasyonu kapatarak satır satır izlemeyi kolaylaştırır, `-g` ise değişken adlarını hata ayıklayıcıya taşır. Bu fark çalışmanın bir sınırlılığıdır ve sonuçlar yorumlanırken akılda tutulmalıdır.

Analizde kullanılan iki ortamın ayrıntıları Tablo 1'de verilmiştir. Programlama dili her iki tarafta da C'dir ve kaynak kod birebir aynıdır; farklılık yalnızca işletim sistemi, derleyici ve araç sürümlerindedir.

| Bilgi | Statik analiz ortamı (Ghidra) | Dinamik analiz ortamı (GDB) |
|---|---|---|
| Programlama dili | C | C (aynı kaynak kod) |
| İşletim sistemi | Windows, x86-64 | Ubuntu 24.04 Linux, x86-64 (Claude bulut ortamı) |
| Derleyici | MinGW-w64 gcc (CLion) | gcc 13.3.0 |
| Derleme seçenekleri | Hata ayıklama bilgisiyle (değişken adları korunmuş) | `-g -O0` |
| Analiz aracı | Ghidra 12.2 | GDB 15.1 |
| Java | 25.0.5.1 (Ghidra için) | Kullanılmadı |

*Tablo 1. Analiz ortamları*

Windows bilgisayarda GDB 16.2.0 da kuruludur; ancak bu rapordaki GDB çıktıları Linux ortamında GDB 15.1 ile üretilmiştir. GDB'nin bu iki sürümü arasında, burada kullanılan temel komutlar (`break`, `print`, `next`, `finish`, `set var`) aynı şekilde çalışır.

**Yapay zekâ kullanımı.** Bu çalışmadaki GDB çalıştırmaları, Claude adlı yapay zekâ asistanı aracılığıyla, Claude'un bulut üzerindeki Linux test ortamında yapılmıştır. Test girdileri ve GDB komut dosyaları bu ortamda hazırlanıp çalıştırılmıştır. `gdb_output.txt` dosyasında GDB'nin ürettiği satırlar değiştirilmeden verilmiş, yalnızca senaryo başlıkları ve açıklama satırları eklenmiştir.

Her senaryo için girdi bir dosyadan verilen bir GDB betiği yazılmıştır. Betikler `islemisareti` fonksiyonunun girişinde, bölme kontrol döngüsünde, işlem kontrolünde ve eleman sayısı döngüsünde durmuş, ilgili değişkenleri yazdırmıştır. Her konu için en az iki farklı değer denenmiştir. Kullanılan değerler ve görülen sonuçlar Tablo 2'de özetlenmiştir.

| No | Girdi (k; sayılar; işlem) | Gözlenen sonuç |
|---|---|---|
| 1 | 3; 10 5 2; + | İşlem sonucunuz: 17.00 |
| 2 | 4; 8 2 2 2; / | İşlem sonucunuz: 1.00 |
| 3a | 3; 10 0 2; / | "Bir sayi 0 ile bolunemez." (çıkış kodu 1) |
| 3b | 3; 5 3 0; / | Aynı uyarı (çıkış kodu 1) |
| 3c | 3; 0 5 2; / | 0.00 (ilk eleman bölünen olduğu için engellenmez) |
| 4a / 4b | 2; 1 2; % ve x | "Yanlis islem girdiniz." (çıkış kodu 1) |
| 5a | k = 0, 101, sonra 2; 3 4; * | 12.00 (soru üç kez soruldu) |
| 5b | k = -5, 150, sonra 1; 7; + | 7.00 (soru üç kez soruldu) |
| 6a | 2; 1e38 10; * | inf |
| 6b | 2; 3e38 3e38; + | inf |
| 6c | 2; 1e-40 1e30; / | 0.00 |
| 7 | 4; 8 2 2 2; / (çalışırken dizi[2] = 0 yapıldı) | inf |
| 8 | k yerine abc | Sonsuz döngü |
| 9 | 2; 1 abc; + | "Yanlis islem girdiniz." (işlem karakteri a olarak okundu) |

*Tablo 2. GDB ile denenen değerler ve sonuçları*

## 5. GDB ile Dinamik Analiz: Normal Değerler

> **Yapılan işlem ve nedeni.** `islemisareti` fonksiyonunun başına durma noktası (`break`) konuldu; `print dizi[0]@n` ile dizinin tamamı yazdırıldı, `next` ile satır satır ilerlendi, `info locals` ile yerel değişkenlere bakıldı ve `finish` ile fonksiyonun dönüş değeri alındı. Ayrıca `sizeof` ve `print &` komutlarıyla dizinin bellekteki yeri incelendi. Bu işlemler önce programın doğru çalıştığı temel durumu kanıtlamak için yapıldı: riskli girdilerde görülen sapmaların anlamlı olabilmesi için normal davranışın ölçülmüş olması gerekir. Fonksiyonun girişinde durmak, `main` fonksiyonundan gönderilen değerlerin fonksiyona doğru ulaşıp ulaşmadığını da göstermiştir.

İlk değer setinde (k = 3, sayılar 10 5 2, işlem `+`) GDB, `islemisareti` fonksiyonunun girişinde durduğunda argümanlar şöyle görüldü: dizi = {10, 5, 2}, n = 3, isaret = 43 ('+'). Bir sonraki satırlara geçildiğinde `sonuc` değişkeninin ilk elemanla, yani 10 ile başladığı, döngü sayacının ise 1'den başladığı doğrulandı. `finish` komutu fonksiyondan dönüş değerini 17 olarak gösterdi ve program 17.00 yazdı.

İkinci değer setinde (k = 4, sayılar 8 2 2 2, işlem `/`) dizi = {8, 2, 2, 2}, n = 4 ve isaret = 47 ('/') görüldü. Sonuç 8 / 2 = 4, 4 / 2 = 2, 2 / 2 = 1 şeklinde ilerleyip 1.00 çıktı. Bu, bölmenin soldan sağa uygulandığını ve ilk elemanın bölünen olduğunu kanıtlar. Bellek düzenine bakıldığında dizinin 400 bayt yer kapladığı (`sizeof` = 400), ilk elemanın `0x7fffffff49a0`, son elemanın `0x7fffffff4b2c` adresinde olduğu görüldü; 99 eleman × 4 bayt = 396 bayt = `0x18c` farkı bu iki adresle uyumludur.

## 6. GDB ile Dinamik Analiz: Riskli Girdiler

> **Yapılan işlem ve nedeni.** Riskli durumlar için kontrol satırlarına durma noktası konuldu ve `commands` bloğuyla her turda değişkenler otomatik yazdırıldı; çalışma sırasında `set var dizi[2] = 0` komutuyla bir değer değiştirildi, harf girişi denendiğinde döngü birkaç tur izlenip `kill` ile sonlandırıldı. Sıfır, negatif sayı, 100’den büyük sayı, geçersiz işlem karakteri, çok büyük ve çok küçük sayılar ile harf girişi seçildi, çünkü bunlar bir kullanıcının yanlışlıkla bile girebileceği ve programın sınırlarını zorlayan değerlerdir. Değerin çalışma sırasında değiştirilmesi, `main` içindeki sıfır kontrolü atlatılırsa `islemisareti` fonksiyonunun kendi başına güvenli olup olmadığını görmek için yapıldı.

**Sıfıra bölme.** Bölme kontrol döngüsü iki değerle izlendi. 10 0 2 girdisinde döngü `i = 1`'de sıfırı buldu ve program uyarı verip 1 koduyla çıktı. 5 3 0 girdisinde ise `i = 1`'de değer 3 olduğu için geçildi, `i = 2`'de sıfır bulundu ve aynı uyarı verildi; yani sıfırın dizideki konumu fark etmeksizin yakalanıyor. 0 5 2 girdisinde ilk eleman sıfır olduğu halde program engellemedi ve 0.00 yazdı. Bu davranış doğrudur, çünkü sıfır bölünen konumundadır. **Sınır dışı eleman sayısı** için `k = 0` ve 101 değerleri ile ayrıca -5 ve 150 değerleri denendi; döngü her seferinde soruyu tekrarladı ve geçerli değer gelince devam etti. **Geçersiz işlem** için `%` (37) ve `x` (120) karakterleri denendi, koşul her ikisinde de doğru çıktı ve program hata koduyla sonlandı.

**Float taşması.** 1e38 × 10 ve 3e38 + 3e38 işlemlerinin ikisi de `inf` verdi, çünkü `float` türünün en büyük değeri yaklaşık 3,4e38'dir. 1e-40 değeri bu türün normal aralığının altında kalan bir "denormal" sayıdır ve 1e30'a bölününce sonuç 0.00 oldu (alttan taşma). Program `inf` sonucunu hata olarak görmeden olduğu gibi yazdırdı. Çalışma sırasında GDB ile `dizi[2] = 0` yapıldığında bölmenin `inf` ürettiği, programın ise çökmediği görüldü: kayan noktalı sayıların sıfıra bölünmesi tamsayılardan farklı olarak hata sinyali üretmez. Bu da sıfır kontrolünün yalnızca `main` içinde bulunmasının, `islemisareti` fonksiyonunu tek başına güvenli yapmadığını gösterir.

**Harf girişi.** `k` yerine `abc` yazıldığında `scanf` sayıyı okuyamadı ve `abc` metni tamponda kaldı. `k` ilklenmemiş olduğundan değişmedi (bu çalıştırmada rastgele bir değer olan 2432'de kaldı) ve dört tur boyunca aynı değer görüldü; yani döngü sonsuza kadar dönüyor. Girdi tamamen bittiğinde de aynı davranış gözlendi: boş girdiyle istem satırı art arda yazılmaya devam etti. Bu çalıştırmadaki 2432 değeri yığındaki rastgele bir artıktır; başka bir çalıştırmada bu değer 1 ile 100 arasında çıksaydı program sonsuz döngüye girmek yerine yanlış bir `k` ile devam ederdi. Bu, tanımsız davranışın tam karşılığıdır. İkinci durumda (2; 1 abc; +) dizinin ikinci elemanı hiç yazılmadı ve GDB'de 0 göründü, ancak bu bellek ilklenmemiştir ve güvenilir değildir. `abc` metnindeki `a` karakteri ise işlem karakteri olarak okundu (`isaret` = 97) ve program "Yanlis islem girdiniz." yazdı.

## 7. Ghidra ile Statik Analiz

> **Yapılan işlem ve nedeni.** Ghidra’nın ürettiği `main` decompile çıktısı kaynak kodla satır satır eşleştirildi, aracın verdiği uyarılar ve yanlış adlandırmalar not edildi, ardından decompile kodu GDB’de kullanılan aynı değerlerle elle izlendi. Ghidra programı çalıştırmadığı için ona değer verilemez; bu nedenle elle izleme yöntemi kullanıldı ve sonuçlar GDB çıktılarıyla karşılaştırıldı. Statik incelemenin yapılma nedeni, derleyicinin kodu gerçekte nasıl çevirdiğini görmek ve `scanf` dönüş değerinin kullanılmaması gibi sorunları program çalıştırılmadan tespit edebilmektir.

Ghidra'nın `main` için ürettiği decompile çıktısında `k`, `i`, `isaret`, `girileceksayi[100]` ve `islemsonucu` değişken adlarının korunması, dosyanın hata ayıklama bilgisiyle (`-g`) derlendiğini gösterir; aksi halde bu adlar `local_xx` biçiminde görünürdü. Kaynak kodda tek bir koşul olan `k < 1 || k > 100`, Ghidra'da iç içe iki `do-while` döngüsü olarak görünür; ikisi mantıksal olarak eşdeğerdir. Çıktıdaki en önemli bulgu, `__mingw_scanf` çağrılarının dönüş değerlerinin hiçbir yerde saklanıp denetlenmemesidir. GDB'de gözlenen sonsuz döngü riski, kod çalıştırılmadan da bu eksiklikten tahmin edilebilir.

Ghidra'nın hatalı veya eksik gösterdiği yerler de önemlidir. Çıktının başında "Unknown calling convention" uyarısı vardır ve `main` fonksiyonuna kaynak kodda bulunmayan `in_RDX`, `in_R8`, `in_R9` parametreleri eklenmiştir. `printf` fonksiyonu `.text(...)` adıyla görünür. Daha önemlisi, `islemisareti` çağrısındaki argümanlar `in_stack_fffffffffffffe28` gibi ilklenmemiş yığın değişkenleri olarak gösterilmiştir; oysa gerçekte aktarılanlar `girileceksayi`, `k` ve `isaret` değerleridir. Aynı çağrı GDB'de `dizi`, `n = 3`, `isaret = '+'` olarak doğru görülmüştür. Biçim metinleri ise `DAT_140014025` gibi adreslerle gösterilir ve kaynak koda göre `%d`, `%f` ve ` %c` metinleridir.

Ghidra programı çalıştırmadığı için ona değer verilemez. Bu nedenle decompile kodu, GDB'de kullanılan değerlerle elle izlenmiştir. 3 / 10 5 2 / `+` girdisinde iki döngüden çıkılır, üç sayı okunur, sıfır kontrolü atlanır ve sonuç 17.00 bulunur. 4 / 8 2 2 2 / `/` girdisinde sıfır kontrolü geçilir ve sonuç 1.00 olur. 10 0 2 ve `/` girdisinde `girileceksayi[1] == 0.0` koşulu doğru olur ve program 1 döndürür. Bu tahminlerin hepsi GDB çalıştırmalarıyla doğrulanmıştır. Ayrıca `== 0.0` karşılaştırması NaN değerini yakalamaz, çünkü NaN hiçbir değere eşit değildir; bu da statik incelemede görülen bir risktir. Ghidra çıktısında yalnızca `main` fonksiyonu paylaşıldığı için `islemisareti` içindeki işlem döngüsü kaynak koddan incelenmiştir.

## 8. İki Aracın Bulgularının Karşılaştırılması

> **Yapılan işlem ve nedeni.** İki aracın bulguları bir tabloda konu konu yan yana getirildi ve birbiriyle çelişen noktalar ayrıca incelendi. Bunun amacı, bir aracın bulduğu sorunu diğeriyle doğrulamak ve çelişki olduğunda hangi kaynağın güvenilir olduğuna karar vermektir. Örneğin fonksiyon argümanları konusunda Ghidra ile GDB farklı sonuç vermiş, gerçek çalıştırmayı gösteren GDB’nin doğru olduğu kaynak kodla teyit edilmiştir.

İki araç aynı programa farklı sorular sorar. GDB "bu girdiyle ne oldu" sorusuna cevap verir: sonsuz döngü, `inf` sonucu ve ilklenmemiş bellek gerçekten gözlenmiştir. Ghidra ise "hangi koşulda ne olabilir" sorusuna cevap verir: `scanf` dönüş değerinin kullanılmaması ve `float` karşılaştırmasının NaN'i yakalamaması gibi sorunlar, program hiç çalıştırılmadan fark edilmiştir. Tablo 3 farkları özetler.

| Konu | GDB (dinamik) | Ghidra (statik) |
|---|---|---|
| Girdi değeri | Gerçek değerlerle çalıştırılır | Değer verilemez, kod elle izlenir |
| Kapsam | Yalnızca çalışan yol | Bütün dallar görülür |
| Sonsuz döngü | k = 2432 ile tekrar tekrar gözlendi | `scanf` dönüşünün kullanılmadığı görüldü |
| Float taşması | `inf` değeri görüldü | Sonuç kontrolü olmadığı görülür, değer görülmez |
| Çağrı argümanları | Doğru (dizi, n, isaret) | Yanlış çıkarım (`in_stack_...`) |
| Bellek | Gerçek adresler, yığın çerçevesi | Yığın ofsetleri (`in_stack_...`) |

*Tablo 3. GDB ve Ghidra bulgularının karşılaştırması*

Araçların birbirini düzelttiği bir örnek de vardır. Ghidra `islemisareti` çağrısının argümanlarını yanlış gösterirken GDB aynı çağrıda doğru değerleri verdi; buna karşılık GDB yalnızca denenen girdileri görebildiği için, NaN gibi hiç denenmemiş durumları Ghidra'nın kod incelemesi akla getirdi. Bu nedenle güvenilir bir analiz için statik incelemenin ipuçlarını dinamik denemelerle sınamak ve decompile çıktısını tek başına kanıt saymamak gerekir.

## 9. Tespit Edilen Riskler ve Çözüm Önerileri

> **Yapılan işlem ve nedeni.** Bulunan sorunlar ortak kök nedenlerine göre gruplandı, her biri için bir çözüm önerildi ve düzeltilmiş kod yazılarak aynı riskli değerlerle (abc, 1 abc, 1e38 × 10, 3e38 + 3e38, nan, sıfıra bölme, boş girdi) yeniden test edildi. Normal değerlerle (10 5 2 ve toplama) de denenerek sonucun hâlâ 17.00 olduğu doğrulandı. Sorunları yalnızca listelemek yeterli değildir; önerilen düzeltmenin gerçekten işe yaradığını ve programın doğru çalışan kısımlarını bozmadığını göstermek için bu yeniden test yapıldı.

İncelemede beş risk belirlenmiştir. Birincisi, `scanf` dönüş değerlerinin kontrol edilmemesidir; harf girildiğinde sonsuz döngü ve ilklenmemiş bellek kullanımı bundan doğar. İkincisi, `k` ve `girileceksayi` değişkenlerinin ilklenmemiş olmasıdır. Üçüncüsü, `float` taşmasında sonucun `inf` olarak sessizce yazdırılmasıdır. Dördüncüsü, `nan` girişinin sıfır kontrolünden geçip sonucu `nan` yapmasıdır. Beşincisi, `islemisareti` fonksiyonunda `default` dalının bulunmamasıdır; `main` geçersiz işlemleri önceden elediği için bugün erişilemez, fakat fonksiyon başka yerden çağrılırsa sessizce ilk elemanı döndürür. Bu son madde yalnızca kaynak koddan çıkarılmıştır.

Çözüm olarak her `scanf` dönüşü kontrol edilmeli, başarısız okumada tampon temizlenmeli, `isfinite` ile sonsuz ve NaN değerler reddedilmeli ve değişkenlere başlangıç değeri verilmelidir. Aşağıdaki düzeltilmiş eleman sayısı döngüsü ve diğer eklemeler denenmiş; `abc` girişinde soru tekrarlanıp geçerli değerle devam etmiş, 1 abc girişinde "Gecersiz sayi girdiniz." uyarısı verilmiş, 1e38 × 10 ve 3e38 + 3e38 işlemlerinde "Sonuc float araligini asti." uyarısı çıkmış, `nan` girişi reddedilmiş ve girdi bittiğinde program "Girdi bitti." yazıp 1 koduyla çıkmıştır.

```c
int k = 0;
for (;;) {
    printf("Kac tane sayi gireceksiniz (1-100)? ");
    int r = scanf("%d", &k);
    if (r == EOF) { printf("Girdi bitti.\n"); return 1; }
    if (r == 1 && k >= 1 && k <= 100) break;
    if (r != 1) { int ch; while ((ch = getchar()) != '\n' && ch != EOF) { } }
    printf("Gecersiz deger.\n");
}

if (scanf("%f", &girileceksayi[i]) != 1 || !isfinite(girileceksayi[i])) {
    printf("Gecersiz sayi girdiniz.\n");
    return 1;
}

float sonuc = islemisareti(girileceksayi, k, isaret);
if (!isfinite(sonuc)) { printf("Sonuc float araligini asti.\n"); return 1; }
```

*Kod 1. Düzeltmelerin özeti (math.h dosyası eklenmelidir)*

## 10. Sonuç

> **Yapılan işlem ve nedeni.** Bu bölümde bütün bulgular özetlendi ve çalışmanın sınırlılıkları açıkça yazıldı. Sınırlılıkların belirtilmesi, okuyucunun sonuçların hangi koşullarda geçerli olduğunu bilmesi için gereklidir: GDB denemeleri Linux derlemesinde, Ghidra incelemesi Windows derlemesinde yapılmıştır ve Ghidra çıktısında yalnızca `main` fonksiyonu bulunmaktadır. Sonuç bölümünün amacı, yapılan bütün işlemlerden çıkan genel dersi, yani girdi doğrulamanın önemini, tek bir yerde toplamaktır.

Bu çalışmada küçük bir hesap makinesi programı, GDB ile on ayrı senaryoda ve Ghidra ile statik olarak incelenmiştir. Normal değerlerde (10 5 2 ile toplama, 8 2 2 2 ile bölme) program beklendiği gibi çalışmıştır. Riskli girdilerde ise sıfıra bölme, sınır dışı eleman sayısı ve geçersiz işlem doğru biçimde engellenmiş; buna karşılık harf girişi sonsuz döngüye ve ilklenmemiş belleğin kullanımına, aşırı büyük sayılar ise sessiz bir `inf` sonucuna yol açmıştır. Her iki araç da aynı kök nedene işaret etmiştir: girdi okuma işleminin başarısının denetlenmemesi.

Çalışmanın üç sınırlılığı vardır. GDB denemeleri Linux derlemesinde, Ghidra çıktısı ise Windows derlemesinde yapılmıştır. Ghidra çıktısında yalnızca `main` fonksiyonu bulunmuştur. Ayrıca decompile çıktısındaki bazı ayrıntılar (özellikle fonksiyon argümanları) hatalı olabildiği için kaynak kod ve GDB ile doğrulanmıştır. Genel ders şudur: statik analiz şüpheli yerleri gösterir, dinamik analiz bunların gerçekten sorun olup olmadığını kanıtlar ve iyi bir girdi doğrulaması her ikisinin de bulduğu sorunları baştan önler.

## Ek: Kaynak Kod

Aşağıda analiz edilen programın kaynak kodu, değiştirilmeden ve satır numaralarıyla verilmiştir. `gdb_output.txt` dosyasındaki satır numaraları (örneğin `p.c:50`) bu numaralarla aynıdır.

```c
 1  #include <stdio.h>
 2  
 3  float islemisareti(float dizi[], int n, char isaret) {
 4      float sonuc = dizi[0];          // her işlem ilk elemandan başlar
 5  
 6      for (int i = 1; i < n; i++) {
 7          switch (isaret) {
 8              case '+': sonuc += dizi[i]; break;
 9              case '-': sonuc -= dizi[i]; break;
10              case '*': sonuc *= dizi[i]; break;
11              case '/': sonuc /= dizi[i]; break;
12          }
13      }
14  
15      return sonuc;
16  }
17  
18  int main() {
19      float girileceksayi[100];
20      int k, i;
21      char isaret;
22  
23      do {
24          printf("Kac tane sayi gireceksiniz (1-100)? ");
25          scanf("%d", &k);
26      } while (k < 1 || k > 100);
27  
28      printf("Sayilari girin:\n");
29      for (i = 0; i < k; i++) {
30          scanf("%f", &girileceksayi[i]);
31      }
32  
33      printf("Islem girin (+, -, *, /): ");
34      scanf(" %c", &isaret);
35  
36      if (isaret != '+' && isaret != '-' && isaret != '*' && isaret != '/') {
37          printf("Yanlis islem girdiniz.\n");
38          return 1;
39      }
40  
41      if (isaret == '/') {
42          for (i = 1; i < k; i++) {
43              if (girileceksayi[i] == 0) {
44                  printf("Bir sayi 0 ile bolunemez.\n");
45                  return 1;
46              }
47          }
48      }
49  
50      float islemsonucu = islemisareti(girileceksayi, k, isaret);
51  
52      printf("Islem sonucunuz: %.2f\n", islemsonucu);
53      return 0;
54  }
```

*Kod 2. Analiz edilen programın kaynak kodu*
