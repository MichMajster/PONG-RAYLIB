#include "kompaletka.h"
#include "raylib.h"

void CpuPaddle::SetBallY(int ball_y) {
    this->ball_y = ball_y;
}

void CpuPaddle::Draw() {
    DrawRectangleRounded(Rectangle{ x, y, width, height }, 0.75, 0, WHITE);
}

void CpuPaddle::Update() {
    if (y + height / 2 > ball_y) {
        y -= speed;
    }
    if (y + height / 2 <= ball_y) {
        y += speed;
    }
    LimitMovement();
}