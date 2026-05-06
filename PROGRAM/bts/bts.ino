// Program Motor Control - Quick Fix Version
// Gunakan pin berbeda jika pin 10 bermasalah

int LPWM = 11;  // Ubah ke pin 11 (coba pin lain)
int RPWM = 9;   // Pin 9 tetap

void setup() {
  Serial.begin(9600);
  pinMode(LPWM, OUTPUT);
  pinMode(RPWM, OUTPUT);
  
  // Inisialisasi dengan PWM 0
  analogWrite(LPWM, 0);
  analogWrite(RPWM, 0);
  
  Serial.println("Motor Ready - Using Pin 11 & 9");
}

void loop() {
  // Maju
  Serial.println("Maju");
  analogWrite(LPWM, 0);     // Pastikan mundur OFF
  delay(100);               // Delay ekstra
  analogWrite(RPWM, 180);   // Maju ON
  delay(2000);
  
  // Stop
  Serial.println("Stop");
  analogWrite(RPWM, 0);
  analogWrite(LPWM, 0);
  delay(1000);
  
  // Mundur
  Serial.println("Mundur");
  analogWrite(RPWM, 0);     // Pastikan maju OFF
  delay(100);               // Delay ekstra
  analogWrite(LPWM, 180);   // Mundur ON
  delay(2000);
  
  // Stop
  Serial.println("Stop");
  analogWrite(RPWM, 0);
  analogWrite(LPWM, 0);
  delay(4000);
}

// Alternatif dengan digitalWrite + delay lebih panjang
void motorBackwardAlternative() {
  digitalWrite(RPWM, LOW);
  delay(200);  // Delay lebih lama
  digitalWrite(LPWM, HIGH);
}