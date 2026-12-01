#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <Adafruit_INA219.h>
#include <EEPROM.h>

// LCD
LiquidCrystal_I2C lcd(0x3F, 16, 2);

// DHT11
#define DHTPIN 2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// INA219
Adafruit_INA219 ina219;

// Pinler
#define SARJ_BUTON 4
#define SAYFA_BUTON 5
#define BUZZER 6
#define ROLE 8

#define KIRMIZI 9
#define YESIL 10
#define MAVI 11

// Sistem değişkenleri
bool sarjAktif = false;
int sayfa = 1;

float sicaklik = 0;
float nem = 0;
float gerilim = 0;
float akim = 0;
float guc = 0;

bool dhtHazir = false;

// Enerji sayaçları
float oturumWh = 0;
float oturumMah = 0;

float toplamWh = 0;
float toplamMah = 0;

// Batarya bilgileri
const float BATARYA_WH = 24.3;
const float SARJ_VERIMI = 0.85;

int baslangicSOC = 25;
float tahminiSOC = 25;

float kalanEnerjiWh = 0;
float kalanSureDakika = 0;
float ortalamaGuc = 0;
float toplamGuc = 0;
int gucSayaci = 0;

// EEPROM kayıt yapısı
struct EnerjiKaydi {
  unsigned long imza;
  float toplamWh;
  float toplamMah;
  float oturumWh;
  float oturumMah;
};

const unsigned long EEPROM_IMZA = 12345678;

// Zaman kontrolü
unsigned long sonDhtZamani = 0;
unsigned long sonOlcumZamani = 0;
unsigned long sonEkranZamani = 0;
unsigned long sonSeriZamani = 0;
unsigned long sonEnerjiZamani = 0;
unsigned long sonKayitZamani = 0;

unsigned long sonSarjButonZamani = 0;
unsigned long sonSayfaButonZamani = 0;

bool oncekiSarjButon = HIGH;
bool oncekiSayfaButon = HIGH;

// EEPROM'a kayıt
void enerjiKaydet() {
  EnerjiKaydi kayit;

  kayit.imza = EEPROM_IMZA;
  kayit.toplamWh = toplamWh;
  kayit.toplamMah = toplamMah;
  kayit.oturumWh = oturumWh;
  kayit.oturumMah = oturumMah;

  EEPROM.put(0, kayit);

  sonKayitZamani = millis();
}

// EEPROM'dan değerleri yükle
void enerjiYukle() {
  EnerjiKaydi kayit;

  EEPROM.get(0, kayit);

  if (kayit.imza == EEPROM_IMZA) {
    toplamWh = kayit.toplamWh;
    toplamMah = kayit.toplamMah;
    oturumWh = kayit.oturumWh;
    oturumMah = kayit.oturumMah;
  }
  else {
    toplamWh = 0;
    toplamMah = 0;
    oturumWh = 0;
    oturumMah = 0;

    enerjiKaydet();
  }
}

// Röle kontrolü
void roleAyarla() {
  if (sarjAktif == true) {
    digitalWrite(ROLE, HIGH);
  }
  else {
    digitalWrite(ROLE, LOW);
  }
}

// RGB LED kontrolü
void renkAyarla() {
  if (sarjAktif == true) {
    digitalWrite(KIRMIZI, LOW);
    digitalWrite(YESIL, LOW);
    digitalWrite(MAVI, HIGH);
  }
  else {
    digitalWrite(KIRMIZI, HIGH);
    digitalWrite(YESIL, LOW);
    digitalWrite(MAVI, LOW);
  }
}

// Sesli uyarı
void sarjSesi() {
  if (sarjAktif == true) {
    tone(BUZZER, 1000);
    delay(150);
    noTone(BUZZER);
  }
  else {
    tone(BUZZER, 1000);
    delay(150);
    noTone(BUZZER);

    delay(150);

    tone(BUZZER, 1000);
    delay(150);
    noTone(BUZZER);
  }
}


// Enerji hesaplama
void enerjiHesapla(unsigned long simdi) {
  unsigned long gecenZaman = simdi - sonEnerjiZamani;

  sonEnerjiZamani = simdi;

  if (sarjAktif == true) {

    if (akim > 0 && guc > 0) {

      float eklenenWh =
        guc * gecenZaman / 3600000000.0;

      float eklenenMah =
        akim * gecenZaman / 3600000.0;

      oturumWh = oturumWh + eklenenWh;
      oturumMah = oturumMah + eklenenMah;

      toplamWh = toplamWh + eklenenWh;
      toplamMah = toplamMah + eklenenMah;

      // Tahmini batarya doluluk oranı
      tahminiSOC = baslangicSOC +
                   (oturumWh * SARJ_VERIMI / BATARYA_WH) * 100.0;

      if (tahminiSOC > 100) {
        tahminiSOC = 100;
      }
      // Kalan enerji hesabı
      kalanEnerjiWh = (100.0 - tahminiSOC) / 100.0 * BATARYA_WH;

      // Ortalama güç hesabı
      if (guc > 0) {

        toplamGuc = toplamGuc + guc;
        gucSayaci++;

      if (gucSayaci >= 10) {
        ortalamaGuc = toplamGuc / gucSayaci;

        toplamGuc = 0;
        gucSayaci = 0;
      }
    }

      // Kalan şarj süresi hesabı
      if (ortalamaGuc > 0) {
        kalanSureDakika =
        (kalanEnerjiWh / SARJ_VERIMI) /
        (ortalamaGuc / 1000.0) * 60.0;
      } 
      else if (guc > 0) {
        kalanSureDakika =
        (kalanEnerjiWh / SARJ_VERIMI) /
        (guc / 1000.0) * 60.0;
      }
    }
  }
}


// Şarj butonu
void sarjButonKontrol() {
  bool butonDurumu = digitalRead(SARJ_BUTON);

  if (butonDurumu == LOW && oncekiSarjButon == HIGH) {

    if (millis() - sonSarjButonZamani > 250) {

      sonSarjButonZamani = millis();

      if (sarjAktif == false) {

        // Yeni şarj oturumu
        oturumWh = 0;
        oturumMah = 0;
        toplamGuc = 0;
        gucSayaci = 0;
        ortalamaGuc = 0;

        tahminiSOC = baslangicSOC;

        sarjAktif = true;
        sonEnerjiZamani = millis();

      }
      else {

        // Şarjı durdur
        enerjiHesapla(millis());

        sarjAktif = false;

      }

      roleAyarla();
      renkAyarla();
      sarjSesi();

      // Değerleri EEPROM'a kaydet
      enerjiKaydet();
    }
  }

  oncekiSarjButon = butonDurumu;
}

// LCD sayfa butonu
void sayfaButonKontrol() {
  bool butonDurumu = digitalRead(SAYFA_BUTON);

  if (butonDurumu == LOW && oncekiSayfaButon == HIGH) {

    if (millis() - sonSayfaButonZamani > 250) {

      sonSayfaButonZamani = millis();

      if (sayfa == 5 && sarjAktif == false) {

        baslangicSOC = baslangicSOC + 25;

        if (baslangicSOC > 100) {
          baslangicSOC = 25;
        }

        tahminiSOC = baslangicSOC;

      }
      else {

        sayfa++;

        if (sayfa > 5) {
          sayfa = 1;
        }
      }
    }
  }

  oncekiSayfaButon = butonDurumu;
}

// DHT11 ölçümü
void sicaklikNemOku() {
  if (millis() - sonDhtZamani >= 2000) {

    sonDhtZamani = millis();

    float yeniSicaklik = dht.readTemperature();
    float yeniNem = dht.readHumidity();

    if (!isnan(yeniSicaklik) && !isnan(yeniNem)) {

      sicaklik = yeniSicaklik;
      nem = yeniNem;
      dhtHazir = true;
    }
  }
}

// INA219 ölçümü
void enerjiOku() {
  if (millis() - sonOlcumZamani >= 1000) {

    sonOlcumZamani = millis();

    gerilim = ina219.getBusVoltage_V();
    akim = ina219.getCurrent_mA();
    guc = ina219.getPower_mW();

    enerjiHesapla(millis());
  }
}

// EEPROM kayıt zamanlaması
void kayitKontrol() {
  if (sarjAktif == true) {

    if (millis() - sonKayitZamani >= 60000) {

      enerjiKaydet();
    }
  }
}

// LCD ekranı
void ekranGuncelle() {
  if (millis() - sonEkranZamani >= 500) {

    sonEkranZamani = millis();

    lcd.clear();

    // SAYFA 1
    if (sayfa == 1) {

      lcd.setCursor(0, 0);

      if (sarjAktif == true) {
        lcd.print("SARJ: AKTIF");
      }
      else {
        lcd.print("SARJ: BEKLEME");
      }

      lcd.setCursor(0, 1);

      if (dhtHazir == true) {
        lcd.print(sicaklik, 0);
      }
      else {
        lcd.print("--");
      }

      lcd.print("C ");

      lcd.print(gerilim, 2);
      lcd.print("V ");

      lcd.print(akim, 0);
      lcd.print("mA");
    }

    // SAYFA 2
    else if (sayfa == 2) {

      lcd.setCursor(0, 0);
      lcd.print("Nem: ");

      if (dhtHazir == true) {
        lcd.print(nem, 0);
        lcd.print("%");
      }
      else {
        lcd.print("Okunamiyor");
      }

      lcd.setCursor(0, 1);
      lcd.print("Guc: ");
      lcd.print(guc / 1000.0, 2);
      lcd.print("W");
    }

    // SAYFA 3: OTURUM
    else if (sayfa == 3) {

      lcd.setCursor(0, 0);
      lcd.print("OTURUM Wh:");
      lcd.print(oturumWh, 2);

      lcd.setCursor(0, 1);
      lcd.print("mAh:");
      lcd.print(oturumMah, 1);
    }

    // SAYFA 4: GENEL TOPLAM
    else if (sayfa == 4) {

      lcd.setCursor(0, 0);
      lcd.print("TOPLAM Wh:");
      lcd.print(toplamWh, 2);

      lcd.setCursor(0, 1);
      lcd.print("mAh:");
      lcd.print(toplamMah, 1);
    }
    // SAYFA 5: BATARYA DURUMU
    else if (sayfa == 5) {

      lcd.setCursor(0, 0);

    if (sarjAktif == false) {
      lcd.print("BASLANGIC SOC");
      lcd.setCursor(0, 1);
      lcd.print("SECILEN: %");
      lcd.print(baslangicSOC);
    }
    else {
      lcd.print("SOC:");
      lcd.print(tahminiSOC, 1);
      lcd.print("%");

      lcd.setCursor(0, 1);
      lcd.print("KALAN:");
      lcd.print(kalanSureDakika, 0);
      lcd.print(" dk");
    }
}
  }
}

// Seri monitör
void seriYazdir() {
  if (millis() - sonSeriZamani >= 1000) {

    sonSeriZamani = millis();

    Serial.print("Gerilim: ");
    Serial.print(gerilim, 2);

    Serial.print(" V | Akim: ");
    Serial.print(akim, 2);

    Serial.print(" mA | Guc: ");
    Serial.print(guc, 2);

    Serial.print(" mW | Oturum: ");
    Serial.print(oturumWh, 4);

    Serial.print(" Wh / ");
    Serial.print(oturumMah, 2);

    Serial.print(" mAh | Toplam: ");
    Serial.print(toplamWh, 4);

    Serial.print(" Wh / ");
    Serial.print(toplamMah, 2);

    Serial.println(" mAh");
  }
}

void setup() {
  Serial.begin(9600);

  pinMode(SARJ_BUTON, INPUT_PULLUP);
  pinMode(SAYFA_BUTON, INPUT_PULLUP);

  pinMode(BUZZER, OUTPUT);
  pinMode(ROLE, OUTPUT);

  pinMode(KIRMIZI, OUTPUT);
  pinMode(YESIL, OUTPUT);
  pinMode(MAVI, OUTPUT);

  // Önceki ölçümleri yükle
  enerjiYukle();

  // Sistem başlangıçta beklemede
  sarjAktif = false;

  roleAyarla();
  renkAyarla();

  lcd.init();
  lcd.backlight();

  dht.begin();

  lcd.setCursor(0, 0);
  lcd.print("SISTEM BASLIYOR");
  delay(1000);

  if (!ina219.begin()) {

    lcd.clear();
    lcd.print("INA219 HATASI!");

    Serial.println("INA219 bulunamadi!");

    while (1) {
      delay(10);
    }
  }

  sonEnerjiZamani = millis();

  lcd.clear();
  lcd.print("SISTEM HAZIR");
  delay(1000);
}

void loop() {

  sarjButonKontrol();
  sayfaButonKontrol();

  sicaklikNemOku();
  enerjiOku();

  kayitKontrol();

  ekranGuncelle();
  seriYazdir();
}
