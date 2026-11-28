#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <Adafruit_INA219.h>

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

// Zaman kontrolü
unsigned long sonDhtZamani = 0;
unsigned long sonOlcumZamani = 0;
unsigned long sonEkranZamani = 0;

unsigned long sonSarjButonZamani = 0;
unsigned long sonSayfaButonZamani = 0;

bool oncekiSarjButon = HIGH;
bool oncekiSayfaButon = HIGH;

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

// Şarj butonu
void sarjButonKontrol() {
  bool butonDurumu = digitalRead(SARJ_BUTON);

  if (butonDurumu == LOW && oncekiSarjButon == HIGH) {
    if (millis() - sonSarjButonZamani > 250) {
      sonSarjButonZamani = millis();

      if (sarjAktif == false) {
        sarjAktif = true;
      }
      else {
        sarjAktif = false;
      }

      roleAyarla();
      renkAyarla();
      sarjSesi();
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

      if (sayfa == 1) {
        sayfa = 2;
      }
      else {
        sayfa = 1;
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
  }
}

// LCD ekranı
void ekranGuncelle() {
  if (millis() - sonEkranZamani >= 500) {
    sonEkranZamani = millis();

    lcd.clear();

    if (sayfa == 1) {
      lcd.setCursor(0, 0);

      if (sarjAktif == true) {
        lcd.print("SARJ:AKTIF");
      }
      else {
        lcd.print("SARJ:BEKLEME");
      }

      lcd.setCursor(10, 0);
      lcd.print("T:");

      if (dhtHazir == true) {
        lcd.print(sicaklik, 0);
      }
      else {
        lcd.print("--");
      }

      lcd.write(byte(223));
      lcd.print("C");

      lcd.setCursor(0, 1);
      lcd.print(gerilim, 2);
      lcd.print("V ");
      lcd.print(akim, 0);
      lcd.print("mA");
    }

    else {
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

  lcd.clear();
  lcd.print("SISTEM HAZIR");
  delay(1000);
}

void loop() {
  sarjButonKontrol();
  sayfaButonKontrol();

  sicaklikNemOku();
  enerjiOku();

  ekranGuncelle();

  Serial.print("Gerilim: ");
  Serial.print(gerilim);
  Serial.print(" V | Akim: ");
  Serial.print(akim);
  Serial.print(" mA | Guc: ");
  Serial.print(guc);
  Serial.println(" mW");
}



