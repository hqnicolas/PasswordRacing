#ifndef LED_CONTROLLER_H
#define LED_CONTROLLER_H

#include <Arduino.h>

class LedController {
public:
    LedController(Stream& serialPort);
    
    // Inicializar comunicação
    void begin();
    
    // Definir cor de um LED específico (0-3)
    void setColor(byte led, byte r, byte g, byte b);
    
    // Definir todos os LEDs para a mesma cor
    void setAll(byte r, byte g, byte b);
    
    // Tocar um tom no buzzer
    void playBuzzer(unsigned int toneFreq, unsigned int duration);

private:
    Stream& _serialPort;
    byte _ledState[4][3]; // [LED][R,G,B]
    
    void sendCommand(byte cmd, byte* data, byte len);
    void sendDisplayState();
};

#endif
