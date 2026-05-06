#include <AccelStepper.h>

// Tombol
#define button1 24       // PB ON (LOW = ditekan)
#define button2 22       // PB OFF (LOW = ditekan)

// Lampu indikator
#define Lamp1 23         // Kuning
#define Lamp2 25         // Hijau
#define Lamp3 27         // Merah

// Sensor
#define sensor1 2        // Proximity Konveyor
#define sensor2 3        // Proximity Pemotong

// Motor induksi & konveyor
#define pwmPin 8
#define RPWM 10
#define LPWM 9

// Stepper
#define dirPin 5
#define stepPin 6
#define enaPin 4

//Limit
#define limitKiriPin 12
#define limitKananPin 11

AccelStepper stepper(1, stepPin, dirPin);

// Variabel
bool modeON = false;
int tahap = 0;
// unsigned long waktuJeda = 0;
// const unsigned long durasiJeda1 = 600;
// const unsigned long durasiJeda2 = 200;
// const int jumlahStep = -135;

int speed = 1900;         // Delay antar langkah (microsecond)
bool arahKanan = true;   // Status arah gerak
bool lastKiri = HIGH;
bool lastKanan = HIGH;

void setup() {
  Serial.begin(9600);

  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);
  
  pinMode(sensor1, INPUT_PULLUP);
  pinMode(sensor2, INPUT_PULLUP);

  pinMode(Lamp1, OUTPUT);
  pinMode(Lamp2, OUTPUT);
  pinMode(Lamp3, OUTPUT);

  pinMode(pwmPin, OUTPUT);
  pinMode(RPWM, OUTPUT);
  pinMode(LPWM, OUTPUT);

  pinMode(enaPin, OUTPUT);
  pinMode(stepPin, OUTPUT);
  pinMode(dirPin, OUTPUT);

  pinMode(limitKiriPin, INPUT_PULLUP);
  pinMode(limitKananPin, INPUT_PULLUP);

  digitalWrite(enaPin, LOW);       // Aktifkan driver
  digitalWrite(dirPin, HIGH);      // Arah awal ke kanan

  stepper.setMaxSpeed(4000);
  stepper.setAcceleration(4000);
  stepper.setSpeed(4000);
  stepper.setEnablePin(enaPin);
  stepper.setPinsInverted(false, false, true);
  stepper.setCurrentPosition(0);
  stepper.disableOutputs();
  
  Serial.println("Setup selesai.");
}

void loop() {
  bacaTombol();
  if (modeON) {
    digitalWrite(Lamp1, HIGH);  // Kuning
    digitalWrite(Lamp2, HIGH);  // Hijau
    digitalWrite(Lamp3, LOW);   // Merah
    modeAktif();
  } else {
    digitalWrite(Lamp1, LOW);
    digitalWrite(Lamp2, LOW);
    digitalWrite(Lamp3, HIGH);
    digitalWrite(enaPin, LOW);
    modeMati();
  }
  stepper.run(); 
//  tampilkanStatus();
//  tampilkanAnonymous();
}

void bacaTombol() {
  static bool lastStateON = HIGH;
  static bool lastStateOFF = HIGH;

  bool stateON = digitalRead(button1);
  bool stateOFF = digitalRead(button2);

  if (lastStateON == LOW && stateON == HIGH) {
    modeON = true;
    Serial.println("MODE ON AKTIF");
    delay(300);
  }

  if (lastStateOFF == HIGH && stateOFF == LOW) {
    modeON = false;
    Serial.println("MODE OFF AKTIF");
    delay(300);
  }

  lastStateON = stateON;
  lastStateOFF = stateOFF;
}

void modeAktif() {
  analogWrite(pwmPin, 5);      // Motor induksi ON
  stepper.enableOutputs();

  if (digitalRead(sensor1) == LOW) {
    analogWrite(RPWM, 50);      // Konveyor ON
    analogWrite(LPWM, 0);
  } else {
    analogWrite(RPWM, 0);       // Konveyor OFF
    analogWrite(LPWM, 0);
  }

  if (digitalRead(sensor2) == LOW) {
    prosesPotong();
  } else {
    tahap = 0;
    stepper.moveTo(0);
  }
}

void modeMati() {
  analogWrite(pwmPin, 0);       // Motor induksi mati
  analogWrite(RPWM, 0);         // Konveyor mati
  analogWrite(LPWM, 0);
  
  if (stepper.currentPosition() != 0) {
  stepper.moveTo(0);
  stepper.runToPosition();  // Ini langsung gerak dan nahan posisi
}
}
 
void prosesPotong() {
  digitalWrite(stepPin, HIGH);
  delayMicroseconds(speed);
  digitalWrite(stepPin, LOW);
  delayMicroseconds(speed);

  // Baca limit
  bool kiriNow = digitalRead(limitKiriPin);
  bool kananNow = digitalRead(limitKananPin);

  // Jika limit kanan baru disentuh → balik ke kiri
  if (lastKanan == HIGH && kananNow == LOW) {
    arahKanan = false;
    digitalWrite(dirPin, LOW);
    Serial.println("LIMIT KANAN TERSENTUH → BALIK KIRI");
    //delay(200); // debounce
  }

  // Jika limit kiri baru disentuh → balik ke kanan
  if (lastKiri == HIGH && kiriNow == LOW) {
    arahKanan = true;
    digitalWrite(dirPin, HIGH);
    Serial.println("LIMIT KIRI TERSENTUH → BALIK KANAN");
    //delay(200); // debounce
  }

  // Simpan status sebelumnya
  lastKiri = kiriNow;
  lastKanan = kananNow;
}

void tampilkanStatus() {
  static unsigned long waktuTerakhir = 0;
  unsigned long intervalTampil = 10000;

  if (millis() - waktuTerakhir >= intervalTampil) {
    waktuTerakhir = millis();

    Serial.println(F("+--------------------------------------------------------------+"));
    Serial.println(F("|                   CYBER STATUS MONITOR                       |"));
    Serial.println(F("|                    Powered by : NOPUNK                       |"));
    Serial.println(F("+--------------------------------------------------------------+"));

    char buffer[80];

    sprintf(buffer, "| MODE               : %-10s                              |", modeON ? "ACTIVE" : "STANDBY");
    Serial.println(buffer);

    sprintf(buffer, "| KONVEYOR SENSOR    : %-10s                              |", digitalRead(sensor1) == HIGH ? "DETECTED" : "CLEAR");
    Serial.println(buffer);

    sprintf(buffer, "| PEMOTONG SENSOR    : %-10s                              |", digitalRead(sensor2) == HIGH ? "DETECTED" : "CLEAR");
    Serial.println(buffer);

    sprintf(buffer, "| LAMPU KUNING       : %-10s                              |", digitalRead(Lamp1) == HIGH ? "ON" : "OFF");
    Serial.println(buffer);

    sprintf(buffer, "| LAMPU HIJAU        : %-10s                              |", digitalRead(Lamp2) == HIGH ? "ON" : "OFF");
    Serial.println(buffer);

    sprintf(buffer, "| LAMPU MERAH        : %-10s                              |", digitalRead(Lamp3) == HIGH ? "ON" : "OFF");
    Serial.println(buffer);

    sprintf(buffer, "| STEPPER POSITION   : %-10ld                              |", stepper.currentPosition());
    Serial.println(buffer);

    sprintf(buffer, "| MOTOR INDUKSI      : %-10s                              |", modeON ? "ON" : "OFF");
    Serial.println(buffer);

    sprintf(buffer, "| KONVEYOR STATUS    : %-10s                              |", digitalRead(sensor1) == HIGH ? "RUNNING" : "STOPPED");
    Serial.println(buffer);

    Serial.println(F("+--------------------------------------------------------------+"));
    Serial.println(F("|    SYSTEM STABLE — EXECUTE WITH CONFIDENCE. TRUST NOPUNK.   |"));
    Serial.println(F("+--------------------------------------------------------------+\n"));
  }
}

void tampilkanAnonymous() {

  static unsigned long waktuTerakhir = 0;
  unsigned long intervalTampil = 9999;

  if (millis() - waktuTerakhir >= intervalTampil) {
  waktuTerakhir = millis();
    
  Serial.println(F("┌─────────────────────────────────────┐"));
  Serial.println(F("│     CONVEYOR CUTTING MACHINE        │"));
  Serial.println(F("│         STATUS: OPERATIONAL         │"));
  Serial.println(F("│                                     │"));
  Serial.println(F("│   ████████████████████████████      │"));
  Serial.println(F("│   ██                        ██      │"));
  Serial.println(F("│   ██  AUTOMATED SYSTEM      ██      │"));
  Serial.println(F("│   ██       READY            ██      │"));
  Serial.println(F("│   ██                        ██      │"));
  Serial.println(F("│   ████████████████████████████      │"));
  Serial.println(F("│                                     │"));
  Serial.println(F("└─────────────────────────────────────┘"));
  Serial.println();
  }
}