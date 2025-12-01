#include "InputHandler.h"

InputHandler::InputHandler(I2CKeyPad& kpd1, Keypad& kpd2)
  : _kpd1(kpd1), _kpd2(kpd2), _p1DebounceEndTime(0) {
}

void InputHandler::begin() {
  Wire.begin();
  Wire.setClock(I2C_CLOCK_SPEED); // Fast I2C (400kHz)
  
  if (_kpd1.begin()) {
    _kpd1.loadKeyMap(p1KeyMap);
  }
}

char InputHandler::readPlayer1() {
  return getDebouncedP1Key();
}

char InputHandler::readPlayer2() {
  return _kpd2.getKey();
}

void InputHandler::resetDebounce() {
  _p1DebounceEndTime = 0;
}

char InputHandler::getDebouncedP1Key() {
  unsigned long currentTime = millis();
  
  // Check if we're still in debounce lockout period
  if (currentTime < _p1DebounceEndTime) {
    return 0; // Still debouncing, ignore input
  }
  
  char key1Raw = _kpd1.getChar();
  
  // Filter out 'N' (NoKey) and 'F' (Fail)
  if (key1Raw == 'N' || key1Raw == 'F') {
    return 0; // No valid key
  }
  
  // Valid key detected - Leading Edge Debounce
  // Return immediately and start debounce lockout
  _p1DebounceEndTime = currentTime + DEBOUNCE_DELAY;
  return key1Raw;
}
