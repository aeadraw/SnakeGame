#pragma once
#include "raylib.h"

constexpr Color green{ 143,184,52,255 }; // defining color
constexpr Color darkgreen{ 41,63,33,255 };

constexpr int cellSize{ 30 };
constexpr int cellCount{ 15 };

constexpr int height{ cellCount * cellSize };
constexpr int width{ cellCount * cellSize };

constexpr int offset{ 70 };

struct Vector2D { // MAP CLASS
    int x;
    int y;

    Vector2D operator + (const Vector2D& other) {
        return Vector2D{ x + other.x, y + other.y };
    }
};