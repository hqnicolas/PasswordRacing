# Guia de Fiação - Jogo Desafio da Senha Arduino

## Visão Geral
Este documento fornece instruções detalhadas de fiação para conectar todos os componentes ao Arduino Uno.

## Lista de Componentes

### Hardware Necessário
- 1x Arduino Uno
- 1x Teclado Matricial 4x4 com Módulo I2C PCF8574 (Jogador 1)
- 1x Teclado Matricial 4x4 (Direto, Jogador 2)
- 2x Controladores de LED RGB STM8S (Firmware UART) com buzzers integrados
- Fios Jumper
- Protoboard (opcional, para organização)
- Fonte de alimentação externa de 5V (recomendada se usar LEDs brilhantes)

## Barramentos de Comunicação

### Barramento I2C (Teclado Jogador 1)
- **SDA**: Arduino A4
- **SCL**: Arduino A5
- **VCC**: 5V
- **GND**: GND

### Barramento UART (Controladores de LED)
- **TX**: Pino Arduino 1 (Conecta ao RX do STM8)
- **RX**: Pino Arduino 0 (Conecta ao TX do STM8)
- **Nota**: Ambos os controladores compartilham o mesmo barramento UART. Garanta que o código lide com isso ou desconecte um durante a programação.

## Conexões dos Dispositivos

### Teclado Jogador 1 (PCF8574 I2C)
```
Módulo PCF8574 → Arduino
─────────────────────────
VCC  → 5V
GND  → GND
SDA  → A4
SCL  → A5
```
**Endereço I2C**: 0x20 (padrão)

### Controlador de LED Jogador 1 (UART)
```
Controlador STM8S → Arduino
─────────────────────────
VCC  → 5V
GND  → GND
RX (PD5) → Pino 1 (TX)
TX (PD6) → Pino 0 (RX)

**Fiação Interna do LED (STM8S):**
- Anodo Vermelho: PC4
- Anodo Verde: PC5
- Anodo Azul: PA1
- Catodos: PC3, PB4, PB5, PD4
```

### Controlador de LED Jogador 2 (UART)
```
Controlador STM8S → Arduino
─────────────────────────
VCC  → 5V
GND  → GND
RX (PD5) → Pino 1 (TX)
TX (PD6) → Pino 0 (RX)

**Fiação Interna do LED (STM8S):**
- Anodo Vermelho: PC4
- Anodo Verde: PC5
- Anodo Azul: PA1
- Catodos: PC3, PB4, PB5, PD4
```

## Conexões Teclado Direto Jogador 2

### Mapeamento de Pinos
**Nota**: Colunas movidas para 7-10.

```
Teclado 4x4 → Arduino Uno
──────────────────────────
Linha 1 → A0 (Digital 14)
Linha 2 → A1 (Digital 15)
Linha 3 → A2 (Digital 16)
Linha 4 → A3 (Digital 17)
Col 1 → Digital 7
Col 2 → Digital 8
Col 3 → Digital 9
Col 4 → Digital 10
```

### Referência de Pinagem do Teclado
A maioria dos teclados de membrana 4x4 tem 8 pinos na seguinte ordem (esquerda para a direita olhando para o conector):

```
Pino 1: Linha 1
Pino 2: Linha 2
Pino 3: Linha 3
Pino 4: Linha 4
Pino 5: Coluna 1
Pino 6: Coluna 2
Pino 7: Coluna 3
Pino 8: Coluna 4
```

## Considerações de Energia

### Orçamento de Energia
Calcule o consumo total de corrente:
- Arduino Uno: ~50mA
- Módulo PCF8574: ~1mA
- 2x Controladores STM8S: ~10mA cada (ocioso)
- 2x LEDs RGB (por controlador, 4 total): 20mA × 4 = 80mA cada
- **Total**: ~200-300mA (dependendo do brilho do LED)

### Opções de Energia

#### Opção 1: Alimentação USB (Configuração Simples)
```
Cabo USB → Arduino Uno → Todos os componentes via pinos 5V/GND
```
**Usar quando**: Testando com LEDs fracos ou poucos LEDs ativos simultaneamente
**Limite**: ~500mA máx

#### Opção 2: Alimentação Externa (Recomendado)
```
Fonte Externa 5V → Arduino VIN (7-12V) ou pino 5V
                  └→ Todos os componentes
```
**Usar quando**: Usando LEDs brilhantes ou todos os 8 LEDs com brilho total
**Recomendado**: Fonte de alimentação 5V 2A

## Diagrama de Fiação Completo (Formato Texto)

```
                    Arduino Uno
                    ┌─────────┐
                    │         │
            USB/Ext─┤VIN   5V ├─── Trilho 5V ───┬─── PCF8574 VCC
                    │         │                 ├─── LED1 VCC
                    │   GND   ├─── Trilho GND ──┼─── LED2 VCC
                    │         │                 │
                    │    A4   ├─── SDA ─────────┼─── PCF8574 SDA
                    │    A5   ├─── SCL ─────────┼─── PCF8574 SCL
                    │         │                
                    │     1   ├─── TX ──────────┼─── LED1 RX (PD5)
                    │         │                 └─── LED2 RX (PD5)
                    │     0   ├─── RX ──────────┼─── LED1 TX (PD6)
                    │         │                 └─── LED2 TX (PD6)
                    │         │
                    │    A0   ├─── Teclado2 L1
                    │    A1   ├─── Teclado2 L2
                    │    A2   ├─── Teclado2 L3
                    │    A3   ├─── Teclado2 L4
                    │         │
                    │     7   ├─── Teclado2 C1
                    │     8   ├─── Teclado2 C2
                    │     9   ├─── Teclado2 C3
                    │    10   ├─── Teclado2 C4
                    │         │
                    └─────────┘
```

## Montagem Passo-a-Passo

### Passo 1: Preparar Arduino
1. Coloque o Arduino Uno na protoboard ou superfície de trabalho
2. NÃO conecte a energia ainda

### Passo 2: Conectar Barramento I2C (Teclado 1)
1. Conecte VCC/GND ao Arduino 5V/GND
2. Conecte SDA ao A4, SCL ao A5

### Passo 3: Conectar Barramento UART (Controladores de LED)
1. Conecte VCC/GND
2. Conecte RX (PD5) de ambos os controladores ao Pino 11 e 12 (TX)
4. **Nota**: Desconecte esses pinos ao carregar o código para o Arduino.

### Passo 4: Conectar Teclado Jogador 2
1. Conecte pinos de Linha 1-4 ao A0-A3
2. Conecte pinos de Coluna 1-4 ao Digital 7-10
