#ifndef PERSISTENCE_IMPL_H
#define PERSISTENCE_IMPL_H

#include "Persistence.h"

class PersistenceImpl : public Persistence {
public:
  bool saveConfig(const String &key, const String &value) override;
  String loadConfig(const String &key) override;
};

#endif
