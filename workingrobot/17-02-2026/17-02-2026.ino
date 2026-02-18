/* -------------------------------------------------
   Autonomous Robot: A → B → C → Start (Right Turns)
   Ultrasonic Obstacle Detection < 20 cm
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

#define MOTOR_SPEED 200
#define STOP_DISTANCE 25 // cm

// Movement times (ms)
#define CLASS_A_TIME 3000
#define CLASS_B_TIME 3000
#define CLASS_C_TIME 3000
#define TURN_TIME 1500     // time to rotate right

// ===================== MOTOR CONTROL =====================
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

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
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

// ===================== ULTRASONIC =====================
long getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);
  if (duration == 0) return 400;
  return duration * 0.034 / 2;
}

// ===================== SETUP =====================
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

// ===================== MOVE WITH CHECK =====================
void moveWithObstacleCheck(unsigned long duration) {
  unsigned long startTime = millis();

  while (millis() - startTime < duration) {

    long distance = getDistance();
    Serial.print("Distance: ");
    Serial.println(distance);

    if (distance < STOP_DISTANCE) {
      stopMotors();
      digitalWrite(RED_LED, HIGH);
      digitalWrite(GREEN_LED, LOW);
      digitalWrite(BUZZER, HIGH);   // stable buzzer
      delay(100);
      continue;
    }

    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BUZZER, LOW);

    moveForward();
    delay(40);
  }

  stopMotors();
}

// ===================== TURN RIGHT FUNCTION =====================
void turnRightWithCheck() {

  unsigned long startTime = millis();
  while (millis() - startTime < TURN_TIME) {

    long distance = getDistance();

    if (distance < STOP_DISTANCE) {
      stopMotors();
      digitalWrite(RED_LED, HIGH);
      digitalWrite(GREEN_LED, LOW);
      digitalWrite(BUZZER, HIGH);
      delay(100);
      continue;
    }

    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BUZZER, LOW);

    turnRight();
  }

  stopMotors();
}

// ===================== MAIN LOOP =====================
void loop() {

  Serial.println("➡ Moving to Class A");
  moveWithObstacleCheck(CLASS_A_TIME);
  delay(2000);

  Serial.println("↪ Turning Right");
  turnRightWithCheck();
  delay(1000);

  Serial.println("➡ Moving to Class B");
  moveWithObstacleCheck(CLASS_B_TIME);
  delay(2000);

  Serial.println("↪ Turning Right");
  turnRightWithCheck();
  delay(1000);

  Serial.println("➡ Moving to Class C");
  moveWithObstacleCheck(CLASS_C_TIME);
  delay(2000);

  Serial.println("↪ Turning Right");
  turnRightWithCheck();
  delay(1000);

  Serial.println("➡ Returning to Start");
  moveWithObstacleCheck(CLASS_A_TIME);
  delay(3000);
}
