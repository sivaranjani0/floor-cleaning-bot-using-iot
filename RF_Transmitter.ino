
#include <RCSwitch.h>

RCSwitch rf = RCSwitch();

#define RF_TX 12

#define FORWARD 3
#define BACKWARD 4
#define LEFT 5
#define RIGHT 6
#define STOP 7
#define PUMP 8

bool pumpState = false;
bool previousPumpButton = HIGH;

void sendCommand(unsigned long code) {
  rf.send(code, 24);
}

void setup() {
  Serial.begin(9600);

  rf.enableTransmit(RF_TX);
  rf.setProtocol(1);
  rf.setPulseLength(350);

  pinMode(FORWARD, INPUT_PULLUP);
  pinMode(BACKWARD, INPUT_PULLUP);
  pinMode(LEFT, INPUT_PULLUP);
  pinMode(RIGHT, INPUT_PULLUP);
  pinMode(STOP, INPUT_PULLUP);
  pinMode(PUMP, INPUT_PULLUP);
}

void loop() {

  if (digitalRead(FORWARD) == LOW) {
    sendCommand(1111);
  }
  else if (digitalRead(BACKWARD) == LOW) {
    sendCommand(2222);
  }
  else if (digitalRead(LEFT) == LOW) {
    sendCommand(3333);
  }
  else if (digitalRead(RIGHT) == LOW) {
    sendCommand(4444);
  }
  else if (digitalRead(STOP) == LOW) {
    sendCommand(5555);
  }

  bool currentPumpButton = digitalRead(PUMP);

  if (previousPumpButton == HIGH &&
      currentPumpButton == LOW) {

    pumpState = !pumpState;

    if (pumpState) {
      sendCommand(6666);
    } else {
      sendCommand(7777);
    }

    delay(250);
  }

  previousPumpButton = currentPumpButton;

  delay(30);
}
