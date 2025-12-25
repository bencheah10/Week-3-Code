#include <LiquidCrystal.h>

LiquidCrystal lcd_1(8, 9, 4, 5, 6, 7);

float distance = 0;
float distanceL = 0;
float distanceR = 0;
float duration;


int ECHO = A3;
int TRIG = A2;

int fastSpeed = 160;
int slowSpeed = 130;

void setup() {
  lcd_1.begin(16, 2);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  Serial.begin(9600);
}

void forward(int leftSpeed, int rightSpeed) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, leftSpeed);
  analogWrite(ENB, rightSpeed);
}

void turnLeft(int leftSpeed, int rightSpeed) {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, leftSpeed);
  analogWrite(ENB, rightSpeed);
}

void turnRight(int leftSpeed, int rightSpeed) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, leftSpeed);
  analogWrite(ENB, rightSpeed);
}

void stopCar() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

float readDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  duration = pulseIn(ECHO, HIGH);
  return (duration * 0.034) / 2;
}

void loop() {
  forward(140,140);
  distance = readDistance();

  if (distance <= 30) {
    stopCar();
    delay(500);

    turnLeft(0, 150);
    delay(500);
    distanceL = readDistance();
    stopCar();
    delay(300);

    turnRight(150, 0);
    delay(500);
    distanceR = readDistance();
    stopCar();
    delay(300);

    if (distanceR >= distanceL) {
      stopCar();
      delay(300);
      turnRight(150, 0);
      delay(2000);
    } 
    else {
      stopCar();
      delay(300);
      turnLeft(0, 150);
      delay(2000);
    }

  } else {
    forward(140, 140);
  }
}
