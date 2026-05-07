
#include "raylib.h"
#include <assert.h>
#include <stddef.h>
#include <time.h>
#include<stdio.h>
#define D 15//Dimensions of the grid
#define PozScorW 20
#define PozScorH 30
typedef struct{
    int x;
    int y;
}Point;//coord snake
typedef enum
{
    Grid_Empty=0,
    Grid_Food,
    Grid_North,
    Grid_South,
    Grid_East,
    Grid_West,   
    //////////////////
    Grid2_North,
    Grid2_South,
    Grid2_East,
    Grid2_West

}Grid_Type;

static inline Point point_plus_direction(Point p,Grid_Type t)
{
    Point new_p=p;
    switch(t)
    {
        case Grid_North:
        case Grid2_North:
            --new_p.y;
            break;
        case Grid_South:
        case Grid2_South:
            ++new_p.y;
            break;
        case Grid_East:
        case Grid2_East:
            ++new_p.x;
            break;
        case Grid_West:
        case Grid2_West:
            --new_p.x;
            break;
        case Grid_Empty:
        case Grid_Food:
        default:
            return p;//This should never happen, as the snake should only move in one of the four directions
            break;
        
    }
    return new_p;
}
typedef enum{
    Scene_Menu=0,
    Scene_Game,
    Scene_Win,
    Scene_Lost,
    Scene_Lost2,
    Scene_Win2,
    Scene_Draw
}Scene;

static inline void place_food( Grid_Type grid[D][D], const int snake_size)
{   
    Point p;
    if(D*D/3 < snake_size )//snake e foarte mare, e ineficient a ghicesti o pozitie pentru mancare
    {
        Point points[D*D];
        int len=0;
        for(size_t y=0;y<D;++y)
        {
            for(size_t x=0; x<D; ++x)
            {
                if(grid[y][x]==Grid_Empty){
                    points[len].x=x;
                    points[len].y=y;
                    ++len;
                }
            }
        }
      
        p=points[GetRandomValue(0,len-1)];
        
        
    }
    else//practic pune random mancarea
    {
        
        do{
            p.x= GetRandomValue(0,D-1);
            p.y= GetRandomValue(0,D-1);   
        }while(grid[p.y][p.x]!=Grid_Empty);

        
    }

    grid[p.y][p.x]=Grid_Food;
   
} 
void DrawEndScreen(const char* title, const char* result, Color col, int frame_count)
{
    ClearBackground((Color){10,10,15,255});

    // grid subtil
    for(int i=0;i<800;i+=40)
        DrawLine(i,0,i,800,(Color){40,40,60,80});
    for(int i=0;i<800;i+=40)
        DrawLine(0,i,800,i,(Color){40,40,60,80});

    // titlu (SNAKE 1 / 2)
    int tsize = 40;
    int tw = MeasureText(title, tsize);
    DrawText(title, (800 - tw)/2, 80, tsize, col);

    // rezultat (YOU WON / LOST)
    int msize = 80;
    int mw = MeasureText(result, msize);

    // glow
    DrawText(result, (800-mw)/2 - 3, 160, msize, (Color){col.r,col.g,col.b,80});
    DrawText(result, (800-mw)/2 + 3, 160, msize, (Color){col.r,col.g,col.b,80});
    DrawText(result, (800-mw)/2, 160, msize, col);

    // mascotă
    int mx = 400;
    int my = 320;

    int wave = (frame_count % 30 < 15) ? 10 : -10;

    DrawRectangle(mx-60, my, 20,20,col);
    DrawRectangle(mx-40, my+wave,20,20,col);
    DrawRectangle(mx-20, my,20,20,col);
    DrawRectangle(mx, my+wave,20,20,col);
    DrawRectangle(mx+20, my,20,20,col);

    // cap
    DrawRectangle(mx+40, my,30,30,col);

    if(result[4] == 'W') // WON
    {
        DrawRectangle(mx+50, my+10,5,5,BLACK);
        DrawRectangle(mx+60, my+10,5,5,BLACK);
    }
    else // LOST (ochi X)
    {
        DrawText("X", mx+50, my+8, 20, BLACK);
        DrawText("X", mx+62, my+8, 20, BLACK);
    }
}
int main(void)
{
    //pt personaj
    float mascot_offset = 0.0f;
    float mascot_dir = 1.0f;
    int tongue_anim = 0;

    bool snake2_eats_snake=0,snake_eats_snake2=0;

    int grow_counter_1=0;
    int grow_counter_2=0;

    bool snake_alive=1, snake2_alive=1;


    const int screenWidth = 800;
    const int screenHeight = 800;

    const int start_d=(int)(screenWidth*0.1f);//The distance from the edge of the screen to the start of the playable area
    const int play_d=(int)(screenWidth*0.8f);//The size of the playable area, which is a square
    const int grid_d=play_d/D;//The size of each cell in the grid
    unsigned int frame_count = 0;

    int snake_size;//size of the snake
    Point snake_head;//capul snake
    Point snake_tail;//coada snake
    Grid_Type snake_direction;//direcția în care se mișcă șarpele

    Grid_Type grid[D][D]={0};//The grid of the game, initially empty

    ///////////////////////////////////////////////
    //date al 2-lea sarpe
    Point snake2_head;
    Point snake2_tail;
    Grid_Type snake2_direction;
    int snake2_size;
    ////////////////////////////////////////////////


    bool show_menu_instructions=true;//Whether to show the instructions in the menu scene or not

    Scene current_scene = Scene_Menu;//The game starts in the menu scene

    InitWindow(screenWidth, screenHeight, "Snake");

    SetTargetFPS(60);

    SetRandomSeed(time(NULL));

    while (!WindowShouldClose())
    {
        ++frame_count;
        ////////////////////////////////////////////////////////////////////////
        ////Update the game
            switch(current_scene)
            {
                case Scene_Menu:
                {
                   if(IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER))
                   {
                        current_scene = Scene_Game;
                        snake_size=1;
                        snake_head.x=D/2+1;
                        snake_head.y=D/2;
                        snake_tail=snake_head;
                        snake_direction=Grid_North;

                        //////////////////////////////////////
                        //initializare sarpe 2 
                        snake2_head.x = D/2 - 1;
                        snake2_head.y = D/2;
                        snake2_tail = snake2_head;
                        snake2_direction = Grid2_East;
                        snake2_size = 1;


                        for(size_t y=0;y<D;++y)
                        {
                            for(size_t x=0;x<D;++x)
                            {
                                grid[y][x]=Grid_Empty;
                            }
                        }
                        snake2_eats_snake=0;
                        snake_eats_snake2=0;

                        grow_counter_1=0;
                        grow_counter_2=0;

                        grid[snake_head.y][snake_head.x]=snake_direction;
                        grid[snake2_head.y][snake2_head.x] = snake2_direction;
                        place_food(grid, snake_size+snake2_size);
                        place_food(grid, snake_size+snake2_size);
                        

                        frame_count=1;//Reset the frame count when starting the game, so that the instructions toggle in the menu doesn't affect the game
                   }
                   if(frame_count%30==0)
                   {
                        show_menu_instructions=!show_menu_instructions;//Toggle the instructions every 30 frames,practic se misca
                   }
                    break;
                }
                case Scene_Game:
                { 
                    if(IsKeyPressed(KEY_Q))
                    {
                        current_scene = Scene_Menu;
                    }
                    if(!snake2_eats_snake)
                    {
                        if(IsKeyPressed(KEY_UP)  && grid[snake_head.y][snake_head.x]!=Grid_South)
                        {
                            
                            snake_direction=Grid_North;
                        }
                        else if(IsKeyPressed(KEY_DOWN) && grid[snake_head.y][snake_head.x]!=Grid_North)
                        {
                            snake_direction=Grid_South;
                        }
                        else if(IsKeyPressed(KEY_RIGHT)  && grid[snake_head.y][snake_head.x]!=Grid_West)
                        {
                            snake_direction=Grid_East;
                        }
                        else if(IsKeyPressed(KEY_LEFT) && grid[snake_head.y][snake_head.x]!=Grid_East)
                        {
                            snake_direction=Grid_West;
                        }
                    }
                    /////////////////////////////////////////////////////////////////////
                    //////controale pt snake 2
                    if(!snake_eats_snake2)
                    {
                        if(IsKeyPressed(KEY_W) && grid[snake2_head.y][snake2_head.x]!=Grid2_South)
                        {
                            snake2_direction=Grid2_North;
                        }
                        else if(IsKeyPressed(KEY_S) && grid[snake2_head.y][snake2_head.x]!=Grid2_North)
                        {
                            snake2_direction=Grid2_South;
                        }
                        else if(IsKeyPressed(KEY_D) && grid[snake2_head.y][snake2_head.x]!=Grid2_West)
                        {
                            snake2_direction=Grid2_East;
                        }
                        else if(IsKeyPressed(KEY_A) && grid[snake2_head.y][snake2_head.x]!=Grid2_East)
                        {
                            snake2_direction=Grid2_West;
                        } 
                    }       
                    ///////////////////////////////////////////////////////////////////   
                    if(frame_count % 30 == 0)
                    {   
                        //ii plimba capul
                        grid[snake_head.y][snake_head.x]=snake_direction;//Update the grid with the new direction of the snake head
                        snake_head=point_plus_direction(snake_head, snake_direction);//Move the snake head in the direction it's moving
                         // 1. muți capul la al doilea
                        
                        //Point next1 = point_plus_direction(snake_head, snake_direction);
                        //Point next2 = point_plus_direction(snake2_head, snake2_direction);

                        //if(next1.x == next2.x && next1.y == next2.y)
                        //{
                            //current_scene=Scene_Draw;
                            //frame_count=1;
                        //}
                        if(snake_head.x == snake2_head.x && snake_head.y == snake2_head.y)
                        {
                            current_scene=Scene_Draw;
                            frame_count=1;
                        }
                        /*
                        snake_eats_snake2 = 0;

                        if(grid[snake_head.y][snake_head.x] >= Grid2_North &&
                        grid[snake_head.y][snake_head.x] <= Grid2_West)
                        {
                            snake_eats_snake2 = 1;
                        } 
                            */
                        

                        
                        /*
                        if(grid[next1.y][next1.x] >= Grid2_North && grid[next1.y][next1.x] <= Grid2_West)
                        {
                            snake_eats_snake2=1;
                            
                        }
                        else if(grid[next2.y][next2.x] >= Grid_North && grid[next2.y][next2.x] <= Grid_West)
                        {
                            
                            snake2_eats_snake=1;
                        }
                            */
                        //////////////////
                        if(!snake2_eats_snake)
                        {
                            if(snake_head.x<0 || snake_head.x >=D || snake_head.y < 0 || snake_head.y >= D)
                            {
                                current_scene=Scene_Lost;
                                frame_count=1;
                            }
                            else
                            {
                                switch(grid[snake_head.y][snake_head.x])
                                {

                                case Grid_Food:
                                {
                                    ++snake_size;

                                   
                                    //cand daam de mancare nu se goleste patratul de coada, aparent snakeul creste
                                    if(snake_size==D*D)
                                    {
                                        current_scene=Scene_Win;
                                        frame_count=1;
                                    }
                                    else
                                    {
                                        place_food(grid, snake_size+snake2_size);
                                    }
                                    break;
                                }
                                case Grid_North:
                                case Grid_East:
                                case Grid_South:
                                case Grid_West:
                                {
                                    current_scene=Scene_Lost;
                                    frame_count=1;
                                    break;
                                }
                                ////
                                
                                //dc nu e nimic acolo nu ne pasa 
                                
                                /////////////////////////
                                //dc e corp de alt snake
                                case Grid2_North:
                                case Grid2_South:
                                case Grid2_East:
                                case Grid2_West:
                                {
                                    //if(snake_e)
                                snake_eats_snake2 = 1;
                                grow_counter_1 += snake2_size;
                                if(snake_size==D*D)
                                    {
                                        current_scene=Scene_Win;
                                        frame_count=1;
                                    }
                                    else
                                    {
                                        place_food(grid, snake_size+snake2_size);
                                    }
                                    for(int y = 0; y < D; y++)
                                    {
                                        for(int x = 0; x < D; x++)
                                        {
                                            if(grid[y][x] == Grid2_North ||
                                            grid[y][x] == Grid2_South ||
                                            grid[y][x] == Grid2_East ||
                                            grid[y][x] == Grid2_West)
                                            {
                                                grid[y][x] = Grid_Empty;
                                            }
                                        }
                                    }
                                    snake2_size = 0;
                                    snake2_direction=Grid_Empty;

                                    break;
                                }
                                case Grid_Empty:{
                                    if(grow_counter_1>0){
                                        grow_counter_1--;
                                        snake_size++;
                                    }
                                    else
                                    {
                                    //ii trage coada dupa el
                                    Grid_Type temp_dir=grid[snake_tail.y][snake_tail.x];//Get the direction of the snake tail, which is the direction of the next cell in the snake body
                                    grid[snake_tail.y][snake_tail.x]=Grid_Empty;//Clear the cell of the snake tail, as it will move forward
                                    snake_tail=point_plus_direction(snake_tail, temp_dir);//Move the snake tail in the direction of the next cell in the snake body
                                    }
                                }
                                default:
                                break;
                                }
                                grid[snake_head.y][snake_head.x]=snake_direction;

                            }
                        }
                        

                        
                        
                        if(!snake2_eats_snake)
                        {
                            // ================= SNAKE 2 =================
                            grid[snake2_head.y][snake2_head.x]=snake2_direction;//Update the grid with the new direction of the snake head
                            snake2_head=point_plus_direction(snake2_head, snake2_direction);
                           

                            // 2. verificare perete
                            if(snake2_head.x < 0 || snake2_head.x >= D || snake2_head.y < 0 || snake2_head.y >= D)
                            {
                                current_scene = Scene_Lost2;
                                frame_count = 1;
                            }
                            else
                            {
                                switch(grid[snake2_head.y][snake2_head.x])
                                {
                                    case Grid_Food:
                                    {
                                        ++snake2_size;

                                        if(snake2_size == D*D)
                                        {
                                            current_scene = Scene_Win2;
                                            frame_count = 1;
                                        }
                                        else
                                        {
                                            place_food(grid, snake2_size+snake_size);
                                        }
                                        grid[snake2_head.y][snake2_head.x] = snake2_direction;
                                        break;
                                    }

                                    //  coliziune (include și snake1 dacă ai enum separat)
                                    case Grid_North:
                                    case Grid_South:
                                    case Grid_East:
                                    case Grid_West:
                                    {
                                        snake2_eats_snake = 1;
                                        grow_counter_2 += snake_size;
                                        /*if(snake2_size==D*D)
                                            {
                                                current_scene=Scene_Win;
                                                frame_count=1;
                                            }
                                            else
                                            {
                                                place_food(grid, snake_size+snake2_size);
                                            }*/
                                            for(int y = 0; y < D; y++)
                                            {
                                                for(int x = 0; x < D; x++)
                                                {
                                                    if(grid[y][x] == Grid_North ||
                                                    grid[y][x] == Grid_South ||
                                                    grid[y][x] == Grid_East ||
                                                    grid[y][x] == Grid_West)
                                                    {
                                                        grid[y][x] = Grid_Empty;
                                                    }
                                                }
                                            }
                                            snake_size = 0;
                                            snake_direction=Grid_Empty;

                                        break;
                                    }
                                    case Grid2_North:
                                    case Grid2_South:
                                    case Grid2_East:
                                    case Grid2_West:
                                    {
                                        current_scene = Scene_Lost2;
                                        frame_count = 1;
                                        break;
                                    }

                                    case Grid_Empty:
                                    {
                                        if(grow_counter_2>0)
                                        {
                                            grow_counter_2--;
                                            snake2_size++;
                                        }
                                        /*
                                        else
                                        {
                                        // 3. mută coada
                                        Grid_Type temp_dir2 = grid[snake2_tail.y][snake2_tail.x];
                                        if(temp_dir2 == Grid_Empty || temp_dir2 == Grid_Food)
                                        {
                                            // fallback – nu miști coada dacă direcția e invalidă
                                        }
                                        */
                                        else
                                        {
                                            Grid_Type temp_dir2 = grid[snake2_tail.y][snake2_tail.x];
                                            grid[snake2_tail.y][snake2_tail.x] = Grid_Empty;
                                            snake2_tail = point_plus_direction(snake2_tail, temp_dir2);
                                        }
                                    
                                       break;
                                    }

                                    default:
                                        break;
                                }

                                // 4. marchezi noul cap
                                grid[snake2_head.y][snake2_head.x] = snake2_direction;
                            }
                        }
                        
  
                    }
                                


                    break;
                }
                case Scene_Lost:
                case Scene_Win:
                case Scene_Lost2:
                case Scene_Win2:
                case Scene_Draw:
                {
                    if(frame_count%90==0)
                    {
                        current_scene=Scene_Menu;
                    }
                    break;
                }
                
                {
                    break;
                }
                default:
                    break;
            } 
        ////////////////////////////////////////////////////////////////////////
        ////Render the game 

        BeginDrawing();
        ClearBackground(BLACK);
        switch(current_scene)
        {
            case Scene_Menu:
            {
               
               ClearBackground((Color){10, 10, 15, 255});

                //  GRID subtil (arcade vibe)
                for(int i = 0; i < screenWidth; i += 40)
                    DrawLine(i, 0, i, screenHeight, (Color){40, 40, 60, 100});

                for(int i = 0; i < screenHeight; i += 40)
                    DrawLine(0, i, screenWidth, i, (Color){40, 40, 60, 100});

                //  TITLU (glow)
                const char* title = "SNAKE";
                int fontSize = 80;
                int w = MeasureText(title, fontSize);

                int mx = screenWidth/2 + (int)mascot_offset;
                int my = screenHeight/2 + 60;

                //  HEAD (cu puls ușor)
                int pulse = (frame_count % 40 < 20) ? 2 : 0;
                DrawRectangle(mx - 20 - pulse, my - pulse, 40 + pulse*2, 40 + pulse*2, YELLOW);

                //  ochi (clipesc)
                if(frame_count % 80 < 70)
                {
                    DrawRectangle(mx - 10, my + 10, 6, 6, BLACK);
                    DrawRectangle(mx + 4, my + 10, 6, 6, BLACK);
                }
                else
                {
                    DrawRectangle(mx - 10, my + 14, 6, 2, BLACK);
                    DrawRectangle(mx + 4, my + 14, 6, 2, BLACK);
                }

                //  limbă animată
                if(tongue_anim)
                {
                    DrawRectangle(mx - 2, my + 40, 4, 12, RED);
                    DrawRectangle(mx - 6, my + 52, 4, 4, RED);
                    DrawRectangle(mx + 2, my + 52, 4, 4, RED);
                }

                // corp (se mișcă ușor)
                int wave = (frame_count % 30 < 15) ? 5 : -5;

                DrawRectangle(mx - 20, my + 40, 20, 20, YELLOW);
                DrawRectangle(mx - 40, my + 40 + wave, 20, 20, YELLOW);
                DrawRectangle(mx - 40, my + 60 + wave, 20, 20, YELLOW);
                
                 // text principal
                DrawText(title, (screenWidth - w)/2, screenHeight/4, fontSize, RED);

                // PRESS ENTER (clipire)
                if(show_menu_instructions)
                {
                    const char* msg = ">> PRESS ENTER TO PLAY <<";
                    int size = 30;
                    int mw = MeasureText(msg, size);

                    DrawText(msg, (screenWidth - mw)/2, screenHeight/2, size, YELLOW);
                }

                // snake decorativ stânga
                DrawRectangle(100, screenHeight/2, 20, 20, RED);
                DrawRectangle(120, screenHeight/2, 20, 20, RED);
                DrawRectangle(140, screenHeight/2, 20, 20, RED);
                DrawRectangle(140, screenHeight/2 + 20, 20, 20, RED);
                DrawRectangle(140, screenHeight/2 + 40, 20, 20, RED);

                //  snake decorativ dreapta
                DrawRectangle(screenWidth - 160, screenHeight/2, 20, 20, YELLOW);
                DrawRectangle(screenWidth - 180, screenHeight/2, 20, 20, YELLOW);
                DrawRectangle(screenWidth - 200, screenHeight/2, 20, 20, YELLOW);
                DrawRectangle(screenWidth - 200, screenHeight/2 + 20, 20, 20, YELLOW);
                DrawRectangle(screenWidth - 200, screenHeight/2 + 40, 20, 20, YELLOW);

                //  mesaj mic jos
                const char* tip = "EAT THE ENEMY";
                int tipSize = 20;
                int tw = MeasureText(tip, tipSize);

                DrawText(tip, (screenWidth - tw)/2, screenHeight - 40, tipSize, (Color){0, 200, 255, 255});
                /////////////////
                // mișcare stânga-dreapta
                mascot_offset += 0.5f * mascot_dir;

                if(mascot_offset > 20) mascot_dir = -1;
                if(mascot_offset < -20) mascot_dir = 1;

                // animație limbă
                if(frame_count % 20 == 0)
                    tongue_anim = !tongue_anim;
                break;

            }
            case Scene_Game:
            {
                ////////////////////////////
                //tine scor
                //const char* scor_snake[100];
                //sprintf(scor_snake, " SNAKE 1: %d", snake_size);
                //const int t_size_scor_1 = 20;
                //const int t_w_scor_1=MeasureText(scor_snake, t_size_scor_1);
                //DrawText(scor_snake, (screenWidth - 11 /*t_w_scor_1*/) /8, 0/*screenHeight/10*/, t_size_scor_1, RED);
                DrawText(TextFormat("Snake 1: %d", snake_size), PozScorW, PozScorH, 30, RED);
                DrawText(TextFormat("Snake 2: %d", snake2_size), screenWidth/2 +PozScorW, PozScorH, 30, YELLOW);
                for(int y_i=0;y_i<D;++y_i)
                {
                    const int y_r=start_d+(y_i*grid_d);
                    for(int x_i=0;x_i<D;++x_i)
                    {
                        const int x_r=start_d+(x_i*grid_d);
                        switch (grid[y_i][x_i])
                        {
                                break;
                            case Grid_Food:
                                DrawRectangle(x_r, y_r, grid_d-1, grid_d-1, GREEN);
                                break;
                            case Grid_North:
                            case Grid_South:
                            case Grid_East:
                            case Grid_West:
                                DrawRectangle(x_r, y_r, grid_d-1, grid_d-1, RED);
                                break;
                            case Grid2_North:
                            case Grid2_South:
                            case Grid2_East:
                            case Grid2_West:
                                DrawRectangle(x_r, y_r, grid_d-1, grid_d-1, YELLOW);
                                break;
                            case Grid_Empty:
                                DrawRectangle(x_r, y_r, grid_d-1, grid_d-1, BLUE);
                                break;
                            default:
                                break;
                            }

                    }
                 
                }
                
                break;
            }
            case Scene_Lost:
            {
                DrawEndScreen("SNAKE 1", "YOU LOST!", RED, frame_count);
                break;
                /*
                const char* title = "Snake 1, you Lost :(";
                const int t_size = 40;
                const int t_w=MeasureText(title, t_size);
                DrawText(title, (screenWidth - t_w) / 2, screenHeight/4, t_size, RED);
                break;
                */
            }
            case Scene_Lost2:
            {
                DrawEndScreen("SNAKE 2", "YOU LOST!", YELLOW, frame_count);
                break;
                /*
                const char* title = "Snake 2, you Lost :(";
                const int t_size = 40;
                const int t_w=MeasureText(title, t_size);
                DrawText(title, (screenWidth - t_w) / 2, screenHeight/4, t_size, RED);
                break;
                */
            }
            case Scene_Win:
            {
                DrawEndScreen("SNAKE 1", "YOU WON!", RED, frame_count);
                break;
                /*
                const char* title = "Snake 1, you Won!!!";
                const int t_size = 40;
                const int t_w=MeasureText(title, t_size);
                DrawText(title, (screenWidth - t_w) / 2, screenHeight/4, t_size, GREEN);
                break;
                */
            }
            case Scene_Win2:
            {
                DrawEndScreen("SNAKE 2", "YOU WON!", YELLOW, frame_count);
                break;

                /*
                const char* title = "Snake 2, you Won!!!";
                const int t_size = 40;
                const int t_w=MeasureText(title, t_size);
                DrawText(title, (screenWidth - t_w) / 2, screenHeight/4, t_size, GREEN);
                break;
                */
            }
            case Scene_Draw:
            {
                const char* title = "It's a draw.";
                const int t_size = 40;
                const int t_w=MeasureText(title, t_size);
                DrawText(title, (screenWidth - t_w) / 2, screenHeight/4, t_size, PINK);
                break;
            }
            default:
                break;
        }
        EndDrawing();
    }

    CloseWindow();

    return 0;
}