/*
 * Controlador RGB LED STM8S – Versão UART
 *
 * Este firmware controla 4 LEDs RGB (cátodo comum) via multiplexação
 * e um buzzer piezo, controlados por comandos UART.
 *
 * Protocolo (38400 baud):
 * 1. Definir Cor: [0x01] [LED_ID] [R] [G] [B]
 * 2. Definir Todos: [0x02] [R] [G] [B]
 * 3. Buzzer:      [0x03] [Tom] [DurAlta] [DurBaixa]
 */

#include <Arduino.h>
#include <HardwareSerial.h> // Inclusão explícita para garantir que Serial esteja disponível

// Define CLK_CKDIVR se não estiver definido (específico para sduino/SDCC)
#ifndef CLK_CKDIVR
#define CLK_CKDIVR (*(volatile uint8_t *)0x50C6)
#endif

// Definições de pinos (pinos STM8S)
#define ANODE_R    PC4   // Ânodo Vermelho
#define ANODE_G    PC5   // Ânodo Verde
#define ANODE_B    PA1   // Ânodo Azul
#define CATHODE_1  PC3   // Driver do cátodo LED‑1 (gate P‑MOSFET)
#define CATHODE_2  PB4   // Driver do cátodo LED‑2
#define CATHODE_3  PB5   // Driver do cátodo LED‑3
#define CATHODE_4  PD4   // Driver do cátodo LED‑4
#define BUZZER_PIN PD2   // Buzzer piezo

// Comandos do protocolo
#define CMD_SET_DISPLAY 0x01
#define CMD_BUZZER      0x03

// Variáveis de estado
uint8_t ledColors[4][3]; // [LED][R,G,B]

// Multiplexação do display
uint8_t currentLed = 0;
unsigned long lastMultiplexTime = 0;
const unsigned long multiplexInterval = 2000; // 2000us = 2ms por LED → ~125Hz de atualização

// Controle do buzzer
unsigned long buzzerStartTime = 0;
unsigned int buzzerDuration = 0;
unsigned long lastBuzzerToggle = 0;
unsigned int buzzerHalfPeriod = 500; // Padrão 1kHz
bool buzzerState = false;
bool buzzerActive = false;

// Análise da serial
uint8_t cmdState = 0; // 0: Ocioso, 1: Lendo Payload
uint8_t currentCmd = 0;
uint8_t payload[16]; // Aumentado de 4 para comportar MAX_PAYLOAD_LEN (13)
uint8_t payloadIdx = 0;
uint8_t payloadLen = 0;

// Prototótipos de funções
void processSerial();
void executeCommand();
void updateBuzzer();
void updateDisplay();
void turnOffCathodes();

void setup() {
    // Configura o clock da CPU para 16 MHz (HSI/1)
    CLK_CKDIVR = 0x00;

    // Configura os pinos
    pinMode(ANODE_R, OUTPUT);
    pinMode(ANODE_G, OUTPUT);
    pinMode(ANODE_B, OUTPUT);
    pinMode(CATHODE_1, OUTPUT);
    pinMode(CATHODE_2, OUTPUT);
    pinMode(CATHODE_3, OUTPUT);
    pinMode(CATHODE_4, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);

    // Estado inicial: tudo desligado
    digitalWrite(ANODE_R, LOW);
    digitalWrite(ANODE_G, LOW);
    digitalWrite(ANODE_B, LOW);
    turnOffCathodes();

    // Inicializa UART
    Serial_begin(38400);
}

void loop() {
    processSerial();
    updateBuzzer();
    updateDisplay();
}

void turnOffCathodes() {
    digitalWrite(CATHODE_1, HIGH);
    digitalWrite(CATHODE_2, HIGH);
    digitalWrite(CATHODE_3, HIGH);
    digitalWrite(CATHODE_4, HIGH);
}

#define START_BYTE 0xAA
#define MAX_PAYLOAD_LEN 13
unsigned long lastStateChange = 0; // para detecção de timeout

void processSerial() {
    while (Serial_available()) {
        uint8_t b = (uint8_t)Serial_read();
        unsigned long now = millis();
        // Timeout: se ficar preso em um estado >500ms, reinicia e garante que o buzzer esteja desligado
        if (now - lastStateChange > 500) {
            cmdState = 0;
            lastStateChange = now; // Atualiza para evitar reinicializações repetidas
            // Reinicia qualquer tom de buzzer em andamento para evitar congelamento
            buzzerActive = false;
            digitalWrite(BUZZER_PIN, LOW);
        }
        if (cmdState == 0) {
            if (b == START_BYTE) {
                currentCmd = 0; // será definido após o comprimento
                cmdState = 1;
                lastStateChange = now;
            }
        } else if (cmdState == 1) {
            // Byte de comprimento
            payloadLen = b;
            if (payloadLen > MAX_PAYLOAD_LEN) {
                // comprimento inválido, reinicia
                cmdState = 0;
                lastStateChange = now;
            } else {
                payloadIdx = 0;
                cmdState = 2;
                lastStateChange = now;
            }
        } else if (cmdState == 2) {
            // Bytes de payload
            payload[payloadIdx++] = b;
            if (payloadIdx >= payloadLen) {
                // Primeiro byte do payload é o comando
                currentCmd = payload[0];
                // Desloca o payload para remover o byte de comando
                for (uint8_t i = 1; i < payloadLen; i++) {
                    payload[i-1] = payload[i];
                }
                payloadLen = payloadLen - 1;
                payloadIdx = 0;
                executeCommand();
                // Reinicia estado
                cmdState = 0;
                lastStateChange = now;
            }
        }
    }
}

void executeCommand() {
    if (currentCmd == CMD_SET_DISPLAY) {
        // Payload: [R1, G1, B1, R2, G2, B2, R3, G3, B3, R4, G4, B4]
        for (int i = 0; i < 4; i++) {
            ledColors[i][0] = payload[i * 3 + 0]; // R
            ledColors[i][1] = payload[i * 3 + 1]; // G
            ledColors[i][2] = payload[i * 3 + 2]; // B
        }
    } else if (currentCmd == CMD_BUZZER) {
        uint8_t toneVal = payload[0];
        unsigned int duration = (payload[1] << 8) | payload[2];

        if (toneVal > 0) {
            // Mapeia valores conhecidos do Master (devido ao truncamento de byte)
            if (toneVal == 44) buzzerHalfPeriod = 1666; // ~300Hz
            else if (toneVal == 176) buzzerHalfPeriod = 416; // ~1200Hz
            else buzzerHalfPeriod = 500; // 1kHz padrão

            buzzerStartTime = millis();
            buzzerDuration = duration;
            buzzerActive = true;
            buzzerState = false;
        } else {
            buzzerActive = false;
            digitalWrite(BUZZER_PIN, LOW);
        }
    }
}

void updateBuzzer() {
    if (buzzerActive) {
        if (millis() - buzzerStartTime < buzzerDuration) {
            unsigned long now = micros();
            if (now - lastBuzzerToggle >= buzzerHalfPeriod) {
                buzzerState = !buzzerState;
                digitalWrite(BUZZER_PIN, buzzerState ? HIGH : LOW);
                lastBuzzerToggle = now;
            }
        } else {
            buzzerActive = false;
            digitalWrite(BUZZER_PIN, LOW);
        }
    }
}

void updateDisplay() {
    unsigned long now = micros();
    if (now - lastMultiplexTime >= multiplexInterval) {
        // Desliga o cátodo do LED atual
        switch (currentLed) {
            case 0: digitalWrite(CATHODE_1, HIGH); break;
            case 1: digitalWrite(CATHODE_2, HIGH); break;
            case 2: digitalWrite(CATHODE_3, HIGH); break;
            case 3: digitalWrite(CATHODE_4, HIGH); break;
        }

        // Avança para o próximo LED
        currentLed++;
        if (currentLed >= 4) currentLed = 0;

        // Define os ânodos para o novo LED (limiar >127 para LIGADO/DESLIGADO)
        digitalWrite(ANODE_R, ledColors[currentLed][0] > 127 ? HIGH : LOW);
        digitalWrite(ANODE_G, ledColors[currentLed][1] > 127 ? HIGH : LOW);
        digitalWrite(ANODE_B, ledColors[currentLed][2] > 127 ? HIGH : LOW);

        // Liga o cátodo do novo LED
        switch (currentLed) {
            case 0: digitalWrite(CATHODE_1, LOW); break;
            case 1: digitalWrite(CATHODE_2, LOW); break;
            case 2: digitalWrite(CATHODE_3, LOW); break;
            case 3: digitalWrite(CATHODE_4, LOW); break;
        }

        lastMultiplexTime = now;
    }
}
