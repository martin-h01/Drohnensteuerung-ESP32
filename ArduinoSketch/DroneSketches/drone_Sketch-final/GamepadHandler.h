#ifndef GAMEPAD_HANDLER_H
#define GAMEPAD_HANDLER_H

#include <Bluepad32.h>

class GamepadHandler {
public:
  static void init();
  static void process();
  static unsigned long getLastUpdateTime();
};

#endif
