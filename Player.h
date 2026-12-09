#pragma once
#include <iostream>
#include "raylib.h"
#include "Collider.h"

struct Player {
    Collider collider{3, 18.0f, 22.0f ,12.0f};
    float x = 600.0;
    float y = 355.0;
    float speed = 200.0;
    Texture2D playerTexture{};

    bool LoadPlayerTexture(const char* path);
    void Unload();
};