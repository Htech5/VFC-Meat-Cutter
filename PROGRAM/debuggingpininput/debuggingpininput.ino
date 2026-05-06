  // === Pin Mapping ===
  #define LS1     11
  #define LS2     12
  #define PB1     22
  #define PB2     24
  #define S1      A2
  #define S2      A0

  #define RELAY1  23
  #define RELAY2  25
  #define RELAY3  27

  String inputString = "";

  void setup() {
    Serial.begin(9600);

    // Input
    pinMode(LS1, INPUT);
    pinMode(LS2, INPUT);
    pinMode(PB1, INPUT);
    pinMode(PB2, INPUT);
    pinMode(S1, INPUT);
    pinMode(S2, INPUT);

    // Output (Relay)
    pinMode(RELAY1, OUTPUT);
    pinMode(RELAY2, OUTPUT);
    pinMode(RELAY3, OUTPUT);

    // Default relay OFF
    digitalWrite(RELAY1, LOW);
    digitalWrite(RELAY2, LOW);
    digitalWrite(RELAY3, LOW);

    Serial.println("=== Debugging Arduino Mega ===");
    Serial.println("Ketik: R1 ON / R1 OFF / R2 ON / R2 OFF / R3 ON / R3 OFF");
    Serial.println("=================================");
  }

  void loop() {
    // --- Normalisasi Push Button ---
    int pb1_status = digitalRead(PB1);        // PB1: normal logic (HIGH saat ditekan)
    int pb2_status = !digitalRead(PB2);       // PB2: inverted logic (LOW saat ditekan, jadi dibalik)

    // --- Monitoring Sensor ---
    Serial.print("LS1: "); Serial.print(!digitalRead(LS1));
    Serial.print(" | LS2: "); Serial.print(!digitalRead(LS2));
    Serial.print(" | PB1: "); Serial.print(pb1_status);
    Serial.print(" | PB2: "); Serial.print(pb2_status);
    Serial.print(" | S1: "); Serial.print(digitalRead(S1));
    Serial.print(" | S2: "); Serial.println(digitalRead(S2));

    delay(500);

    // --- Baca Command Serial ---
    if (Serial.available()) {
      inputString = Serial.readStringUntil('\n');
      inputString.trim(); // hapus spasi/enter

      if (inputString == "R1 ON") {
        digitalWrite(RELAY1, HIGH);
        Serial.println("Relay 1 ON");
      } else if (inputString == "R1 OFF") {
        digitalWrite(RELAY1, LOW);
        Serial.println("Relay 1 OFF");
      } else if (inputString == "R2 ON") {
        digitalWrite(RELAY2, HIGH);
        Serial.println("Relay 2 ON");
      } else if (inputString == "R2 OFF") {
        digitalWrite(RELAY2, LOW);
        Serial.println("Relay 2 OFF");
      } else if (inputString == "R3 ON") {
        digitalWrite(RELAY3, HIGH);
        Serial.println("Relay 3 ON");
      } else if (inputString == "R3 OFF") {
        digitalWrite(RELAY3, LOW);
        Serial.println("Relay 3 OFF");
      } else {
        Serial.println("Command tidak dikenal!");
      }
    }
  }