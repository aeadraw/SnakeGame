#pragma once
#include "raylib.h"

struct SoundEffect {
    Sound hitWall{};
    Sound hitTail{};

    Sound eatApple{};
    Sound eatGoldenApple{};

    Sound moveUp{};
    Sound moveLeft{};
    Sound moveRight{};
    Sound moveDown{};

    // sounds
    SoundEffect() {
        hitWall = LoadSound("SFX/hitWall.mp3");
        hitTail = LoadSound("SFX/hitTail.wav");

        eatApple = LoadSound("SFX/eatApple.wav");
        eatGoldenApple = LoadSound("SFX/eatGoldenApple.wav");

        moveUp = LoadSound("SFX/moveUp.wav");
        moveLeft = LoadSound("SFX/moveLeft.wav");
        moveRight = LoadSound("SFX/moveRight.wav");
        moveDown = LoadSound("SFX/moveDown.wav");
    }
    ~SoundEffect() {
        UnloadSound(hitTail);
        UnloadSound(hitWall);

        UnloadSound(eatApple);
        UnloadSound(eatGoldenApple);

        UnloadSound(moveUp);
        UnloadSound(moveLeft);
        UnloadSound(moveRight);
        UnloadSound(moveDown);
    }
};