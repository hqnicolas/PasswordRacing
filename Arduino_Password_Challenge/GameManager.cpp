#include "GameManager.h"

GameManager::GameManager(Player& player1, Player& player2, InputHandler& inputHandler)
  : _player1(player1), _player2(player2), _inputHandler(inputHandler),
    _currentState(STATE_IDLE), _stateStartTime(0) {
}

void GameManager::begin() {
  playIntro();
  resetGame();
}

void GameManager::update() {
  // Read keys
  char key1 = _inputHandler.readPlayer1();
  char key2 = _inputHandler.readPlayer2();
  
  switch (_currentState) {
    case STATE_IDLE:
      // Wait for any key to start
      if (key1 || key2) {
        startCountdown();
      }
      break;

    case STATE_COUNTDOWN:
      // Should not be reached if startCountdown is blocking, 
      // but kept for structure if we move to non-blocking later.
      updateCountdown();
      break;

    case STATE_PLAYING:
      if (key1) {
        if (_player1.processKey(key1)) {
          handleWin(1);
        }
      }
      if (key2) {
        if (_player2.processKey(key2)) {
          handleWin(2);
        }
      }
      break;

    case STATE_GAME_OVER:
      if (millis() - _stateStartTime > 5000) {
        resetGame();
      }
      break;
  }
}

void GameManager::playIntro() {
  // Sequência de Introdução Rítmica
  // Beat 1: Player 1 - Tom baixo + LED Azul Progressivo
  _player1.getLedController().setColor(0, 0, 0, 100);
  _player1.getLedController().playBuzzer(300, 150);
  delay(150);
  
  // Beat 2: Player 2 - Tom alto + LED Vermelho Progressivo
  _player2.getLedController().setColor(0, 100, 0, 0);
  _player2.getLedController().playBuzzer(1200, 150);
  delay(150);
  
  // Beat 3: Player 1 - Tom baixo + 2 LEDs Azuis
  _player1.getLedController().setColor(0, 0, 0, 150);
  _player1.getLedController().setColor(1, 0, 0, 150);
  _player1.getLedController().playBuzzer(300, 150);
  delay(150);
  
  // Beat 4: Player 2 - Tom alto + 2 LEDs Vermelhos
  _player2.getLedController().setColor(0, 150, 0, 0);
  _player2.getLedController().setColor(1, 150, 0, 0);
  _player2.getLedController().playBuzzer(1200, 150);
  delay(150);
  
  // Beat 5: Player 1 - Tom baixo + 3 LEDs Azuis
  _player1.getLedController().setColor(0, 0, 0, 200);
  _player1.getLedController().setColor(1, 0, 0, 200);
  _player1.getLedController().setColor(2, 0, 0, 200);
  _player1.getLedController().playBuzzer(300, 150);
  delay(150);
  
  // Beat 6: Player 2 - Tom alto + 3 LEDs Vermelhos
  _player2.getLedController().setColor(0, 200, 0, 0);
  _player2.getLedController().setColor(1, 200, 0, 0);
  _player2.getLedController().setColor(2, 200, 0, 0);
  _player2.getLedController().playBuzzer(1200, 150);
  delay(150);
  
  // Beat 7: Ambos - Tom baixo + 4 LEDs Azuis
  _player1.getLedController().setAll(0, 0, 255);
  _player2.getLedController().setAll(0, 0, 255);
  _player1.getLedController().playBuzzer(300, 200);
  _player2.getLedController().playBuzzer(300, 200);
  delay(200);
  
  // Beat 8: Ambos - Tom alto + 4 LEDs Vermelhos
  _player1.getLedController().setAll(255, 0, 0);
  _player2.getLedController().setAll(255, 0, 0);
  _player1.getLedController().playBuzzer(1200, 200);
  _player2.getLedController().playBuzzer(1200, 200);
  delay(200);
  
  // Final: Ambos - Tom médio + LEDs Roxos (Ready!)
  _player1.getLedController().setAll(128, 0, 128);
  _player2.getLedController().setAll(128, 0, 128);
  _player1.getLedController().playBuzzer(1000, 400);
  _player2.getLedController().playBuzzer(1000, 400);
  delay(400);
  
  // Fade out
  _player1.getLedController().setAll(0, 0, 0);
  _player2.getLedController().setAll(0, 0, 0);
  delay(300);
}

void GameManager::resetGame() {
  _currentState = STATE_IDLE;
  _player1.reset();
  _player2.reset();
  
  // Reset debounce state
  _inputHandler.resetDebounce();
  
  // Indicate Ready
  _player1.getLedController().setAll(0, 0, 50); // Dim Blue
  _player2.getLedController().setAll(0, 0, 50); // Dim Blue
}

void GameManager::startCountdown() {
  _currentState = STATE_COUNTDOWN;
  _stateStartTime = millis();

  // 3
  _player1.getLedController().setAll(255, 255, 0); // Yellow
  _player2.getLedController().setAll(255, 255, 0)
  delay(500);
  _player1.getLedController().playBuzzer(500, 200);
  _player2.getLedController().playBuzzer(500, 200);
  delay(500);

  // 2
  _player1.getLedController().setAll(255, 255, 0);
  _player2.getLedController().setAll(255, 255, 0);
  delay(500);
  _player1.getLedController().playBuzzer(500, 200);
  _player2.getLedController().playBuzzer(500, 200);
  delay(500);

  // 1
  _player1.getLedController().setAll(255, 255, 0);
  _player2.getLedController().setAll(255, 255, 0);
  delay(500);
  _player1.getLedController().playBuzzer(500, 200);
  _player2.getLedController().playBuzzer(500, 200);
  delay(500);

  // GO
  _player1.getLedController().setAll(0, 255, 0); // Verde
  _player2.getLedController().setAll(0, 255, 0);
  delay(500);
  _player1.getLedController().playBuzzer(1000, 500);
  _player2.getLedController().playBuzzer(1000, 500);
  delay(500);

  _player1.getLedController().setAll(0, 0, 0);
  _player2.getLedController().setAll(0, 0, 0);

  _currentState = STATE_PLAYING;
}

void GameManager::updateCountdown() {
  // Redundante se startCountdown for bloqueante, mas seguro.
}

void GameManager::handleWin(int winner) {
  _currentState = STATE_GAME_OVER;
  _stateStartTime = millis();

  if (winner == 1) {
    _player1.setWinnerEffect();
    _player2.setLoserEffect();
  } else {
    _player2.setWinnerEffect();
    _player1.setLoserEffect();
  }
}
