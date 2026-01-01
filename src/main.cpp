#include <Arduino.h>

// ==================== Motor Pins ====================
#define MOTOR_RIGHT_IN1 27
#define MOTOR_RIGHT_IN2 26
#define MOTOR_LEFT_IN3  25
#define MOTOR_LEFT_IN4  33
#define MOTOR_RIGHT_ENA 14
#define MOTOR_LEFT_ENB  32

// ==================== Ultrasonic Pins ====================
#define TRIG_PIN 4
#define ECHO_PIN 5

// ==================== Settings ====================
#define OBSTACLE_DISTANCE 45    // Detect real obstacles up to 45 cm
#define MOTOR_SPEED       100   // Adjust as needed
#define TURN_DURATION     500   // Turn time for ~90°
#define POST_TURN_DELAY   800   // Pause after turn to stabilize

const int NUM_SAMPLES = 15;     // For median filtering
const int MIN_VALID_DISTANCE = 15;  // Anything below 26 cm = noise → ignore!

long samples[15];

void moveForward();
void moveBackward();
void turnRight();
void stopMotors();
int getDistance();

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(MOTOR_RIGHT_IN1, OUTPUT);
  pinMode(MOTOR_RIGHT_IN2, OUTPUT);
  pinMode(MOTOR_LEFT_IN3,  OUTPUT);
  pinMode(MOTOR_LEFT_IN4,  OUTPUT);
  pinMode(MOTOR_RIGHT_ENA, OUTPUT);
  pinMode(MOTOR_LEFT_ENB,  OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  stopMotors();
  Serial.println("=== Obstacle Avoiding Robot with Strong Noise Removal ===");
  Serial.println("Ignores readings < 26 cm (treated as noise)");
  Serial.println("Ultrasonic: GPIO4 (Trig), GPIO5 (Echo)");
}

void loop() {
  int distance = getDistance();

  Serial.print("Distance: ");
  if (distance == 999) {
    Serial.println("No reliable reading");
  } else {
    Serial.print(distance);
    Serial.println(" cm");
  }

  if (distance > 0 && distance < OBSTACLE_DISTANCE) {
    Serial.println(">>> REAL OBSTACLE DETECTED! Avoiding...");
    stopMotors();
    delay(300);
    moveBackward();
    delay(500);
    turnRight();
    delay(TURN_DURATION);
    stopMotors();
    delay(POST_TURN_DELAY);
  } else {
    Serial.println("Path clear → Moving forward");
    moveForward();
  }

  delay(100);
}

// ==================== Motor Functions ====================
void moveForward() {
  analogWrite(MOTOR_RIGHT_ENA, MOTOR_SPEED);
  analogWrite(MOTOR_LEFT_ENB,  MOTOR_SPEED);
  digitalWrite(MOTOR_RIGHT_IN1, LOW);
  digitalWrite(MOTOR_RIGHT_IN2, HIGH);
  digitalWrite(MOTOR_LEFT_IN3,  LOW);
  digitalWrite(MOTOR_LEFT_IN4,  HIGH);
}

void moveBackward() {
  analogWrite(MOTOR_RIGHT_ENA, MOTOR_SPEED);
  analogWrite(MOTOR_LEFT_ENB,  MOTOR_SPEED);
  digitalWrite(MOTOR_RIGHT_IN1, HIGH);
  digitalWrite(MOTOR_RIGHT_IN2, LOW);
  digitalWrite(MOTOR_LEFT_IN3,  HIGH);
  digitalWrite(MOTOR_LEFT_IN4,  LOW);
}

void turnRight() {
  analogWrite(MOTOR_RIGHT_ENA, MOTOR_SPEED);
  analogWrite(MOTOR_LEFT_ENB,  MOTOR_SPEED);
  digitalWrite(MOTOR_RIGHT_IN1, HIGH);  // Right backward
  digitalWrite(MOTOR_RIGHT_IN2, LOW);
  digitalWrite(MOTOR_LEFT_IN3,  LOW);   // Left forward
  digitalWrite(MOTOR_LEFT_IN4,  HIGH);
}

void stopMotors() {
  analogWrite(MOTOR_RIGHT_ENA, 0);
  analogWrite(MOTOR_LEFT_ENB,  0);
}

// ==================== High-Accuracy Distance with Strong Noise Filter ====================
int getDistance() {
  int valid = 0;

  for (int i = 0; i < NUM_SAMPLES; i++) {
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    long duration = pulseIn(ECHO_PIN, HIGH, 30000);

    if (duration > 0) {
      int temp_dist = duration * 0.034 / 2;
      // Strong noise removal: ignore anything under 26 cm
      if (temp_dist >= MIN_VALID_DISTANCE && temp_dist <= 400) {
        samples[valid++] = duration;
      }
    }
    delay(40);
  }

  if (valid < NUM_SAMPLES / 2) {
    return 999;  // Not enough good samples
  }

  // Sort for median
  for (int i = 0; i < valid - 1; i++) {
    for (int j = i + 1; j < valid; j++) {
      if (samples[i] > samples[j]) {
        long temp = samples[i];
        samples[i] = samples[j];
        samples[j] = temp;
      }
    }
  }

  long median_duration = samples[valid / 2];
  int final_distance = median_duration * 0.034 / 2;

  // Final check: reject if still too close (extra safety)
  if (final_distance < MIN_VALID_DISTANCE) {
    return 999;
  }

  return final_distance;
}