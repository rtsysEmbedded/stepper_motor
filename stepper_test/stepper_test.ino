#include <Stepper.h>

const int stepsPerRevolution = 2048;

Stepper myStepper(stepsPerRevolution,
                  14, 26, 27, 25);

void setup() {

  Serial.begin(115200);

  myStepper.setSpeed(10);
}

void loop() {

  myStepper.step(2048);

  delay(1000);


}