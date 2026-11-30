#ifndef OBJECTS_H
#define OBJECTS_H

#include <stdbool.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 400

enum { NUM_BULLETS = 5, NUM_COMETS = 10 };

/* escalas usadas para desenhar as texturas */
static const float SHIP_SCALE = 0.5f;
static const float COMET_SCALE = 0.4f;
static const float BULLET_SCALE = 0.6f;

typedef struct {
    float x, y;
    float speed; /* px/s */
    int lives;
    int score;
    int limit_x; /* metade da largura (colisão) */
    int limit_y; /* metade da altura  (colisão) */
} SpaceShip;

typedef struct {
    float x, y;
    bool active; /* o tiro está em voo? */
    float speed;
} Bullet;

typedef struct {
    float x, y;
    bool active;
    float speed;
    int limit_x;
    int limit_y;
} Comet;

#endif