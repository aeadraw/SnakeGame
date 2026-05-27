#pragma once
#include "raylib.h"

struct Map {
	Texture2D ground{LoadTexture("Assets/map/ground.png")};
	Texture2D wall {LoadTexture("Assets/map/wall.png")}; 

	~Map() {
		UnloadTexture(ground);
		UnloadTexture(wall);
	}

	void drawGround() const {
		DrawTexture(ground, 0, 0, WHITE);
	}
	void drawWall() const {
		DrawTexture(wall, 0, 0, WHITE);
	}
	
};
