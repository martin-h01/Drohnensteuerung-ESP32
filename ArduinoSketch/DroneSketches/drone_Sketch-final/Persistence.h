#ifndef PERSISTENCE_H
#define PERSISTENCE_H

#include <Arduino.h>

class Persistence {
public:
  virtual bool saveConfig(const String &key, const String &value) = 0;
  virtual String loadConfig(const String &key) = 0;
};

#endif
