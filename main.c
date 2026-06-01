#include "raylib.h"
#include "snake.h"
#include <time.h>

int main(void) {
    const int SW = 800, SH = 800;
    const int start_d = (int)(SW * 0.1f);
    const int play_d  = (int)(SW * 0.8f);
    const int grid_d  = play_d / D;

    InitWindow(SW, SH, "Snake 2P");
    SetTargetFPS(60);
    SetRandomSeed((unsigned)time(NULL));

    GameState g = {0};
    g.scene            = Scene_Menu;
    g.frame            = 1;
    g.mascot_dir       = 1.0f;
    g.show_instructions = true;

    while (!WindowShouldClose()) {
        game_update(&g);

        BeginDrawing();
        switch (g.scene) {
            case Scene_Menu:
                draw_menu(&g, SW, SH);
                break;
            case Scene_Game:
                draw_game(&g, SW, SH, start_d, grid_d);
                break;
            case Scene_Lost:
                draw_end_screen("SNAKE 1", "YOU LOST!", RED, g.frame);
                break;
            case Scene_Lost2:
                draw_end_screen("SNAKE 2", "YOU LOST!", YELLOW, g.frame);
                break;
            case Scene_Win:
                draw_end_screen("SNAKE 1", "YOU WON!", RED, g.frame);
                break;
            case Scene_Win2:
                draw_end_screen("SNAKE 2", "YOU WON!", YELLOW, g.frame);
                break;
            case Scene_Draw: {
                ClearBackground((Color){10,10,15,255});
                const char *t = "DRAW!"; int ts=90;
                DrawText(t,(SW-MeasureText(t,ts))/2,300,ts,PINK);
                const char *s = "Se intoarce la meniu..."; int ss=20;
                DrawText(s,(SW-MeasureText(s,ss))/2,420,ss,(Color){180,180,180,200});
                break;
            }
            default: break;
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}