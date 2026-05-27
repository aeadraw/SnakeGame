#include "Food.h"
#include "raylib.h"
#include "Snake.h"

void Food::loadFoodTexture() {
    Image img;

    if (texture.id > 0) {
        UnloadTexture(texture);
    }

    // 5 % chance to get a golden apple
    if (GetRandomValue(1, 100) <= 5) { 
         img = LoadImage("Assets/food/GoldenApple.png");
        type = "goldenApple";
        // score += 3;
    }
    // 95 % chance to get reguler apple
    else {
         img = LoadImage("Assets/food/Apple.png");   
        type = "apple";
        // ++score;
    }
    // upload the textur from the image
    texture = LoadTextureFromImage(img);

    // no more need for the image so we delete it
    UnloadImage(img);

}
// to make sure the apple wont spown inside the snake
bool isAppleInsideSnake(int x, int y, const std::deque<Vector2D> &snakeBody) {
    for (const auto& i : snakeBody) {
        if ( x == i.x && y == i.y) {
            return true;
        }  
    }
    return false;
}

// generate randome position for the apple (min, max)
Vector2D Food::randomPosition(const std::deque<Vector2D> &snakeBody) {
    int x{}, y{};

    do {
         x = GetRandomValue(0, cellCount - 1);
         y = GetRandomValue(0, cellCount - 1);

    } while (isAppleInsideSnake(x, y, snakeBody));

    return Vector2D{ x,y };
}

// (texture, x, y, colore(optionale) )
void Food::draw() const { 
    DrawTexture(texture, offset + position.x * cellSize, offset + position.y * cellSize, WHITE);
}