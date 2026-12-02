#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// запись n чисел в файл 
void main()
{
    int x, y, number;
    printf("input amount of numbers:");
    scanf_s("%d", &x);
    printf("input %d numbers", x);
    FILE*F=fopen("file.txt", "w");
    while (y<x)
    {
        scanf("%d", &number);
        fprintf(F, "%d", number);
        y++;
    }
    fclose(F);

}