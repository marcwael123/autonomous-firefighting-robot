#include <LiquidCrystal.h>
#include <Servo.h>

// ==========================================
// --- PIN DEFINITIONS ---
// ==========================================

// 1. LCD Screen
const int rs = 53, en = 51, d4 = 49, d5 = 47, d6 = 45, d7 = 43;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// 2. Motor Pins (L298N)
const int enA = 10;
const int in1 = 9;
const int in2 = 8;
const int in3 = 7;
const int in4 = 6;
const int enB = 5;

// 3. Ultrasonic 3-Sensor Array
const int trigFront = 11; const int echoFront = 12;
const int trigLeft = 22;  const int echoLeft = 23;
const int trigRight = 24; const int echoRight = 25;

// 4. Flame Sensors (Analog)
const int farLeftPin = A4;
const int leftPin = A3;
const int centerPin = A2;
const int rightPin = A1;
const int farRightPin = A0;

// 5. Extinguisher Turret & Pump Relay
const int panServoPin = 2;  // Left/Right aim
const int tiltServoPin = 3; // Up/Down aim
const int pumpRelayPin = 4; // Relay IN
Servo panServo;
Servo tiltServo;

// 6. Alarm System (LEDs & Buzzer)
const int redLED = 46;
const int blueLED = 48;
const int buzzerPin = 52;

// ==========================================
// --- TUNING VARIABLES ---
// ==========================================
const int safeDistance = 35;   // Stop if wall is closer than 35cm
const int driveSpeed = 130;    // Maze driving speed
const int turnSpeed = 180;     // Maze turning speed
const int fireThreshold = 300; // Value ABOVE this means FIRE DETECTED

// Turret Angles
const int centerAngle = 90;
const int lookLeftAngle = 135;
const int lookFarLeftAngle = 170;
const int lookRightAngle = 45;
const int lookFarRightAngle = 10;

void setup() {
  Serial.begin(9600);

  // Setup LCD
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Robot scanning                    ");

  // Setup Alarm Pins
  pinMode(redLED, OUTPUT);
  pinMode(blueLED, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  // Setup Motors
  pinMode(enA, OUTPUT); pinMode(enB, OUTPUT);
  pinMode(in1, OUTPUT); pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT); pinMode(in4, OUTPUT);

  // Setup Ultrasonic Sensors
  pinMode(trigFront, OUTPUT); pinMode(echoFront, INPUT);
  pinMode(trigLeft, OUTPUT);  pinMode(echoLeft, INPUT);
  pinMode(trigRight, OUTPUT); pinMode(echoRight, INPUT);

  // Setup Pump Relay
  // The output can briefly be LOW before the following HIGH write.
  pinMode(pumpRelayPin, OUTPUT);
  digitalWrite(pumpRelayPin, HIGH); // HIGH keeps Active-LOW Relay OFF on startup!

  // Setup Turret Servos
  panServo.attach(panServoPin);
  tiltServo.attach(tiltServoPin);

  // Initialize turret positions
  panServo.write(centerAngle);
  tiltServo.write(90);

  Serial.println("System Online: Priority 1 [FIRE], Priority 2 [3-SENSOR MAZE]");
  delay(3000); // 3-second pause to put the car down
}

void loop() {
  // Update LCD Screen for Normal Driving
  lcd.setCursor(0, 0);
  lcd.print("Robot scanning                     ");


  // ==========================================
  // PRIORITY 1: CHECK FOR FIRE (REVERSED MATH)
  // ==========================================
  int fl = analogRead(farLeftPin);
  int l = analogRead(leftPin);
  int c = analogRead(centerPin);
  int r = analogRead(rightPin);
  int fr = analogRead(farRightPin);

  // Tied maxima select the first match, starting at far left.
  // Find the strongest fire signal (Now looking for the HIGHEST number!)
  int maxVal = max(fl, max(l, max(c, max(r, fr))));

  // Trigger if the number goes ABOVE the threshold
  if (maxVal > fireThreshold) {

    // --- FIRE DETECTED! OVERRIDE MAZE LOGIC ---
    stopCar();

    // Update LCD Screen for Fire
    lcd.setCursor(0, 0);
    lcd.print("ll2saf on fire  ");
    lcd.setCursor(0, 1);
    lcd.print("Extinguishing!  ");
    Serial.println("EMERGENCY: Fire Detected! Engaging Turret...");

    // --- ALARM SEQUENCE ---
    // Flashes lights and sounds siren 3 times before shooting water
    for(int i = 0; i < 3; i++) {
      digitalWrite(redLED, HIGH);
      digitalWrite(blueLED, LOW);
      tone(buzzerPin, 900);
      delay(200);

      digitalWrite(redLED, LOW);
      digitalWrite(blueLED, HIGH);
      tone(buzzerPin, 600);
      delay(200);
    }

    // Aim the Pan Servo based on which sensor saw the fire
    if (maxVal == fl) { panServo.write(lookFarLeftAngle); }
    else if (maxVal == l) { panServo.write(lookLeftAngle); }
    else if (maxVal == c) { panServo.write(centerAngle); }
    else if (maxVal == r) { panServo.write(lookRightAngle); }
    else if (maxVal == fr) { panServo.write(lookFarRightAngle); }

    delay(500); // Give turret half a second to aim

    // Active LOW for 18 x 50 ms of sweep delays. No independent cutoff.
    digitalWrite(pumpRelayPin, LOW);
    Serial.println("Relay CLICK! Pumping Water!");

    // Keep siren tone running steady while spraying
    tone(buzzerPin, 900);
    digitalWrite(redLED, HIGH);
    digitalWrite(blueLED, HIGH);

    // Sweep the Tilt Servo up and down to spread water over the flame
    for (int angle = 70; angle <= 110; angle += 5) {
      tiltServo.write(angle);
      delay(50);
    }
    for (int angle = 110; angle >= 70; angle -= 5) {
      tiltServo.write(angle);
      delay(50);
    }

    // Stop the Water! (Relay OFF)
    digitalWrite(pumpRelayPin, HIGH);
    Serial.println("Relay CLICK! Water Stopped.");

    // Turn Off Alarm
    noTone(buzzerPin);
    digitalWrite(redLED, LOW);
    digitalWrite(blueLED, LOW);

    // The turret stays frozen pointing at the fire.
    delay(1000); // Wait a second to see if fire is actually out

    return; // Restart loop immediately to check if fire is still there!
  }

  // ==========================================
  // PRIORITY 2: 3-SENSOR MAZE NAVIGATION
  // ==========================================
  // The current sample is at or below threshold. This does not prove extinction.

  // Now it is safe to reset the turret to face forward for driving.
  panServo.write(centerAngle);
  tiltServo.write(90);

  int frontDist = getDistance(trigFront, echoFront);
  int leftDist = getDistance(trigLeft, echoLeft);
  int rightDist = getDistance(trigRight, echoRight);

  // Check if there is a wall in front
  if (frontDist > 0 && frontDist <= safeDistance) {

    // Wall detected! Stop immediately.
    stopCar();
    delay(100);

    // Back up slightly to prevent scraping the nose
    moveBackward();
    delay(200);
    stopCar();
    delay(100);

    // Instant Decision: Turn toward the clearest path
    if (rightDist >= leftDist) {
      turnRight();
      delay(400); // Open-loop turn, actual angle depends on the chassis
      stopCar();
    } else {
      turnLeft();
      delay(400); // Open-loop turn, actual angle depends on the chassis
      stopCar();
    }
    delay(200);

  } else {
    // Front is clear, keep driving!
    moveForward();
  }

  delay(50); // Tiny delay to prevent ultrasonic soundwave overlap
}

// ==========================================
// --- SENSOR HELPER FUNCTION ---
// ==========================================

int getDistance(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long duration = pulseIn(echo, HIGH, 30000); // 30ms timeout
  if (duration == 0) return 999; // Timeout is treated as clear space by navigation.
  return duration * 0.034 / 2;
}

// ==========================================
// --- MOTOR MOVEMENT FUNCTIONS ---
// ==========================================

void moveForward() {
  analogWrite(enA, driveSpeed); analogWrite(enB, driveSpeed);
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
}

void moveBackward() {
  analogWrite(enA, driveSpeed); analogWrite(enB, driveSpeed);
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW); digitalWrite(in4, HIGH);
}

void turnLeft() {
  analogWrite(enA, turnSpeed); analogWrite(enB, turnSpeed);
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
}

void turnRight() {
  analogWrite(enA, turnSpeed); analogWrite(enB, turnSpeed);
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, HIGH);
}

void stopCar() {
  // Both direction inputs go LOW on each bridge. Enable PWM remains set.
  digitalWrite(in1, LOW); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, LOW);
}
