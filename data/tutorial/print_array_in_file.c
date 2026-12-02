#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// записать массив в файл
void main()
{
    int x, y, z, j;

    printf("input amount of numbers:");
    scanf_s("%d", &j);
    printf("input numbers:");
    FILE*F=fopen("4.file.txt", "w");

     for(y = 0; y<j;)
    {
        printf("\nz[%d]=", y);
        scanf_s("%d", &x);
       fprintf(F, "%d", x);
       y++;
    }

    fclose(F);
}