#include "raylib.h"
#include <iostream>
#include <cstdlib>
#include <thread> // sleep_for
#include <chrono> // std::chrono::seconds

#include "ball.h"
#include "paletka.h"
#include "kompaletka.h"
#include "gracz.h"

int screen_width = 1280;
int screen_height = 800;

Color Green = { 0, 255, 70, 255 };
Color Dark_Green = { 15, 15, 25, 255 };
Color Light_Green = { 0, 255, 200, 255 };
Color Yellow = { 255, 60, 255, 255 };

int p1_wynik = 0;
int p2_wynik = 0;

Ball ball;
Paddle player1_paddle(KEY_UP, KEY_DOWN, screen_width - 35, screen_height / 2 - 60);
Paddle player2_paddle(KEY_W, KEY_S, 10, screen_height / 2 - 60);
CpuPaddle cpu1_paddle;
CpuPaddle cpu2_paddle;

//FAKTYCZNIE WAZNI
PODSTPaddle* Gracz1 = nullptr;
PODSTPaddle* Gracz2 = nullptr;

void parametry(bool* niesk) {
    char choice;
    std::cout << "Czy gracz 1 (GRACZ PO PRAWEJ) ma byc sterowany przez czlowieka?  (y/n): ";
    std::cin >> choice;
    if (choice == 'y' || choice == 'Y') {
        Gracz1 = &player1_paddle;
    }
    else {
        Gracz1 = &cpu1_paddle;
    }

    std::cout << "Czy gracz 2 (GRACZ PO LEWEJ) ma byc sterowany przez czlowieka? (y/n): ";
    std::cin >> choice;
    if (choice == 'y' || choice == 'Y') {
        Gracz2 = &player2_paddle;
    }
    else {
        Gracz2 = &cpu2_paddle;
    }
    std::cout << "Tryb do 5 (Y) czy tryb nieskonczony (N)?: ";
    std::cin >> choice;
    if (choice == 'y' || choice == 'Y') {
        *niesk = true;
    }
    else {
        *niesk = false;
    }
}

void resetGRY(Ball& ball, Paddle& player1_paddle, Paddle& player2_paddle, CpuPaddle& cpu1_paddle, CpuPaddle& cpu2_paddle) {

    // RESET POZYCJI PALETEK
    player1_paddle.x = screen_width - 35;
    player1_paddle.y = screen_height / 2 - 60;

    player2_paddle.x = 10;
    player2_paddle.y = screen_height / 2 - 60;

    cpu1_paddle.x = screen_width - cpu1_paddle.width - 10;
    cpu1_paddle.y = screen_height / 2 - cpu1_paddle.height / 2;

    cpu2_paddle.x = 10;
    cpu2_paddle.y = screen_height / 2 - cpu2_paddle.height / 2;

    // RESET WYNIKU
    p1_wynik = 0;
    p2_wynik = 0;
}

int main() {
    bool niesk = false;
    bool playAgain = true;

    while (playAgain) {
        system("cls");
        std::cout << "______   ____   ____    ____" << std::endl;
        std::cout << "\\____ \\ /  _ \\ /    \\  / ___\\" << std::endl;
        std::cout << "|  |_> >  <_> )   |  \\/ /_/  >" << std::endl;
        std::cout << "|   __/ \\____/|___|  /\\___  /" << std::endl;
        std::cout << "|__|               \\//_____/" << std::endl;
        parametry(&niesk);

        InitWindow(screen_width, screen_height, "PONG");
        SetTargetFPS(144);

        //// inicjalizacja pi³ki
        //ball.radius = 20;
        //ball.x = screen_width / 2;
        //ball.y = screen_height / 2;
        //ball.speed_x = 3;
        //ball.speed_y = 3;
        

        // inicjalizacja paletek dla graczy
        player1_paddle = Paddle(KEY_UP, KEY_DOWN, screen_width - 35, screen_height / 2 - 60); // Prawa strona
        player2_paddle = Paddle(KEY_W, KEY_S, 10, screen_height / 2 - 60);            // Lewa strona

        // inicjalizacja paletek komputera
        cpu1_paddle.width = 25;
        cpu1_paddle.height = 120;
        cpu1_paddle.x = screen_width - cpu1_paddle.width - 10;
        cpu1_paddle.y = screen_height / 2 - cpu1_paddle.height / 2;
        cpu1_paddle.speed = 5;

        cpu2_paddle.width = 25;
        cpu2_paddle.height = 120;
        cpu2_paddle.x = 10;
        cpu2_paddle.y = screen_height / 2 - cpu2_paddle.height / 2;
        cpu2_paddle.speed = 5;

        while (!WindowShouldClose()) {
            BeginDrawing();
            ClearBackground(Dark_Green);

            // KTO GRA
            if (Gracz1 == &cpu1_paddle) {
                cpu1_paddle.SetBallY(ball.y);
            }
            if (Gracz2 == &cpu2_paddle) {
                cpu2_paddle.SetBallY(ball.y);
            }

            //AKTUALIZACJA EL RUCHOWYCH
            Gracz1->Update();
            Gracz2->Update();

            ball.Update();

            // KOLIZJA
            if (CheckCollisionCircleRec({ ball.x, ball.y }, ball.radius, { Gracz1->x, Gracz1->y, Gracz1->width, Gracz1->height })) {
                ball.speed_x *= -1;
            }
            if (CheckCollisionCircleRec({ ball.x, ball.y }, ball.radius, { Gracz2->x, Gracz2->y, Gracz2->width, Gracz2->height })) {
                ball.speed_x *= -1;

            }
            ball.IncreaseSpeed(); //przyspiesza z czasem a nie kolizja. prosze uwierzyc ze tak lepiej

            //RYSOWANIE FAKTYCZNE
            DrawCircle(screen_width / 2, screen_height / 2, 150, Light_Green);
            DrawLine(screen_width / 2, 0, screen_width / 2, screen_height, WHITE);
            ball.Draw();
            Gracz1->Draw();
            Gracz2->Draw();
            DrawText(TextFormat("%i", p2_wynik), screen_width / 4 - 20, 20, 80, { 0, 255, 200, 255 });
            DrawText(TextFormat("%i", p1_wynik), 3 * screen_width / 4 - 20, 20, 80, { 0, 255, 200, 255 });

            if (niesk == true) {
                if (p1_wynik == 4) {
                    //DrawText(TextFormat("%i", p2_wynik), screen_width / 4 - 20, 20, 80, WHITE);
                    DrawText(TextFormat("%i", p1_wynik), 3 * screen_width / 4 - 20, 20, 80, YELLOW);
                }
                if (p1_wynik == 5) {
                    system("cls");
                    printf("Wygrywa Gracz 2");
                    break;
                }
                if (p2_wynik == 4) {
                    DrawText(TextFormat("%i", p2_wynik), screen_width / 4 - 20, 20, 80, YELLOW);
                    //DrawText(TextFormat("%i", p1_wynik), 3 * screen_width / 4 - 20, 20, 80, WHITE);
                }
                if (p2_wynik == 5) {
                    system("cls");
                    printf("Wygrywa Gracz 1");
                    break;
                }
            }

            EndDrawing();
        }

        CloseWindow();

        // CZY PONOWNIE ZAGRAC
        char choice;
        std::cout << "\nCzy chcesz zagrac ponownie? (y/n): ";
        std::cin >> choice;
        if (choice != 'y' && choice != 'Y') {
            playAgain = false;
        }
        else {
            resetGRY(ball, player1_paddle, player2_paddle, cpu1_paddle, cpu2_paddle);
        }
    }

    return 0;
}