#pragma once
#include <iostream>
#include "raylib.h"
#include "Collider.h"
#include "Animation.h"

struct Player {
    Collider collider{8, 20, 25.0f ,12.0f};
    Animation idle;
    float x = 600.0;
    float y = 355.0;
    float speed = 200.0;
    Texture2D playerTexture{};
};