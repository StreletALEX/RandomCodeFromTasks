#include <stdio.h>
#include <unistd.h>
// 4.5 sastantua
int main()
{
    int size;
    scanf("%d", &size);

    if (size <= 0)
    {
        return 0;
    }
    // ===== Calcularea datelor =====
    int stars[1000]; // Cate stele are fiecare rand
    int s = 1;       // numarul de stele
    int rand = 0;    // indexul la rand

    for (int t = 1; t <= size; t++)
    {
        // calcularea stelelor intr-o sectiune
        for (int l = 0; l < t + 2; l++)
        {
            stars[rand] = s;
            rand++;
            s += 2;
        }

        // calcularea dimensiunii la urmatoarei sectiuni
        if (t < size)
        {
            // daca sectiunea urmatoare e impar adauga 2 stele prin parti
            s += t + 1 + (((t + 1) % 2) ? 1 : 2);
        }
    }
    // ===============

    int door = (size % 2 == 1) ? size : size - 1; // inaltimea si laatimea usii (size * size) trebuie sa fie impara
    int door_start = rand - door;                 // randul de unde se incepe usa
    int maner = door_start + door / 2;            // randul manerului
    // printarea piramidei
    for (int r = 0; r < rand; r++)
    {
        for (int i = 0; i < ((stars[rand - 1] - stars[r]) / 2); i++)
            printf(" ");

        printf("/");

        // daca suntem in randul usii
        if (r >= door_start)
        {
            // Stanga de la usa
            for (int i = 0; i < ((stars[r] - door) / 2); i++)
                printf("*");

            // usa
            for (int j = 0; j < door; j++)
            {
                if (door > 3 && r == maner && j == door - 2)
                    printf("$");
                else
                    printf("|");
            }

            // Dreapta de la usa
            for (int i = 0; i < (stars[r] - ((stars[r] - door) / 2) - door); i++)
                printf("*");
        }
        else
        {
            // printarea stelelor foara usa
            for (int i = 0; i < stars[r]; i++)
                printf("*");
        }

        printf("\\\n");
    }
    fflush(stdout);

    sleep(2);
    return 0;
}