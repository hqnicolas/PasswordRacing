# Arquitetura do Sistema - Desafio da Senha Arduino


## Arquitetura de Software

```
┌────────────────────────────────────────────────────────┐
│           Arduino_Password_Challenge.ino               │
│                  (Loop Principal do Jogo)              │
│                                                        │
│  ┌──────────────┐  ┌──────────────┐                  │
│  │Máquina Estado│  │Lógica do Jogo│                  │
│  ├──────────────┤  ├──────────────┤                  │
│  │ OCIOSO       │  │ Validação    │                  │
│  │ CONTAGEM     │  │ de Senha     │                  │
│  │ JOGANDO      │  │ Vitória/Der. │                  │
│  │ FIM_DE_JOGO  │  │ Reiniciar    │                  │
│  └──────────────┘  └──────────────┘                  │
│          │                 │                          │
│          └────────┬────────┘                          │
│                   ▼                                   │
│     ┌─────────────────────────────┐                  │
│     │     Classe Player (x2)      │                  │
│     ├─────────────────────────────┤                  │
│     │ - Buffer de Entrada         │                  │
│     │ - Verificação de Senha      │                  │
│     │ - Exibição Progresso LED    │                  │
│     │ - Gerenciamento de Estado   │                  │
│     └────────────┬────────────────┘                  │
│                  │                                    │
│                  ▼                                    │
│     ┌─────────────────────────────┐                  │
│     │     Classe LedController    │                  │
│     ├─────────────────────────────┤                  │
│     │ - Protocolo UART            │                  │
│     │ - Controle de Cor LED       │                  │
│     │ - Comandos do Buzzer        │                  │
│     │ - Gerenciamento Dispositivo │                  │
│     └─────────────────────────────┘                  │
│                  │                                    │
└──────────────────┼────────────────────────────────────┘
                   │
                   ▼
        ┌──────────────────────┐
        │  Drivers de Hardware │
        ├──────────────────────┤
        │   Wire.h (I2C)       │
        │   SoftwareSerial.h   │
        │   Keypad.h           │
        └──────────────────────┘
```

## Diagrama de Fluxo de Dados

```
┌──────────┐                ┌──────────┐
│ Jogador 1│                │ Jogador 2│
│ Teclado  │                │ Teclado  │
│ (I2C)    │                │ (Direto) │
└────┬─────┘                └────┬─────┘
     │                           │
     │ Pressionar Tecla          │ Pressionar Tecla
     ▼                           ▼
┌─────────────────────────────────────────┐
│         Loop Principal Arduino          │
│                                         │
│  ┌────────────────────────────────┐    │
│  │  getKeyPlayer1() / getKey()    │    │
│  └─────────────┬──────────────────┘    │
│                │                        │
│                ▼                        │
│  ┌────────────────────────────────┐    │
│  │      processKey()              │    │
│  │  - Adicionar ao buffer         │    │
│  │  - Verificar senha             │    │
│  │  - Atualizar feedback          │    │
│  └─────────────┬──────────────────┘    │
│                │                        │
│                ▼                        │
│  ┌────────────────────────────────┐    │
│  │  Player.updateProgress()       │    │
│  └─────────────┬──────────────────┘    │
│                │                        │
└────────────────┼────────────────────────┘
                 │
                 ▼
      ┌────────────────────┐
      │ Led Controller     │
      │ - setLED()         │
      │ - playBuzzer()     │
      └────────┬───────────┘
               │
               ▼
        ┌──────────────┐
        │ Feedback     │
        │ Visual e     │
        │ Sonoro       │
        └──────────────┘
```

## Transições de Estado

```
┌─────────┐
│ OCIOSO  │ ◄─────────────────────────┐
└────┬────┘                           │
     │                                │
     │ Pressionar Qualquer Tecla      │
     ▼                                │
┌──────────────┐                      │
│   CONTAGEM   │                      │
│  (3-2-1-VAI!)│                      │
└──────┬───────┘                      │
       │                              │
       │ Após 3 segundos              │
       ▼                              │
┌──────────────┐                      │
│   JOGANDO    │                      │
│   (Ativo)    │                      │
└──────┬───────┘                      │
       │                              │
       │ Senha Correta                │
       ▼                              │
┌──────────────┐                      │
│ FIM_DE_JOGO  │                      │
│(Mostrar Res.)│──────────────────────┘
└──────────────┘    Após 5 segundos
```

## Mapa de Endereços I2C

```
┌──────────┬────────────────────────────────┐
│ Endereço │ Dispositivo                    │
├──────────┼────────────────────────────────┤
│ 0x20     │ Teclado Jogador 1 (PCF8574)    │
└──────────┴────────────────────────────────┘
```

## Alocação de Pinos

```
Pinos Arduino Uno:
┌──────────┬────────────────────────────────┐
│ Pino     │ Função                         │
├──────────┼────────────────────────────────┤
│ 0 (RX)   │ UART RX (TX do Controlador LED)│
│ 1 (TX)   │ UART TX (RX do Controlador LED)│
│ 7        │ Teclado Jogador 2 Col 1        │
│ 8        │ Teclado Jogador 2 Col 2        │
│ 9        │ Teclado Jogador 2 Col 3        │
│ 10       │ Teclado Jogador 2 Col 4        │
│ A0       │ Teclado Jogador 2 Lin 1        │
│ A1       │ Teclado Jogador 2 Lin 2        │
│ A2       │ Teclado Jogador 2 Lin 3        │
│ A3       │ Teclado Jogador 2 Lin 4        │
│ A4       │ I2C SDA (Teclado Jogador 1)    │
│ A5       │ I2C SCL (Teclado Jogador 1)    │
└──────────┴────────────────────────────────┘
```

## Estimativa de Uso de Memória

```
┌─────────────────┬──────────┬────────────────┐
│ Componente      │ RAM (B)  │ Flash (B)      │
├─────────────────┼──────────┼────────────────┤
│ Core + Serial   │ ~200     │ ~1500          │
│ Wire (I2C)      │ ~200     │ ~1000          │
│ Libs Teclado    │ ~100     │ ~1500          │
│ Lógica do Jogo  │ ~100     │ ~2000          │
├─────────────────┼──────────┼────────────────┤
│ Total (Aprox)   │ ~600     │ ~6000          │
└─────────────────┴──────────┴────────────────┘
Muito espaço para expansão! (Uno tem 2KB RAM, 32KB Flash)
```

## Protocolo de Comando (Controlador LED I2C)

```
┌──────────┬─────────────────────────────────┐
│ Comando  │ Formato                         │
├──────────┼─────────────────────────────────┤
│ 0x01     │ Definir Cor: [LED_ID, R, G, B]  │
│ 0x02     │ Definir Todos: [R, G, B]        │
│ 0x03     │ Buzzer:    [Tom, DurH, DurL]    │
└──────────┴─────────────────────────────────┘
```

## Diagrama de Tempo (Jogo Típico)

```
Tempo →
0s      1s      2s      3s      4s      5s      6s      7s
│       │       │       │       │       │       │       │
OCIOSO──┤3──────┤2──────┤1──────┤VAI!───┤JOGA───┤VENCE──┤OCIOSO
        │       │       │       │       │       │       │
        └───Contagem────────────┘       └──Jogo─┘       └─Reiniciar
        
Ações do Usuário:
        Aperta  Digita  Digita  Digita  Envia
        Início  tecla   tecla   tecla   (#)
         ↓       ↓       ↓       ↓       ↓
        ┌───────────────────────────────┐
        │      Período Ativo do Jogo    │
        └───────────────────────────────┘
```

---

**Legenda:**
- `┌─┐` Bordas da caixa
- `─│` Conexões
- `▼►` Direção do fluxo de dados
- `◄` Fluxo de retorno
