#include "Snake.h"
#include "raylib.h"
#include "Sounds.h"

Snake::Snake() {
    snakeTexture["head_Right"] = loadSnakeTexture("Assets/snake/head_right.png");
    snakeTexture["head_Left"] = loadSnakeTexture("Assets/snake/head_left.png");
    snakeTexture["head_up"] = loadSnakeTexture("Assets/snake/head_up.png");
    snakeTexture["head_down"] = loadSnakeTexture("Assets/snake/head_down.png");

    snakeTexture["body_up"] = loadSnakeTexture("Assets/snake/body_up.png");
    snakeTexture["body_down"] = loadSnakeTexture("Assets/snake/body_down.png");
    snakeTexture["body_Left"] = loadSnakeTexture("Assets/snake/body_left.png");
    snakeTexture["body_Right"] = loadSnakeTexture("Assets/snake/body_right.png");

    snakeTexture["corner_downRight"] = loadSnakeTexture("Assets/snake/corner_downRight.png");
    snakeTexture["corner_downLeft"] = loadSnakeTexture("Assets/snake/corner_downLeft.png");
    snakeTexture["corner_upRight"] = loadSnakeTexture("Assets/snake/corner_upRight.png");
    snakeTexture["corner_upLeft"] = loadSnakeTexture("Assets/snake/corner_upLeft.png");

    snakeTexture["tail_up"] = loadSnakeTexture("Assets/snake/tail_up.png");
    snakeTexture["tail_down"] = loadSnakeTexture("Assets/snake/tail_down.png");
    snakeTexture["tail_Left"] = loadSnakeTexture("Assets/snake/tail_left.png");
    snakeTexture["tail_Right"] = loadSnakeTexture("Assets/snake/tail_right.png");
}

Snake::~Snake() {
    for (const auto& [name, texture] : snakeTexture) {
        UnloadTexture(texture);
    }
}

void Snake::draw() { // making the snake body 

    for (int i{ 0 }; i < body.size(); ++i) {
        if (i == 0) {
            appropriateTexture("head_", 0, { body[1] });
        }           
        else if (i == body.size()-1) {
            appropriateTexture("tail_", i, { body[i - 1] });
        }
        else if( body[i-1].x != body[i+1].x && body[i - 1].y != body[i + 1].y) {

            appropriateTexture("corner_", i,{body[i - 1], body[i + 1]});
        }
        else {
            appropriateTexture("body_", i, { body[i - 1] });
        }
    }
}

void Snake::appropriateTexture(const std::string &part, int i, const std::deque<Vector2D> &neighbors) {
    std::string finelHeading{};
    std::string vertical{};
    std::string horizontal{};

    for (const auto& n : neighbors) {
        if (n.y < body[i].y) {
            vertical = (part != "head_") ? "up" : "down";
        }
        else if (n.y > body[i].y) {
            vertical = (part != "head_") ? "down" : "up";
        }
        if (n.x < body[i].x) {
            horizontal = (part != "head_") ? "Left" : "Right";
        }
        else if (n.x > body[i].x) {
            horizontal = (part != "head_") ? "Right" : "Left";
        }
    }

    finelHeading = vertical + horizontal;

    drawBodyPart(part, finelHeading, i);
    return;

}

void Snake::drawBodyPart(const std::string& part, const std::string& heading, int i) {

    std::string partName{ part + heading };

    int X{offset + body[i].x * cellSize};
    int Y{offset + body[i].y * cellSize};

    DrawTexture(snakeTexture[partName],X, Y, WHITE);
}

Texture2D Snake::loadSnakeTexture(const std::string &path) {

    Image img{LoadImage(path.c_str())};

    Texture2D texture{ LoadTextureFromImage(img) };

    UnloadImage(img);

    return texture;
}

void Snake::resete() {
    body = { Vector2D{6, 9},Vector2D{5, 9}, Vector2D{4, 9} };
    direction = { 1, 0 };
}

void Snake::update() { // mecanique of mouvement / eating 

    body.push_front(body[0] + direction);

    if (eat) {
        eat = false;
    }
    else {
        body.pop_back();
    }
    inputLocked = false;
}

void Snake::mouvement(Sound &moveLeft,Sound &moveUp,Sound &moveDown,Sound &moveRight) { // controle 

    if (!inputLocked && (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) && direction.y != 1) {
        direction = { 0,-1 };
        PlaySound(moveUp);
        inputLocked = true;
        runnig = true;
    }
    if (!inputLocked && (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) && direction.y != -1) {
        direction = { 0,1 };
        PlaySound(moveUp);
        inputLocked = true;
        runnig = true;
    }
    if (!inputLocked && (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) && direction.x != 1) {
        direction = { -1,0 };
        PlaySound(moveUp);
        inputLocked = true;
        runnig = true;
    }
    if (!inputLocked && (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) && direction.x != -1) {
        direction = { 1,0 };
        PlaySound(moveUp);
        inputLocked = true;
        runnig = true;
    }
}

