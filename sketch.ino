#define BLYNK_TEMPLATE_ID "TMPL6MsQWzHtB"
#define BLYNK_TEMPLATE_NAME "monitoring tanaman"// GANTI dengan Template Name dari Blynk Cloud mu
#define BLYNK_AUTH_TOKEN "73PdvkLQ4DwtoVaAqXtT7-JZxBYcEumw" // GANTI dengan Auth Token dari Blynk Cloud mu

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Inisialisasi LCD I2C (Alamat 0x27, 16 Karakter, 2 Baris)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Definisi Pin ESP32
const int SENSOR_PIN = 34;       // Pin SIG Potensio ke GPIO 34 (Analog Input)
const int RELAY_PIN = 18;        // Pin IN Relay ke GPIO 18 (Digital Output)
const int THRESHOLD_CAHAYA = 40; // Batas lampu menyala (40%)

// Konfigurasi Wi-Fi Simulator Wokwi (Bawaan Wokwi, Jangan Diubah!)
char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "Wokwi-GUEST";
char pass[] = "";

BlynkTimer timer;

// Fungsi untuk membaca sensor dan mengirim data ke Blynk setiap rentang waktu tertentu
void kirimDataSensor() {
  // Baca data sensor (Potensio) dan ubah ke persen (0-100%)
  int nilaiMentah = analogRead(SENSOR_PIN);
  int intensitasCahaya = map(nilaiMentah, 0, 4095, 0, 100);
  
  // Tampilkan ke Serial Monitor
  Serial.print("Cahaya: "); Serial.print(intensitasCahaya); Serial.println("%");

  // Tampilkan ke LCD Baris 1
  lcd.setCursor(0, 0);
  lcd.print("Cahaya: "); lcd.print(intensitasCahaya); lcd.print("%   ");

  // Logika Otomatisasi Saklar Lampu (Relay) & Tampilan LCD Baris 2
  lcd.setCursor(0, 1);
  if (intensitasCahaya < THRESHOLD_CAHAYA) {
    digitalWrite(RELAY_PIN, HIGH); // Relay menyala (Lampu ON)
    lcd.print("Lampu: NYALA    ");
    Blynk.virtualWrite(V2, 1);     // Kirim status Lampu NYALA (angka 1) ke Virtual Pin V2 Blynk
  } else {
    digitalWrite(RELAY_PIN, LOW);  // Relay mati (Lampu OFF)
    lcd.print("Lampu: MATI     ");
    Blynk.virtualWrite(V2, 0);     // Kirim status Lampu MATI (angka 0) ke Virtual Pin V2 Blynk
  }

  // Kirim nilai persentase cahaya ke Virtual Pin V1 di Blynk
  Blynk.virtualWrite(V1, intensitasCahaya);
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  
  lcd.init();
  lcd.backlight();
  lcd.print("Connecting Blynk");

  // Memulai koneksi ke Blynk via Wi-Fi Wokwi
  Blynk.begin(auth, ssid, pass);
  
  lcd.clear();
  lcd.print("Blynk Connected!");
  delay(1500);
  lcd.clear();

  pinMode(SENSOR_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); 

  // Atur timer untuk menjalankan fungsi kirimDataSensor setiap 1 detik (1000 milidetik)
  timer.setInterval(1000L, kirimDataSensor);
}

void loop() {
  Blynk.run();
  timer.run();
}