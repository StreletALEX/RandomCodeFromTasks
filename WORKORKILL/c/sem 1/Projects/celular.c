#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // for usleep (optional, to slow down output)

#define CELL_COUNT 100  // width of the row in terminal
#define GENERATIONS 200 // number of generations

// Rule 110 table
int RULE[8] = {
    0, // 000
    1, // 001
    1, // 010
    1, // 011
    0, // 100
    1, // 101
    1, // 110
    0  // 111
};

// Compute next generation
void next_generation(int *cells, int *new_cells)
{
    for (int i = 0; i < CELL_COUNT; i++)
    {
        int left = cells[(i - 1 + CELL_COUNT) % CELL_COUNT];
        int center = cells[i];
        int right = cells[(i + 1) % CELL_COUNT];

        int index = (left << 2) | (center << 1) | right;
        new_cells[i] = RULE[index];
    }
}

int main()
{
    int cells[CELL_COUNT];
    int new_cells[CELL_COUNT];

    // First generation: one pixel at the end
    for (int i = 0; i < CELL_COUNT - 1; i++)
        cells[i] = 0;
    cells[CELL_COUNT - 1] = 1;

    // Run generations
    for (int g = 0; g < GENERATIONS; g++)
    {
        // Print current generation
        for (int i = 0; i < CELL_COUNT; i++)
        {
            if (cells[i] == 1)
                printf("#");
            else
                printf(" ");
        }
        printf("\n");

        // Compute next generation
        next_generation(cells, new_cells);

        // Copy new_cells into cells
        for (int i = 0; i < CELL_COUNT; i++)
            cells[i] = new_cells[i];

        // Optional: slow down output
        usleep(50000); // 50 milliseconds
    }

    return 0;
}
