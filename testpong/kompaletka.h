#pragma once
#include "gracz.h"

class CpuPaddle : public PODSTPaddle {
private:
    int ball_y; // gdzie pilka

public:
    void SetBallY(int ball_y); // znajdz wys
    void Draw() override;
    void Update() override;
};