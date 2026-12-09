#include <iostream>
#include "raylib.h"
#include "Player.h"


bool Player::LoadPlayerTexture(const char* path) {
        playerTexture = LoadTexture(path);
        SetTextureFilter(playerTexture, TEXTURE_FILTER_POINT);
        if(playerTexture.id == 0) {
            std::cout << "Failed to load texture";
        return false;
        }
        return true;

}

void Player::Unload() {
    UnloadTexture(playerTexture);
}