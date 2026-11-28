# Arduino Kontrollü Elektrikli Araç DC Şarj ve Takip Sistemi

## Proje Hakkında

Bu proje, Arduino Uno kullanılarak geliştirilmiş eğitim amaçlı bir DC şarj kontrol ve takip prototipidir.

Elektrikli araç bataryasını temsil etmek amacıyla bir powerbank kullanılmıştır. Sistem, şarj işlemini manuel olarak kontrol ederken gerilim, akım, güç ve ortam sıcaklığını takip eder.

## Özellikler

- Butonlarla manuel şarj başlatma ve durdurma
- Röle ile şarj hattının kontrol edilmesi
- INA219 ile gerilim, akım ve güç ölçümü
- DHT11 ile sıcaklık ve nem takibi
- 16x2 I2C LCD ekran
- RGB LED ile çalışma durumunun gösterilmesi
- Buzzer ile sesli bildirim

## Kullanılan Malzemeler

- Arduino Uno
- INA219 gerilim ve akım sensörü
- 5V tek kanallı röle modülü
- DHT11 sıcaklık ve nem sensörü
- 16x2 I2C LCD
- KY-016 RGB LED modülü
- Butonlar
- Pasif buzzer
- Powerbank ve USB kabloları

## Çalışma Prensibi

Sistem bekleme durumundayken röle şarj hattını açık tutar. Başlat butonuna basıldığında röle devreye girerek şarj işlemini başlatır. Bitir butonuna basıldığında röle şarj bağlantısını keser.

INA219 sensörü şarj sırasında gerilim, akım ve güç değerlerini ölçer. LCD ekran üzerinden ölçümler ve sistem durumu takip edilebilir.

## Proje Durumu

**Sürüm 1.0 – Çalışan Prototip**

- Manuel şarj kontrolü: Tamamlandı
- Röle kontrolü: Tamamlandı
- Gerilim ve akım ölçümü: Tamamlandı
- LCD ekran: Tamamlandı
- Sıcaklık ve nem takibi: Tamamlandı

## Gelecek Geliştirmeler

- Otomatik şarj bitiş algılama
- Sıcaklığa bağlı güvenlik durdurması
- Şarj verilerinin kaydedilmesi
- Şarj ilerlemesinin tahmini

## Güvenlik Uyarısı

Bu sistem düşük gerilimli, eğitim amaçlı bir prototiptir. Ticari bir elektrikli araç şarj cihazı değildir ve gerçek elektrikli araç bataryalarını şarj etmek için kullanılmamalıdır.
