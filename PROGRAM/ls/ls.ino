// Program pembacaan limit switch untuk Arduino Mega
// Limit Switch 1: Pin 11
// Limit Switch 2: Pin 12

// Definisi pin limit switch
const int LIMIT_SWITCH_1 = 11;
const int LIMIT_SWITCH_2 = 12;

void setup() {
  // Inisialisasi komunikasi serial
  Serial.begin(115200);
  
  // Set pin limit switch sebagai input dengan pull-up
  pinMode(LIMIT_SWITCH_1, INPUT_PULLUP);
  pinMode(LIMIT_SWITCH_2, INPUT_PULLUP);
  
  // Header untuk serial output
  Serial.println("=== LIMIT SWITCH MONITOR ===");
  Serial.println("LS1\tLS2\tStatus");
  Serial.println("------------------------");
}

void loop() {
  // Baca dan tampilkan data mentah kedua limit switch
  int ls1 = digitalRead(LIMIT_SWITCH_1);
  int ls2 = digitalRead(LIMIT_SWITCH_2);
  
  // Format output yang rapi
  Serial.print(ls1);
  Serial.print("\t");
  Serial.println(ls2);
  
  delay(100); // Delay untuk mengurangi spam output
}