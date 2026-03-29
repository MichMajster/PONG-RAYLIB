#pragma once
#include "raylib.h"

class PODSTPaddle {
public:
    float x, y;
    float width, height;
    float speed;

    virtual void Draw() = 0;
    virtual void Update() = 0;
    void LimitMovement() {
        if (y < 0) {
            y = 0;
        }
        if (y + height > GetScreenHeight()) {
            y = GetScreenHeight() - height;
        }
    }
};