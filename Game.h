#pragma once
#include "GlobalHeaders.h"
#include <iostream>
#include <fstream>

class Game { // The game
    int score{ 0 };
    int highestScore{ 0 };
public:
    Food food{};
    Snake snake{};
    SoundEffect SFX{};
    SavingSystem memory{};
    Map map{};

    Game() {
        memory.Load(highestScore);
    }

    ~Game() {
        memory.save(highestScore);
    }

    int getScore() const { return score; }
    int getHighestScore() const { return highestScore; }
    void update();
    void changePositionProcesse();
    void draw();
    void scoreSysteme();
    void snakeEatAppel();
    void gameOver();   
    void checkCollision();
};

bool isEventTreger(double intervale);