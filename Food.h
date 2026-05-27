#pragma once
#include <string>
#include "Constants.h"
#include "Snake.h"


class Food { // FOOD CLASS
public:   
    std::string_view type{ " " };
    Snake snake{};
    Vector2D position{ randomPosition(snake.body)};
    Texture2D texture{};

    Food() { loadFoodTexture(); }

    void loadFoodTexture();// to load an image NOTE: dont use "\" use this instead "/"
    Vector2D randomPosition(const std::deque<Vector2D> &snakeBody);
    void draw() const; 

    ~Food() { UnloadTexture(texture); }
};
