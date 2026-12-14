// SMART PARKING SYSTEM // PROJEK AKHIR EMBEDDED SYSTEM // Wiratirta Tuhu Alirkahuripan (245150300111017)
#include <Wire.h>                                       // Rafael Prima Sirait          (245150300111018)
#include <LiquidCrystal_I2C.h>                          // M. Musawwirul Husna          (245150300111021)
#include <Servo.h>                                      // Dillon Imtitsal Pratama      (245150300111026)
#include <avr/wdt.h>                                    // I Gede Tio Pradipta Jasapada (245150307111028)

// Inisialisasi LCD I2C
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Inisialisasi 2 buah objek Servo
Servo servo1;
Servo servo2;

// Definisi PIN Ultrasonik masuk
const int trigPin1 = 2;
const int echoPin1 = 3;

// Definisi PIN Ultrasonik keluar
const int trigPin2 = 4;
const int echoPin2 = 5;

// Definisi PIN Servo
const int servoPin1 = 6; // palang keluar
const int servoPin2 = 7; // palang masuk

// Definisi PIN InfraRed
const int pinSensorA1 = 8;
const int pinSensorA2 = 9;
// const int pinSensorA3 = 10;
// const int pinSensorB1 = 11;
// const int pinSensorB2 = 12;
// const int pinSensorB3 = 13;
bool slotFull = false;

// Variabel penampung jarak
int jarak1, jarak2;

// Variabel LCD                     // Jika konstruksi selesai
char panel1[] = "slot- A1 A2     "; // "slot- A1 A2 A3"
char panel2[] = "open-           "; // "open- B1 B2 B3"

// Fungsi untuk membaca jarak dari sensor ultrasonik
int bacaJarak(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  
  long durasi = pulseIn(echo, HIGH, 30000); // Timeout 30ms agar program tidak hang jika sensor lepas
  if (durasi == 0) return 999;              // Jika tidak ada pantulan, anggap jarak jauh
  return durasi * 0.0343 / 2;
}

void bacaSlot() {
  int nilaiSensorA1 = digitalRead(pinSensorA1);
  if (nilaiSensorA1 == LOW) {
    panel1[6] = ' '; panel1[7] = ' ';
  } else {
    panel1[6] = 'A'; panel1[7] = '1';
  }
  int nilaiSensorA2 = digitalRead(pinSensorA2);
  if (nilaiSensorA2 == LOW) {
    panel1[9] = ' '; panel1[10] = ' ';
  } else {
    panel1[9] = 'A'; panel1[10] = '2';
  }
  // nilaiSensorA3 = digitalRead(pinSensorA3);
  // if (nilaiSensorA3 == LOW) {
  //   panel1[12] = ' '; panel1[13] = ' ';
  // } else {
  //   panel1[12] = 'A'; panel1[13] = '3';
  // }
  // nilaiSensorB1 = digitalRead(pinSensorB1);
  // if (nilaiSensorB1 == LOW) {
  //   panel2[6] = ' '; panel2[7] = ' ';
  // } else {
  //   panel2[6] = 'B'; panel2[7] = '1';
  // }
  // nilaiSensorB2 = digitalRead(pinSensorB2);
  // if (nilaiSensorB2 == LOW) {
  //   panel2[9] = ' '; panel2[10] = ' ';
  // } else {
  //   panel2[9] = 'B'; panel2[10] = '2';
  // }
  // nilaiSensorB3 = digitalRead(pinSensorB3);
  // if (nilaiSensorB3 == LOW) {
  //   panel2[12] = ' '; panel2[13] = ' ';
  // } else {
  //   panel2[12] = 'B'; panel2[13] = '3';
  // }

  if (nilaiSensorA1 == HIGH || nilaiSensorA2 == HIGH /*|| nilaiSensorA3...*/)
    slotFull = false;
  else 
    slotFull = true;
}

void setup() {
  wdt_disable();

  // Mengaktifkan Serial Monitor dengan Baud Rate 9600
  Serial.begin(9600);

  // Setup PIN
  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
  pinMode(pinSensorA1, INPUT);
  pinMode(pinSensorA2, INPUT);
  // pinMode(pinSensorA3, INPUT);
  // pinMode(pinSensorB1, INPUT);
  // pinMode(pinSensorB2, INPUT);
  // pinMode(pinSensorB3, INPUT);

  // Setup Servo dan set ke posisi awal (0 derajat)
  servo1.attach(servoPin1);
  servo2.attach(servoPin2);
  servo1.write(0);
  servo2.write(0);
  
  // Setup LCD
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Sistem Starting");
  delay(2000);

  wdt_enable(WDTO_8S);
}

void loop() {
  // Ambil data dari semua sensor
  jarak1 = bacaJarak(trigPin1, echoPin1);
  delay(20); // Jeda agar sinyal ultrasonik tidak saling mengganggu
  jarak2 = bacaJarak(trigPin2, echoPin2);
  
  // Menampilkan data jarak ke Serial Monitor
  Serial.print("Jarak 1 (Masuk): ");
  Serial.print(jarak1);
  Serial.print(" cm | Jarak 2 (Keluar): ");
  Serial.print(jarak2);
  Serial.println(" cm");
  
  // LOGIKA UNTUK PALANG MASUK
  if (jarak1 <= 2) {
    if (slotFull == false) {
      servo2.write(90); // Bergerak ke 90 derajat jika masih ada slot
      delay(200); 
      lcd.init();
    } 
  } else {
    servo2.write(0);  // Kembali ke posisi awal
  }
  
  // LOGIKA UNTUK PALANG KELUAR
  if (jarak2 <= 2) {
    servo1.write(90); // Bergerak ke 90 derajat
    delay(200); 
    lcd.init();
  } else {
    servo1.write(0);  // Kembali ke posisi awal
  }

  bacaSlot();
  lcd.setCursor(0, 0);
  if (slotFull) {
    lcd.print("======SLOT======");
    lcd.setCursor(0, 1);
    lcd.print("=====PENUH!=====");
  } else {
    lcd.print(panel1);
    lcd.setCursor(0, 1);
    lcd.print(panel2);
  }

  wdt_reset();
  delay(1000); // Jeda pengulangan utama
}