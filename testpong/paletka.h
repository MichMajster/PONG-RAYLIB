#pragma once
#include "gracz.h"

class Paddle : public PODSTPaddle {
private:
    int upKey;    // czym w gore
    int downKey;  // czym w dol

public:
    Paddle();
    Paddle(int upKey, int downKey, float startX, float startY);
    void Draw() override;
    void Update() override;
};