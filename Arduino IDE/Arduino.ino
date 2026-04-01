#include <Servo.h>

// Ultrasonic pins
const int trigPin = 10;
const int echoPin = 11;

// LED and Buzzer pins
const int ledPin = 6;   // Moved to PWM pin (D6)
const int buzzerPin = 8;

// Variables
long duration;
int distance;

Servo myServo;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  Serial.begin(9600);
  myServo.attach(12);
}

void loop() {
  // Sweep servo from 15 to 165
  for (int i = 15; i <= 165; i++) {
    myServo.write(i);
    delay(30);
    distance = calculateDistance();

    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");

    // LED and buzzer logic
    if (distance > 0 && distance <= 10) {
      analogWrite(ledPin, 80);   // dim LED (max 255, so 80 ≈ 30%)
      digitalWrite(buzzerPin, HIGH);
    } else {
      analogWrite(ledPin, 0);    // LED off
      digitalWrite(buzzerPin, LOW);
    }
  }

  // Sweep servo back from 165 to 15
  for (int i = 165; i > 15; i--) {
    myServo.write(i);
    delay(30);
    distance = calculateDistance();

    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");

    if (distance > 0 && distance <= 10) {
      analogWrite(ledPin, 80);
      digitalWrite(buzzerPin, HIGH);
    } else {
      analogWrite(ledPin, 0);
      digitalWrite(buzzerPin, LOW);
    }
  }
}

int calculateDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;
  return distance;
}                          