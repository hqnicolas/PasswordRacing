#include "Player.h"

Player::Player(LedController& controller, const char* password) 
    : _controller(controller), _password(password), _inputIndex(0), _won(false) {
    memset(_inputBuffer, 0, sizeof(_inputBuffer));
}

void Player::reset() {
    _inputIndex = 0;
    _won = false;
    memset(_inputBuffer, 0, sizeof(_inputBuffer));
    _controller.setAll(0, 0, 0); // Desligar LEDs
}

void Player::clearInput() {
    _inputIndex = 0;
    memset(_inputBuffer, 0, sizeof(_inputBuffer));
    updateLeds();
}

bool Player::processKey(char key) {
    if (_won) return true;

    if (key == '#') {
        // Enviar
        if (strcmp(_inputBuffer, _password) == 0) {
            _won = true;
            return true;
        } else {
            // Senha incorreta
            _controller.playBuzzer(300, 300); // Tom baixo
            _controller.setAll(255, 0, 0); // Piscar Vermelho
            _controller.setAll(0, 0, 0);
            clearInput();
            return false;
        }
    } else if (key == '*') {
        // Limpar
        clearInput();
        _controller.playBuzzer(600, 50);
    } else {
        // Adicionar char
        if (_inputIndex < 4) {
            _inputBuffer[_inputIndex++] = key;
            _controller.playBuzzer(1000, 50); // Clique de tecla
            updateLeds();
        } else {
            // Buffer cheio
            _controller.playBuzzer(300, 100);
        }
    }
    return false;
}

void Player::updateLeds() {
    // Mostrar progresso: 1 LED por caractere inserido
    // LEDs são 0-3.
    // Se inputIndex é 1, LED 0 LIGADO.
    // Se inputIndex é 2, LED 0, 1 LIGADO.
    
    for (int i = 0; i < 4; i++) {
        if (i < _inputIndex) {
            _controller.setColor(i, 0, 0, 255); // Azul para dígitos ativos
        } else {
            _controller.setColor(i, 0, 0, 0);
        }
    }
}

bool Player::hasWon() const {
    return _won;
}

void Player::setWinnerEffect() {
    _controller.setAll(0, 255, 0); // Verde
    _controller.playBuzzer(1200, 100);
    delay(100);
    _controller.playBuzzer(1500, 300);
}

void Player::setLoserEffect() {
    _controller.setAll(255, 0, 0); // Vermelho
    _controller.playBuzzer(300, 500);
}

void Player::update() {
    // Placeholder para animações não-bloqueantes
}

LedController& Player::getLedController() {
    return _controller;
}
