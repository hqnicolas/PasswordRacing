#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <Arduino.h>
#include <Wire.h>
#include <Keypad.h>
#include "I2CKeyPad.h"
#include "Config.h"

class InputHandler {
public:
  InputHandler(I2CKeyPad& kpd1, Keypad& kpd2);
  
  void begin();
  char readPlayer1();
  char readPlayer2();
  void resetDebounce();

private:
  I2CKeyPad& _kpd1;
  Keypad& _kpd2;
  
  // Debouncing para Player 1 (I2C) - Leading Edge
  unsigned long _p1DebounceEndTime;
  
  char getDebouncedP1Key();
};

#endif // INPUT_HANDLER_H
