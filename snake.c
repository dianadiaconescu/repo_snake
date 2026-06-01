#include "snake.h"
#include <stddef.h>
#include <string.h>

// ─── Utilitare directii ──────────────────────────────────────────────────────
bool is_s1_dir(Grid_Type t) { return t >= Grid_North  && t <= Grid_West; }
bool is_s2_dir(Grid_Type t) { return t >= Grid2_North && t <= Grid2_West; }

Grid_Type opposite_dir(Grid_Type t) {
    switch(t) {
        case Grid_North:  return Grid_South;
        case Grid_South:  return Grid_North;
        case Grid_East:   return Grid_West;
        case Grid_West:   return Grid_East;
        case Grid2_North: return Grid2_South;
        case Grid2_South: return Grid2_North;
        case Grid2_East:  return Grid2_West;
        case Grid2_West:  return Grid2_East;
        default:          return t;
    }
}

Point point_move(Point p, Grid_Type dir) {
    switch(dir) {
        case Grid_North: case Grid2_North: --p.y; break;
        case Grid_South: case Grid2_South: ++p.y; break;
        case Grid_East:  case Grid2_East:  ++p.x; break;
        case Grid_West:  case Grid2_West:  --p.x; break;
        default: break;
    }
    return p;
}

// ─── Plasare mancare / power-up ──────────────────────────────────────────────
void place_food(Grid_Type grid[D][D], int total_snake) {
    Point p;
    if (D*D/3 < total_snake) {
        Point pts[D*D]; int len = 0;
        for (int y=0;y<D;y++) for (int x=0;x<D;x++)
            if (grid[y][x]==Grid_Empty) { pts[len].x=x; pts[len].y=y; len++; }
        if (len==0) return;
        p = pts[GetRandomValue(0, len-1)];
    } else {
        do { p.x=GetRandomValue(0,D-1); p.y=GetRandomValue(0,D-1); }
        while (grid[p.y][p.x] != Grid_Empty);
    }
    grid[p.y][p.x] = Grid_Food;
}

void place_powerup(Grid_Type grid[D][D], int total_snake) {
    // 40% sansa sa apara un power-up
    if (GetRandomValue(0,9) >= 4) return;

    Point p;
    int attempts = 0;
    do {
        p.x = GetRandomValue(0,D-1);
        p.y = GetRandomValue(0,D-1);
        attempts++;
    } while (grid[p.y][p.x] != Grid_Empty && attempts < 50);
    if (attempts >= 50) return;

    Grid_Type pu_types[] = { Grid_PowerUp_Speed, Grid_PowerUp_Ghost, Grid_PowerUp_Reverse };
    grid[p.y][p.x] = pu_types[GetRandomValue(0,2)];
}

// ─── Sterge corpul unui sarpe din grila ──────────────────────────────────────
void clear_snake1(GameState *g) {
    for (int y=0;y<D;y++) for (int x=0;x<D;x++)
        if (is_s1_dir(g->grid[y][x])) g->grid[y][x] = Grid_Empty;
    g->s1_size = 0;
    g->s1_dir  = Grid_Empty;
    g->s1_alive = false;
}

void clear_snake2(GameState *g) {
    for (int y=0;y<D;y++) for (int x=0;x<D;x++)
        if (is_s2_dir(g->grid[y][x])) g->grid[y][x] = Grid_Empty;
    g->s2_size = 0;
    g->s2_dir  = Grid_Empty;
    g->s2_alive = false;
}

// ─── Initializare joc ────────────────────────────────────────────────────────
void game_init(GameState *g) {
    memset(g->grid, 0, sizeof(g->grid));

    g->s1_head.x = D/2+1; g->s1_head.y = D/2;
    g->s1_tail = g->s1_head;
    g->s1_dir  = Grid_North;
    g->s1_size = 1;
    g->s1_alive = true;
    g->grow1 = 0;
    memset(&g->pu1, 0, sizeof(g->pu1));

    g->s2_head.x = D/2-1; g->s2_head.y = D/2;
    g->s2_tail = g->s2_head;
    g->s2_dir  = Grid2_East;
    g->s2_size = 1;
    g->s2_alive = true;
    g->grow2 = 0;
    memset(&g->pu2, 0, sizeof(g->pu2));

    g->grid[g->s1_head.y][g->s1_head.x] = g->s1_dir;
    g->grid[g->s2_head.y][g->s2_head.x] = g->s2_dir;

    place_food(g->grid, 2);
    place_food(g->grid, 2);
    place_powerup(g->grid, 2);

    g->scene = Scene_Game;
    g->frame = 1;
}

// ─── Avansare un sarpe (helper intern) ───────────────────────────────────────
// Returneaza false daca sarpele a murit
static bool step_snake1(GameState *g) {
    if (!g->s1_alive) return true;

    // aplica reverse pending (de la power-up adversar)
    if (g->pu1.reverse_pending) {
        g->s1_dir = opposite_dir(g->s1_dir);
        g->pu1.reverse_pending = 0;
    }

    g->grid[g->s1_head.y][g->s1_head.x] = g->s1_dir;
    Point next = point_move(g->s1_head, g->s1_dir);

    // ghost: wrap through walls
    if (g->pu1.ghost_timer > 0) {
        if (next.x < 0) next.x = D-1;
        if (next.x >= D) next.x = 0;
        if (next.y < 0) next.y = D-1;
        if (next.y >= D) next.y = 0;
    } else {
        if (next.x < 0 || next.x >= D || next.y < 0 || next.y >= D) {
            clear_snake1(g);
            g->scene = Scene_Lost;
            g->frame = 1;
            return false;
        }
    }

    Grid_Type cell = g->grid[next.y][next.x];

    if (cell == Grid_Food) {
        g->s1_size++;
        if (g->s1_size == D*D) { g->scene = Scene_Win; g->frame = 1; return false; }
        place_food(g->grid, g->s1_size + g->s2_size);
        place_powerup(g->grid, g->s1_size + g->s2_size);
    } else if (cell == Grid_PowerUp_Speed) {
        g->pu1.speed_timer = 300; // ~10 secunde la 30fps
    } else if (cell == Grid_PowerUp_Ghost) {
        g->pu1.ghost_timer = 150;
    } else if (cell == Grid_PowerUp_Reverse) {
        // inverseaza adversarul
        g->pu2.reverse_pending = 1;
    } else if (is_s1_dir(cell)) {
        // lovit propriul corp
        clear_snake1(g);
        g->scene = Scene_Lost;
        g->frame = 1;
        return false;
    } else if (is_s2_dir(cell)) {
        // mananca sarpele 2!
        g->grow1 += g->s2_size;
        clear_snake2(g);
        place_food(g->grid, g->s1_size + g->s2_size);
    }
    // else Grid_Empty → normal

    g->s1_head = next;
    g->grid[g->s1_head.y][g->s1_head.x] = g->s1_dir;

    // coada
    if (cell == Grid_Food || g->grow1 > 0) {
        if (cell != Grid_Food && g->grow1 > 0) { g->grow1--; g->s1_size++; }
    } else {
        Grid_Type td = g->grid[g->s1_tail.y][g->s1_tail.x];
        g->grid[g->s1_tail.y][g->s1_tail.x] = Grid_Empty;
        g->s1_tail = point_move(g->s1_tail, td);
    }

    // decrementeaza timere power-up
    if (g->pu1.speed_timer > 0) g->pu1.speed_timer--;
    if (g->pu1.ghost_timer > 0) g->pu1.ghost_timer--;

    return true;
}

static bool step_snake2(GameState *g) {
    if (!g->s2_alive) return true;

    if (g->pu2.reverse_pending) {
        g->s2_dir = opposite_dir(g->s2_dir);
        g->pu2.reverse_pending = 0;
    }

    g->grid[g->s2_head.y][g->s2_head.x] = g->s2_dir;
    Point next = point_move(g->s2_head, g->s2_dir);

    if (g->pu2.ghost_timer > 0) {
        if (next.x < 0) next.x = D-1;
        if (next.x >= D) next.x = 0;
        if (next.y < 0) next.y = D-1;
        if (next.y >= D) next.y = 0;
    } else {
        if (next.x < 0 || next.x >= D || next.y < 0 || next.y >= D) {
            clear_snake2(g);
            g->scene = Scene_Lost2;
            g->frame = 1;
            return false;
        }
    }

    Grid_Type cell = g->grid[next.y][next.x];

    if (cell == Grid_Food) {
        g->s2_size++;
        if (g->s2_size == D*D) { g->scene = Scene_Win2; g->frame = 1; return false; }
        place_food(g->grid, g->s1_size + g->s2_size);
        place_powerup(g->grid, g->s1_size + g->s2_size);
    } else if (cell == Grid_PowerUp_Speed) {
        g->pu2.speed_timer = 300;
    } else if (cell == Grid_PowerUp_Ghost) {
        g->pu2.ghost_timer = 150;
    } else if (cell == Grid_PowerUp_Reverse) {
        g->pu1.reverse_pending = 1;
    } else if (is_s2_dir(cell)) {
        clear_snake2(g);
        g->scene = Scene_Lost2;
        g->frame = 1;
        return false;
    } else if (is_s1_dir(cell)) {
        // mananca sarpele 1!
        g->grow2 += g->s1_size;
        clear_snake1(g);
        place_food(g->grid, g->s1_size + g->s2_size);
    }

    g->s2_head = next;
    g->grid[g->s2_head.y][g->s2_head.x] = g->s2_dir;

    if (cell == Grid_Food || g->grow2 > 0) {
        if (cell != Grid_Food && g->grow2 > 0) { g->grow2--; g->s2_size++; }
    } else {
        Grid_Type td = g->grid[g->s2_tail.y][g->s2_tail.x];
        g->grid[g->s2_tail.y][g->s2_tail.x] = Grid_Empty;
        g->s2_tail = point_move(g->s2_tail, td);
    }

    if (g->pu2.speed_timer > 0) g->pu2.speed_timer--;
    if (g->pu2.ghost_timer > 0) g->pu2.ghost_timer--;

    return true;
}

// ─── Update principal ────────────────────────────────────────────────────────
void game_update(GameState *g) {
    g->frame++;

    switch (g->scene) {
        case Scene_Menu: {
            if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER))
                game_init(g);
            if (g->frame % 30 == 0)
                g->show_instructions = !g->show_instructions;
            // animatii meniu
            g->mascot_offset += 0.5f * g->mascot_dir;
            if (g->mascot_offset >  20) g->mascot_dir = -1;
            if (g->mascot_offset < -20) g->mascot_dir =  1;
            if (g->frame % 20 == 0) g->tongue_anim = !g->tongue_anim;
            break;
        }
        case Scene_Game: {
            if (IsKeyPressed(KEY_Q)) { g->scene = Scene_Menu; break; }

            // input sarpe 1
            if (g->s1_alive) {
                if (IsKeyPressed(KEY_UP)    && g->s1_dir != Grid_South) g->s1_dir = Grid_North;
                if (IsKeyPressed(KEY_DOWN)  && g->s1_dir != Grid_North) g->s1_dir = Grid_South;
                if (IsKeyPressed(KEY_RIGHT) && g->s1_dir != Grid_West)  g->s1_dir = Grid_East;
                if (IsKeyPressed(KEY_LEFT)  && g->s1_dir != Grid_East)  g->s1_dir = Grid_West;
            }
            // input sarpe 2
            if (g->s2_alive) {
                if (IsKeyPressed(KEY_W) && g->s2_dir != Grid2_South) g->s2_dir = Grid2_North;
                if (IsKeyPressed(KEY_S) && g->s2_dir != Grid2_North) g->s2_dir = Grid2_South;
                if (IsKeyPressed(KEY_D) && g->s2_dir != Grid2_West)  g->s2_dir = Grid2_East;
                if (IsKeyPressed(KEY_A) && g->s2_dir != Grid2_East)  g->s2_dir = Grid2_West;
            }

            // capete simultane → draw
            if (g->s1_alive && g->s2_alive) {
                Point n1 = point_move(g->s1_head, g->s1_dir);
                Point n2 = point_move(g->s2_head, g->s2_dir);
                if (n1.x == n2.x && n1.y == n2.y) {
                    g->scene = Scene_Draw; g->frame = 1; break;
                }
            }

            // tick sarpe 1 (speed → la 15 frame-uri)
            int tick1 = (g->pu1.speed_timer > 0) ? 15 : 30;
            int tick2 = (g->pu2.speed_timer > 0) ? 15 : 30;

            if (g->frame % tick1 == 0 && g->s1_alive) {
                if (!step_snake1(g)) break;
            }
            if (g->frame % tick2 == 0 && g->s2_alive) {
                if (!step_snake2(g)) break;
            }

            // daca ambii au murit → draw
            if (!g->s1_alive && !g->s2_alive) {
                g->scene = Scene_Draw; g->frame = 1;
            }
            break;
        }
        case Scene_Lost:
        case Scene_Lost2:
        case Scene_Win:
        case Scene_Win2:
        case Scene_Draw: {
            if (g->frame % 180 == 0) g->scene = Scene_Menu;
            break;
        }
        default: break;
    }
}

// ─── Render ──────────────────────────────────────────────────────────────────
void draw_end_screen(const char *title, const char *result, Color col, int fc) {
    ClearBackground((Color){10,10,15,255});
    for(int i=0;i<800;i+=40) DrawLine(i,0,i,800,(Color){40,40,60,80});
    for(int i=0;i<800;i+=40) DrawLine(0,i,800,i,(Color){40,40,60,80});

    int tsize=40, tw=MeasureText(title,tsize);
    DrawText(title,(800-tw)/2,80,tsize,col);

    int msize=80, mw=MeasureText(result,msize);
    DrawText(result,(800-mw)/2-3,160,msize,(Color){col.r,col.g,col.b,80});
    DrawText(result,(800-mw)/2+3,160,msize,(Color){col.r,col.g,col.b,80});
    DrawText(result,(800-mw)/2,160,msize,col);

    int mx=400, my=320, wave=(fc%30<15)?10:-10;
    DrawRectangle(mx-60,my,20,20,col);
    DrawRectangle(mx-40,my+wave,20,20,col);
    DrawRectangle(mx-20,my,20,20,col);
    DrawRectangle(mx,my+wave,20,20,col);
    DrawRectangle(mx+20,my,20,20,col);
    DrawRectangle(mx+40,my,30,30,col);
    if(result[4]=='W'){
        DrawRectangle(mx+50,my+10,5,5,BLACK);
        DrawRectangle(mx+60,my+10,5,5,BLACK);
    } else {
        DrawText("X",mx+50,my+8,20,BLACK);
        DrawText("X",mx+62,my+8,20,BLACK);
    }

    const char *ret = "Se intoarce la meniu in 3s...";
    int rsz=18; int rw=MeasureText(ret,rsz);
    DrawText(ret,(800-rw)/2,680,rsz,(Color){180,180,180,200});
}

void draw_menu(GameState *g, int sw, int sh) {
    ClearBackground((Color){10,10,15,255});
    for(int i=0;i<sw;i+=40) DrawLine(i,0,i,sh,(Color){40,40,60,100});
    for(int i=0;i<sh;i+=40) DrawLine(0,i,sw,i,(Color){40,40,60,100});

    const char *title="SNAKE"; int fs=80;
    int w=MeasureText(title,fs);
    DrawText(title,(sw-w)/2,sh/4,fs,RED);

    int mx=sw/2+(int)g->mascot_offset, my=sh/2+60;
    int pulse=(g->frame%40<20)?2:0;
    DrawRectangle(mx-20-pulse,my-pulse,40+pulse*2,40+pulse*2,YELLOW);
    if(g->frame%80<70){
        DrawRectangle(mx-10,my+10,6,6,BLACK);
        DrawRectangle(mx+4, my+10,6,6,BLACK);
    } else {
        DrawRectangle(mx-10,my+14,6,2,BLACK);
        DrawRectangle(mx+4, my+14,6,2,BLACK);
    }
    if(g->tongue_anim){
        DrawRectangle(mx-2,my+40,4,12,RED);
        DrawRectangle(mx-6,my+52,4,4,RED);
        DrawRectangle(mx+2,my+52,4,4,RED);
    }
    int wave=(g->frame%30<15)?5:-5;
    DrawRectangle(mx-20,my+40,20,20,YELLOW);
    DrawRectangle(mx-40,my+40+wave,20,20,YELLOW);
    DrawRectangle(mx-40,my+60+wave,20,20,YELLOW);

    if(g->show_instructions){
        const char *msg=">> PRESS ENTER TO PLAY <<";
        int sz=30, mw=MeasureText(msg,sz);
        DrawText(msg,(sw-mw)/2,sh/2,sz,YELLOW);
    }

    // legenda power-ups
    DrawText("POWER-UPS:",20,sh-160,18,(Color){200,200,200,255});
    DrawRectangle(20,sh-135,16,16,(Color){0,255,255,255});
    DrawText("SPEED x2",42,sh-135,16,(Color){200,200,200,220});
    DrawRectangle(20,sh-110,16,16,(Color){180,0,255,255});
    DrawText("GHOST (trece ziduri)",42,sh-110,16,(Color){200,200,200,220});
    DrawRectangle(20,sh-85,16,16,(Color){255,165,0,255});
    DrawText("REVERSE adversar",42,sh-85,16,(Color){200,200,200,220});

    // snake decorativ stanga/dreapta
    DrawRectangle(100,sh/2,20,20,RED);
    DrawRectangle(120,sh/2,20,20,RED);
    DrawRectangle(140,sh/2,20,20,RED);
    DrawRectangle(140,sh/2+20,20,20,RED);
    DrawRectangle(sw-160,sh/2,20,20,YELLOW);
    DrawRectangle(sw-180,sh/2,20,20,YELLOW);
    DrawRectangle(sw-200,sh/2,20,20,YELLOW);
    DrawRectangle(sw-200,sh/2+20,20,20,YELLOW);

    const char *tip="EAT THE ENEMY"; int tsz=20;
    int tw=MeasureText(tip,tsz);
    DrawText(tip,(sw-tw)/2,sh-40,tsz,(Color){0,200,255,255});
}

void draw_game(const GameState *g, int sw, int sh, int start_d, int grid_d) {
    ClearBackground(BLACK);

    // scor + status power-ups
    DrawText(TextFormat("Snake 1: %d", g->s1_size), PozScorW, PozScorH, 28, RED);
    DrawText(TextFormat("Snake 2: %d", g->s2_size), sw/2+PozScorW, PozScorH, 28, YELLOW);

    if (g->pu1.speed_timer > 0)
        DrawText(TextFormat("SPD:%d", g->pu1.speed_timer/30+1), PozScorW, PozScorH+32, 18, (Color){0,255,255,255});
    if (g->pu1.ghost_timer > 0)
        DrawText(TextFormat("GHO:%d", g->pu1.ghost_timer/30+1), PozScorW+70, PozScorH+32, 18, (Color){180,0,255,255});
    if (g->pu2.speed_timer > 0)
        DrawText(TextFormat("SPD:%d", g->pu2.speed_timer/30+1), sw/2+PozScorW, PozScorH+32, 18, (Color){0,255,255,255});
    if (g->pu2.ghost_timer > 0)
        DrawText(TextFormat("GHO:%d", g->pu2.ghost_timer/30+1), sw/2+PozScorW+70, PozScorH+32, 18, (Color){180,0,255,255});

    // grila
    for(int yi=0;yi<D;yi++){
        int yr=start_d+(yi*grid_d);
        for(int xi=0;xi<D;xi++){
            int xr=start_d+(xi*grid_d);
            Color c = {20,20,40,255}; // empty
            switch(g->grid[yi][xi]){
                case Grid_Food:
                    c = GREEN; break;
                case Grid_PowerUp_Speed:
                    c = (Color){0,255,255,255}; break;
                case Grid_PowerUp_Ghost:
                    c = (Color){180,0,255,255}; break;
                case Grid_PowerUp_Reverse:
                    c = (Color){255,165,0,255}; break;
                case Grid_North: case Grid_South:
                case Grid_East:  case Grid_West:
                    c = RED; break;
                case Grid2_North: case Grid2_South:
                case Grid2_East:  case Grid2_West:
                    c = YELLOW; break;
                case Grid_Empty: default: break;
            }
            DrawRectangle(xr,yr,grid_d-1,grid_d-1,c);
        }
    }
    // cap snake1 mai luminos
    if(g->s1_alive){
        int xr=start_d+g->s1_head.x*grid_d;
        int yr=start_d+g->s1_head.y*grid_d;
        DrawRectangle(xr,yr,grid_d-1,grid_d-1,(Color){255,80,80,255});
    }
    if(g->s2_alive){
        int xr=start_d+g->s2_head.x*grid_d;
        int yr=start_d+g->s2_head.y*grid_d;
        DrawRectangle(xr,yr,grid_d-1,grid_d-1,(Color){255,255,80,255});
    }

    // ghost overlay
    if(g->pu1.ghost_timer>0){
        int xr=start_d+g->s1_head.x*grid_d;
        int yr=start_d+g->s1_head.y*grid_d;
        DrawRectangleLines(xr,yr,grid_d,grid_d,(Color){180,0,255,180});
    }
    if(g->pu2.ghost_timer>0){
        int xr=start_d+g->s2_head.x*grid_d;
        int yr=start_d+g->s2_head.y*grid_d;
        DrawRectangleLines(xr,yr,grid_d,grid_d,(Color){180,0,255,180});
    }

    // border arena
    DrawRectangleLines(start_d,start_d,D*grid_d,D*grid_d,(Color){80,80,120,255});

    // Q = meniu
    DrawText("[Q] Meniu", sw-130, sh-30, 16, (Color){120,120,120,200});
}