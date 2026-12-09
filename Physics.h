#pragma once
#include <iostream>
#include "raylib.h"
#include "Player.h"
#include "Collider.h"


bool isWalkable(const Collider &object,std::vector<Collider> &walls ,float posX, float posY);
