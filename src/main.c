/* Bloco 10 - Shooter com efeitos sonoros e música */
#include "objects.h"
#include "raylib.h"
#include "../../resource_dir.h"

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 400;

#define NUM_BULLETS 5
#define NUM_COMETS 10
#define NUM_EXPLOSIONS 5
#define NUM_STARS 60

const float SHIP_SCALE = 0.5f;
const float COMET_SCALE = 0.4f;
const float BULLET_SCALE = 0.6f;
const float EXPLOSION_SCALE = 0.5f;

/* animação */
Animation create_animation(Texture2D tex, int columns, int rows,
                           int frame_count, float fps, bool loop);
void update_animation(Animation *anim, float dt);
Rectangle frame_rect(const Animation *anim);
void draw_animation(const Animation *anim, Vector2 center, float scale);

/* recursos */
Assets load_assets(void);
void unload_assets(Assets *assets);

/* áudio */
Sounds load_sounds(void);
void unload_sounds(Sounds *sounds);
void play_laser(Sounds *sounds);
void play_explosion(const Sounds *sounds, float x);
void toggle_music(Sounds *sounds);

/* cenário */
void init_background(Background *bg, Texture2D tex, float speed);
void update_background(Background *bg, float dt);
void draw_background(const Background *bg);

void init_stars(Star s[], int size);
void update_stars(Star s[], int size, float dt);
void draw_stars(const Star s[], int size);

/* objetos */
void init_ship(SpaceShip *ship, const Assets *assets);
void draw_ship(const SpaceShip *ship, const Assets *assets);
void move_ship(SpaceShip *ship, float dt);
void draw_lives(const SpaceShip *ship, const Assets *assets);

void init_bullets(Bullet b[], int size);
bool fire_bullet(Bullet b[], int size, const SpaceShip *ship);
void draw_bullets(const Bullet b[], int size, const Assets *assets);
void update_bullets(Bullet b[], int size, float dt);

void init_comets(Comet c[], int size, const Assets *assets);
void spawn_comet(Comet c[], int size);
void draw_comets(const Comet c[], int size, const Assets *assets);
void update_comets(Comet c[], int size, float dt);

void init_explosions(Explosion e[], int size, const Assets *assets);
void start_explosion(Explosion e[], int size, float x, float y);
void update_explosions(Explosion e[], int size, float dt);
void draw_explosions(const Explosion e[], int size);

void colide_bullets(Bullet b[], int bSize, Comet c[], int cSize,
                    Explosion e[], int eSize, SpaceShip *ship,
                    const Sounds *sounds);
void colide_comets(Comet c[], int cSize, Explosion e[], int eSize,
                   SpaceShip *ship, const Sounds *sounds);

int main(void) {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Space Shooter");
    InitAudioDevice();
    SetTargetFPS(60);

    SearchAndSetResourceDir("resources");
    Assets assets = load_assets();
    Sounds sounds = load_sounds();
    PlayMusicStream(sounds.music);

    SpaceShip ship;
    Bullet bullets[NUM_BULLETS];
    Comet comets[NUM_COMETS];
    Explosion explosions[NUM_EXPLOSIONS];
    Background background;
    Star stars[NUM_STARS];

    init_background(&background, assets.background, 20.0f);
    init_stars(stars, NUM_STARS);
    init_ship(&ship, &assets);
    init_bullets(bullets, NUM_BULLETS);
    init_comets(comets, NUM_COMETS, &assets);
    init_explosions(explosions, NUM_EXPLOSIONS, &assets);

    bool game_over = false;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        UpdateMusicStream(sounds.music); /* em todo quadro, até no fim de jogo */
        if (IsKeyPressed(KEY_M))
            toggle_music(&sounds);

        if (!game_over) {
            /* ATUALIZAR */
            move_ship(&ship, dt);
            if (IsKeyPressed(KEY_SPACE) && fire_bullet(bullets, NUM_BULLETS, &ship))
                play_laser(&sounds); /* só toca se o tiro saiu */
            update_bullets(bullets, NUM_BULLETS, dt);
            spawn_comet(comets, NUM_COMETS);
            update_comets(comets, NUM_COMETS, dt);
            colide_bullets(bullets, NUM_BULLETS, comets, NUM_COMETS,
                           explosions, NUM_EXPLOSIONS, &ship, &sounds);
            colide_comets(comets, NUM_COMETS, explosions, NUM_EXPLOSIONS,
                          &ship, &sounds);
            if (ship.lives <= 0) {
                game_over = true;
                PlaySound(sounds.game_over);
                SetMusicVolume(sounds.music, 0.15f); /* música ao fundo */
            }
        } else if (IsKeyPressed(KEY_ENTER)) {
            init_ship(&ship, &assets);
            init_bullets(bullets, NUM_BULLETS);
            init_comets(comets, NUM_COMETS, &assets);
            init_explosions(explosions, NUM_EXPLOSIONS, &assets);
            game_over = false;
            SetMusicVolume(sounds.music, 0.5f);
            StopMusicStream(sounds.music); /* recomeça a música do início */
            PlayMusicStream(sounds.music);
        }
        /* cenário e explosões continuam animando mesmo no fim de jogo */
        update_background(&background, dt);
        update_stars(stars, NUM_STARS, dt);
        update_explosions(explosions, NUM_EXPLOSIONS, dt);

        /* DESENHAR */
        BeginDrawing();
        ClearBackground(BLACK);
        draw_background(&background); /* mais distante: desenhado primeiro */
        draw_stars(stars, NUM_STARS);
        if (!game_over) {
            draw_ship(&ship, &assets);
            draw_bullets(bullets, NUM_BULLETS, &assets);
            draw_comets(comets, NUM_COMETS, &assets);
            draw_explosions(explosions, NUM_EXPLOSIONS);
            draw_lives(&ship, &assets);
            DrawText(TextFormat("Score: %d", ship.score), SCREEN_WIDTH - 130,
                     8, 20, WHITE);
            if (!sounds.music_on)
                DrawText("music off (M)", SCREEN_WIDTH - 130, 32, 10, GRAY);
        } else {
            draw_explosions(explosions, NUM_EXPLOSIONS);
            const char *msg = TextFormat("End of game. Score: %d", ship.score);
            int txt_width = MeasureText(msg, 30);
            DrawText(msg, (SCREEN_WIDTH - txt_width) / 2,
                     SCREEN_HEIGHT / 2 - 30, 30, WHITE);
            DrawText("ENTER to restart",
                     (SCREEN_WIDTH - MeasureText("ENTER to restart", 20)) / 2,
                     SCREEN_HEIGHT / 2 + 10, 20, GRAY);
        }
        EndDrawing();
    }

    unload_assets(&assets);
    unload_sounds(&sounds);
    CloseAudioDevice(); /* depois de descarregar todos os sons */
    CloseWindow();
    return 0;
}

/* ---------- animação ---------- */

Animation create_animation(Texture2D tex, int columns, int rows,
                           int frame_count, float fps, bool loop) {
    Animation anim = {0};
    anim.texture = tex;
    anim.columns = columns;
    anim.rows = rows;
    anim.frame_count = frame_count;
    anim.frame_duration = 1.0f / fps;
    anim.loop = loop;
    return anim;
}

void update_animation(Animation *anim, float dt) {
    if (anim->finished)
        return;
    anim->timer += dt;
    while (anim->timer >= anim->frame_duration) {
        anim->timer -= anim->frame_duration;
        anim->current_frame++;
        if (anim->current_frame >= anim->frame_count) {
            if (anim->loop) {
                anim->current_frame = 0;
            } else {
                anim->current_frame = anim->frame_count - 1;
                anim->finished = true;
                return;
            }
        }
    }
}

Rectangle frame_rect(const Animation *anim) {
    float w = (float)anim->texture.width / anim->columns;
    float h = (float)anim->texture.height / anim->rows;
    int col = anim->current_frame % anim->columns;
    int row = anim->current_frame / anim->columns;
    return (Rectangle){col * w, row * h, w, h};
}

void draw_animation(const Animation *anim, Vector2 center, float scale) {
    Rectangle src = frame_rect(anim);
    Rectangle dst = {center.x, center.y, src.width * scale,
                     src.height * scale};
    Vector2 origin = {dst.width / 2, dst.height / 2};
    DrawTexturePro(anim->texture, src, dst, origin, 0.0f, WHITE);
}

/* ---------- recursos ---------- */

Assets load_assets(void) {
    Assets a;
    a.ship = LoadTexture("ship.png");
    a.comet = LoadTexture("meteor.png");
    a.bullet = LoadTexture("laser.png");
    a.explosion = LoadTexture("explosion.png");
    a.background = LoadTexture("background.png");
    return a;
}

void unload_assets(Assets *assets) {
    UnloadTexture(assets->ship);
    UnloadTexture(assets->comet);
    UnloadTexture(assets->bullet);
    UnloadTexture(assets->explosion);
    UnloadTexture(assets->background);
}

/* ---------- áudio ---------- */

Sounds load_sounds(void) {
    Sounds s;
    s.laser = LoadSound("laser.ogg");
    for (int i = 0; i < NUM_LASER_ALIASES; i++) {
        s.laser_alias[i] = LoadSoundAlias(s.laser);
        SetSoundVolume(s.laser_alias[i], 0.4f); /* tiro mais discreto */
    }
    s.next_laser = 0;
    s.explosion = LoadSound("explosion.ogg");
    s.game_over = LoadSound("game_over.ogg");
    s.music = LoadMusicStream("music.mp3");
    SetMusicVolume(s.music, 0.5f);
    s.music_on = true;
    return s;
}

void unload_sounds(Sounds *sounds) {
    for (int i = 0; i < NUM_LASER_ALIASES; i++)
        UnloadSoundAlias(sounds->laser_alias[i]); /* aliases primeiro */
    UnloadSound(sounds->laser);
    UnloadSound(sounds->explosion);
    UnloadSound(sounds->game_over);
    UnloadMusicStream(sounds->music);
}

void play_laser(Sounds *sounds) {
    PlaySound(sounds->laser_alias[sounds->next_laser]);
    sounds->next_laser = (sounds->next_laser + 1) % NUM_LASER_ALIASES;
}

void play_explosion(const Sounds *sounds, float x) {
    /* pan pela posição na tela: x = 0 -> -1 (esquerda), x = largura -> +1 */
    float pan = 2.0f * x / SCREEN_WIDTH - 1.0f;
    /* pitch levemente aleatório (0.85 a 1.15) para não soar repetitivo */
    float pitch = GetRandomValue(85, 115) / 100.0f;
    SetSoundPan(sounds->explosion, pan);
    SetSoundPitch(sounds->explosion, pitch);
    PlaySound(sounds->explosion);
}

void toggle_music(Sounds *sounds) {
    sounds->music_on = !sounds->music_on;
    if (sounds->music_on)
        ResumeMusicStream(sounds->music);
    else
        PauseMusicStream(sounds->music);
}

/* ---------- cenário ---------- */

void init_background(Background *bg, Texture2D tex, float speed) {
    bg->texture = tex;
    bg->offset = 0.0f;
    bg->speed = speed;
}

void update_background(Background *bg, float dt) {
    bg->offset -= bg->speed * dt;
    if (bg->offset <= -bg->texture.width)
        bg->offset += bg->texture.width;
}

void draw_background(const Background *bg) {
    /* ladrilha a tela inteira com a textura (256 x 256) */
    for (float y = 0; y < SCREEN_HEIGHT; y += bg->texture.height)
        for (float x = bg->offset; x < SCREEN_WIDTH; x += bg->texture.width)
            DrawTextureV(bg->texture, (Vector2){x, y}, WHITE);
}

void init_stars(Star s[], int size) {
    for (int i = 0; i < size; i++) {
        int layer = i % 3; /* 0 = longe, 1 = meio, 2 = perto */
        s[i].x = (float)GetRandomValue(0, SCREEN_WIDTH);
        s[i].y = (float)GetRandomValue(0, SCREEN_HEIGHT);
        s[i].speed = 40.0f + layer * 80.0f;
        s[i].radius = 0.8f + layer * 0.7f;
        s[i].color = Fade(WHITE, 0.3f + layer * 0.3f);
    }
}

void update_stars(Star s[], int size, float dt) {
    for (int i = 0; i < size; i++) {
        s[i].x -= s[i].speed * dt;
        if (s[i].x < 0) { /* reaparece à direita, em outra altura */
            s[i].x += SCREEN_WIDTH;
            s[i].y = (float)GetRandomValue(0, SCREEN_HEIGHT);
        }
    }
}

void draw_stars(const Star s[], int size) {
    for (int i = 0; i < size; i++)
        DrawCircleV((Vector2){s[i].x, s[i].y}, s[i].radius, s[i].color);
}

/* ---------- nave ---------- */

void init_ship(SpaceShip *ship, const Assets *assets) {
    ship->x = 40.0f;
    ship->y = SCREEN_HEIGHT / 2.0f;
    ship->speed = 250.0f;
    ship->angle = 90.0f;
    ship->lives = 3;
    ship->score = 0;
    ship->limit_x = (int)(assets->ship.height * SHIP_SCALE / 2);
    ship->limit_y = (int)(assets->ship.width * SHIP_SCALE / 2);
}

void draw_ship(const SpaceShip *ship, const Assets *assets) {
    Texture2D tex = assets->ship;
    Rectangle src = {0, 0, (float)tex.width, (float)tex.height};
    Rectangle dst = {ship->x, ship->y, tex.width * SHIP_SCALE,
                     tex.height * SHIP_SCALE};
    Vector2 origin = {dst.width / 2, dst.height / 2};
    DrawTexturePro(tex, src, dst, origin, ship->angle, WHITE);
}

void move_ship(SpaceShip *ship, float dt) {
    ship->angle = 90.0f; /* reta */
    if (IsKeyDown(KEY_UP)) {
        ship->y -= ship->speed * dt;
        ship->angle = 75.0f; /* inclina para cima */
    }
    if (IsKeyDown(KEY_DOWN)) {
        ship->y += ship->speed * dt;
        ship->angle = 105.0f; /* inclina para baixo */
    }
    if (IsKeyDown(KEY_LEFT))
        ship->x -= ship->speed * dt;
    if (IsKeyDown(KEY_RIGHT))
        ship->x += ship->speed * dt;

    if (ship->y < ship->limit_y)
        ship->y = ship->limit_y;
    if (ship->y > SCREEN_HEIGHT - ship->limit_y)
        ship->y = SCREEN_HEIGHT - ship->limit_y;
    if (ship->x < ship->limit_x)
        ship->x = ship->limit_x;
    if (ship->x > SCREEN_WIDTH / 3)
        ship->x = SCREEN_WIDTH / 3;
}

void draw_lives(const SpaceShip *ship, const Assets *assets) {
    for (int i = 0; i < ship->lives; i++) {
        Vector2 pos = {8.0f + i * 30.0f, 8.0f};
        DrawTextureEx(assets->ship, pos, 0.0f, 0.25f, WHITE);
    }
}

/* ---------- tiros ---------- */

void init_bullets(Bullet b[], int size) {
    for (int i = 0; i < size; i++) {
        b[i].active = false;
        b[i].speed = 600.0f;
    }
}

/* devolve true se encontrou um tiro livre (para tocar o som) */
bool fire_bullet(Bullet b[], int size, const SpaceShip *ship) {
    for (int i = 0; i < size; i++) {
        if (!b[i].active) {
            b[i].x = ship->x + ship->limit_x;
            b[i].y = ship->y;
            b[i].active = true;
            return true;
        }
    }
    return false;
}

void draw_bullets(const Bullet b[], int size, const Assets *assets) {
    Texture2D tex = assets->bullet;
    Rectangle src = {0, 0, (float)tex.width, (float)tex.height};
    for (int i = 0; i < size; i++) {
        if (b[i].active) {
            Rectangle dst = {b[i].x, b[i].y, tex.width * BULLET_SCALE,
                             tex.height * BULLET_SCALE};
            Vector2 origin = {dst.width / 2, dst.height / 2};
            DrawTexturePro(tex, src, dst, origin, 90.0f, WHITE);
        }
    }
}

void update_bullets(Bullet b[], int size, float dt) {
    for (int i = 0; i < size; i++) {
        if (b[i].active) {
            b[i].x += b[i].speed * dt;
            if (b[i].x > SCREEN_WIDTH)
                b[i].active = false;
        }
    }
}

/* ---------- cometas ---------- */

void init_comets(Comet c[], int size, const Assets *assets) {
    for (int i = 0; i < size; i++) {
        c[i].active = false;
        c[i].speed = 300.0f;
        c[i].rotation = 0.0f;
        c[i].rot_speed = 0.0f;
        c[i].limit_x = (int)(assets->comet.width * COMET_SCALE / 2);
        c[i].limit_y = (int)(assets->comet.height * COMET_SCALE / 2);
    }
}

void spawn_comet(Comet c[], int size) {
    for (int i = 0; i < size; i++) {
        if (!c[i].active) {
            if (GetRandomValue(0, 499) == 0) {
                c[i].active = true;
                c[i].x = SCREEN_WIDTH + c[i].limit_x;
                c[i].y = (float)GetRandomValue(30, SCREEN_HEIGHT - 30);
                c[i].rotation = (float)GetRandomValue(0, 359);
                c[i].rot_speed = (float)GetRandomValue(-180, 180);
                break;
            }
        }
    }
}

void draw_comets(const Comet c[], int size, const Assets *assets) {
    Texture2D tex = assets->comet;
    Rectangle src = {0, 0, (float)tex.width, (float)tex.height};
    for (int i = 0; i < size; i++) {
        if (c[i].active) {
            Rectangle dst = {c[i].x, c[i].y, tex.width * COMET_SCALE,
                             tex.height * COMET_SCALE};
            Vector2 origin = {dst.width / 2, dst.height / 2};
            DrawTexturePro(tex, src, dst, origin, c[i].rotation, WHITE);
        }
    }
}

void update_comets(Comet c[], int size, float dt) {
    for (int i = 0; i < size; i++) {
        if (c[i].active) {
            c[i].x -= c[i].speed * dt;
            c[i].rotation += c[i].rot_speed * dt;
        }
    }
}

/* ---------- explosões ---------- */

void init_explosions(Explosion e[], int size, const Assets *assets) {
    for (int i = 0; i < size; i++) {
        e[i].active = false;
        e[i].anim = create_animation(assets->explosion, 5, 5, 25, 40.0f, false);
    }
}

void start_explosion(Explosion e[], int size, float x, float y) {
    for (int i = 0; i < size; i++) {
        if (!e[i].active) {
            e[i].active = true;
            e[i].x = x;
            e[i].y = y;
            e[i].anim.current_frame = 0;
            e[i].anim.timer = 0.0f;
            e[i].anim.finished = false;
            break;
        }
    }
}

void update_explosions(Explosion e[], int size, float dt) {
    for (int i = 0; i < size; i++) {
        if (e[i].active) {
            update_animation(&e[i].anim, dt);
            if (e[i].anim.finished)
                e[i].active = false; /* volta para o pool */
        }
    }
}

void draw_explosions(const Explosion e[], int size) {
    for (int i = 0; i < size; i++)
        if (e[i].active)
            draw_animation(&e[i].anim, (Vector2){e[i].x, e[i].y},
                           EXPLOSION_SCALE);
}

/* ---------- colisões ---------- */

void colide_bullets(Bullet b[], int bSize, Comet c[], int cSize,
                    Explosion e[], int eSize, SpaceShip *ship,
                    const Sounds *sounds) {
    for (int i = 0; i < bSize; i++) {
        if (!b[i].active)
            continue;
        for (int j = 0; j < cSize; j++) {
            if (!c[j].active)
                continue;
            if (b[i].x > c[j].x - c[j].limit_x &&
                b[i].x < c[j].x + c[j].limit_x &&
                b[i].y > c[j].y - c[j].limit_y &&
                b[i].y < c[j].y + c[j].limit_y) {
                b[i].active = false;
                c[j].active = false;
                ship->score++;
                start_explosion(e, eSize, c[j].x, c[j].y);
                play_explosion(sounds, c[j].x);
            }
        }
    }
}

void colide_comets(Comet c[], int cSize, Explosion e[], int eSize,
                   SpaceShip *ship, const Sounds *sounds) {
    for (int i = 0; i < cSize; i++) {
        if (!c[i].active)
            continue;
        if (c[i].x - c[i].limit_x < ship->x + ship->limit_x &&
            c[i].x + c[i].limit_x > ship->x - ship->limit_x &&
            c[i].y - c[i].limit_y < ship->y + ship->limit_y &&
            c[i].y + c[i].limit_y > ship->y - ship->limit_y) {
            ship->lives--;
            c[i].active = false;
            start_explosion(e, eSize, ship->x, ship->y);
            play_explosion(sounds, ship->x);
        } else if (c[i].x < -c[i].limit_x) { /* saiu totalmente da tela */
            c[i].active = false;
            ship->lives--;
        }
    }
}
