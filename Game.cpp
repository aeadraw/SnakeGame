#include "Game.h"
#include "raylib.h"
#include <deque>



void Game::draw() {
    food.draw();
    snake.draw();
}

void Game::update() {
    if (snake.runnig) {
        snake.update();
        checkCollision();
    }

}

void Game::changePositionProcesse() {
        food.loadFoodTexture();// add a new appel with random texture
        food.position = food.randomPosition(snake.body);//give it randome position, adding snake body to make sure it wont spawn inside it 
}

void Game::scoreSysteme() {
    if (food.type == "goldenApple") {
        score += 3;
        return;
    }
    ++score;
}

// if the snake ate the apple
void Game::snakeEatAppel() {
    int snakeHead_X{ snake.body[0].x };// just for readabilty
    int snakeHead_Y{ snake.body[0].y };

    if ((snakeHead_X == food.position.x) && 
        (snakeHead_Y == food.position.y)) { 

        //temp
        if (food.type == "goldenApple") {
            PlaySound(SFX.eatGoldenApple);
        }
        else {
            PlaySound(SFX.eatApple);
        }

        scoreSysteme();
        changePositionProcesse();
        snake.eat = true;
    }
};

void Game::gameOver() {
    highestScore = (score > highestScore) ? score : highestScore;
  
    memory.save(highestScore);

    snake.resete();
    snake.runnig = false;    
    changePositionProcesse();
    score = 0;
}

void Game::checkCollision() {
    // To check if the snake hit the wall
    if (snake.body[0].x == cellCount || snake.body[0].x == -1) {
        PlaySound(SFX.hitWall);   
        gameOver();
        return;
    }
    if (snake.body[0].y == cellCount || snake.body[0].y == -1) {
        PlaySound(SFX.hitWall);       
        gameOver();
        return;
    }
    // To check if the snake eat himself
    std::deque<Vector2D> snakeTail{ snake.body };
    snakeTail.pop_front();

    for (const auto& i : snakeTail) {
        if (snake.body[0].x == i.x && snake.body[0].y == i.y) {
            PlaySound(SFX.hitTail);      
            gameOver();
            return;
        }
    }
}

// this was made to slow down the snake speed 
double lastUpdatTime{ 0 };
bool isEventTreger(double intervale) {

    double currentTime{ GetTime() };

    if (currentTime - lastUpdatTime >= intervale) {
        lastUpdatTime = currentTime;
        return true;
    }
    return false;
}

