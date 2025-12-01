#ifndef PLAYER_H
#define PLAYER_H

#include <Arduino.h>
#include "LedController.h"

class Player {
public:
    Player(LedController& controller, const char* password);
    
    // Reiniciar estado do jogador para novo jogo
    void reset();
    bool processKey(char key);
    bool hasWon() const;
    
    // Acionar efeitos visuais/sonoros
    void setWinnerEffect();
    void setLoserEffect();
    void update();
    
    // Accessor para LED Controller
    LedController& getLedController();

private:
    LedController& _controller;
    const char* _password;
    char _inputBuffer[5];
    byte _inputIndex;
    bool _won;
    
    void updateLeds();
    void clearInput();
};

#endif
