#pragma once
#include <iostream>
#include <functional>
#include "raylib.h"

struct Collider {
    bool isTrigger = false;
    bool wasInside = false;
    float OffX = 0, OffY = 0, w = 0, h = 0; 

    std::function<void(Collider&)> onEnter, onStay, onExit;

    Rectangle At(float posX, float posY) const {
        return Rectangle{posX + OffX, posY + OffY, w, h};
    }

    Collider(float offX, float offY, float width, float height, bool trigger = false) {
        OffX = offX;
        OffY = offY;
        w = width;
        h = height;
        isTrigger = trigger;
    }
};