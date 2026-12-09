#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 3
#define CELL 100
#define WINW (CELL * SIZE)
#define WINH (CELL * SIZE + 50) // extra space for reset button

// --- Game logic ---
int check_win(int arr[3][3], int who)
{
    for (int i = 0; i < SIZE; i++)
        if (arr[0][i] == who && arr[1][i] == who && arr[2][i] == who)
            return 1;
    for (int i = 0; i < SIZE; i++)
        if (arr[i][0] == who && arr[i][1] == who && arr[i][2] == who)
            return 1;
    if (arr[0][0] == who && arr[1][1] == who && arr[2][2] == who)
        return 1;
    if (arr[0][2] == who && arr[1][1] == who && arr[2][0] == who)
        return 1;
    return 0;
}

int block(int arr[3][3], int *xtemp, int *ytemp)
{
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (arr[i][j] == 0)
            {
                arr[i][j] = 1;
                if (check_win(arr, 1))
                {
                    *xtemp = i;
                    *ytemp = j;
                    arr[i][j] = 0;
                    return 1;
                }
                arr[i][j] = 0;
            }
    return 0;
}

int Owin(int arr[3][3], int *xtemp, int *ytemp)
{
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (arr[i][j] == 0)
            {
                arr[i][j] = 2;
                if (check_win(arr, 2))
                {
                    *xtemp = i;
                    *ytemp = j;
                    arr[i][j] = 0;
                    return 1;
                }
                arr[i][j] = 0;
            }
    return 0;
}

// --- Drawing ---
void draw_grid(SDL_Renderer *r)
{
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    for (int i = 1; i < SIZE; i++)
    {
        SDL_RenderDrawLine(r, i * CELL, 0, i * CELL, CELL * SIZE);
        SDL_RenderDrawLine(r, 0, i * CELL, CELL * SIZE, i * CELL);
    }
}

void draw_X(SDL_Renderer *r, int i, int j)
{
    SDL_SetRenderDrawColor(r, 200, 0, 0, 255);
    int x1 = j * CELL + 20, y1 = i * CELL + 20;
    int x2 = (j + 1) * CELL - 20, y2 = (i + 1) * CELL - 20;
    SDL_RenderDrawLine(r, x1, y1, x2, y2);
    SDL_RenderDrawLine(r, x1, y2, x2, y1);
}

void draw_O(SDL_Renderer *r, int i, int j)
{
    SDL_SetRenderDrawColor(r, 0, 0, 90, 255);
    int cx = j * CELL + CELL / 2, cy = i * CELL + CELL / 2;
    int radius = CELL / 2 - 20;
    for (int a = 0; a < 360; a += 4)
    {
        double rad = a * 3.14159 / 180;
        int x = cx + (int)(cos(rad) * radius);
        int y = cy + (int)(sin(rad) * radius);
        SDL_RenderDrawPoint(r, x, y);
    }
}

void draw_reset_button(SDL_Renderer *r)
{
    SDL_Rect rect = {WINW / 2 - 50, WINH - 40, 100, 30};
    SDL_SetRenderDrawColor(r, 180, 180, 180, 255);
    SDL_RenderFillRect(r, &rect);

    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderDrawRect(r, &rect);
    // Could add text with SDL_ttf here, but rectangle is clickable
}

// --- Main ---
int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    srand(time(NULL));

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 1;
    }
    SDL_Window *win = SDL_CreateWindow("Tic Tac Toe", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINW, WINH, 0);
    SDL_Renderer *r = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);

    int arr[SIZE][SIZE] = {0};
    int result = 0, running = 1;
    int move_count = 0;

    while (running)
    {
        SDL_Event e;
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
                running = 0;

            else if (e.type == SDL_MOUSEBUTTONDOWN)
            {
                int x = e.button.x;
                int y = e.button.y;

                // Click reset button
                if (x >= WINW / 2 - 50 && x <= WINW / 2 + 50 && y >= WINH - 40 && y <= WINH - 10)
                {
                    for (int i = 0; i < SIZE; i++)
                        for (int j = 0; j < SIZE; j++)
                            arr[i][j] = 0;
                    result = 0;
                    move_count = 0;
                    continue;
                }

                // Click grid
                if (result == 0 && x < CELL * SIZE && y < CELL * SIZE)
                {
                    int j = x / CELL;
                    int i = y / CELL;
                    if (arr[i][j] == 0)
                    {
                        arr[i][j] = 1;
                        move_count++;
                        if (check_win(arr, 1))
                        {
                            result = 1;
                            break;
                        }

                        // AI move
                        if (move_count <= 4)
                        {
                            int xt = -1, yt = -1;
                            if (Owin(arr, &xt, &yt))
                                arr[xt][yt] = 2;
                            else if (block(arr, &xt, &yt))
                                arr[xt][yt] = 2;
                            else if (move_count == 1 && arr[1][1] == 0)
                                arr[1][1] = 2;
                            else if (move_count == 1 && arr[1][1] == 1)
                                arr[2][2] = 2;
                            else if (move_count == 2 && ((arr[0][0] == 1 && arr[2][2] == 1) || (arr[0][2] == 1 && arr[2][0] == 1)))
                                arr[2][1] = 2;
                            else if (move_count == 2 && (arr[0][0] == 1 && arr[1][1] == 1))
                            {
                                arr[2][0] = 2;
                            }

                            else
                            {
                                int rx, ry;
                                do
                                {
                                    rx = rand() % 3;
                                    ry = rand() % 3;
                                } while (arr[rx][ry] != 0);
                                arr[rx][ry] = 2;
                            }
                            if (check_win(arr, 2))
                                result = 2;
                        }
                    }
                }
            }
        }

        // --- Draw ---
        SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
        SDL_RenderClear(r);
        draw_grid(r);

        for (int i = 0; i < SIZE; i++)
            for (int j = 0; j < SIZE; j++)
            {
                if (arr[i][j] == 1)
                    draw_X(r, i, j);
                else if (arr[i][j] == 2)
                    draw_O(r, i, j);
            }

        draw_reset_button(r);
        SDL_RenderPresent(r);
        SDL_Delay(10);
    }

    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
