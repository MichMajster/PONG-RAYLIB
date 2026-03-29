#include "Ball.h"
#include "raylib.h"

extern int p1_wynik;
extern int p2_wynik;

const float ACCELERATION_MNOZNIK = 1.0005f; //144 klatek/s * predkosc og * AC_FACT

Ball::Ball() {
    radius = 20;
    x = GetScreenWidth() / 2;
    y = GetScreenHeight() / 2;
    speed_x = 3.5f;
    speed_y = 3.5f;
    original_speed_x = speed_x;
    original_speed_y = speed_y;
}

void Ball::Draw() {
    DrawCircle(x, y, radius, YELLOW);
}

void Ball::Update() {
    x += speed_x;
    y += speed_y;

    // odbicie od gornej/dolnej krawedzi
    if (y + radius >= GetScreenHeight() || y - radius <= 0) {
        speed_y *= -1;
    }

    // przekroczy granice to punkt
    if (x + radius >= GetScreenWidth()) {
        p2_wynik++;
        ResetBall();
    }
    if (x - radius <= 0) {
        p1_wynik++;
        ResetBall();
    }
}

void Ball::ResetBall() {
    x = GetScreenWidth() / 2;
    y = GetScreenHeight() / 2;

    // ZRESETUJ PREDKOSC
    speed_x = original_speed_x;
    speed_y = original_speed_y;

    // losowy kierunek
    int speed_choices[2] = { -1, 1 };
    speed_x *= speed_choices[GetRandomValue(0, 1)];
    speed_y *= speed_choices[GetRandomValue(0, 1)];
}

void Ball::IncreaseSpeed() {
    speed_x *= ACCELERATION_MNOZNIK;
    speed_y *= ACCELERATION_MNOZNIK;
}