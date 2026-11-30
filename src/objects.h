#ifndef OBJECTS_H
#define OBJECTS_H

#include <stdbool.h>
#include "raylib.h"

/* animação por folha de sprites */
typedef struct {
    Texture2D texture;
    int columns;
    int rows;
    int frame_count;
    int current_frame;
    float frame_duration; /* segundos por quadro */
    float timer;
    bool loop;
    bool finished;
} Animation;

/* todas as texturas do jogo em um só lugar */
typedef struct {
    Texture2D ship;
    Texture2D comet;
    Texture2D bullet;
    Texture2D explosion;
    Texture2D background;
} Assets;

/* todos os sons do jogo em um só lugar */
#define NUM_LASER_ALIASES 4

typedef struct {
    Sound laser;                           /* som original (dono dos dados) */
    Sound laser_alias[NUM_LASER_ALIASES];  /* cópias leves para sobrepor */
    int next_laser;                        /* próximo alias do rodízio */
    Sound explosion;
    Sound game_over;
    Music music;
    bool music_on;
} Sounds;

/* fundo que rola: uma textura repetida lado a lado */
typedef struct {
    Texture2D texture;
    float offset; /* deslocamento x atual */
    float speed;  /* px/s */
} Background;

/* estrela do campo de estrelas (desenhada com primitivas) */
typedef struct {
    float x, y;
    float speed; /* estrelas "mais próximas" são mais rápidas */
    float radius;
    Color color;
} Star;

typedef struct {
    float x, y;
    float speed; /* px/s */
    float angle; /* graus: 90 = apontando para a direita */
    int lives;
    int score;
    int limit_x; /* metade da largura (colisão) */
    int limit_y; /* metade da altura  (colisão) */
} SpaceShip;

typedef struct {
    float x, y;
    bool active;
    float speed;
} Bullet;

typedef struct {
    float x, y;
    bool active;
    float speed;
    float rotation;  /* graus */
    float rot_speed; /* graus/s */
    int limit_x;
    int limit_y;
} Comet;

typedef struct {
    float x, y;
    bool active;
    Animation anim; /* cada explosão tem seu próprio quadro e timer */
} Explosion;

#endif
