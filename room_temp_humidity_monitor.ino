#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTPIN 2       // Pin OUT DHT11 terhubung ke D2
#define DHTTYPE DHT11  // Tipe sensor DHT11

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

unsigned long waktuBacaTerakhir = 0;
const unsigned long intervalBaca = 1500; // Coba tiap 1.5 detik (bisa diubah ke 2000 jika sering gagal baca)

float suhu = 0;
float kelembapan = 0;
bool dataValid = false;

void setup() {
  dht.begin();
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("MONITOR RUANGAN");
  lcd.setCursor(0, 1);
  lcd.print("SIAP...");
  delay(800);
  lcd.clear();

  // Baca awal langsung setelah start
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  if (!isnan(h) && !isnan(t)) {
    kelembapan = h;
    suhu = t;
    dataValid = true;
  }
  waktuBacaTerakhir = millis();
}

void loop() {
  unsigned long sekarang = millis();

  if (sekarang - waktuBacaTerakhir >= intervalBaca) {
    waktuBacaTerakhir = sekarang;

    float h = dht.readHumidity();
    float t = dht.readTemperature();

    if (!isnan(h) && !isnan(t)) {
      kelembapan = h;
      suhu = t;
      dataValid = true;
    } else {
      dataValid = false;
    }
  }

  if (!dataValid) {
    lcd.setCursor(0, 0);
    lcd.print("Menunggu/Cek DHT");
    lcd.setCursor(0, 1);
    lcd.print("Cek Pin D2 / 5V ");
    return;
  }

  lcd.setCursor(0, 0);
  lcd.print("Suhu   : ");
  lcd.print(suhu, 1);
  lcd.print((char)223);
  lcd.print("C   ");

  lcd.setCursor(0, 1);
  lcd.print("Lembap : ");
  lcd.print(kelembapan, 0);
  lcd.print(" %    ");
}
