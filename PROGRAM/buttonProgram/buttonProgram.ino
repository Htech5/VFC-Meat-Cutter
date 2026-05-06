// Program sederhana untuk membaca button pada pin 22 dan 24
// Hanya membaca digitalRead tanpa debouncing

// Definisi pin button
const int BUTTON_PIN_1 = 22;
const int BUTTON_PIN_2 = 24;

void setup() {
  // Inisialisasi komunikasi serial
  Serial.begin(115200);
  Serial.println("Program Baca Button Sederhana");

  // Set pin button sebagai input
  pinMode(BUTTON_PIN_1, INPUT_PULLUP);
  pinMode(BUTTON_PIN_2, INPUT_PULLUP);

  Serial.println("Setup selesai - Reading button values...");
  Serial.println("========================================");
}

void loop() {
  // Baca langsung nilai digital pin
  int button1 = digitalRead(BUTTON_PIN_1);
  int button2 = digitalRead(BUTTON_PIN_2);

  // Tampilkan hasil pembacaan
  Serial.print("Button 1 (Pin 22): ");
  Serial.print(button1 ? "HIGH" : "LOW");
  Serial.print(" | Button 2 (Pin 24): ");
  Serial.println(button2 ? "HIGH" : "LOW");

  delay(500);  // Delay 500ms untuk readability
}