#include "paletka.h"
#include "raylib.h"


Paddle::Paddle() : upKey(KEY_W), downKey(KEY_S) {
    width = 25;
    height = 120;
    speed = 4;
    x = 0;
    y = 0;
}


Paddle::Paddle(int upKey, int downKey, float startX, float startY)
    : upKey(upKey), downKey(downKey) {
    width = 25;
    height = 120;
    speed = 3;
    x = startX;
    y = startY;
}

void Paddle::Draw() {
    DrawRectangleRounded(Rectangle{ x, y, width, height }, 0.75, 0, WHITE);
    //DrawRectangle(x, y, width, height, WHITE);
    //DrawLine(x, y, x, y + height, WHITE);
}

void Paddle::Update() {
    if (IsKeyDown(upKey)) {
        y -= speed;
    }
    if (IsKeyDown(downKey)) {
        y += speed;
    }
    LimitMovement();
}