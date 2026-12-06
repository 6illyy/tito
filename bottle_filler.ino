// Automatic Bottle Filling System Controller
// Components: IR Sensor, 12V DC Conveyor Motor (L298N), Filling Valve/Pump Relay

const int irSensorPin = 2;    // IR sensor digital output
const int relayPin = 3;       // Filling pump/valve relay
const int motorEnablePin = 5; // L298N ENA (PWM speed control)
const int motorIn1 = 6;       // L298N IN1
const int motorIn2 = 7;       // L298N IN2

const int conveyorSpeed = 140;      // PWM speed (0-255)
const unsigned long fillTime = 2500; // Filling duration in milliseconds

void setup() {
  pinMode(irSensorPin, INPUT);
  pinMode(relayPin, OUTPUT);
  pinMode(motorEnablePin, OUTPUT);
  pinMode(motorIn1, OUTPUT);
  pinMode(motorIn2, OUTPUT);

  digitalWrite(relayPin, LOW); // Ensure valve is off initially
  Serial.begin(9600);
  Serial.println("System Initialized: Conveyor Running...");
}

void loop() {
  int bottleDetected = digitalRead(irSensorPin);

  // Most IR obstacle sensors output LOW when an object is detected
  if (bottleDetected == LOW) {
    stopConveyor();
    Serial.println("Bottle detected! Starting filling process...");
    
    delay(300); // Brief settle time
    digitalWrite(relayPin, HIGH); // Start filling
    delay(fillTime);
    digitalWrite(relayPin, LOW);  // Stop filling
    Serial.println("Filling complete. Resuming conveyor...");

    // Move bottle past the sensor before reading again
    runConveyor(conveyorSpeed);
    delay(1000);
  } else {
    runConveyor(conveyorSpeed);
  }
}

void runConveyor(int speedVal) {
  digitalWrite(motorIn1, HIGH);
  digitalWrite(motorIn2, LOW);
  analogWrite(motorEnablePin, speedVal);
}

void stopConveyor() {
  digitalWrite(motorIn1, LOW);
  digitalWrite(motorIn2, LOW);
  analogWrite(motorEnablePin, 0);
}
