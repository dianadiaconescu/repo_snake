#ifndef SNAKE_H
#define SNAKE_H

#include "raylib.h"
#include <stdbool.h>

// ─── Constante ───────────────────────────────────────────────────────────────
#define D            15       // dimensiunea grilei
#define PozScorW     20
#define PozScorH     10

// ─── Tipuri de bază ──────────────────────────────────────────────────────────
typedef struct { int x, y; } Point;

typedef enum {
    Grid_Empty = 0,
    Grid_Food,
    // Power-up-uri
    Grid_PowerUp_Speed,    // viteza dubla
    Grid_PowerUp_Ghost,    // trece prin ziduri
    Grid_PowerUp_Reverse,  // inverseaza directia adversarului
    // Corpul sarpelui 1
    Grid_North,
    Grid_South,
    Grid_East,
    Grid_West,
    // Corpul sarpelui 2
    Grid2_North,
    Grid2_South,
    Grid2_East,
    Grid2_West
} Grid_Type;

typedef enum {
    Scene_Menu = 0,
    Scene_Game,
    Scene_Win,
    Scene_Lost,
    Scene_Lost2,
    Scene_Win2,
    Scene_Draw
} Scene;

// ─── Power-up state ──────────────────────────────────────────────────────────
typedef struct {
    int  speed_timer;    // > 0 → miscare la frame%15 in loc de %30
    int  ghost_timer;    // > 0 → trece prin ziduri
    int  reverse_pending; // adversarul face reverse la urmatorul step
} PowerUpState;

// ─── State-ul complet al jocului ─────────────────────────────────────────────
typedef struct {
    Grid_Type grid[D][D];

    // Sarpe 1 (sageti)
    Point      s1_head, s1_tail;
    Grid_Type  s1_dir;
    int        s1_size;
    bool       s1_alive;
    int        grow1;
    PowerUpState pu1;

    // Sarpe 2 (WASD)
    Point      s2_head, s2_tail;
    Grid_Type  s2_dir;
    int        s2_size;
    bool       s2_alive;
    int        grow2;
    PowerUpState pu2;

    Scene      scene;
    unsigned   frame;

    // meniu
    float      mascot_offset;
    float      mascot_dir;
    int        tongue_anim;
    bool       show_instructions;
} GameState;

// ─── Functii utilitare / logica ──────────────────────────────────────────────
Point     point_move(Point p, Grid_Type dir);
bool      is_s1_dir(Grid_Type t);
bool      is_s2_dir(Grid_Type t);
Grid_Type opposite_dir(Grid_Type t);

void      game_init(GameState *g);
void      game_update(GameState *g);
void      game_render(const GameState *g, int sw, int sh,
                      int start_d, int play_d, int grid_d);

void      place_food(Grid_Type grid[D][D], int total_snake);
void      place_powerup(Grid_Type grid[D][D], int total_snake);
void      clear_snake1(GameState *g);
void      clear_snake2(GameState *g);

void      draw_end_screen(const char *title, const char *result,
                          Color col, int frame_count);
void      draw_menu(GameState *g, int sw, int sh);
void      draw_game(const GameState *g, int sw, int sh,
                    int start_d, int grid_d);

#endif // SNAKE_H
#ifndef SNAKE_H
#define SNAKE_H

#include "raylib.h"
#include <stdbool.h>

// ─── Constante ───────────────────────────────────────────────────────────────
#define D            15       // dimensiunea grilei
#define PozScorW     20
#define PozScorH     10

// ─── Tipuri de bază ──────────────────────────────────────────────────────────
typedef struct { int x, y; } Point;

typedef enum {
    Grid_Empty = 0,
    Grid_Food,
    // Power-up-uri
    Grid_PowerUp_Speed,    // viteza dubla
    Grid_PowerUp_Ghost,    // trece prin ziduri
    Grid_PowerUp_Reverse,  // inverseaza directia adversarului
    // Corpul sarpelui 1
    Grid_North,
    Grid_South,
    Grid_East,
    Grid_West,
    // Corpul sarpelui 2
    Grid2_North,
    Grid2_South,
    Grid2_East,
    Grid2_West
} Grid_Type;

typedef enum {
    Scene_Menu = 0,
    Scene_Game,
    Scene_Win,
    Scene_Lost,
    Scene_Lost2,
    Scene_Win2,
    Scene_Draw
} Scene;

// ─── Power-up state ──────────────────────────────────────────────────────────
typedef struct {
    int  speed_timer;    // > 0 → miscare la frame%15 in loc de %30
    int  ghost_timer;    // > 0 → trece prin ziduri
    int  reverse_pending; // adversarul face reverse la urmatorul step
} PowerUpState;

// ─── State-ul complet al jocului ─────────────────────────────────────────────
typedef struct {
    Grid_Type grid[D][D];

    // Sarpe 1 (sageti)
    Point      s1_head, s1_tail;
    Grid_Type  s1_dir;
    int        s1_size;
    bool       s1_alive;
    int        grow1;
    PowerUpState pu1;

    // Sarpe 2 (WASD)
    Point      s2_head, s2_tail;
    Grid_Type  s2_dir;
    int        s2_size;
    bool       s2_alive;
    int        grow2;
    PowerUpState pu2;

    Scene      scene;
    unsigned   frame;

    // meniu
    float      mascot_offset;
    float      mascot_dir;
    int        tongue_anim;
    bool       show_instructions;
} GameState;

// ─── Functii utilitare / logica ──────────────────────────────────────────────
Point     point_move(Point p, Grid_Type dir);
bool      is_s1_dir(Grid_Type t);
bool      is_s2_dir(Grid_Type t);
Grid_Type opposite_dir(Grid_Type t);

void      game_init(GameState *g);
void      game_update(GameState *g);
void      game_render(const GameState *g, int sw, int sh,
                      int start_d, int play_d, int grid_d);

void      place_food(Grid_Type grid[D][D], int total_snake);
void      place_powerup(Grid_Type grid[D][D], int total_snake);
void      clear_snake1(GameState *g);
void      clear_snake2(GameState *g);

void      draw_end_screen(const char *title, const char *result,
                          Color col, int frame_count);
void      draw_menu(GameState *g, int sw, int sh);
void      draw_game(const GameState *g, int sw, int sh,
                    int start_d, int grid_d);

#endif // SNAKE_H
#ifndef SNAKE_H
#define SNAKE_H

#include "raylib.h"
#include <stdbool.h>

// ─── Constante ───────────────────────────────────────────────────────────────
#define D            15       // dimensiunea grilei
#define PozScorW     20
#define PozScorH     10

// ─── Tipuri de bază ──────────────────────────────────────────────────────────
typedef struct { int x, y; } Point;

typedef enum {
    Grid_Empty = 0,
    Grid_Food,
    // Power-up-uri
    Grid_PowerUp_Speed,    // viteza dubla
    Grid_PowerUp_Ghost,    // trece prin ziduri
    Grid_PowerUp_Reverse,  // inverseaza directia adversarului
    // Corpul sarpelui 1
    Grid_North,
    Grid_South,
    Grid_East,
    Grid_West,
    // Corpul sarpelui 2
    Grid2_North,
    Grid2_South,
    Grid2_East,
    Grid2_West
} Grid_Type;

typedef enum {
    Scene_Menu = 0,
    Scene_Game,
    Scene_Win,
    Scene_Lost,
    Scene_Lost2,
    Scene_Win2,
    Scene_Draw
} Scene;

// ─── Power-up state ──────────────────────────────────────────────────────────
typedef struct {
    int  speed_timer;    // > 0 → miscare la frame%15 in loc de %30
    int  ghost_timer;    // > 0 → trece prin ziduri
    int  reverse_pending; // adversarul face reverse la urmatorul step
} PowerUpState;

// ─── State-ul complet al jocului ─────────────────────────────────────────────
typedef struct {
    Grid_Type grid[D][D];

    // Sarpe 1 (sageti)
    Point      s1_head, s1_tail;
    Grid_Type  s1_dir;
    int        s1_size;
    bool       s1_alive;
    int        grow1;
    PowerUpState pu1;

    // Sarpe 2 (WASD)
    Point      s2_head, s2_tail;
    Grid_Type  s2_dir;
    int        s2_size;
    bool       s2_alive;
    int        grow2;
    PowerUpState pu2;

    Scene      scene;
    unsigned   frame;

    // meniu
    float      mascot_offset;
    float      mascot_dir;
    int        tongue_anim;
    bool       show_instructions;
} GameState;

// ─── Functii utilitare / logica ──────────────────────────────────────────────
Point     point_move(Point p, Grid_Type dir);
bool      is_s1_dir(Grid_Type t);
bool      is_s2_dir(Grid_Type t);
Grid_Type opposite_dir(Grid_Type t);

void      game_init(GameState *g);
void      game_update(GameState *g);
void      game_render(const GameState *g, int sw, int sh,
                      int start_d, int play_d, int grid_d);

void      place_food(Grid_Type grid[D][D], int total_snake);
void      place_powerup(Grid_Type grid[D][D], int total_snake);
void      clear_snake1(GameState *g);
void      clear_snake2(GameState *g);

void      draw_end_screen(const char *title, const char *result,
                          Color col, int frame_count);
void      draw_menu(GameState *g, int sw, int sh);
void      draw_game(const GameState *g, int sw, int sh,
                    int start_d, int grid_d);

#endif // SNAKE_H
