
#include <RCSwitch.h>

RCSwitch rf = RCSwitch();


#define RF_RX 2

#define ENA 9
#define IN1 4
#define IN2 5

#define ENB 10
#define IN3 6
#define IN4 7


#define PUMP_RELAY 8

unsigned long lastMovementTime = 0;

void stopRobot() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void setup() {

  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(PUMP_RELAY, OUTPUT);

  digitalWrite(ENA, HIGH);
  digitalWrite(ENB, HIGH);

  stopRobot();

  // Assumes an active-HIGH relay module
  digitalWrite(PUMP_RELAY, LOW);

  rf.enableReceive(digitalPinToInterrupt(RF_RX));

  Serial.println("Floor Cleaning Robot Started");
}

void loop() {

  if (rf.available()) {

    unsigned long data = rf.getReceivedValue();

    Serial.print("Received Command: ");
    Serial.println(data);

    switch (data) {

      case 1111:
        moveForward();
        lastMovementTime = millis();
        break;

      case 2222:
        moveBackward();
        lastMovementTime = millis();
        break;

      case 3333:
        turnLeft();
        lastMovementTime = millis();
        break;

      case 4444:
        turnRight();
        lastMovementTime = millis();
        break;

      case 5555:
        stopRobot();
        lastMovementTime = millis();
        break;

      case 6666:
        digitalWrite(PUMP_RELAY, HIGH);
        break;

      case 7777:
        digitalWrite(PUMP_RELAY, LOW);
        break;

      default:
        Serial.println("Unknown Command");
        break;
    }

    rf.resetAvailable();
  }


  if (millis() - lastMovementTime > 600) {
    stopRobot();
  }
}
