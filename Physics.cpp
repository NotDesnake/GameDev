#include <iostream>
#include "raylib.h"
#include "Player.h"
#include "Collider.h"

bool isWalkable(const Collider &object,std::vector<Collider> &walls ,float posX, float posY) {
    Rectangle hb = object.At(posX, posY);
    for (Collider& w : walls) {
        if (w.isTrigger) continue;          
        if (CheckCollisionRecs(hb, w.At(0,0))) return false;
    }
    return true;
}