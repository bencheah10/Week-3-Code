//Motor pins
#define ENA 11
#define IN1 1
#define IN2 2
#define ENB 3
#define IN3 12
#define IN4 13

//IR line sensors
#define LEFT_SENSOR A1
#define RIGHT_SENSOR A2

//Encoders
#define LEFT_ENCODER A4
#define RIGHT_ENCODER A3

volatile long leftTicks = 0;
volatile long rightTicks = 0;

//Encoder parameters
const float PULSES_PER_REV = 20.0;
const float WHEEL_CIRCUMFERENCE = 20.73;

//LCD
#include <LiquidCrystal.h>
LiquidCrystal lcd(8, 9, 4, 5, 6, 7);

//Last encoder state
volatile uint8_t lastA3 = 0;
volatile uint8_t lastA4 = 0;
int count;

unsigned long startTime;

//Boolean to stop at 320cm
bool stoppedAt320 = false;

//Pin change interrupt setup
void setupEncoders()
{
  pinMode(LEFT_ENCODER, INPUT);
  pinMode(RIGHT_ENCODER, INPUT);

  PCICR  |= (1 << PCIE1);
  PCMSK1 |= (1 << PCINT11);
  PCMSK1 |= (1 << PCINT12);

  lastA3 = digitalRead(A3);
  lastA4 = digitalRead(A4);
}

//Interrupt
ISR(PCINT1_vect)
{
  uint8_t newA3 = digitalRead(A3);
  uint8_t newA4 = digitalRead(A4);

  if (newA3 != lastA3 && newA3 == HIGH) {
    rightTicks++;
  }
  if (newA4 != lastA4 && newA4 == HIGH) {
    leftTicks++;
  }
  lastA3 = newA3;
  lastA4 = newA4;
}

//Distance calculation
float getDistanceCM()
{
  float avgTicks = (leftTicks + rightTicks) / 2.0;
  return (avgTicks * WHEEL_CIRCUMFERENCE) / PULSES_PER_REV;
}

//Car moving logic
void forward()
{
  analogWrite(ENA, 120);
  analogWrite(ENB, 120);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnLeft()
{
  analogWrite(ENA, 200);
  analogWrite(ENB, 200);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight()
{
  analogWrite(ENA, 200);
  analogWrite(ENB, 200);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopCar() 
{
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

//Setup
void setup()
{
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(LEFT_SENSOR, INPUT);
  pinMode(RIGHT_SENSOR, INPUT);

  setupEncoders();

  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Distance:");

  startTime = millis();
}

//Loop
void loop()
{
  int leftVal  = digitalRead(LEFT_SENSOR);
  int rightVal = !digitalRead(RIGHT_SENSOR);

  //CALCULATE DISTANCE
  float dist = getDistanceCM();

  //Stop the car ar 320cm for 3 seconds
  if (!stoppedAt320 && dist >= 320.0)
  {
    stopCar();

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Stopped @320cm");
    lcd.setCursor(0, 1);
    lcd.print("Wait 3 sec");

    delay(3000);

    stoppedAt320 = true;
  }

  //Logic for line following
  if (leftVal==LOW && rightVal==HIGH)
  {
    turnLeft();
  }
  else if (leftVal==HIGH && rightVal ==LOW)
  {
    turnRight();
  }
  else if (leftVal==HIGH && rightVal==HIGH)
  {
    forward();
  }

  if (leftVal == LOW && rightVal == LOW)
  {
    stopCar();
  }

  //LCD display of time & distance
  unsigned long currentTime = millis();
  unsigned long elapsedSeconds = (currentTime - startTime) / 1000;

  lcd.setCursor(0, 0);
  lcd.print("Dist:");
  lcd.print(dist);
  lcd.print("cm");
  lcd.setCursor(0, 1);
  lcd.print("Time:");
  lcd.print(elapsedSeconds);
  lcd.print("s");
}