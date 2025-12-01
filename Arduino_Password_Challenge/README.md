# Jogo Desafio da Senha Arduino - 2 Jogadores

## Visão Geral
Este é um jogo competitivo de entrada de senha para 2 jogadores usando um Arduino Uno como controlador mestre.

## Funcionalidades
- **Modo Corrida**: O primeiro jogador a inserir a senha correta vence
- **Feedback Visual**: Indicadores de progresso com LEDs RGB para cada jogador
- **Feedback Sonoro**: Sons de buzzer para pressionamento de teclas, sucesso e erros
- **Métodos de Entrada Duplos**: 
  - Jogador 1: Teclado I2C (PCF8574)
  - Jogador 2: Teclado Matricial Direto

## Requisitos de Hardware

### Controlador Mestre
- Arduino Uno (ou compatível)

### Jogador 1
- Teclado Matricial 4x4 com Adaptador I2C PCF8574 (Endereço: 0x27)
- Controlador de LED UART RGB STM8S com Buzzer

### Jogador 2
- Teclado Matricial 4x4 (Conexão direta)
- Controlador de LED UART RGB STM8S com Buzzer

#### Layout do Teclado
```
[1] [2] [3] [A]
[4] [5] [6] [B]
[7] [8] [9] [C]
[*] [0] [#] [D]
```

## Dependências de Software

Instale estas bibliotecas via Gerenciador de Bibliotecas do Arduino:

1. **I2CKeyPad** por Rob Tillaart - Para o teclado I2C
2. **Keypad** por Mark Stanley & Alexander Brevig - Para o teclado direto

## Instalação

1. Copie toda a pasta `Arduino_Password_Challenge` para o seu sketchbook do Arduino
2. Instale as bibliotecas necessárias
3. Abra `Arduino_Password_Challenge.ino` na IDE do Arduino
4. Verifique se os endereços I2C correspondem ao seu hardware (edite as constantes se necessário)
5. Carregue para o Arduino Uno

## Configuração

Edite estas constantes no arquivo `.ino`:

```cpp

const uint8_t KEYPAD1_ADDR = 0x27;   // Teclado do Jogador 1
```

## Como Jogar

1. **Ligar** - LEDs mostram estado ocioso (azul fraco)
2. **Pressione qualquer tecla** para iniciar a contagem regressiva (3-2-1-VAI!)
3. **Digite a senha** usando o teclado:
   - Digite os caracteres (0-9, A-D)
   - Pressione `*` para apagar (backspace)
   - Pressione `#` para enviar
4. **LEDs mostram o progresso** - Mais LEDs acendem conforme você digita
5. **A primeira entrada correta vence!**

## Feedback dos LEDs

- **Azul Fraco**: Ocioso/aguardando
- **Verde**: Digitando/progresso
- **Verde Brilhante**: Vencedor!
- **Vermelho**: Perdedor
- **Laranja**: Senha incorreta

## Feedback do Buzzer

- **Bip curto**: Pressionamento de tecla
- **Tom de sucesso**: Senha correta
- **Tom de erro**: Senha incorreta


## Ideias de Personalização

- Alterar o comprimento da senha (edite `MAX_PASSWORD_LENGTH`)
- Adicionar níveis de dificuldade com limites de tempo
- Múltiplas rodadas com contagem de pontuação
- Geração aleatória de senha
- Modo torneio melhor de 3
