#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#include <Arduino.h>

class MotorControl {
public:
  static void init();
  static void stopMotors();
  static void updateMotorSpeeds(int motorSpeed15, int motorSpeed22, int motorSpeed13, int motorSpeed32);
};

#endif
