#include "objects.h" /* definições das structs */
#include "raylib.h"

void init_ship(SpaceShip *ship, Texture2D tex) {
    ship->x = 40.0f;
    ship->y = SCREEN_HEIGHT / 2.0f;
    ship->speed = 250.0f;
    ship->lives = 3;
    ship->score = 0;
    /* a imagem aponta para cima e será girada 90 graus:
       largura e altura trocam de lugar na tela */
    ship->limit_x = (int)(tex.height * SHIP_SCALE / 2);
    ship->limit_y = (int)(tex.width * SHIP_SCALE / 2);
}

void draw_ship(const SpaceShip *ship, Texture2D tex) {
    Rectangle src = {0, 0, (float)tex.width, (float)tex.height};
    Rectangle dst = {ship->x, ship->y, tex.width * SHIP_SCALE,
                     tex.height * SHIP_SCALE};
    Vector2 origin = {dst.width / 2, dst.height / 2}; /* centro */
    DrawTexturePro(tex, src, dst, origin, 90.0f, WHITE);
}

void move_ship(SpaceShip *ship, float dt) {
    if (IsKeyDown(KEY_UP))
        ship->y -= ship->speed * dt;
    if (IsKeyDown(KEY_DOWN))
        ship->y += ship->speed * dt;
    if (IsKeyDown(KEY_LEFT))
        ship->x -= ship->speed * dt;
    if (IsKeyDown(KEY_RIGHT))
        ship->x += ship->speed * dt;

    /* limites: a nave inteira fica dentro da tela */
    if (ship->y < ship->limit_y)
        ship->y = ship->limit_y;
    if (ship->y > SCREEN_HEIGHT - ship->limit_y)
        ship->y = SCREEN_HEIGHT - ship->limit_y;
    if (ship->x < ship->limit_x)
        ship->x = ship->limit_x;
    if (ship->x > SCREEN_WIDTH / 3)
        ship->x = SCREEN_WIDTH / 3;
}