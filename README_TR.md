# Arduino Kontrollü Elektrikli Araç DC Şarj ve Takip Sistemi

Şarj kontrolü, elektriksel ölçüm, ortam takibi ve enerji hesaplama uygulamalarını göstermek amacıyla geliştirilen Arduino tabanlı eğitim prototipidir.

Projede batarya temsili olarak bir powerbank kullanılmaktadır. Sistem 5V DC şarj hattı üzerinden çalışır. Gerçek bir elektrikli araç şarj istasyonu değildir.

## Özellikler

- Manuel şarj başlatma ve durdurma
- Röle kontrollü şarj hattı
- INA219 ile gerilim, akım ve güç ölçümü
- DHT11 ile sıcaklık ve nem takibi
- Beş bilgi sayfalı 16x2 I2C LCD ekran
- RGB LED ile şarj durumunun gösterilmesi
- Buzzer ile sesli bildirim
- Oturum bazlı enerji ve kapasite takibi (Wh / mAh)
- Genel toplam enerji ve kapasite takibi (Wh / mAh)
- EEPROM ile verilerin saklanması
- Başlangıç batarya SOC seçimi (%25, %50, %75, %100)
- Tahmini batarya doluluk oranı (SOC) hesaplama
- Kalan enerji miktarının hesaplanması
- Daha kararlı süre tahmini için ortalama güç hesabı
- Tahmini kalan şarj süresinin LCD ekranında gösterilmesi

## Kullanılan Donanımlar

- Arduino Uno
- INA219 gerilim ve akım sensörü
- DHT11 sıcaklık ve nem sensörü
- 16x2 I2C LCD ekran (0x3F)
- 5V tek kanallı röle modülü
- KY-016 RGB LED modülü
- Butonlar
- Pasif buzzer
- 5V powerbank'ler
- Bağlantı kabloları

## Devre Şeması

Aşağıdaki şema, V1.1 prototipinin donanım bağlantılarını göstermektedir.

![Arduino EV Şarj ve Takip Sistemi V1.1 Devre Şeması](Arduino_EV_Charging_System_V1_1_Wiring.png)

**Düzenlenebilir Fritzing Projesi:** [Fritzing Dosyasını İndir](Arduino_EV_Charging_System_V1_1_Wiring.fzz)

## LCD Ekran Sayfaları

| Sayfa | Gösterilen Bilgiler |
|---|---|
| 1 | Şarj durumu, sıcaklık, gerilim ve akım |
| 2 | Nem ve anlık güç |
| 3 | Mevcut şarj oturumunun enerjisi (Wh) ve kapasitesi (mAh) |
| 4 | Genel toplam enerji (Wh) ve kapasite (mAh) |
| 5 | Başlangıç SOC seçimi / Tahmini SOC ve kalan şarj süresi |

## Enerji Takibi

Sistem iki ayrı ölçüm kaydı tutar:

**Oturum takibi**
- Yeni şarj başlatıldığında sıfırlanır.
- Şarj durdurulduğunda son değerlerini korur.

**Genel toplam takibi**
- Her şarj oturumundaki ölçümleri biriktirir.
- Arduino EEPROM hafızasına kaydedilir.
- Arduino resetlendiğinde kayıtlı değerler geri yüklenir.

EEPROM kaydı şarj başlatıldığında, durdurulduğunda ve şarj devam ederken belirli aralıklarla (60 saniyede bir) yapılır.

Beklenmedik bir reset durumunda son EEPROM kaydından sonraki ölçümler kaybolabilir.

## Pin Bağlantıları

| Bileşen | Arduino Pini |
|---|---|
| DHT11 | D2 |
| Şarj Butonu | D4 |
| Sayfa Butonu | D5 |
| Buzzer | D6 |
| Röle | D8 |
| RGB Kırmızı | D9 |
| RGB Yeşil | D10 |
| RGB Mavi | D11 |
| INA219 SDA | A4 |
| INA219 SCL | A5 |
| LCD SDA | A4 |
| LCD SCL | A5 |

## Kullanılan Yazılım Kütüphaneleri

- Wire
- LiquidCrystal_I2C
- DHT
- Adafruit INA219
- EEPROM (Arduino yerleşik kütüphanesi)

## Sürümler

**V1.0**
- İlk çalışan prototip.
- Manuel şarj kontrolü.
- Gerilim, akım, güç, sıcaklık ve nem takibi.
- LCD, RGB LED, röle ve buzzer entegrasyonu.

**V1.1**
- Oturum bazlı enerji takibi (Wh ve mAh).
- Genel toplam enerji takibi (Wh ve mAh).
- EEPROM ile veri saklama.
- Dört LCD bilgi sayfası.
- LCD ekran bilgilerinin yeniden düzenlenmesi.

**V1.2**

- Başlangıç batarya SOC seçimi eklendi (%25, %50, %75, %100).
- Tahmini batarya doluluk oranı hesaplama özelliği eklendi.
- Kalan enerji miktarı hesaplaması eklendi.
- Daha kararlı süre tahmini için ortalama güç hesabı eklendi.
- Tahmini kalan şarj süresi LCD'nin 5. sayfasına eklendi.

## Önemli Notlar

- Bu proje eğitim amaçlı 5V DC prototiptir; gerçek bir elektrikli araç şarj istasyonu değildir.
- INA219 ölçümleri şarj giriş hattındaki elektriksel enerji ve kapasiteyi gösterir. Powerbank'in iç bataryasının gerçek doluluk yüzdesini doğrudan göstermez.
- Gösterilen enerji ve kapasite değerleri ölçüme dayalı hesaplamalardır.
- Şarj akımına uygun kablo kullanılmalı ve açıkta kalan bağlantılar izole edilmelidir.
- 9V besleme doğrudan 5V powerbank girişine bağlanmamalıdır.
- Arduino resetlendiğinde sistem güvenlik amacıyla bekleme modunda başlar.
- SOC ve kalan şarj süresi; ölçülen giriş enerjisi, varsayılan batarya kapasitesi ve şarj verimi üzerinden hesaplanan yazılımsal tahminlerdir. Doğrudan BMS ölçümü değildir.

## Projenin Amacı

Bu projenin amacı mikrodenetleyiciler, elektriksel ölçüm sensörleri, röle kontrolü, LCD arayüzleri ve temel enerji takibi uygulamalarını pratik olarak göstermektir.

Kontrol ve Otomasyon Teknolojisi alanında eğitim projesi olarak geliştirilmiştir.
