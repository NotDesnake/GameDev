#include <iostream>
#include "raylib.h"
#include <cmath>
#include <vector>
#include <functional>
#include "Collider.h"
#include "Player.h"
#include "Physics.h"
#include <fstream>
#include <string>
#include <cctype>
#include <raymath.h>
bool isHitboxShow = false;
bool isFullScreen = true;

Texture2D InitTexture(const char *path) {
    Texture2D texture = LoadTexture(path);
    if(texture.id == 0) {
        std::cout << "Failed to load texture: " << path;
    }
    SetTextureFilter(texture, TEXTURE_FILTER_BILINEAR);
    return texture;
}

void SwitchScreenMode(int &monitor) {
    float windowRatio = 0.7f;
    ToggleBorderlessWindowed();
    if(!IsWindowState(FLAG_BORDERLESS_WINDOWED_MODE)) {

        int windowModeWidth = (int)(GetMonitorWidth(monitor) * windowRatio);
        int windowModeHeight = (int)(GetMonitorHeight(monitor) * windowRatio);

        int posX = (GetMonitorWidth(monitor) - windowModeWidth)/2;
        int posY = (GetMonitorHeight(monitor) - windowModeHeight)/2;

        ClearWindowState(FLAG_WINDOW_UNDECORATED);
        SetWindowSize(windowModeWidth, windowModeHeight);
        SetWindowPosition(posX, posY);
        isFullScreen = false;
    }
}

int main() {

    // ==== LOAD AND READ MAP ====
    std::ifstream map_file("C:/GameProject/map.txt");
    if(!map_file.is_open()) {
        std::cout << "Failed to load map"; 
        return 1;
    }

    float scale = 2.2f;
    const float exp_sm = 5;

    float dirX=0;
    float dirY=0;

    // === Window setting ===

    int monitor = GetCurrentMonitor();
    unsigned int WindowWidth = 1920; 
    unsigned int WindowHeight = 1080;

    SetConfigFlags(FLAG_VSYNC_HINT);
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(WindowWidth,WindowHeight , "Game");
    WindowWidth = GetMonitorWidth(monitor);
    WindowHeight = GetMonitorHeight(monitor);
    ToggleBorderlessWindowed();

    if(!IsWindowReady()) {
        std::cout << "Window not initialized!";
        return 1;
    }

    // == TEXTURE == 

    Player player;
    player.LoadPlayerTexture("assets/main_hero.png");
    if(player.playerTexture.id == 0) {return 1;}

    Texture2D GrassTileTexture = InitTexture("assets/GrassTile.png");
    Texture2D SandTileTexture = InitTexture("assets/SandTile.png");
    Texture2D WaterTileTexture = InitTexture("assets/WaterTile.png");
    if(GrassTileTexture.id == 0 || SandTileTexture.id == 0 || WaterTileTexture.id == 0) {return 1;}

    int row=0;

    std::vector<std::vector<char>> map = {{}};
    char ch;
    while(map_file.get(ch)) {
        if(ch == '\n') {
            map.push_back({});
            row++;
            continue;
        }
        if(ch != ' ') {
            map[row].push_back(ch);
        }
    }

    int tileSize = static_cast<int>(GrassTileTexture.width * scale);

    // == CAMERA == 
    const float BASE_WIDTH = 1920.0f;
    const float BASE_HEIGHT = 1080.0f;

    float zoom = 1.5f;
    
    float kx = static_cast<float>(BASE_WIDTH / GetMonitorWidth(monitor));
    float ky = static_cast<float>(BASE_HEIGHT / GetMonitorHeight(monitor));
    float k = std::sqrt(kx * ky);

    Camera2D camera;
    camera.offset = {static_cast<float>(WindowWidth/2), static_cast<float>(WindowHeight/2)};
    camera.target = {static_cast<float>(player.x+16), static_cast<float>(player.y+16)};
    camera.rotation = 0;
    camera.zoom = zoom * k;

    float camX = player.x;
    float camY = player.y;

    std::vector<Collider> walls = {Collider(100, 100, 100, 100, false), Collider(200, 200, 300, 300,true)};

    walls[1].onEnter = [](Collider&) {std::cout << "on enter\n";};
    walls[1].onExit = [](Collider&) {std::cout << "on exit\n";};

    int GazeDirection = 1;

    while(!WindowShouldClose()) {
        float deltaTime = static_cast<float>(GetFrameTime()) < 0.01f ? static_cast<float>(GetFrameTime()) : 0.01f;
        float smoothnessCf = 1 - std::exp(-exp_sm*deltaTime);

        dirX = 0;
        dirY = 0;


        if(IsKeyDown(KEY_W)) {dirY-=1;}
        if(IsKeyDown(KEY_S)) {dirY+=1;}
        if(IsKeyDown(KEY_A)) {dirX-=1; GazeDirection = -1;}
        if(IsKeyDown(KEY_D)) {dirX+=1; GazeDirection = 1;}

        if(IsKeyPressed(KEY_F11)) {SwitchScreenMode(monitor);}

        if (IsWindowResized()) {
            camera.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };
        }

        float vector_len = sqrt(dirX * dirX + dirY * dirY);
        if(vector_len > 0) {
        dirX /= vector_len;
        dirY /= vector_len;
        }
        

        float newX = player.x + dirX * player.speed * deltaTime;
        if(isWalkable(player.collider, walls, newX, player.y)) {
            player.x = newX;
        }
        float newY = player.y + dirY * player.speed * deltaTime;
        if(isWalkable(player.collider, walls, player.x, newY)) {
            player.y = newY;
        }


        float dx = player.x - camX;
        float dy = player.y - camY; 

        camX += dx * smoothnessCf;
        camY += dy * smoothnessCf;
        camera.target.x = camX;
        camera.target.y = camY;

        kx = static_cast<float>(GetScreenWidth() / BASE_WIDTH);
        ky = static_cast<float>(GetScreenHeight() / BASE_HEIGHT);
        k = std::sqrt(kx * ky);
        camera.zoom = zoom * k;
        
        for(auto &w : walls) {
            if(w.isTrigger == false) {continue;}
            bool InsideNow = CheckCollisionRecs(player.collider.At(player.x, player.y), w.At(0,0));
            if(InsideNow && !w.wasInside) {if(w.onEnter){w.onEnter(w);}}
            if(InsideNow && w.wasInside) {if(w.onStay){w.onStay(w);}}
            if(!InsideNow && w.wasInside) {if(w.onExit){w.onExit(w);}}
            w.wasInside = InsideNow;
        }

        BeginDrawing();
        ClearBackground(DARKGRAY);
        BeginMode2D(camera); 


        for(int i = 0; i < map.size(); i++) {
            for(int j = 0; j < map[i].size(); j++) {
                switch (map[i][j]) {
                    case '1':
                        DrawTextureEx(GrassTileTexture,{(float)j * GrassTileTexture.width * scale,(float)i * GrassTileTexture.height * scale},0,scale, WHITE);
                        break;
                    case '2':
                        DrawTextureEx(SandTileTexture,{(float)j * SandTileTexture.width * scale,(float)i * SandTileTexture.height * scale},0,scale, WHITE);
                        break;
                    case '3':
                        DrawTextureEx(WaterTileTexture,{(float)j * WaterTileTexture.width * scale,(float)i * WaterTileTexture.height * scale},0,scale, WHITE);
                        break;
                }
            }
        }

        for(auto &w : walls) { DrawRectangleRec(w.At(0,0), WHITE); }

        //Draws the player texture, depending on the direction 
        if(GazeDirection == -1) {DrawTexturePro(player.playerTexture, {0,0,static_cast<float>(-player.playerTexture.width), static_cast<float>(player.playerTexture.height)}, {player.x,player.y,static_cast<float>(player.playerTexture.width * scale), static_cast<float>(player.playerTexture.height * scale)},{0,0}, 0, WHITE);}
        else {DrawTexturePro(player.playerTexture, {0,0,static_cast<float>(player.playerTexture.width), static_cast<float>(player.playerTexture.height)}, {player.x,player.y,static_cast<float>(player.playerTexture.width * scale), static_cast<float>(player.playerTexture.height * scale)},{0,0}, 0, WHITE);}


        if(isHitboxShow) {
            DrawRectangleRec(player.collider.At(player.x, player.y), Fade(WHITE, 0.4f));
        }

        EndMode2D();
        EndDrawing();
    }
    player.Unload();
    UnloadTexture(SandTileTexture);
    UnloadTexture(WaterTileTexture);
    UnloadTexture(GrassTileTexture);
    CloseWindow();
    return 0;
}