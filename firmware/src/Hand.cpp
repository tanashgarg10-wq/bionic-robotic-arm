#include "Hand.h"
#include <string.h>
bool Hand::gesture(const char *name) {
  for (auto &pose : cfg::poses)
    if (!strcmp(name, pose.name)) {
      for (int i = 0; i < 6; ++i)
        finger[i].set(pose.values[i]);
      return true;
    }
  return false;
}
void Hand::stop() {
  for (auto &f : finger)
    f.stop();
}
bool Hand::busy() const {
  for (auto &f : finger)
    if (f.busy())
      return true;
  return false;
}
void Hand::update(float seconds) {
  for (auto &f : finger)
    f.update(seconds, speed);
}
