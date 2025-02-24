#include "PersistenceImpl.h"
#include "Logger.h"

bool PersistenceImpl::saveConfig(const String &key, const String &value) {
  // Hier könnte z. B. die ESP32-Preferences-API zum Einsatz kommen.
  Logger::log("Saving config: " + key + " = " + value);
  return true;
}

String PersistenceImpl::loadConfig(const String &key) {
  Logger::log("Loading config for key: " + key);
  return "";
}
