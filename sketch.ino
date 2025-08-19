#include <Wire.h>
#include <RTClib.h>
#include <DHTesp.h>
#include <LiquidCrystal.h>
#include <ESP32Servo.h>

//––– PIN DEFINITIONS –––
#define DHT_PIN        15    // DHT22 data ke GPIO15
#define SERVO_PIN      25    // Servo signal ke GPIO25
#define PH_PIN         34    // Sensor pH ke GPIO34 (analog)
#define SOIL_PIN       35    // Sensor kelembapan tanah ke GPIO35 (analog)
#define TEMP_THRESHOLD 30.0  // Batas suhu untuk aktivasi pupuk otomatis

//––– OBJECTS –––
RTC_DS1307    rtc;
DHTesp        dht;
LiquidCrystal lcd(14, 12, 13, 27, 26, 33); // RS, E, D4, D5, D6, D7
Servo         pupukServo;

//––– FLAG –––
bool hasPumpedToday = false;

void setup() {
  Serial.begin(115200);

  //––– I2C RTC –––
  Wire.begin(21, 22);  // SDA = 21, SCL = 22

  if (!rtc.begin()) {
    Serial.println("RTC tidak ditemukan!");
    while (1);
  }
  if (!rtc.isrunning()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  //––– Sensor dan Aktuator –––
  dht.setup(DHT_PIN, DHTesp::DHT22);
  pupukServo.attach(SERVO_PIN);
  pupukServo.write(0);

  //––– LCD –––
  lcd.begin(16, 2);
  lcd.clear();
}

void loop() {
  DateTime now = rtc.now();
  TempAndHumidity th = dht.getTempAndHumidity();
  float suhu = th.temperature;

  //––– Baca nilai sensor –––
  int phValue = analogRead(PH_PIN);
  int soilValue = analogRead(SOIL_PIN);
  float ph = map(phValue, 0, 4095, 0, 1400) / 100.0;
  float kelembaban = map(soilValue, 0, 4095, 0, 100); // persen

  //––– Klasifikasi kategori kelembapan –––
  String kategoriKelembapan;
  if (kelembaban <= 15) {
    kategoriKelembapan = "Sgt Kering";
  } else if (kelembaban <= 20) {
    kategoriKelembapan = "Kering";
  } else if (kelembaban <= 25) {
    kategoriKelembapan = "Lembab";
  } else if (kelembaban <= 30) {
    kategoriKelembapan = "Basah";
  } else {
    kategoriKelembapan = "Sgt Basah";
  }

  //––– Tampilkan data ke LCD –––
  lcd.setCursor(0, 0);
  lcd.printf("pH:%.2f T:%.1fC", ph, suhu);

  lcd.setCursor(0, 1);
  lcd.printf("%02d:%02d:%02d %s", 
              now.hour(), now.minute(), now.second(), 
              kategoriKelembapan.c_str());

  //––– Log serial (opsional) –––
  Serial.printf("pH=%.2f, Suhu=%.1fC, Kelembaban=%.1f%%, %s\n", 
                 ph, suhu, kelembaban, kategoriKelembapan.c_str());

  //––– Auto Pemupukan –––
  bool allow = suhu > TEMP_THRESHOLD;
  if (now.hour() == 6 && now.minute() == 0 && !hasPumpedToday && allow) {
    pupukServo.write(90);     // buka
    delay(5000);              // 5 detik
    pupukServo.write(0);      // tutup
    hasPumpedToday = true;
  }

  //––– Reset flag harian –––
  if (now.hour() == 0 && now.minute() == 0 && now.second() == 0) {
    hasPumpedToday = false;
  }

  delay(1000);
}
