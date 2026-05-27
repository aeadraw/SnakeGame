#pragma once
#include <deque>
#include "Constants.h"
#include "raylib.h"
#include "Sounds.h"
#include <string>
#include <map>



class Snake { // SNAKE CLASS
    std::map<std::string, Texture2D> snakeTexture{};
public:
    Snake();
    ~Snake();

    // deque let us add from the start and from the end unlike the vector
    std::deque<Vector2D> body{ Vector2D{6, 9},Vector2D{5, 9}, Vector2D{4, 9} }; 
    Vector2D direction{ 1, 0 }; 
    bool inputLocked{ false }; // to prevent the glich of cliking two key quickly

    bool eat{ false };
    bool runnig{ false };

    Texture2D loadSnakeTexture(const std::string &path);    

    void draw();
    void appropriateTexture(const std::string &part, int i, const std::deque<Vector2D> &neighbors);
    void drawBodyPart(const std::string &part, const std::string &heading, int i);

    void update();
    void mouvement(Sound& moveLeft, Sound& moveUp, Sound& moveDown, Sound& moveRight);
    void resete();
};