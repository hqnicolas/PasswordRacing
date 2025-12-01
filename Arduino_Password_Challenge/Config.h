#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// --- Configuração de Hardware ---

// Teclado Jogador 1 (I2C)
const byte P1_I2C_ADDR = 0x27;
const byte ROWS = 4;
const byte COLS = 4;

// I2C Speed - Standard Mode (100kHz) para melhor estabilidade com SoftwareSerial
const long I2C_CLOCK_SPEED = 100000;

// Mapa de teclas para I2CKeyPad (String plana: 16 teclas + NoKey + Fail)
// 1 2 3 A
// 4 5 6 B
// 7 8 9 C
// * 0 # D
extern char p1KeyMap[];

// Pinos do Teclado Jogador 2 (Direto)
extern byte p2RowPins[4];
extern byte p2ColPins[4];

// LED Controller - Player 1 Serial (SoftwareSerial)
const byte P1_RX_PIN = 5;  // Unused, stabilized with INPUT_PULLUP
const byte P1_TX_PIN = 11; // To Player 1 RX

// LED Controller - Player 2 Serial (SoftwareSerial)
const byte P2_RX_PIN = 6;  // Unused, stabilized with INPUT_PULLUP
const byte P2_TX_PIN = 12; // To Player 2 RX

// --- Configuração de Timing ---
const unsigned long DEBOUNCE_DELAY = 50; // 50ms debounce delay

// --- Senhas dos Jogadores ---
extern const char* PLAYER1_PASSWORD;
extern const char* PLAYER2_PASSWORD;

// --- Configuração de Serial ---
const long SERIAL_BAUD_RATE = 38400;

#endif // CONFIG_H
