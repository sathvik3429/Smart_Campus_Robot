/* -------------------------------------------------
   Autonomous Robot: Class A → Class B → Start
   Ultrasonic Obstacle Detection < 1 cm
   LED + Buzzer Integration
   ------------------------------------------------- */

// Motor driver pins
#define IN1 2
#define IN2 3
#define ENA 5
#define IN3 4
#define IN4 7
#define ENB 6

// LEDs and Buzzer
#define RED_LED 10
#define GREEN_LED 11
#define BUZZER 13

// Ultrasonic sensor
#define TRIG 8
#define ECHO 9

// Motor speed
#define MOTOR_SPEED 200

// Obstacle threshold
#define STOP_DISTANCE 20 // cm

// Movement times (ms)
#define CLASS_A_TIME 3000
#define CLASS_B_TIME 3000
#define RETURN_TIME 6000

// =====================
// Motor Control
// =====================
void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

// =====================
// Ultrasonic Distance
// =====================
long getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);
  if (duration == 0) return 400; // no echo
  return duration * 0.034 / 2;
}

// =====================
// Setup
// =====================
void setup() {
  Serial.begin(9600);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  stopMotors();
}

// =====================
// Move with Obstacle Check
// =====================
void moveWithObstacleCheck(unsigned long duration, bool forward) {
  unsigned long startTime = millis();
  while (millis() - startTime < duration) {
    long distance = getDistance();
    Serial.print("Distance: ");
    Serial.println(distance);

    if (distance < STOP_DISTANCE) {
      stopMotors();
      digitalWrite(RED_LED, HIGH);
      digitalWrite(GREEN_LED, LOW);
      tone(BUZZER, 1000);
      delay(100); // wait briefly while obstacle present
      continue;   // keep checking until obstacle clears
    }

    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    noTone(BUZZER);

    if (forward) moveForward();
    else moveBackward();

    delay(50);
  }

  stopMotors(); // stop after completing duration
}

// =====================
// Main Loop
// =====================
void loop() {
  Serial.println("➡ Moving to Class A");
  moveWithObstacleCheck(CLASS_A_TIME, true);
  Serial.println("🏫 Arrived at Class A");
  delay(2000);

  Serial.println("➡ Moving to Class B");
  moveWithObstacleCheck(CLASS_B_TIME, true);
  Serial.println("🏫 Arrived at Class B");
  delay(2000);

  Serial.println("↩ Returning to Start");
  moveWithObstacleCheck(RETURN_TIME, false);
  Serial.println("✔ Returned to Start");
  delay(2000);
}
