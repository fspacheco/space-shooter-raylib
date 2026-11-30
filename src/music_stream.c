/* Música em streaming: Music, pausa, volume e barra de progresso */
#include "../resource_dir.h"
#include "raylib.h"
#include "raymath.h"

int main(void) {
    InitWindow(800, 400, "Music stream");
    InitAudioDevice();
    SetTargetFPS(60);

    SearchAndSetResourceDir("resources");
    Music music = LoadMusicStream("music.mp3");
    music.looping = true; /* já é o padrão; false = toca uma vez só */
    float volume = 0.5f;
    SetMusicVolume(music, volume);
    PlayMusicStream(music);
    bool paused = false;

    while (!WindowShouldClose()) {
        /* ATUALIZAR */
        UpdateMusicStream(music); /* OBRIGATÓRIO em todo quadro */

        if (IsKeyPressed(KEY_P)) {
            paused = !paused;
            if (paused)
                PauseMusicStream(music);
            else
                ResumeMusicStream(music);
        }
        if (IsKeyPressed(KEY_R)) { /* recomeça do início */
            StopMusicStream(music);
            PlayMusicStream(music);
            paused = false;
        }
        float length = GetMusicTimeLength(music); /* segundos */
        float played = GetMusicTimePlayed(music);
        if (IsKeyPressed(KEY_RIGHT))
            SeekMusicStream(music, Clamp(played + 10.0f, 0.0f, length - 1.0f));
        if (IsKeyPressed(KEY_LEFT))
            SeekMusicStream(music, Clamp(played - 10.0f, 0.0f, length - 1.0f));
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN)) {
            volume += IsKeyPressed(KEY_UP) ? 0.1f : -0.1f;
            volume = Clamp(volume, 0.0f, 1.0f);
            SetMusicVolume(music, volume);
        }

        /* DESENHAR */
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText(
            "P: pausa   R: reinicia   LEFT/RIGHT: -/+ 10 s   UP/DOWN: volume",
            40, 30, 20, DARKGRAY);

        float progress = played / length; /* 0.0 .. 1.0 */
        DrawRectangle(100, 180, (int)(600 * progress), 24, MAROON);
        DrawRectangleLines(100, 180, 600, 24, GRAY);
        DrawText(TextFormat("%d:%02d / %d:%02d", (int)played / 60,
                            (int)played % 60, (int)length / 60,
                            (int)length % 60),
                 100, 215, 20, BLACK);
        DrawText(TextFormat("volume: %.1f", volume), 560, 215, 20, BLACK);
        if (paused)
            DrawText("PAUSADO", 330, 120, 30, GRAY);
        EndDrawing();
    }

    UnloadMusicStream(music);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
