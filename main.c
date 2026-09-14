#include <stdio.h>

#define HEIGHT 20
#define WIDTH 10

void 
print_playfield(const char playfield[HEIGHT][WIDTH])
{
        for (int i = 0; i < HEIGHT; ++i)
        {
                for (int j = 0; j < WIDTH; ++j)
                {
                        printf("%c", playfield[i][j]);
                }

                printf("\n");
        }
}

int
main()
{
        char playfield[HEIGHT][WIDTH] = { 0 };
        print_playfield(playfield);

        return 0;
}
