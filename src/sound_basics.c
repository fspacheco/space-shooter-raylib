/* Efeitos sonoros: Sound, volume, pitch, pan e alias */
#include "../resource_dir.h"
#include "raylib.h"
#include "raymath.h"

#define NUM_ALIASES 4

void play_with(Sound s, float volume, float pitch, float pan);

int main(void) {
    InitWindow(800, 400, "Sound basics");
    InitAudioDevice(); /* sempre depois de InitWindow */
    SetTargetFPS(60);

    SearchAndSetResourceDir("resources");
    Sound laser = LoadSound("laser.ogg");
    Sound coin = LoadSound("coin.wav");

    /* aliases: compartilham os dados do laser, mas tocam de forma independente
     */
    Sound aliases[NUM_ALIASES];
    for (int i = 0; i < NUM_ALIASES; i++)
        aliases[i] = LoadSoundAlias(laser);
    int next_alias = 0;

    float volume = 1.0f; /* 0.0 (mudo) .. 1.0 (máximo) */
    float pitch = 1.0f;  /* 1.0 = normal, 2.0 = uma oitava acima */
    float pan = 0.0f;    /* -1.0 esquerda, 0.0 centro, 1.0 direita */

    while (!WindowShouldClose()) {
        /* ATUALIZAR */
        if (IsKeyPressed(KEY_UP))
            volume += 0.1f;
        if (IsKeyPressed(KEY_DOWN))
            volume -= 0.1f;
        if (IsKeyPressed(KEY_W))
            pitch += 0.1f;
        if (IsKeyPressed(KEY_S))
            pitch -= 0.1f;
        if (IsKeyPressed(KEY_RIGHT))
            pan += 0.25f;
        if (IsKeyPressed(KEY_LEFT))
            pan -= 0.25f;
        volume = Clamp(volume, 0.0f, 1.0f);
        pitch = Clamp(pitch, 0.5f, 2.0f);
        pan = Clamp(pan, -1.0f, 1.0f);

        if (IsKeyPressed(KEY_SPACE)) /* mesmo Sound: reinicia do começo */
            play_with(laser, volume, pitch, pan);
        if (IsKeyPressed(KEY_ENTER)) { /* rodízio de aliases: sobrepõe */
            play_with(aliases[next_alias], volume, pitch, pan);
            next_alias = (next_alias + 1) % NUM_ALIASES;
        }
        if (IsKeyPressed(KEY_C))
            play_with(coin, volume, pitch, pan);

        /* DESENHAR */
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("SPACE: laser   ENTER: laser (alias)   C: moeda", 40, 30, 20,
                 DARKGRAY);
        DrawText("UP/DOWN: volume   W/S: pitch   LEFT/RIGHT: pan", 40, 60, 20,
                 DARKGRAY);

        DrawText(TextFormat("volume: %.1f", volume), 40, 120, 30, MAROON);
        DrawRectangle(260, 125, (int)(300 * volume), 20, MAROON);
        DrawRectangleLines(260, 125, 300, 20, GRAY);

        DrawText(TextFormat("pitch:  %.1f", pitch), 40, 170, 30, DARKBLUE);

        DrawText(TextFormat("pan:   %+.2f", pan), 40, 220, 30, DARKGREEN);
        DrawLine(260, 235, 560, 235, GRAY);
        DrawText("E", 240, 225, 20, GRAY);
        DrawText("D", 570, 225, 20, GRAY);
        DrawCircle(410 + (int)(150 * pan), 235, 10, DARKGREEN);

        int playing = 0;
        for (int i = 0; i < NUM_ALIASES; i++)
            if (IsSoundPlaying(aliases[i]))
                playing++;
        DrawText(TextFormat("laser tocando: %s",
                            IsSoundPlaying(laser) ? "sim" : "nao"),
                 40, 290, 20, BLACK);
        DrawText(TextFormat("aliases tocando: %d de %d", playing, NUM_ALIASES),
                 40, 320, 20, BLACK);
        EndDrawing();
    }

    /* descarregar: aliases antes do som original, tudo antes de fechar o áudio
     */
    for (int i = 0; i < NUM_ALIASES; i++)
        UnloadSoundAlias(aliases[i]);
    UnloadSound(laser);
    UnloadSound(coin);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}

/* aplica os parâmetros e toca; Sound é passado por valor, mas guarda um
   ponteiro para o buffer interno, então os Set* alteram o som verdadeiro */
void play_with(Sound s, float volume, float pitch, float pan) {
    SetSoundVolume(s, volume);
    SetSoundPitch(s, pitch);
    SetSoundPan(s, pan);
    PlaySound(s);
}
