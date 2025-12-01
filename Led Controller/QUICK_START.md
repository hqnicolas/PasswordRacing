# Guia de Início Rápido - Controlador de LED (Versão UART)

## Pré-requisitos
- ✅ Arduino IDE instalado
- ✅ sduino (STM8 Arduino) instalado
- ✅ Programador ST-LINK conectado
- ✅ Hardware STM8S103F3 pronto

## Configuração de Pinos (Versão UART)
| Função | Pino | Tipo | Conexão |
|----------|-----|------|------------|
| Ânodo Vermelho | PC4 | Saída | LED Vermelho |
| Ânodo Verde | PC5 | Saída | LED Verde |
| Ânodo Azul | PA1 | Saída | LED Azul |
| Cátodo LED 1 | PC3 | Saída | LED 1 Comum |
| Cátodo LED 2 | PB4 | Saída | LED 2 Comum |
| Cátodo LED 3 | PB5 | Saída | LED 3 Comum |
| Cátodo LED 4 | PD4 | Saída | LED 4 Comum |
| Buzzer | PD2 | Saída | Buzzer piezo |
| UART RX | PD5 | Entrada | Conectar ao TX do host |

## Guia de Fiação (UART ↔ STM8)
```
Arduino (UART)  ←→  STM8 (UART)
TX (Serial)    →  PD5 (RX)   // Conectar ao pino RX do STM8 (RX Serial padrão)
GND            ↔  GND
```

## Teste com Arduino Master (UART)
Use o sketch incluído `LedControllerMaster.ino` ou este exemplo:

## Especificações de Performance
- **Taxa de Baud:** 9600 (confiável para conexões lentas)
- **Taxa de Atualização:** ~60 Hz (multiplexado)
- **Profundidade de Cor:** R ou G ou B
- **Tempo de Resposta:** < 100 ms após comando UART