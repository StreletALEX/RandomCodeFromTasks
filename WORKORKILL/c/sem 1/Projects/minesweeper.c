#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define ROWS 10
#define COLS 10
#define MINES 15

typedef struct
{
    bool is_mine;
    bool is_revealed;
    bool is_flagged;
    int adjacent_mines;
} Cell;

Cell board[ROWS][COLS];
char display[ROWS][COLS]; // What player sees

void init_board()
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            board[i][j] = (Cell){false, false, false, 0};
            display[i][j] = '.';
        }
    }
}

void place_mines(int avoid_r, int avoid_c)
{
    int placed = 0;
    while (placed < MINES)
    {
        int r = rand() % ROWS;2
        int c = rand() % COLS;
        if (!board[r][c].is_mine && !(r == avoid_r && c == avoid_c))
        {
            board[r][c].is_mine = true;
            placed++;
        }
    }
}

void calculate_adjacent()
{
    int dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
    int dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (board[i][j].is_mine)
                continue;
            int count = 0;
            for (int d = 0; d < 8; d++)
            {
                int ni = i + dr[d];
                int nj = j + dc[d];
                if (ni >= 0 && ni < ROWS && nj >= 0 && nj < COLS && board[ni][nj].is_mine)
                    count++;
            }
            board[i][j].adjacent_mines = count;
        }
    }
}

void reveal(int r, int c)
{
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS || board[r][c].is_revealed)
        return;

    board[r][c].is_revealed = true;

    if (board[r][c].is_mine)
        return;

    if (board[r][c].adjacent_mines > 0)
    {
        display[r][c] = '0' + board[r][c].adjacent_mines;
        return;
    }

    display[r][c] = ' ';

    int dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
    int dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};
    for (int d = 0; d < 8; d++)
    {
        reveal(r + dr[d], c + dc[d]);
    }
}

int count_flags()
{
    int flags = 0;
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            if (board[i][j].is_flagged)
                flags++;
    return flags;
}

bool check_win()
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (!board[i][j].is_mine && !board[i][j].is_revealed)
                return false;
        }
    }
    return true;
}

void print_board(bool game_over)
{
    printf("\n   ");
    for (int j = 0; j < COLS; j++)
        printf(" %d ", j);
    printf("\n   ");
    for (int j = 0; j < COLS; j++)
        printf("___");
    printf("\n");

    for (int i = 0; i < ROWS; i++)
    {
        printf("%2d|", i);
        for (int j = 0; j < COLS; j++)
        {
            if (board[i][j].is_revealed)
            {
                if (board[i][j].is_mine)
                    printf(" * ");
                else if (board[i][j].adjacent_mines == 0)
                    printf("   ");
                else
                    printf(" %d ", board[i][j].adjacent_mines);
            }
            else
            {
                if (game_over && board[i][j].is_mine)
                    printf(" * ");
                else if (board[i][j].is_flagged)
                    printf(" F ");
                else
                    printf(" %c ", display[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n   Mines: %d   Flags: %d\n\n", MINES, count_flags());
}

int main()
{
    srand(time(NULL));
    init_board();

    printf("==================================\n");
    printf("   MINESWEEPER - C + struct EDITION   \n");
    printf("==================================\n");
    printf("Commands:\n");
    printf("  r row col   -> reveal cell\n");
    printf("  f row col   -> toggle flag\n");
    printf("  q           -> quit\n\n");

    bool first_click = true;
    bool game_over = false;
    bool won = false;
    time_t start_time = 0;

    while (!game_over)
    {
        print_board(game_over);
        if (start_time == 0)
            start_time = time(NULL);

        printf("> ");
        char cmd;
        scanf(" %c", &cmd);

        if (cmd == 'q')
        {
            printf("See you next time!\n");
            break;
        }

        int r, c;
        if (cmd == 'f' || cmd == 'r')
        {
            if (scanf("%d %d", &r, &c) != 2 || r < 0 || r >= ROWS || c < 0 || c >= COLS)
            {
                printf("Invalid coordinates!\n");
                while (getchar() != '\n')
                    ;
                continue;
            }

            if (cmd == 'f')
            {
                if (board[r][c].is_revealed)
                {
                    printf("Can't flag a revealed cell!\n");
                }
                else
                {
                    board[r][c].is_flagged = !board[r][c].is_flagged;
                    printf("Flag %s at (%d,%d)\n", board[r][c].is_flagged ? "placed" : "removed", r, c);
                }
            }
            else
            { // 'r'
                if (board[r][c].is_revealed)
                {
                    printf("Already revealed!\n");
                    continue;
                }
                if (board[r][c].is_flagged)
                {
                    printf("Remove flag first!\n");
                    continue;
                }

                if (first_click)
                {
                    place_mines(r, c);
                    calculate_adjacent();
                    first_click = false;
                }

                if (board[r][c].is_mine)
                {
                    game_over = true;
                    printf("\nBOOM! You hit a mine at (%d,%d)!\n", r, c);
                }
                else
                {
                    reveal(r, c);
                    if (check_win())
                    {
                        game_over = true;
                        won = true;
                    }
                }
            }
        }
        else
        {
            printf("Unknown command. Use 'r row col' or 'f row col'\n");
            while (getchar() != '\n')
                ;
        }
    }

    print_board(true);

    if (won)
    {
        time_t end = time(NULL);
        printf("\nCONGRATULATIONS! You won in %ld seconds!\n", end - start_time);
    }
    else if (game_over)
    {
        printf("\nGame Over! Try again!\n");
    }

    return 0;
}