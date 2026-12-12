#pragma once
#include <iostream>
#include "raylib.h"

struct Animation {
    Texture2D animTexture{}; //texture with animation frames
    int framesQuantity = 1; // Number of frames in an animation
    float OneShotTime = 0.1f; // Duration of a single frame
    int frameNum = 0; // Current frame number
    float timer = 0; // timer: how much time has elapsed since the last frame change

    bool Load(const char* path, int framesQuantity, float OneShotTime) {
        animTexture = LoadTexture(path);
        SetTextureFilter(animTexture, TEXTURE_FILTER_POINT);
        if(animTexture.id == 0) {
            std::cout << "Failed to load texture";
        return false;
        }
        this->framesQuantity = framesQuantity;
        this->OneShotTime = OneShotTime;
        return true;
    }

    bool Update(float deltaTime) {
        timer += deltaTime;
        if(timer >= OneShotTime) {
            frameNum = (frameNum + 1) % framesQuantity;
            timer -= OneShotTime;
            return true;
        }
        return false;
    }

    void Draw(Rectangle dest, int GazeDirection) {
        Rectangle source = {(float)frameNum * (animTexture.width/framesQuantity),0,(float)animTexture.width/framesQuantity, (float)animTexture.height};
        if(GazeDirection == 1) {
        DrawTexturePro(animTexture, source, dest,{0,0},0,WHITE);
        } 
        else {
            DrawTexturePro(animTexture, {(float)frameNum * (animTexture.width/framesQuantity),0,-((float)animTexture.width/framesQuantity), (float)animTexture.height}, dest,{0,0},0,WHITE);
        }
    }

    void Unload() {
        UnloadTexture(animTexture);
    }
};