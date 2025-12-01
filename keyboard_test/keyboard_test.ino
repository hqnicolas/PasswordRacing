#include <Wire.h>
#include <I2CKeyPad.h>

// Framework de Asserção Simples para Arduino Serial
void assertEqual(long expected, long actual, const char* name) {
  if (expected == actual) {
    Serial.print("[PASS] ");
    Serial.print(name);
    Serial.println();
  } else {
    Serial.print("[FALHA] ");
    Serial.print(name);
    Serial.print(" Esperado: ");
    Serial.print(expected);
    Serial.print(" Atual: ");
    Serial.println(actual);
  }
}

void assertEqualChar(char expected, char actual, const char* name) {
  if (expected == actual) {
    Serial.print("[PASS] ");
    Serial.print(name);
    Serial.println();
  } else {
    Serial.print("[FALHA] ");
    Serial.print(name);
    Serial.print(" Esperado: '");
    Serial.print(expected);
    Serial.print("' Atual: '");
    Serial.print(actual);
    Serial.println("'");
  }
}

// --- Configuração ---
const uint8_t KEYPAD_ADDRESS = 0x20; // Padrão, mude se necessário
I2CKeyPad keyPad(KEYPAD_ADDRESS);

void setup() {
  Serial.begin(38400);
  while (!Serial);
  Serial.println("Iniciando Teste do Teclado...");

  Wire.begin();

  // --- Escanear Endereço do Teclado ---
  Serial.println("Escaneando endereços I2C...");
  uint8_t addresses[] = {0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 
                         0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F};
  uint8_t foundAddr = 0;
  for (int i = 0; i < 16; i++) {
    Wire.beginTransmission(addresses[i]);
    if (Wire.endTransmission() == 0) {
      Serial.print("Dispositivo I2C encontrado em 0x");
      Serial.println(addresses[i], HEX);
      foundAddr = addresses[i];
      break; 
    }
  }

  if (foundAddr != 0) {
    if (foundAddr != KEYPAD_ADDRESS) {
       Serial.print("Atualizando endereço do Teclado para 0x");
       Serial.println(foundAddr, HEX);
       keyPad = I2CKeyPad(foundAddr);
    }
  } else {
    Serial.println("Nenhum dispositivo I2C encontrado!");
  }
  
  // --- Constantes de Teste ---
  Serial.println("\n--- Testando Constantes ---");
  assertEqual(16, I2C_KEYPAD_NOKEY, "I2C_KEYPAD_NOKEY");
  assertEqual(17, I2C_KEYPAD_FAIL, "I2C_KEYPAD_FAIL");
  assertEqual(255, I2C_KEYPAD_THRESHOLD, "I2C_KEYPAD_THRESHOLD");
  assertEqual(44, I2C_KEYPAD_4x4, "I2C_KEYPAD_4x4");

  // --- Testar Conexão ---
  Serial.println("\n--- Testando Conexão ---");
  if (keyPad.begin()) {
    Serial.println("[PASS] keyPad.begin() - Dispositivo Encontrado");
  } else {
    Serial.println("[FALHA] keyPad.begin() - Dispositivo NÃO Encontrado (Verifique Fiação/Endereço)");
  }
  
  if (keyPad.isConnected()) {
    Serial.println("[PASS] keyPad.isConnected()");
  } else {
    Serial.println("[FALHA] keyPad.isConnected()");
  }

  // --- Testar Construtor/Estado Inicial ---
  Serial.println("\n--- Testando Estado Inicial ---");
  assertEqual(I2C_KEYPAD_NOKEY, keyPad.getLastKey(), "LastKey Inicial deve ser NOKEY");

  // --- Testar Modo ---
  Serial.println("\n--- Testando Definição de Modo ---");
  assertEqual(I2C_KEYPAD_4x4, keyPad.getKeyPadMode(), "Modo Padrão 4x4");
  


  // --- Testar Mapa de Teclas ---
  Serial.println("\n--- Testando Mapa de Teclas ---");
  char keymap[19] = "123A456B789C*0#DNF";
  keyPad.loadKeyMap(keymap);
  Serial.println("[PASS] loadKeyMap()");
  assertEqualChar('N', keyPad.getLastChar(), "LastChar após carregar deve ser 'N' (NOKEY mapeado)");

  // --- Testar Debounce ---
  Serial.println("\n--- Testando Debounce ---");
  assertEqual(0, keyPad.getDebounceThreshold(), "Debounce Padrão 0");
  keyPad.setDebounceThreshold(100);
  assertEqual(100, keyPad.getDebounceThreshold(), "Definir Debounce 100");
  keyPad.setDebounceThreshold(0); // Restore

  Serial.println("\n--- Testes Completos ---");
  Serial.println("Entrando no Modo Interativo. Pressione teclas no teclado...");
}

void loop() {
  // Loop Interativo
  if (keyPad.isPressed()) {
    char key = keyPad.getChar();
    int rawKey = keyPad.getLastKey();
    
    if (rawKey != I2C_KEYPAD_NOKEY && rawKey != I2C_KEYPAD_FAIL) {
      Serial.print("Tecla Pressionada: ");
      Serial.print(key);
      Serial.print(" (Bruto: ");
      Serial.print(rawKey);
      Serial.println(")");
    } else if (rawKey == I2C_KEYPAD_FAIL) {
      Serial.println("Erro: I2C_KEYPAD_FAIL");
    }
    delay(100); // Debounce simples para exibição
  }
}
