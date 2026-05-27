
#include "Game.h"
#include "Sounds.h"
#include <iostream>
#include <ctime>

int main() {
    InitWindow(2 * offset + height,2 * offset + width, "Snake game"); // height wedth and title

    Image logo = LoadImage("Assets/Logo.png");
    SetWindowIcon(logo);
    UnloadImage(logo);

    SetTargetFPS(60); // 60 fps

    SetRandomSeed(static_cast<unsigned int>(time(0)));
    InitAudioDevice();

    Game game{};

    while (!WindowShouldClose()) { // the game loop, stops when I click on "close"
        BeginDrawing();

        ClearBackground(RAYWHITE); // the bg color

        game.map.drawGround();

        game.draw();// Putting the game assets texture

        game.map.drawWall();

        game.snakeEatAppel(); // to change it position if it got eaten

        // scor
        DrawText(TextFormat("%i", game.getScore()), 106, 10, 20, darkgreen);
        // hightscore
        DrawText(TextFormat("%i", game.getHighestScore()), 203, 608 + offset, 20, darkgreen);

        if (isEventTreger(0.2)) {// to slow down the mouvement of the snake
            game.update();
        }  
        game.snake.mouvement(game.SFX.moveLeft, game.SFX.moveUp, game.SFX.moveDown, game.SFX.moveRight);

        EndDrawing();

    }
  
    CloseAudioDevice();

    CloseWindow();
    return 0;
}