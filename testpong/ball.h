#pragma once
#ifndef BALL_H
#define BALL_H

#include <raylib.h>

extern int p1_wynik;
extern int p2_wynik;

class Ball {
public:
    float x, y;
    float speed_x, speed_y;
    float original_speed_x, original_speed_y; // przechowuje oryginaln¹ predkosc na potem
    int radius;

    Ball();
    void Draw();
    void Update();
    void ResetBall();
    void IncreaseSpeed();
};

#endif