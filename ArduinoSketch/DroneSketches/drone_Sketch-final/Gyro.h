#ifndef GYRO_H
#define GYRO_H

#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

class Gyro {
public:
  static bool init();
  static void calibrate();
  static void getCorrectedAngles(double &pitch, double &roll);
};

#endif
