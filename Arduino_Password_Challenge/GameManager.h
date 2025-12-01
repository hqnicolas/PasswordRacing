#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include <Arduino.h>
#include "Player.h"
#include "InputHandler.h"
#include "LedController.h"

enum GameState {
  STATE_IDLE,
  STATE_COUNTDOWN,
  STATE_PLAYING,
  STATE_GAME_OVER
};

class GameManager {
public:
  GameManager(Player& player1, Player& player2, InputHandler& inputHandler);
  
  void begin();
  void update();

private:
  Player& _player1;
  Player& _player2;
  InputHandler& _inputHandler;
  
  GameState _currentState;
  unsigned long _stateStartTime;
  
  void resetGame();
  void playIntro();
  void startCountdown();
  void updateCountdown();
  void handleWin(int winner);
};

#endif // GAME_MANAGER_H
