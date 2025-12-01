/*
 * Controlador de LED STM8S - Teste Mestre
 *
 * Este Arduino atua como Teste Mestre para o firmware LedController_SPL_UART.
 * Ele pode controlar duas unidades de Controlador de LED STM8S simultaneamente para fins de teste.
 *
 * Firmware Alvo: LedController_SPL_UART.ino
 * Comunicação: UART a 38400 baud
 *
 * Requisitos de Hardware:
 * - Arduino Uno R3 (ou compatível)
 * - 1 ou 2 unidades de Controlador de LED STM8S (gravadas com LedController_SPL_UART)
 *
 * Conexões de Fiação:
 * -------------------
 * Comum:
 *   GND do Arduino  <->  GND da(s) Unidade(s) STM8
 *
 * Unidade 1 (Serial de Hardware):
 *   Pino 1 do Arduino (TX)  -->  RX da Unidade 1 STM8 (PD5)
 *   (Nota: Desconecte este fio ao enviar código para o Arduino)
 *
 * Unidade 2 (Serial de Software):
 *   Pino 13 do Arduino (TX) -->  RX da Unidade 2 STM8 (PD5)
 *   Pino 12 do Arduino (RX) -->  Não usado/Flutuante (configurado como INPUT_PULLUP)
 *
 * Notas do Protocolo:
 * - O firmware STM8S usa um protocolo binário customizado.
 * - Valores de cor são binários (LIGADO/DESLIGADO) no receptor: >127 é LIGADO, <=127 é DESLIGADO.
 * - Frequência do buzzer é enviada como byte truncado, mapeada para frequências específicas no escravo.
 */

#include <SoftwareSerial.h>

// Protocolo de Comandos
#define CMD_SET_DISPLAY 0x01
#define CMD_BUZZER      0x03

// Definições de Pinos para a Unidade 2 (SoftwareSerial)
#define UNIT2_RX_PIN 12 // Não usado, mas necessário para a biblioteca
#define UNIT2_TX_PIN 13 // Conectar ao RX da Unidade 2

// Inicializa SoftwareSerial para a Unidade 2
SoftwareSerial unit2Serial(UNIT2_RX_PIN, UNIT2_TX_PIN);

void setup() {
  // Atraso de inicialização para estabilizar a energia
  delay(2000);

  // Habilita pull‑up no RX da UART de hardware (pino 0) para prevenir ruído
  pinMode(0, INPUT_PULLUP);

  // Configura pino RX da Unidade 2
  pinMode(UNIT2_RX_PIN, INPUT_PULLUP);

  // Inicializa Unidade 1 (Serial de Hardware)
  Serial.begin(38400);

  // Inicializa Unidade 2 (Serial de Software)
  unit2Serial.begin(38400);

  // Aguarda inicialização
  delay(1000);
}

// --- Funções Auxiliares ---

void sendCommand(Stream &serialPort, byte cmd, byte* data, byte len) {
  // Formato do pacote: START_BYTE, LENGTH (cmd+data), CMD, DATA...
  const byte START_BYTE = 0xAA;
  byte packetLen = len + 1; // comprimento do comando + dados

  // Envia pacote (sem checksum)
  serialPort.write(START_BYTE);
  serialPort.write(packetLen);
  serialPort.write(cmd);
  for (byte i = 0; i < len; i++) {
    serialPort.write(data[i]);
  }
}

void setDisplay(Stream &serialPort, byte colors[4][3]) {
  // Envia estado completo do display: R1,G1,B1, R2,G2,B2, R3,G3,B3, R4,G4,B4
  byte data[12];
  for (byte i = 0; i < 4; i++) {
    data[i * 3 + 0] = colors[i][0]; // R
    data[i * 3 + 1] = colors[i][1]; // G
    data[i * 3 + 2] = colors[i][2]; // B
  }
  sendCommand(serialPort, CMD_SET_DISPLAY, data, 12);
}

void playBuzzer(Stream &serialPort, unsigned int toneFreq, unsigned int duration) {
  // Peculiaridade do protocolo: toneFreq é enviado como um único byte (truncado).
  // O firmware STM8 mapeia valores truncados específicos para frequências:
  // 300Hz  -> 44  (0x2C)
  // 1200Hz -> 176 (0xB0)
  // Outros  -> 1000Hz padrão

  byte toneByte = (byte)(toneFreq & 0xFF);
  byte durHigh = (byte)((duration >> 8) & 0xFF);
  byte durLow = (byte)(duration & 0xFF);

  byte data[] = {toneByte, durHigh, durLow};
  sendCommand(serialPort, CMD_BUZZER, data, 3);
}

// --- Sequência de Teste ---

void runTestSequence(Stream &serialPort, const char* unitName) {
  byte displayState[4][3]; // [LED][R,G,B]

  // 1. Reset: Todos Desligados
  for (int i = 0; i < 4; i++) {
    displayState[i][0] = 0;
    displayState[i][1] = 0;
    displayState[i][2] = 0;
  }
  setDisplay(serialPort, displayState);
  delay(500);

  // 2. Testar Cores Completas (Todas as LEDs)
  // Vermelho
  for (int i = 0; i < 4; i++) {
    displayState[i][0] = 255;
    displayState[i][1] = 0;
    displayState[i][2] = 0;
  }
  setDisplay(serialPort, displayState);
  delay(500);

  // Verde
  for (int i = 0; i < 4; i++) {
    displayState[i][0] = 0;
    displayState[i][1] = 255;
    displayState[i][2] = 0;
  }
  setDisplay(serialPort, displayState);
  delay(500);

  // Azul
  for (int i = 0; i < 4; i++) {
    displayState[i][0] = 0;
    displayState[i][1] = 0;
    displayState[i][2] = 255;
  }
  setDisplay(serialPort, displayState);
  delay(500);

  // Branco (Todos Ligados)
  for (int i = 0; i < 4; i++) {
    displayState[i][0] = 255;
    displayState[i][1] = 255;
    displayState[i][2] = 255;
  }
  setDisplay(serialPort, displayState);
  delay(500);

  // Desligar
  for (int i = 0; i < 4; i++) {
    displayState[i][0] = 0;
    displayState[i][1] = 0;
    displayState[i][2] = 0;
  }
  setDisplay(serialPort, displayState);
  delay(500);

  // 3. Sequência de Percurso (LEDs Individuais)
  // Ciclo Vermelho através das LEDs 0-3
  for (int led = 0; led < 4; led++) {
    for (int i = 0; i < 4; i++) {
      displayState[i][0] = (i == led) ? 255 : 0;
      displayState[i][1] = 0;
      displayState[i][2] = 0;
    }
    setDisplay(serialPort, displayState);
    delay(200);
  }

  // Ciclo Verde através das LEDs 0-3
  for (int led = 0; led < 4; led++) {
    for (int i = 0; i < 4; i++) {
      displayState[i][0] = 0;
      displayState[i][1] = (i == led) ? 255 : 0;
      displayState[i][2] = 0;
    }
    setDisplay(serialPort, displayState);
    delay(200);
  }

  // Ciclo Azul através das LEDs 0-3
  for (int led = 0; led < 4; led++) {
    for (int i = 0; i < 4; i++) {
      displayState[i][0] = 0;
      displayState[i][1] = 0;
      displayState[i][2] = (i == led) ? 255 : 0;
    }
    setDisplay(serialPort, displayState);
    delay(200);
  }

  delay(500);

  // 4. Testar Buzzer
  // Tom Baixo (300Hz)
  playBuzzer(serialPort, 300, 200);
  delay(300);

  // Tom Alto (1200Hz)
  playBuzzer(serialPort, 1200, 200);
  delay(300);

  // 5. Desligamento Final
  for (int i = 0; i < 4; i++) {
    displayState[i][0] = 0;
    displayState[i][1] = 0;
    displayState[i][2] = 0;
  }
  setDisplay(serialPort, displayState);
}

void loop() {
  // Executa sequência na Unidade 1
  runTestSequence(Serial, "Unidade 1");

  delay(500);

  // Executa sequência na Unidade 2
  runTestSequence(unit2Serial, "Unidade 2");

  delay(2000);
}
