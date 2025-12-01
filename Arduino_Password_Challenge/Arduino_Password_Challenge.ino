#include <Wire.h>
#include <Keypad.h>
#include "I2CKeyPad.h"
#include <SoftwareSerial.h>
#include "Config.h"
#include "LedController.h"
#include "Player.h"
#include "InputHandler.h"
#include "GameManager.h"

// --- Definições Globais ---
const char* PLAYER1_PASSWORD = "1234";
const char* PLAYER2_PASSWORD = "1234";
char p1KeyMap[] = "123A456B789C*0#DNF";

byte p2RowPins[4] = {A0, A1, A2, A3};
byte p2ColPins[4] = {7, 8, 9, 10};

// Teclado Jogador 2 (Direto)
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

// --- Instâncias de Hardware ---
I2CKeyPad kpd1(P1_I2C_ADDR);
Keypad kpd2 = Keypad(makeKeymap(keys), p2RowPins, p2ColPins, ROWS, COLS);

// LED Controllers with SoftwareSerial
SoftwareSerial p1Serial(P1_RX_PIN, P1_TX_PIN);
LedController led1(p1Serial);

SoftwareSerial p2Serial(P2_RX_PIN, P2_TX_PIN);
LedController led2(p2Serial);

// Players
Player player1(led1, PLAYER1_PASSWORD);
Player player2(led2, PLAYER2_PASSWORD);

// Input
InputHandler inputHandler(kpd1, kpd2);

// Game Manager
GameManager gameManager(player1, player2, inputHandler);

void setup() {
  // Initialize Hardware Serial for Debugging
  Serial.begin(SERIAL_BAUD_RATE);
  
  // Estabilizar pinos RX não utilizados dos SoftwareSerial para evitar ruído
  pinMode(P1_RX_PIN, INPUT_PULLUP);
  pinMode(P2_RX_PIN, INPUT_PULLUP);
  
  // Initialize SoftwareSerial for LED Controllers
  p1Serial.begin(SERIAL_BAUD_RATE);
  p2Serial.begin(SERIAL_BAUD_RATE);

  // Initialize Input Handler (Keypads)
  inputHandler.begin();

  // Initialize LED Controllers (Wait for startup)
  delay(2000);
  led1.begin();
  led2.begin();

  // Initialize Game
  gameManager.begin();
}

void loop() {
  gameManager.update();
}