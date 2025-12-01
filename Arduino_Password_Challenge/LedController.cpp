#include "LedController.h"

// Protocolo de Comandos
#define CMD_SET_DISPLAY 0x01
#define CMD_BUZZER      0x03

LedController::LedController(Stream& serialPort) : _serialPort(serialPort) {
    memset(_ledState, 0, sizeof(_ledState));
}

void LedController::begin() {
    sendDisplayState();
}

void LedController::sendCommand(byte cmd, byte* data, byte len) {
    // Formato do pacote: START_BYTE, LENGTH (cmd+data), CMD, DATA...
    const byte START_BYTE = 0xAA;
    byte packetLen = len + 1; // comprimento comando + dados
  
    // Enviar pacote (sem checksum)
    _serialPort.write(START_BYTE);
    _serialPort.write(packetLen);
    _serialPort.write(cmd);
    for (byte i = 0; i < len; i++) {
        _serialPort.write(data[i]);
    }
}

void LedController::setColor(byte led, byte r, byte g, byte b) {
    if (led < 4) {
        _ledState[led][0] = r;
        _ledState[led][1] = g;
        _ledState[led][2] = b;
        sendDisplayState();
    }
}

void LedController::setAll(byte r, byte g, byte b) {
    for (int i = 0; i < 4; i++) {
        _ledState[i][0] = r;
        _ledState[i][1] = g;
        _ledState[i][2] = b;
    }
    sendDisplayState();
}

void LedController::sendDisplayState() {
    // Enviar estado completo do display: R1,G1,B1, R2,G2,B2, R3,G3,B3, R4,G4,B4
    byte data[12];
    for (byte i = 0; i < 4; i++) {
        data[i * 3 + 0] = _ledState[i][0]; // R
        data[i * 3 + 1] = _ledState[i][1]; // G
        data[i * 3 + 2] = _ledState[i][2]; // B
    }
    sendCommand(CMD_SET_DISPLAY, data, 12);
}

void LedController::playBuzzer(unsigned int toneFreq, unsigned int duration) {
    // Peculiaridade do protocolo: toneFreq é enviado como um único byte (truncado).
    // O firmware STM8 mapeia valores truncados específicos para frequências:
    // 300Hz  -> 44  (0x2C)
    // 1200Hz -> 176 (0xB0)
    // Outros -> 1000Hz padrão
  
    byte toneByte = (byte)(toneFreq & 0xFF);
    byte durHigh = (byte)((duration >> 8) & 0xFF);
    byte durLow = (byte)(duration & 0xFF);
  
    byte data[] = {toneByte, durHigh, durLow};
    sendCommand(CMD_BUZZER, data, 3);
}
