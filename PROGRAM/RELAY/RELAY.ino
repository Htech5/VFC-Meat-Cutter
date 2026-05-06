// Simple Relay Control Program
// Using pins from previous program

// Pin definitions from previous program
#define greenPin 25    // Green LED (relay 1)
#define yellowPin 23   // Yellow LED (relay 2)
#define redPin 27      // Red LED (relay 3)

void setup() {
  Serial.begin(9600);
  
  // Initialize all relay pins as OUTPUT
  pinMode(greenPin, OUTPUT);  // Relay 1
  pinMode(yellowPin, OUTPUT); // Relay 2
  pinMode(redPin, OUTPUT);    // Relay 3
  
  // Initial state - all relays OFF
  digitalWrite(greenPin, LOW);
  digitalWrite(yellowPin, LOW);
  digitalWrite(redPin, LOW);
  
  Serial.println("=== SIMPLE RELAY CONTROL ===");
  Serial.println("Pin 25 (greenPin): Relay 1 - Green LED");
  Serial.println("Pin 23 (yellowPin): Relay 2 - Yellow LED");
  Serial.println("Pin 27 (redPin): Relay 3 - Red LED");
  Serial.println("All relays initialized to OFF");
  Serial.println("===============================");
}

void loop() {
  // Test sequence - turn ON each relay for 2 seconds, then OFF
  
  Serial.println("Testing Relay 1 (Pin 25 - Green LED)");
  digitalWrite(yellowPin, HIGH);
  delay(2000);
  digitalWrite(yellowPin, LOW);
  delay(1000);
  
  Serial.println("Testing Relay 2 (Pin 23 - Yellow LED)");
  digitalWrite(greenPin, HIGH);
  delay(2000);
  digitalWrite(greenPin, LOW);
  delay(1000);
  
  Serial.println("Testing Relay 3 (Pin 27 - Red LED)");
  digitalWrite(redPin, HIGH);
  delay(2000);
  digitalWrite(redPin, LOW);
  delay(1000);
  
  Serial.println("All relays tested. Repeating cycle...");
  Serial.println("===============================");
  delay(2000);
}