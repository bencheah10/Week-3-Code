#define FORWARD 'F'
#define BACKWARD 'B'
#define LEFT 'L'
#define RIGHT 'R'
#define START 'A'
#define PAUSE 'P'

const int IN1 = 3;
const int IN2 = 11;
const int ENA = A5;

const int IN3 = 12;
const int IN4 = 13;
const int ENB = A4;

int currentSpeed = 180;

void executeCommand(char command);
void setMotorDirectionAndSpeed(int motor, int direction, int speed);
void stopMotors();
void moveForward();
void moveBackward();
void turnLeft();
void turnRight();

void setup() {
  Serial.begin(9600);
  Serial.println("4-Wheel Bluetooth Car Ready. Send F, B, L, R, X commands.");

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  stopMotors();
}

void loop() {
  if (Serial.available()) {
    char command = Serial.read();
    executeCommand(command);
  }
}

void setMotorDirectionAndSpeed(int motor, int direction, int speed) {
  if (motor == 1) {
    if (direction == 1) {
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
    } else if (direction == -1) {
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
    } else {
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, LOW);
    }
    analogWrite(ENA, speed);
  } 
  else if (motor == 2) {
    if (direction == 1) {
      digitalWrite(IN3, HIGH);
      digitalWrite(IN4, LOW);
    } else if (direction == -1) {
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
    } else {
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, LOW);
    }
    analogWrite(ENB, speed);
  }
}

void moveForward() {
  setMotorDirectionAndSpeed(1, 1, currentSpeed);
  setMotorDirectionAndSpeed(2, 1, currentSpeed);
}

void moveBackward() {
  setMotorDirectionAndSpeed(1, -1, currentSpeed);
  setMotorDirectionAndSpeed(2, -1, currentSpeed);
}

void turnLeft() {
  setMotorDirectionAndSpeed(1, 1, currentSpeed);
  setMotorDirectionAndSpeed(2, -1, currentSpeed);
}

void turnRight() {
  setMotorDirectionAndSpeed(1, -1, currentSpeed);
  setMotorDirectionAndSpeed(2, 1, currentSpeed);
}

void stopMotors() {
  setMotorDirectionAndSpeed(1, 0, 0);
  setMotorDirectionAndSpeed(2, 0, 0);
}

void executeCommand(char command) {
  char upperCommand = toupper(command); 
  Serial.print("Command received: ");
  Serial.println(upperCommand);

  switch (upperCommand) {
    case FORWARD:
      moveForward();
      break;
    case BACKWARD:
      moveBackward();
      break;
    case LEFT:
      turnLeft();
      break;
    case RIGHT:
      turnRight();
      break;
    case PAUSE:
      stopMotors();
      Serial.println("Car Paused.");
      break;
    case START:
      Serial.println("Process Active. Use F, B, L, R to move.");
      break;
    default:
      Serial.println("Invalid command.");
      break;
  }
}

