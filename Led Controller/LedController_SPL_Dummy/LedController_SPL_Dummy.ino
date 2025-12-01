/*
 * Controlador RGB LED STM8S – Versão de Teste Dummy
 *
 * Este sketch verifica as saídas de hardware para quatro LEDs RGB acionados via
 * configuração de cátodo comum. Os cátodos dos LEDs são comutados usando
 * MOSFETs do tipo P‑channel, que ligam quando seu gate é puxado para LOW.
 */

#include <Arduino.h>
#include <stm8s.h>

// Definições de pinos (pinos STM8S)
#define ANODE_R    PC4   // Ânodo Vermelho
#define ANODE_G    PC5   // Ânodo Verde
#define ANODE_B    PA1   // Ânodo Azul
#define CATHODE_1  PC3   // Driver do cátodo LED‑1 (gate P‑MOSFET)
#define CATHODE_2  PB4   // Driver do cátodo LED‑2
#define CATHODE_3  PB5   // Driver do cátodo LED‑3
#define CATHODE_4  PD4   // Driver do cátodo LED‑4
#define BUZZER_PIN PD2   // Buzzer piezo

// Protótipos de funções
void testLEDColor(uint8_t led, bool red, bool green, bool blue);
void turnOffAll();
void testBuzzer();

void setup() {
    // Configura o Clock da CPU para 16 MHz (HSI/1)
    CLK->CKDIVR = 0x00; // Sem divisão

    // Configura todos os pinos como saída
    pinMode(ANODE_R, OUTPUT);
    pinMode(ANODE_G, OUTPUT);
    pinMode(ANODE_B, OUTPUT);
    pinMode(CATHODE_1, OUTPUT);
    pinMode(CATHODE_2, OUTPUT);
    pinMode(CATHODE_3, OUTPUT);
    pinMode(CATHODE_4, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);

    // Garante que tudo esteja desligado no início (cátodos HIGH = MOSFET desligado)
    turnOffAll();

    // Pequena pausa antes de iniciar o padrão de teste
    delay(1000);
}

void loop() {
    // Itera sobre cada LED e acende com cada cor
    for (uint8_t led = 0; led < 4; ++led) {
        // Vermelho
        testLEDColor(led, true, false, false);
        delay(500);
        turnOffAll();
        delay(100);

        // Verde
        testLEDColor(led, false, true, false);
        delay(500);
        turnOffAll();
        delay(100);

        // Azul
        testLEDColor(led, false, false, true);
        delay(500);
        turnOffAll();
        delay(100);
    }

    // Teste do buzzer
    testBuzzer();
    delay(1000);
}

// Acende um único LED com os componentes de cor solicitados
void testLEDColor(uint8_t led, bool red, bool green, bool blue) {
    // Garante um estado limpo (todos MOSFETs desligados)
    turnOffAll();

    // Define cores dos ânodos – HIGH acende a cor para LEDs de cátodo comum
    digitalWrite(ANODE_R, red ? HIGH : LOW);
    digitalWrite(ANODE_G, green ? HIGH : LOW);
    digitalWrite(ANODE_B, blue ? HIGH : LOW);

    // Habilita o cátodo do LED selecionado puxando seu gate P‑MOSFET para LOW
    switch (led) {
        case 0: digitalWrite(CATHODE_1, LOW); break;
        case 1: digitalWrite(CATHODE_2, LOW); break;
        case 2: digitalWrite(CATHODE_3, LOW); break;
        case 3: digitalWrite(CATHODE_4, LOW); break;
    }
}

// Desliga todos os LEDs – ânodos LOW, cátodos HIGH (MOSFET desligado)
void turnOffAll() {
    digitalWrite(ANODE_R, LOW);
    digitalWrite(ANODE_G, LOW);
    digitalWrite(ANODE_B, LOW);
    digitalWrite(CATHODE_1, HIGH);
    digitalWrite(CATHODE_2, HIGH);
    digitalWrite(CATHODE_3, HIGH);
    digitalWrite(CATHODE_4, HIGH);
}

// Beep simples do buzzer (≈1 kHz por ciclos de 100 µs alto/baixo)
void testBuzzer() {
    for (int i = 0; i < 100; ++i) {
        digitalWrite(BUZZER_PIN, HIGH);
        delayMicroseconds(500);
        digitalWrite(BUZZER_PIN, LOW);
        delayMicroseconds(500);
    }
}
