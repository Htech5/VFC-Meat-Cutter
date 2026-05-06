// Program Sensor Sederhana untuk Arduino Mega
// Sensor 1 aktif = Hijau, Sensor 2 aktif = Merah, Tidak ada = Kuning

#define sensor1 2        // Sensor 1
#define sensor2 3        // Sensor 2
#define kuning 23        // Lampu Kuning
#define hijau 25         // Lampu Hijau
#define merah 27         // Lampu Merah

void setup() {
  Serial.begin(9600);
  pinMode(sensor1, INPUT_PULLUP);
  pinMode(sensor2, INPUT_PULLUP);
  pinMode(kuning, OUTPUT);
  pinMode(hijau, OUTPUT);
  pinMode(merah, OUTPUT);
}

void loop() {
  // Baca status kedua sensor
  int statusSensor1 = digitalRead(sensor1);
  int statusSensor2 = digitalRead(sensor2);
  
  // Print status kedua sensor secara terpisah
  Serial.print("Sensor1: ");
  Serial.print(statusSensor1);
  Serial.print(" | Sensor2: ");
  Serial.print(statusSensor2);
  Serial.print(" => ");
  
  // Logika kontrol LED berdasarkan prioritas
  if (statusSensor2 == 0) {
    // Sensor 2 aktif - Merah menyala
    digitalWrite(kuning, LOW);
    digitalWrite(hijau, LOW);
    digitalWrite(merah, HIGH);
    Serial.println("LED MERAH menyala");
  }
  else if (statusSensor1 == 0) {
    // Sensor 1 aktif - Hijau menyala
    digitalWrite(kuning, LOW);
    digitalWrite(hijau, HIGH);
    digitalWrite(merah, LOW);
    Serial.println("LED HIJAU menyala");
  }
  else {
    // Tidak ada sensor aktif - Kuning menyala
    digitalWrite(kuning, HIGH);
    digitalWrite(hijau, LOW);
    digitalWrite(merah, LOW);
    Serial.println("LED KUNING menyala");
  }
  
  delay(500);
}