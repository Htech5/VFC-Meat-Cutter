#include <AccelStepper.h>

// Pin definitions
#define stepPin 7
#define dirPin 6
#define enaPin 5
#define ls1Pin 11     // Left limit switch
#define ls2Pin 12     // Right limit switch
#define startPin 24   // Start button (GREEN)
#define stopPin 22    // Stop button (RED)
#define greenPin A9   // Green LED
#define yellowPin A8  // Yellow LED (blinking)
#define redPin A10    // Red LED
#define lpwmPin 10    // BTS Left PWM (HIGH = move left)
#define rpwmPin 9     // BTS Right PWM (keep LOW)
#define pwmPin 8      // Motor induksi control pin (ADDED)
#define proxA0Pin A2  // Proximity sensor A0 (untuk deteksi barang masuk)
#define proxA2Pin A0  // Proximity sensor A2 (untuk deteksi barang keluar)

AccelStepper stepper(1, stepPin, dirPin);

// Global variables
bool systemRunning = false;
bool movingRight = true;
bool isStopRequested = false;  // Flag untuk menandai bahwa STOP telah ditekan
bool movingToHome = false;     // Flag untuk menandai sedang bergerak ke home position
bool isInitializing = true;    // Flag untuk inisialisasi ke home position
unsigned long lastBlinkTime = 0;
bool yellowState = false;
const unsigned long blinkInterval = 500;  // 500ms blink interval

// BTS Motor control variables
bool btsShouldRun = false;              // Flag untuk mengontrol apakah BTS boleh jalan
bool btsRunning = false;                // Status apakah BTS sedang jalan
bool waitingForA0 = true;               // Flag menunggu sensor A0 mendeteksi barang (hanya sekali di awal)
bool waitingForA2AfterStepper = false;  // Flag menunggu A2 setelah stepper selesai
bool firstA0Detected = false;           // Flag bahwa A0 sudah pernah terdeteksi (sistem sudah aktif penuh)

// Button state variables
bool lastStartPressed = false;
bool lastStopPressed = false;
unsigned long lastButtonCheck = 0;
const unsigned long buttonDebounce = 100;  // 100ms debounce

// Debug monitoring
unsigned long lastDebugTime = 0;
const unsigned long debugInterval = 2000;  // Print debug info every 2 seconds

// Delay state variables for LS2
bool isDelayingLS2 = false;
unsigned long delayStartTime = 0;
const unsigned long ls2DelayTime = 1000;  // 3 second delay

void setup() {
  Serial.begin(9600);

  // Pin modes
  pinMode(enaPin, OUTPUT);
  pinMode(ls1Pin, INPUT_PULLUP);
  pinMode(ls2Pin, INPUT_PULLUP);
  pinMode(startPin, INPUT_PULLUP);
  pinMode(stopPin, INPUT_PULLUP);
  pinMode(greenPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(redPin, OUTPUT);
  pinMode(lpwmPin, OUTPUT);
  pinMode(rpwmPin, OUTPUT);
  pinMode(pwmPin, OUTPUT);    // Motor induksi pin (ADDED)
  pinMode(proxA0Pin, INPUT);  // Proximity sensor A0
  pinMode(proxA2Pin, INPUT);  // Proximity sensor A2

  // Initialize stepper
  stepper.setMaxSpeed(1500);
  stepper.setAcceleration(800);
  stepper.enableOutputs();

  // Initial state - system stopped but need to initialize to home position
  systemRunning = false;
  isStopRequested = false;
  movingToHome = false;
  isInitializing = true;     // Start with initialization flag
  btsShouldRun = false;
  btsRunning = false;
  waitingForA0 = true;
  waitingForA2AfterStepper = false;
  digitalWrite(greenPin, LOW);   // Green LED off
  digitalWrite(yellowPin, HIGH); // Yellow LED on during initialization
  digitalWrite(redPin, LOW);     // Red LED off during initialization
  digitalWrite(lpwmPin, LOW);    // BTS Left PWM off
  digitalWrite(rpwmPin, LOW);    // BTS Right PWM off
  analogWrite(pwmPin, 0);        // Motor induksi OFF (ADDED)

  Serial.println("=== SYSTEM INITIALIZING - MOVING TO HOME POSITION ===");
  Serial.println("- Yellow LED: ON (Initializing)");
  Serial.println("- Moving stepper to home position (left limit switch)");
  Serial.println("- All motors: OFF during initialization");
  Serial.println("- BTS Motor: STOPPED (both pins LOW)");
  Serial.println("- Motor Induksi: OFF (PWM = 0)");
  
  // Start moving to home position
  moveToHomePosition();
}

void moveToHomePosition() {
  Serial.println("Starting home position initialization...");
  
  // Check if already at home position
  if (digitalRead(ls1Pin) == LOW) {
    Serial.println("Already at home position!");
    finishInitialization();
    return;
  }
  
  // Move left until left limit switch is triggered
  stepper.setSpeed(-800);  // Move left at moderate speed
  Serial.println("Moving left to find home position...");
}

void finishInitialization() {
  isInitializing = false;
  stepper.stop();
  
  // Set final initial state after reaching home
  digitalWrite(redPin, HIGH);    // Red LED on (indicates system stopped but ready)
  digitalWrite(greenPin, LOW);   // Green LED off
  digitalWrite(yellowPin, LOW);  // Yellow LED off
  
  Serial.println("=== HOME POSITION REACHED - SYSTEM READY ===");
  Serial.println("- Red LED: ON (System Stopped but Ready)");
  Serial.println("- Stepper: At Home Position (Left Limit)");
  Serial.println("- All motors: OFF");
  Serial.println("- BTS Motor: STOPPED (both pins LOW)");
  Serial.println("- Motor Induksi: OFF (PWM = 0)");
  Serial.println("Controls:");
  Serial.println("  - GREEN button (pin 24): START system");
  Serial.println("  - RED button (pin 22): STOP system (will move to home first)");
  Serial.println("Sensors:");
  Serial.println("  - A0: Proximity sensor untuk deteksi barang masuk");
  Serial.println("  - A2: Proximity sensor untuk deteksi barang keluar");
  Serial.println("BTS Pin Configuration:");
  Serial.print("  - Left PWM Pin: ");
  Serial.println(lpwmPin);
  Serial.print("  - Right PWM Pin: ");
  Serial.println(rpwmPin);
  Serial.print("  - Motor Induksi Pin: ");
  Serial.println(pwmPin);
  Serial.println("=== SYSTEM READY FOR OPERATION ===");
}

void loop() {
  // Handle initialization phase
  if (isInitializing) {
    // Continue moving left until home position is reached
    if (digitalRead(ls1Pin) == LOW) {
      Serial.println("Home position reached during initialization!");
      finishInitialization();
    } else {
      stepper.runSpeed();  // Continue moving left
    }
    return;  // Skip normal operation during initialization
  }
  
  checkButtons();
  checkProximitySensors();

  // Run system if active
  if (systemRunning) {
    runSystem();
    controlBTSMotor();
    blinkYellowLED();
  }

  // Debug monitoring
  debugMonitoring();
}

void checkButtons() {
  unsigned long currentTime = millis();

  // Only check buttons every buttonDebounce milliseconds
  if (currentTime - lastButtonCheck < buttonDebounce) {
    return;
  }
  lastButtonCheck = currentTime;

  // Read button states
  bool startPressed = (digitalRead(startPin) == LOW);
  bool stopPressed = (digitalRead(stopPin) == HIGH);  // Inverted logic for stop

  // START button logic - detect press (transition from not pressed to pressed)
  if (startPressed && !lastStartPressed && !systemRunning && !isInitializing) {
    Serial.println("START button detected - Starting system...");
    startSystem();
  }

  // STOP button logic - detect press (transition from not pressed to pressed)
  if (stopPressed && !lastStopPressed && systemRunning && !isStopRequested) {
    Serial.println("STOP button detected - Moving to home position...");
    requestStop();
  }

  // Update button states for next iteration
  lastStartPressed = startPressed;
  lastStopPressed = stopPressed;
}

void checkProximitySensors() {
  if (!systemRunning) return;

  // Read proximity sensors (assuming 0 = detected, 1 = not detected)
  bool a0Detected = (digitalRead(proxA0Pin) == LOW);
  bool a2Detected = (digitalRead(proxA2Pin) == LOW);

  // Logic untuk sensor A0 - hanya untuk trigger pertama kali setelah START
  if (waitingForA0 && a0Detected && !firstA0Detected) {
    Serial.println("A0: First detection after START - BTS motor STARTED, system fully active");
    btsShouldRun = true;
    waitingForA0 = false;
    firstA0Detected = true;            // Mark bahwa A0 sudah pernah terdeteksi
    waitingForA2AfterStepper = false;  // Reset flag A2
  }

  // Logic untuk sensor A2 - mendeteksi barang keluar, BTS berhenti
  if (btsShouldRun && a2Detected) {
    Serial.println("A2: Barang terdeteksi - BTS motor berhenti, stepper akan bergerak");
    btsShouldRun = false;
    waitingForA2AfterStepper = true;  // Siap untuk stepper bergerak
  }
}

void controlBTSMotor() {
  // Control BTS motor berdasarkan kondisi
  if (btsShouldRun && !btsRunning && !isStopRequested && !movingToHome) {
    // Start BTS motor
    digitalWrite(lpwmPin, LOW);   // LEFT direction
    digitalWrite(rpwmPin, HIGH);  // RIGHT direction off
    btsRunning = true;
    Serial.println("BTS Motor: STARTED");
  } else if ((!btsShouldRun || isStopRequested || movingToHome) && btsRunning) {
    // Stop BTS motor
    digitalWrite(lpwmPin, LOW);  // Turn off left direction
    digitalWrite(rpwmPin, LOW);  // Turn off right direction
    if (isStopRequested || movingToHome) {
      analogWrite(pwmPin, 0);  // Turn off motor induksi only when stopping system
    }
    btsRunning = false;
    Serial.println("BTS Motor: STOPPED");
  }
}

void startSystem() {
  systemRunning = true;
  movingRight = true;
  isDelayingLS2 = false;             // Reset delay state
  isStopRequested = false;           // Reset stop request
  movingToHome = false;              // Reset home movement flag
  btsShouldRun = false;              // Reset BTS control - hanya jalan kalau A0 detect pertama kali
  btsRunning = false;                // Reset BTS status
  waitingForA0 = true;               // Mulai dengan menunggu sensor A0 (hanya sekali)
  waitingForA2AfterStepper = false;  // Reset A2 waiting flag
  firstA0Detected = false;           // Reset first detection flag

  // Turn on green LED, turn off red LED
  digitalWrite(greenPin, HIGH);
  digitalWrite(redPin, LOW);

  // BTS motor akan dikontrol oleh controlBTSMotor() berdasarkan sensor A0
  digitalWrite(lpwmPin, LOW);  // Start with BTS off
  digitalWrite(rpwmPin, LOW);  // Start with BTS off
  analogWrite(pwmPin, 20);      // Start with motor induksi off

  // Set stepper to move right (will be controlled in runSystem)
  stepper.setSpeed(1000);

  Serial.println("=== SYSTEM STARTED ===");
  Serial.println("- Green LED: ON");
  Serial.println("- Yellow LED: BLINKING");
  Serial.println("- Stepper: Ready (at home position)");
  Serial.println("- BTS Motor: Waiting for FIRST A0 sensor detection");
  Serial.println("- Motor Induksi: Waiting for FIRST A0 sensor detection");
  Serial.println("- Waiting for A0 sensor to detect object for the first time...");
}

void requestStop() {
  isStopRequested = true;
  movingToHome = true;
  isDelayingLS2 = false;  // Cancel any ongoing delay
  btsShouldRun = false;   // Stop BTS motor

  // Cancel current stepper movement and start moving to home (left)
  stepper.stop();
  stepper.setSpeed(-1000);  // Move left to home position

  Serial.println("=== STOP REQUESTED - MOVING TO HOME POSITION ===");
  Serial.println("- Stepper: Moving Left to Home");
  Serial.println("- BTS Motor: Will stop");
  Serial.println("- System will stop when Left Limit Switch is reached");
}

void stopSystem() {
  systemRunning = false;
  isStopRequested = false;
  movingToHome = false;
  isDelayingLS2 = false;             // Reset delay state
  btsShouldRun = false;              // Reset BTS control
  btsRunning = false;                // Reset BTS status
  waitingForA0 = true;               // Reset sensor waiting state
  waitingForA2AfterStepper = false;  // Reset A2 waiting flag
  firstA0Detected = false;           // Reset first A0 detection flag

  // Stop stepper motor
  stepper.stop();

  // Stop BTS motor - SIMPLE STOP
  digitalWrite(lpwmPin, LOW);  // Turn off left direction
  digitalWrite(rpwmPin, LOW);  // Turn off right direction

  // Stop Motor Induksi (ADDED)
  analogWrite(pwmPin, 0);  // Motor induksi OFF

  // Turn off green and yellow LEDs, turn on red LED
  digitalWrite(greenPin, LOW);
  digitalWrite(yellowPin, LOW);
  digitalWrite(redPin, HIGH);

  Serial.println("=== SYSTEM STOPPED AT HOME POSITION ===");
  Serial.println("- Red LED: ON");
  Serial.println("- All motors: OFF");
  Serial.println("- BTS Motor: STOPPED (both pins LOW)");
  Serial.println("- Motor Induksi: OFF (PWM = 0)");  // ADDED
  Serial.println("- Stepper at Home Position (Left Limit)");
  Serial.println("- Ready for next START command");
}

void runSystem() {
  unsigned long currentTime = millis();

  // If stop is requested, move to home position
  if (isStopRequested && movingToHome) {
    stepper.setSpeed(-1000);  // Move left to home

    // Check if left limit switch is reached
    if (digitalRead(ls1Pin) == LOW) {
      Serial.println("Home position reached - System stopping...");
      stopSystem();
      return;
    } else {
      stepper.runSpeed();
      return;  // Don't execute normal operation logic
    }
  }

  // Normal operation - stepper hanya jalan kalau A2 sudah terdeteksi (barang keluar)
  if (waitingForA2AfterStepper && movingRight) {
    // Moving right - stepper bergerak setelah A2 terdeteksi
    stepper.setSpeed(1000);

    // Check if right limit switch is hit
    if (digitalRead(ls2Pin) == LOW && !isDelayingLS2) {
      stepper.stop();
      isDelayingLS2 = true;
      delayStartTime = currentTime;
      Serial.println("Right limit reached - Starting 3 second delay...");
    }

    // Handle the 3-second delay for LS2
    if (isDelayingLS2) {
      if (currentTime - delayStartTime >= ls2DelayTime) {
        // Delay is complete, change direction
        movingRight = false;
        isDelayingLS2 = false;
        Serial.println("3 second delay complete - changing direction to left");

        // Change stepper direction to left
        stepper.setSpeed(-1000);
      }
      // Don't run stepper during delay
    } else {
      stepper.runSpeed();
    }
  } else if (!movingRight && waitingForA2AfterStepper) {
    // Moving left after completing right movement
    stepper.setSpeed(-1000);

    // Check if left limit switch is hit
    if (digitalRead(ls1Pin) == LOW) {
      stepper.stop();
      movingRight = true;                // Reset untuk cycle berikutnya
      waitingForA2AfterStepper = false;  // Reset flag
      // BTS motor otomatis start lagi setelah stepper kembali ke home
      if (firstA0Detected) {  
        btsShouldRun = true;  // BTS langsung jalan lagi tanpa tunggu A0
        Serial.println("Left limit reached - BTS motor STARTED again, waiting for next A2");
      }
      delay(1000);  // Keep original 1 second delay for LS1
    } else {
      stepper.runSpeed();
    }
  }
}

void blinkYellowLED() {
  unsigned long currentTime = millis();

  if (currentTime - lastBlinkTime >= blinkInterval) {
    yellowState = !yellowState;
    digitalWrite(yellowPin, yellowState);
    lastBlinkTime = currentTime;
  }
}

void debugMonitoring() {
  unsigned long currentTime = millis();

  if (currentTime - lastDebugTime >= debugInterval) {
    Serial.println("=== DEBUG STATUS ===");
    Serial.print("Initializing: ");
    Serial.println(isInitializing ? "TRUE" : "FALSE");
    Serial.print("System Running: ");
    Serial.println(systemRunning ? "TRUE" : "FALSE");
    Serial.print("Stop Requested: ");
    Serial.println(isStopRequested ? "TRUE" : "FALSE");
    Serial.print("Moving to Home: ");
    Serial.println(movingToHome ? "TRUE" : "FALSE");
    Serial.print("Moving Right: ");
    Serial.println(movingRight ? "TRUE" : "FALSE");
    Serial.print("BTS Should Run: ");
    Serial.println(btsShouldRun ? "TRUE" : "FALSE");
    Serial.print("BTS Running: ");
    Serial.println(btsRunning ? "TRUE" : "FALSE");
    Serial.print("Waiting for A0: ");
    Serial.println(waitingForA0 ? "TRUE" : "FALSE");
    Serial.print("First A0 Detected: ");
    Serial.println(firstA0Detected ? "TRUE" : "FALSE");
    Serial.print("Waiting for A2 after Stepper: ");
    Serial.println(waitingForA2AfterStepper ? "TRUE" : "FALSE");
    Serial.print("LS2 Delaying: ");
    Serial.println(isDelayingLS2 ? "TRUE" : "FALSE");
    if (isDelayingLS2) {
      unsigned long elapsed = currentTime - delayStartTime;
      Serial.print("Delay remaining: ");
      Serial.print((ls2DelayTime - elapsed) / 1000.0);
      Serial.println(" seconds");
    }
    Serial.print("Proximity A0: ");
    Serial.println(digitalRead(proxA0Pin) == LOW ? "DETECTED" : "CLEAR");
    Serial.print("Proximity A2: ");
    Serial.println(digitalRead(proxA2Pin) == LOW ? "DETECTED" : "CLEAR");
    Serial.print("START button (pin 24): ");
    Serial.println(digitalRead(startPin) == LOW ? "PRESSED" : "RELEASED");
    Serial.print("STOP button (pin 22): ");
    Serial.println(digitalRead(stopPin) == HIGH ? "PRESSED" : "RELEASED");
    Serial.print("Left Limit (pin 12): ");
    Serial.println(digitalRead(ls1Pin) == LOW ? "TRIGGERED" : "OK");
    Serial.print("Right Limit (pin 11): ");
    Serial.println(digitalRead(ls2Pin) == LOW ? "TRIGGERED" : "OK");
    Serial.print("LPWM Pin 10: ");
    Serial.println(digitalRead(lpwmPin) ? "HIGH" : "LOW");
    Serial.print("RPWM Pin 9: ");
    Serial.println(digitalRead(rpwmPin) ? "HIGH" : "LOW");
    Serial.print("Motor Induksi Pin 8: ");
    Serial.println(btsRunning ? "PWM=5" : "PWM=0");
    Serial.println("==================");
    lastDebugTime = currentTime;
  }
}