/*
 * Fire Extinguishing Robot
 * Author: OLipi Mohan Vamsi
 *
 * Description:
 *   Autonomous robot that detects fire using flame sensors and extinguishes it
 *   using a water pump and servo-controlled nozzle. The robot navigates toward
 *   the fire source using sensor array triangulation and activates the pump
 *   when within range.
 *
 * Microcontroller: Arduino Uno (ATmega328P)
 */

#include <Servo.h>

// ── Pin Definitions ─────────────────────────────────────────────────────────
// Flame Sensors (analog)
#define FLAME_SENSOR_LEFT    A0
#define FLAME_SENSOR_CENTER  A1
#define FLAME_SENSOR_RIGHT   A2

// Motor Driver (L298N)
#define MOTOR_LEFT_EN   5    // PWM
#define MOTOR_LEFT_IN1  2
#define MOTOR_LEFT_IN2  3
#define MOTOR_RIGHT_EN  6    // PWM
#define MOTOR_RIGHT_IN1 7
#define MOTOR_RIGHT_IN2 8

// Water Pump & Servo
#define PUMP_PIN        9
#define SERVO_PIN       10

// ── Thresholds & Parameters ──────────────────────────────────────────────────
#define FIRE_THRESHOLD      400   // ADC value below this = fire detected
#define MOTOR_SPEED         180   // 0–255
#define TURN_SPEED          140
#define PUMP_ACTIVATION_MS  3000  // pump ON duration (ms)

Servo nozzleServo;

// ── Setup ────────────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);

  // Motor pins
  pinMode(MOTOR_LEFT_EN,   OUTPUT);
  pinMode(MOTOR_LEFT_IN1,  OUTPUT);
  pinMode(MOTOR_LEFT_IN2,  OUTPUT);
  pinMode(MOTOR_RIGHT_EN,  OUTPUT);
  pinMode(MOTOR_RIGHT_IN1, OUTPUT);
  pinMode(MOTOR_RIGHT_IN2, OUTPUT);

  // Pump
  pinMode(PUMP_PIN, OUTPUT);
  digitalWrite(PUMP_PIN, LOW);

  // Servo
  nozzleServo.attach(SERVO_PIN);
  nozzleServo.write(90);  // center position

  stopMotors();
  Serial.println("Fire Extinguishing Robot Initialized");
}

// ── Main Loop ────────────────────────────────────────────────────────────────
void loop() {
  int leftVal   = analogRead(FLAME_SENSOR_LEFT);
  int centerVal = analogRead(FLAME_SENSOR_CENTER);
  int rightVal  = analogRead(FLAME_SENSOR_RIGHT);

  Serial.print("L:"); Serial.print(leftVal);
  Serial.print(" C:"); Serial.print(centerVal);
  Serial.print(" R:"); Serial.println(rightVal);

  bool fireLeft   = leftVal   < FIRE_THRESHOLD;
  bool fireCenter = centerVal < FIRE_THRESHOLD;
  bool fireRight  = rightVal  < FIRE_THRESHOLD;

  if (!fireLeft && !fireCenter && !fireRight) {
    // No fire — scan/idle
    stopMotors();
  } else if (fireCenter) {
    // Fire straight ahead — move forward and extinguish
    if (centerVal < 200) {
      stopMotors();
      extinguishFire();
    } else {
      moveForward();
    }
  } else if (fireLeft && !fireRight) {
    turnLeft();
  } else if (fireRight && !fireLeft) {
    turnRight();
  } else if (fireLeft && fireRight) {
    // Fire on both sides — go forward
    moveForward();
  }

  delay(100);
}

// ── Motor Control ────────────────────────────────────────────────────────────
void moveForward() {
  analogWrite(MOTOR_LEFT_EN,  MOTOR_SPEED);
  analogWrite(MOTOR_RIGHT_EN, MOTOR_SPEED);
  digitalWrite(MOTOR_LEFT_IN1,  HIGH);
  digitalWrite(MOTOR_LEFT_IN2,  LOW);
  digitalWrite(MOTOR_RIGHT_IN1, HIGH);
  digitalWrite(MOTOR_RIGHT_IN2, LOW);
}

void turnLeft() {
  analogWrite(MOTOR_LEFT_EN,  TURN_SPEED);
  analogWrite(MOTOR_RIGHT_EN, TURN_SPEED);
  digitalWrite(MOTOR_LEFT_IN1,  LOW);
  digitalWrite(MOTOR_LEFT_IN2,  HIGH);
  digitalWrite(MOTOR_RIGHT_IN1, HIGH);
  digitalWrite(MOTOR_RIGHT_IN2, LOW);
}

void turnRight() {
  analogWrite(MOTOR_LEFT_EN,  TURN_SPEED);
  analogWrite(MOTOR_RIGHT_EN, TURN_SPEED);
  digitalWrite(MOTOR_LEFT_IN1,  HIGH);
  digitalWrite(MOTOR_LEFT_IN2,  LOW);
  digitalWrite(MOTOR_RIGHT_IN1, LOW);
  digitalWrite(MOTOR_RIGHT_IN2, HIGH);
}

void stopMotors() {
  analogWrite(MOTOR_LEFT_EN,  0);
  analogWrite(MOTOR_RIGHT_EN, 0);
}

// ── Fire Extinguishing Sequence ──────────────────────────────────────────────
void extinguishFire() {
  Serial.println("FIRE DETECTED — Activating pump and servo sweep");

  // Sweep nozzle left → right while pumping
  digitalWrite(PUMP_PIN, HIGH);
  for (int angle = 60; angle <= 120; angle += 5) {
    nozzleServo.write(angle);
    delay(100);
  }
  for (int angle = 120; angle >= 60; angle -= 5) {
    nozzleServo.write(angle);
    delay(100);
  }

  // Keep pump on for remaining duration
  delay(PUMP_ACTIVATION_MS - 1200);
  digitalWrite(PUMP_PIN, LOW);
  nozzleServo.write(90);  // return to center

  Serial.println("Extinguishing complete");
}
